
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/netlink.h>
#include <linux/skbuff.h>
#include <net/sock.h>
#include <net/net_namespace.h>
#include <linux/string.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Shoaib");
MODULE_DESCRIPTION("Kernel module for userspace communication through Netlink");
MODULE_VERSION("1.0");

#define NETLINK_USER 31
#define MAX_PAYLOAD 1024

static struct sock *nl_sk;

/*
 * Callback function.
 * Called when userspace sends a Netlink message.
 */

static void netlink_receive(struct sk_buff *skb)
{
    struct nlmsghdr *nlh;
    struct sk_buff *skb_out;

    u32 pid;
    int payload_len;
    int reply_len;
    int result;

    char *user_message;
    char reply[MAX_PAYLOAD];

    if (!skb) {
        pr_err("netlink_module: received empty skb\n");
        return;
    }

    /* Get Netlink message header */
    nlh = nlmsg_hdr(skb);

    if (!nlmsg_ok(nlh, skb->len)) {
        pr_err("netlink_module: invalid Netlink message\n");
        return;
    }

    /* Get sender port ID */
    pid = NETLINK_CB(skb).portid;

    /* Get payload length (header is already excluded) */
    payload_len = nlmsg_len(nlh);

    if (payload_len <= 0 || payload_len > MAX_PAYLOAD) {
        pr_err("netlink_module: invalid payload size: %d\n",
               payload_len);
        return;
    }

    user_message = (char *)nlmsg_data(nlh);

    /* Ensure null termination */
    if (user_message[payload_len - 1] == '\0') {
        payload_len--;
    }

    if (payload_len >= MAX_PAYLOAD) {
        pr_err("netlink_module: message too large\n");
        return;
    }

    user_message[payload_len] = '\0';

    pr_info("netlink_module: received from PID %u: %s\n",
            pid, user_message);

    /* Prepare response */
    reply_len = scnprintf(
        reply,
        sizeof(reply),
        "Kernel received: %s",
        user_message
    );

    /* Allocate response buffer */
    skb_out = nlmsg_new(reply_len + 1, GFP_KERNEL);

    if (!skb_out) {
        pr_err("netlink_module: failed to allocate skb\n");
        return;
    }

    /* Create Netlink message */
    nlh = nlmsg_put(
        skb_out,
        0,
        0,
        NLMSG_DONE,
        reply_len + 1,
        0
    );

    if (!nlh) {
        pr_err("netlink_module: failed to create Netlink header\n");
        kfree_skb(skb_out);
        return;
    }

    /* Copy response */
    memcpy(nlmsg_data(nlh), reply, reply_len + 1);

    /* Send response to userspace */
    result = nlmsg_unicast(nl_sk, skb_out, pid);

    if (result < 0) {
        pr_err("netlink_module: failed to send response: %d\n",
               result);
    } else {
        pr_info("netlink_module: response sent to PID %u\n", pid);
    }
}


/* Netlink socket configuration */
static struct netlink_kernel_cfg cfg = {
    .input = netlink_receive,
};

/* Module initialization */
static int __init netlink_module_init(void)
{
    pr_info("netlink_module: initializing\n");

    nl_sk = netlink_kernel_create(
        &init_net,
        NETLINK_USER,
        &cfg
    );

    if (!nl_sk) {
        pr_err("netlink_module: failed to create Netlink socket\n");
        return -ENOMEM;
    }

    pr_info("netlink_module: Netlink socket created\n");

    return 0;
}

/* Module cleanup */
static void __exit netlink_module_exit(void)
{
    if (nl_sk) {
        netlink_kernel_release(nl_sk);
        nl_sk = NULL;
    }

    pr_info("netlink_module: module unloaded\n");
}

module_init(netlink_module_init);
module_exit(netlink_module_exit);


