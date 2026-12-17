# Linux Kernel Module – Communication Through `/proc`

## Description

A loadable Linux kernel module was developed to demonstrate bidirectional communication between **Kernel Space** and **User Space** through the `/proc` virtual filesystem.

The module creates a virtual file `/proc/hello_info` that allows users to:

- Read a message stored inside the kernel module.
- Write a new message from User Space.
- Verify that the updated message is stored in Kernel Space.

The implementation also addresses the following requirements:

- Adaptation of handler structures to the current Linux kernel version.
- Replacement of hardcoded values (magic numbers) with named constants.
- Isolation of module variables and internal functions using `static`.

## Project Structure

```text
proc_module/
├── main.c
└── Makefile
```

## 1. Kernel Version and Dependencies

Check the currently running kernel version:

```bash
uname -r
```

Check whether the corresponding kernel headers are installed:

```bash
ls /lib/modules/$(uname -r)/build
```

Install the required dependencies (Ubuntu/Debian):

```bash
sudo apt update
sudo apt install build-essential linux-headers-$(uname -r)
```

### Screenshot 1. Kernel version and installed dependencies

<!-- Insert screenshot here -->

---

## 2. Implementation

The source code is located in `main.c`.

The module implements two main handlers:

- `proc_read()` – transfers data from Kernel Space to User Space.
- `proc_write()` – receives data from User Space and stores it in the kernel buffer.

Additional functions:

- `proc_module_init()` – creates the `/proc/hello_info` entry when the module is loaded.
- `proc_module_exit()` – removes the proc entry when the module is unloaded.

### Module Configuration

The following named constants are used:

```c
#define PROC_FILENAME "hello_info"
#define PROC_FILE_MODE 0644
#define MESSAGE_SIZE 256
```

This avoids hardcoded values throughout the implementation and makes configuration easier to maintain.

### Static Variables and Functions

Module variables and internal functions are declared using `static`.

For example:

```c
static char message[MESSAGE_SIZE];
static struct proc_dir_entry *proc_entry;
```

Using `static` at file scope restricts the visibility of these symbols to the current source file, preventing unnecessary external linkage.

### Kernel Version Compatibility

Linux kernel versions 5.6 and newer use `struct proc_ops`:

```c
static const struct proc_ops proc_file_ops = {
    .proc_read = proc_read,
    .proc_write = proc_write,
};
```

Older kernel versions use `struct file_operations`:

```c
static const struct file_operations proc_file_ops = {
    .owner = THIS_MODULE,
    .read = proc_read,
    .write = proc_write,
};
```

The implementation uses conditional compilation with `LINUX_VERSION_CODE` and `KERNEL_VERSION()` to select the appropriate structure automatically.

### Synchronization

A mutex is used to protect the shared message buffer:

```c
static DEFINE_MUTEX(message_mutex);
```

This prevents simultaneous access to shared data from causing inconsistencies when multiple processes read or write to the proc file.

### Data Transfer

The following kernel functions are used:

- `copy_from_user()` – safely copies data from a User Space buffer into Kernel Space.
- `simple_read_from_buffer()` – transfers data from the kernel buffer to User Space.
- `memcpy()` – updates the message stored inside the module.

---

## 3. Building the Module

The `Makefile` uses the Linux kernel build system (Kbuild).

Compile the module:

```bash
make
```

If compilation succeeds, the following file is generated:

```text
main.ko
```

Check the generated files:

```bash
ls -l
```

Check module metadata:

```bash
modinfo main.ko
```

### Screenshot 2. Successful module compilation

<!-- Insert screenshot here -->

---

## 4. Loading the Module

Load the module into the running kernel:

```bash
sudo insmod main.ko
```

Check whether the module is loaded:

```bash
lsmod | grep main
```

Check the kernel log:

```bash
sudo dmesg | tail -10
```

Expected output:

```text
proc_module: /proc/hello_info created
```

Verify that the proc entry exists:

```bash
ls -l /proc/hello_info
```

### Screenshot 3. Module loading and proc file creation

<!-- Insert screenshot here -->

---

## 5. Reading Data from Kernel Space

Read the contents of the virtual file:

```bash
cat /proc/hello_info
```

Expected output:

```text
Hello from Kernel!
```

When the file is read, the kernel calls the `proc_read()` handler, which transfers the stored message into the User Space buffer.

This demonstrates communication from Kernel Space to User Space.

### Screenshot 4. Reading data from `/proc/hello_info`

<!-- Insert screenshot here -->

---

## 6. Writing Data from User Space

Write a new message into the proc file:

```bash
echo "Hello from userspace!" | sudo tee /proc/hello_info
```

Expected output:

```text
Hello from userspace!
```

Read the file again:

```bash
cat /proc/hello_info
```

Expected output:

```text
Hello from userspace!
```

The `proc_write()` handler receives the data using `copy_from_user()` and updates the kernel buffer.

This demonstrates communication from User Space to Kernel Space.

### Screenshot 5. Writing and reading updated data

<!-- Insert screenshot here -->

---

## 7. Unloading the Module

Remove the module from the kernel:

```bash
sudo rmmod main
```

Check the kernel log:

```bash
sudo dmesg | tail -10
```

Expected output:

```text
proc_module: /proc/hello_info removed
```

Verify that the proc entry no longer exists:

```bash
ls /proc/hello_info
```

Expected output:

```text
ls: cannot access '/proc/hello_info': No such file or directory
```

### Screenshot 6. Module unloading and proc entry removal

<!-- Insert screenshot here -->

---

## 8. Important Concepts

| Concept | Explanation |
|---|---|
| `/proc` | Virtual filesystem used to expose kernel and process information. |
| `proc_create()` | Creates a virtual procfs entry and associates it with file handlers. |
| `proc_read()` | Reads data from Kernel Space into User Space. |
| `proc_write()` | Receives data from User Space and stores it in Kernel Space. |
| `copy_from_user()` | Safely copies data from a user-space pointer. |
| `simple_read_from_buffer()` | Simplifies transferring kernel data to User Space. |
| `static` | Restricts file-scope variables and functions to the current source file. |
| `#define` | Defines named constants instead of using magic numbers. |
| `mutex` | Protects shared data against concurrent access. |
| `proc_ops` | Modern procfs handler structure introduced in Linux 5.6. |
| `proc_remove()` | Removes the procfs entry when the module is unloaded. |

---

## 9. Result

A Linux kernel module was successfully developed to provide bidirectional communication between Kernel Space and User Space through the `/proc/hello_info` virtual file.

The implementation demonstrates:

- Creation and removal of a custom procfs entry.
- Reading kernel data from User Space.
- Writing user data into Kernel Space.
- Kernel-version-dependent handler structures.
- Replacement of magic numbers with named constants.
- Isolation of module variables and functions using `static`.
- Synchronization of shared data using a mutex.

The module was compiled, loaded, tested, and successfully unloaded.