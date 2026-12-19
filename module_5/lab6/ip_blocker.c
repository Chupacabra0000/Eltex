
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/netfilter.h>
#include <linux/netfilter_ipv4.h>
#include <linux/ip.h>
#include <linux/skbuff.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>
#include <linux/inet.h>
#include <linux/spinlock.h>
#include <linux/string.h>
#include <linux/errno.h>

#define PROC_NAME "netfilter_blocklist"
#define MAX_IPS 64
#define INPUT_SIZE 64

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Shoaib");
MODULE_DESCRIPTION("Netfilter IPv4 outgoing IP blocker");
MODULE_VERSION("1.0");

/* IPv4 blacklist, addresses are stored in network byte order */
static __be32 blacklist[MAX_IPS];
static unsigned int blacklist_count;

static DEFINE_SPINLOCK(blacklist_lock);
static struct proc_dir_entry *proc_entry;

/* Add an IP address to the blacklist */
static int add_ip(__be32 ip)
{
    unsigned long flags;
    unsigned int i;

    spin_lock_irqsave(&blacklist_lock, flags);

    for (i = 0; i < blacklist_count; i++) {
        if (blacklist[i] == ip) {
            spin_unlock_irqrestore(&blacklist_lock, flags);
            return -EEXIST;
        }
    }

    if (blacklist_count >= MAX_IPS) {
        spin_unlock_irqrestore(&blacklist_lock, flags);
        return -ENOSPC;
    }

    blacklist[blacklist_count++] = ip;

    spin_unlock_irqrestore(&blacklist_lock, flags);

    return 0;
}

/* Remove an IP address from the blacklist */
static int remove_ip(__be32 ip)
{
    unsigned long flags;
    unsigned int i;

    spin_lock_irqsave(&blacklist_lock, flags);

    for (i = 0; i < blacklist_count; i++) {
        if (blacklist[i] == ip) {
            blacklist[i] = blacklist[blacklist_count - 1];
            blacklist_count--;

            spin_unlock_irqrestore(&blacklist_lock, flags);
            return 0;
        }
    }

    spin_unlock_irqrestore(&blacklist_lock, flags);

    return -ENOENT;
}

/* Check whether an IP address is blocked */
static bool is_ip_blocked(__be32 ip)
{
    unsigned long flags;
    unsigned int i;
    bool found = false;

    spin_lock_irqsave(&blacklist_lock, flags);

    for (i = 0; i < blacklist_count; i++) {
        if (blacklist[i] == ip) {
            found = true;
            break;
        }
    }

    spin_unlock_irqrestore(&blacklist_lock, flags);

    return found;
}

/* Netfilter hook: inspect locally generated outgoing IPv4 packets */
static unsigned int blocker_hook(
    void *priv,
    struct sk_buff *skb,
    const struct nf_hook_state *state)
{
    struct iphdr *iph;

    (void)priv;
    (void)state;

    if (!skb)
        return NF_ACCEPT;

    /* Ensure that the IPv4 header is available */
    if (!pskb_may_pull(skb, sizeof(struct iphdr)))
        return NF_ACCEPT;

    iph = ip_hdr(skb);

    if (iph->version != 4 || iph->ihl < 5)
        return NF_ACCEPT;

    if (!pskb_may_pull(skb, iph->ihl * 4))
        return NF_ACCEPT;

    iph = ip_hdr(skb);

    if (is_ip_blocked(iph->daddr)) {
        pr_info("ip_blocker: blocked outgoing packet to %pI4\n",
                &iph->daddr);

        return NF_DROP;
    }

    return NF_ACCEPT;
}

/* Netfilter hook configuration */
static struct nf_hook_ops nfho = {
    .hook = blocker_hook,
    .pf = NFPROTO_IPV4,
    .hooknum = NF_INET_LOCAL_OUT,
    .priority = NF_IP_PRI_FIRST,
};

/* Display the blacklist through /proc */
static int blacklist_show(struct seq_file *m, void *v)
{
    __be32 snapshot[MAX_IPS];
    unsigned long flags;
    unsigned int count;
    unsigned int i;

    (void)v;

    /* Copy the list while holding the lock */
    spin_lock_irqsave(&blacklist_lock, flags);

    count = blacklist_count;

    for (i = 0; i < count; i++)
        snapshot[i] = blacklist[i];

    spin_unlock_irqrestore(&blacklist_lock, flags);

    seq_puts(m, "Blocked IPv4 addresses:\n");

    for (i = 0; i < count; i++)
        seq_printf(m, "%u. %pI4\n", i + 1, &snapshot[i]);

    if (count == 0)
        seq_puts(m, "Blacklist is empty.\n");

    return 0;
}

static int blacklist_open(struct inode *inode, struct file *file)
{
    return single_open(file, blacklist_show, NULL);
}

/* Process commands written to /proc/netfilter_blocklist */
static ssize_t blacklist_write(
    struct file *file,
    const char __user *user_buf,
    size_t count,
    loff_t *ppos)
{
    char input[INPUT_SIZE];
    char command[8];
    char ip_text[16];
    __be32 ip;
    int ret;

    (void)file;
    (void)ppos;

    if (count == 0 || count >= sizeof(input))
        return -EINVAL;

    if (copy_from_user(input, user_buf, count))
        return -EFAULT;

    input[count] = '\0';
    strim(input);

    if (sscanf(input, "%7s %15s", command, ip_text) != 2)
        return -EINVAL;

    /* Convert dotted IPv4 notation to network byte order */
    if (!in4_pton(ip_text, -1, (u8 *)&ip, -1, NULL))
        return -EINVAL;

    if (strcmp(command, "add") == 0) {
        ret = add_ip(ip);

        if (ret == -EEXIST)
            pr_info("ip_blocker: IP already exists\n");
        else if (ret == -ENOSPC)
            pr_info("ip_blocker: blacklist is full\n");
        else if (ret == 0)
            pr_info("ip_blocker: added %pI4\n", &ip);

    } else if (strcmp(command, "del") == 0) {
        ret = remove_ip(ip);

        if (ret == -ENOENT)
            pr_info("ip_blocker: IP not found\n");
        else if (ret == 0)
            pr_info("ip_blocker: removed %pI4\n", &ip);

    } else {
        return -EINVAL;
    }

    return ret ? ret : count;
}

static const struct proc_ops proc_fops = {
    .proc_open = blacklist_open,
    .proc_read = seq_read,
    .proc_write = blacklist_write,
    .proc_lseek = seq_lseek,
    .proc_release = single_release,
};

/* Module initialization */
static int __init ip_blocker_init(void)
{
    int ret;

    pr_info("ip_blocker: initializing module\n");

    proc_entry = proc_create(
        PROC_NAME,
        0666,
        NULL,
        &proc_fops
    );

    if (!proc_entry) {
        pr_err("ip_blocker: failed to create /proc entry\n");
        return -ENOMEM;
    }

    ret = nf_register_net_hook(&init_net, &nfho);

    if (ret) {
        pr_err("ip_blocker: failed to register Netfilter hook\n");
        proc_remove(proc_entry);
        return ret;
    }

    pr_info("ip_blocker: module loaded successfully\n");
    pr_info("ip_blocker: manage blacklist at /proc/%s\n", PROC_NAME);

    return 0;
}

/* Module cleanup */
static void __exit ip_blocker_exit(void)
{
    nf_unregister_net_hook(&init_net, &nfho);
    proc_remove(proc_entry);

    pr_info("ip_blocker: module unloaded\n");
}

module_init(ip_blocker_init);
module_exit(ip_blocker_exit);
