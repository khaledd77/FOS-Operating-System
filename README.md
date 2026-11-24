<div style="background: linear-gradient(120deg, #0E9F8E 0%, #2F7DE1 100%); color: #ffffff; padding: 36px 28px; border-radius: 16px; margin-bottom: 24px;">
  <h1 style="margin: 0 0 8px 0; color: #ffffff; border: none; font-size: 32px;">IPC#2 (public mailbox)</h1>
  <p style="margin: 0 0 16px 0; font-size: 16px; opacity: 0.95;">PART III: INDIVIDUAL MODULE #5</p>
  <div>
    <img src="https://img.shields.io/badge/OS’26--27_Project-0E9F8E?style=flat-square" alt="OS Project" />
    <img src="https://img.shields.io/badge/lib%2Fipc.c-2F7DE1?style=flat-square" alt="lib/ipc.c" />
    <img src="https://img.shields.io/badge/kern%2Fipc%2Fipc.c-0E9F8E?style=flat-square" alt="kern/ipc/ipc.c" />
  </div>
</div>

### 🧭 Quick Navigation
[Main Functions](#ipc2) &nbsp;•&nbsp; [Given Data Structures](#given-data-structures) &nbsp;•&nbsp; [Given Functions](#given-functions) &nbsp;•&nbsp; [Required Functions](#required-functions)

---

## <span style="color: #0E9F8E;">▌</span> IPC#2

The main functions required to implement IPC#2 are:

| # | Function | Side & File Location | status | testing |
| :-: | :--- | :--- | :--- | :--- |
| **1** | `ipc_broadcast` | ![USER SIDE](https://img.shields.io/badge/USER_SIDE-2F7DE1?style=flat-square) definitions TO DO: `lib/ipc.c` | In Progress | not tested |
| **2** | `ipc_get_mailbox` | ![KERNEL SIDE](https://img.shields.io/badge/KERNEL_SIDE-0E9F8E?style=flat-square) Declarations: `kern/ipc/ipc.h`<br>definitions TO DO: `kern/ipc/ipc.c` | In Progress | not tested |
| **3** | `sys_ipc_create_mailbox` | *(same as above — `kern/ipc/ipc.c`)* | In Progress | not tested |
| **4** | `sys_ipc_delete_mailbox` | *(same as above — `kern/ipc/ipc.c`)* | In Progress | not tested |
| **5** | `sys_ipc_connect` | *(same as above — `kern/ipc/ipc.c`)* | In Progress | not tested |
| **6** | `sys_ipc_disconnect` | *(same as above — `kern/ipc/ipc.c`)* | In Progress | not tested |
| **7** | `sys_ipc_broadcast` | *(same as above — `kern/ipc/ipc.c`)* | In Progress | not tested |

<div style="background-color: #FDF0D5; border-left: 5px solid #D98A0B; color: #12332E; padding: 14px 18px; border-radius: 8px; margin: 16px 0;">
  <strong style="color: #D98A0B;">NOTE:</strong> MOST of them are direct/small functions
</div>

---

## <span style="color: #D98A0B;">▌</span> Given Data Structures

<div style="border-left: 5px solid #D98A0B; padding-left: 16px; margin: 18px 0;">

### ![GIVEN](https://img.shields.io/badge/GIVEN-D98A0B?style=flat-square) 1. Struct declaration of the `Message`
> 📄 **`inc/ipc.h`**

```c
struct Message
{
    /*HEADER*/
    uint32 senderID;      //source Env ID
    uint32 receiverID;    //destination Env ID
    uint8 type;           //MSG_DATA, MSG_SEND_INV_MB, MSG_RCV_INV_MB
    /*BODY OF DATA MSG*/
    uint8 data[MSG_MAX_SIZE]; //data as stream of bytes
    uint16 length;        //length of data
    /*linked list links*/
    LIST_ENTRY(Message) prev_next_info;
} __attribute__((packed));
```
</div>

<div style="border-left: 5px solid #D98A0B; padding-left: 16px; margin: 18px 0;">

### ![GIVEN](https://img.shields.io/badge/GIVEN-D98A0B?style=flat-square) 2. Struct declaration of the `MessageList`
> 📄 **`inc/ipc.h`**

```c
LIST_HEAD(MessagesList, Message);
```
</div>

<div style="border-left: 5px solid #D98A0B; padding-left: 16px; margin: 18px 0;">

### ![GIVEN](https://img.shields.io/badge/GIVEN-D98A0B?style=flat-square) 3. Message types

```c
/*Message Types*/
#define MSG_DATA          1
#define MSG_NULL          2
#define MSG_SEND_INV_MB   3
#define MSG_RCV_INV_MB    4
```
</div>

<div style="border-left: 5px solid #D98A0B; padding-left: 16px; margin: 18px 0;">

### ![GIVEN](https://img.shields.io/badge/GIVEN-D98A0B?style=flat-square) 4. Struct declaration of the `Mailbox`
> 📄 **`kern/ipc/ipc.h`**

```c
struct Mailbox
{
    uint32 ownerID;                    //Env ID of the owner
    char name[NAMELEN];                //Name of mailbox
    struct MessagesList messages;      //List of messages
    int msgsCnt;                       //Actual number of messages
    int msgsMaxCnt;                    //Mailbox capacity
    uint32 senders[MB_MAX_SENDERS];    //Env ID of all registered (connected) senders
    uint32 receivers[MB_MAX_RECEIVERS];//Env ID of all registered (connected) receivers
    struct Channel blockedSenders;     //Queue of blocked senders
    struct Channel blockedReceivers;   //Queue of blocked receivers
    struct kspinlock lk;               //Lock to protect the mailbox
    /*linked list links*/
    LIST_ENTRY(Mailbox) prev_next_info;
} __attribute__((packed));
```
</div>

<div style="border-left: 5px solid #D98A0B; padding-left: 16px; margin: 18px 0;">

### ![GIVEN](https://img.shields.io/badge/GIVEN-D98A0B?style=flat-square) 5. List of ALL created public `Mailbox`’s in the Kernel
> 📄 **`kern/ipc/ipc.h`**

```c
LIST_HEAD(MailBoxList, Mailbox);
struct MailBoxList mailbox_list;
```
</div>

<div style="border-left: 5px solid #D98A0B; padding-left: 16px; margin: 18px 0;">

### ![GIVEN](https://img.shields.io/badge/GIVEN-D98A0B?style=flat-square) 6. Struct declaration of the `MailboxHandle`
> 📄 **`inc/environment_definitions.h`**

Contains info about connected (or owned) mailbox of the env

```c
struct MailboxHandle
{
    uint32 mailboxVA;
    uint8 connectionType;
    /*linked list links*/
    LIST_ENTRY(MailboxHandle) prev_next_info;
} __attribute__((packed));
```
</div>

<div style="border-left: 5px solid #D98A0B; padding-left: 16px; margin: 18px 0;">

### ![GIVEN](https://img.shields.io/badge/GIVEN-D98A0B?style=flat-square) 7. List of `MailboxHandle`’s of all connected (or owned) mailboxes for each env
> 📄 **`inc/environment_definitions.h`**

```c
struct Env {
    //Storage array (and corresponding free list) of objects
    //for all mailbox handles for this process
    struct MailboxHandle __mbhs__[MB_MAX_HANDLES];
    struct MailboxHandle_List __fmbhl__;
    struct {
        //List of all mailbox handlers created/registered by this process
        struct MailboxHandle_List mailbox_handles_list;
        //Lock to protect the list
        struct kspinlock handleslock;
    } mailboxHandles;
```
**Local storage for available `MailboxHandle` objects for this env** (`__mbhs__` and `__fmbhl__`)
</div>

<div style="border-left: 5px solid #D98A0B; padding-left: 16px; margin: 18px 0;">

### ![GIVEN](https://img.shields.io/badge/GIVEN-D98A0B?style=flat-square) 8. Max limits…
> 📄 **`inc/ipc.h`**

```c
/*Sizes*/
#define MSG_MAX_SIZE        128  //max msg length
#define MB_MAX_MESSAGES     128  //max num of msg's in mailbox
#define MB_MAX_HANDLES       32  //max num of handles for each env
#define MB_MAX_LIST_SIZE    256  //max total num of mailboxes in OS
#define MB_MAX_SENDERS       64  //max num of connected senders per mailbox
#define MB_MAX_RECEIVERS     64  //max num of connected receivers per mailbox
```
</div>

<div style="border-left: 5px solid #D98A0B; padding-left: 16px; margin: 18px 0;">

### ![GIVEN](https://img.shields.io/badge/GIVEN-D98A0B?style=flat-square) 9. Possible error codes…
> 📄 **`inc/ipc.h`**

```c
/*Errors*/
#define E_MB_NOT_EXIST      -1
#define E_MB_EXIST          -2
#define E_MB_LIST_FULL      -3
#define E_MB_HANDLES_FULL   -4
#define E_MB_INV_OWNER      -5
#define E_MB_ENV_CONNECTED  -6
#define E_MB_INV_REQUEST    -7
#define E_MB_OPER_FAILED    -8
```
</div>

<div style="border-left: 5px solid #D98A0B; padding-left: 16px; margin: 18px 0;">

### ![GIVEN](https://img.shields.io/badge/GIVEN-D98A0B?style=flat-square) 10. Connection types…
> 📄 **`inc/ipc.h`**

```c
/*Connection Types*/
#define MB_OWNER      1
#define MB_SENDER     2
#define MB_RECEIVER   3
```
</div>

---

## <span style="color: #D98A0B;">▌</span> Given Functions

<div style="border-left: 5px solid #D98A0B; padding-left: 16px; margin: 18px 0;">

### ![GIVEN](https://img.shields.io/badge/GIVEN-D98A0B?style=flat-square) Allocate MailboxHandle object from the env storage
> 📄 **`kern/ipc/ipc.c`**

```c
struct MailboxHandle* allocate_mailbox_handle(struct Env* e)
```
</div>

<div style="border-left: 5px solid #D98A0B; padding-left: 16px; margin: 18px 0;">

### ![GIVEN](https://img.shields.io/badge/GIVEN-D98A0B?style=flat-square) Free MailboxHandle object by returning it to the env storage
> 📄 **`kern/ipc/ipc.c`**

```c
void free_mailbox_handle(struct Env* e, struct MailboxHandle* mailboxHandle)
```
</div>

<div style="border-left: 5px solid #2F7DE1; padding-left: 16px; margin: 18px 0;">

### ![USER SIDE](https://img.shields.io/badge/USER_SIDE-2F7DE1?style=flat-square) Create/Delete mailbox
> 📄 **`lib/ipc.c`**

```c
int ipc_create_mailbox(char *mailboxName)
int ipc_delete_mailbox(uint32 mailboxHandle)
```
</div>

<div style="border-left: 5px solid #2F7DE1; padding-left: 16px; margin: 18px 0;">

### ![USER SIDE](https://img.shields.io/badge/USER_SIDE-2F7DE1?style=flat-square) Connect/Disconnect to/from mailbox
> 📄 **`lib/ipc.c`**

```c
int ipc_connect(uint32 ownerID, char *mailboxName, uint8 connectType)
int ipc_disconnect(uint32 mailboxHandle)
```
</div>

<div style="background-color: #FCE4E0; border-left: 5px solid #E0584A; color: #12332E; padding: 14px 18px; border-radius: 8px; margin: 16px 0;">
  <strong style="color: #E0584A;">REMEMBER:</strong> During your solution, any SHARED data need to be PROTECTED by critical section via LOCKS
</div>

---

## <span style="color: #2F7DE1;">▌</span> Required Functions

<div style="border-left: 5px solid #0E9F8E; padding-left: 16px; margin: 22px 0;">

### ![KERNEL SIDE](https://img.shields.io/badge/KERNEL_SIDE-0E9F8E?style=flat-square) #1: Create Mailbox
> 📄 **`kern/ipc/ipc.c`**

```c
int sys_ipc_create_mailbox(char *mailboxName)
```
</div>

<div style="border-left: 5px solid #0E9F8E; padding-left: 16px; margin: 22px 0;">

### ![KERNEL SIDE](https://img.shields.io/badge/KERNEL_SIDE-0E9F8E?style=flat-square) #2: Delete Mailbox
> 📄 **`kern/ipc/ipc.c`**

```c
int sys_ipc_delete_mailbox(uint32 mailboxHandle)
```
</div>

<div style="border-left: 5px solid #0E9F8E; padding-left: 16px; margin: 22px 0;">

### ![KERNEL SIDE](https://img.shields.io/badge/KERNEL_SIDE-0E9F8E?style=flat-square) #3: Connect Mailbox
> 📄 **`kern/ipc/ipc.c`**

```c
int sys_ipc_connect(uint32 ownerID, char *mailboxName, uint8 connectType)
```
</div>

<div style="border-left: 5px solid #0E9F8E; padding-left: 16px; margin: 22px 0;">

### ![KERNEL SIDE](https://img.shields.io/badge/KERNEL_SIDE-0E9F8E?style=flat-square) #4: Disconnect Mailbox
> 📄 **`kern/ipc/ipc.c`**

```c
int sys_ipc_disconnect(uint32 mailboxHandle, uint8 connectType)
```
</div>

<div style="border-left: 5px solid #0E9F8E; padding-left: 16px; margin: 22px 0;">

### ![KERNEL SIDE](https://img.shields.io/badge/KERNEL_SIDE-0E9F8E?style=flat-square) #5: Get Mailbox
> 📄 **`kern/ipc/ipc.c`**

```c
int ipc_get_mailbox(uint32 mailboxHandle, struct Mailbox *mb)
```
</div>

<div style="border-left: 5px solid #2F7DE1; padding-left: 16px; margin: 22px 0;">

### ![USER SIDE](https://img.shields.io/badge/USER_SIDE-2F7DE1?style=flat-square) #6: Broadcast
> 📄 **`lib/ipc.c`**

```c
int ipc_broadcast(uint32 destMailboxHandle, struct Message *msg)
```
</div>

<div style="border-left: 5px solid #0E9F8E; padding-left: 16px; margin: 22px 0;">

### ![KERNEL SIDE](https://img.shields.io/badge/KERNEL_SIDE-0E9F8E?style=flat-square) #7: Broadcast
> 📄 **`kern/ipc/ipc.c`**

```c
int sys_ipc_broadcast(uint32 destMailboxHandle, struct Message *msg)
```
</div>
