/*
 * ipc.c
 *
 *  Created on: Sep 28, 2026
 *      Author: HP
 */
#include <kern/ipc/ipc.h>
#include <inc/error.h>
#include <kern/proc/user_environment.h>
#include <kern/cpu/cpu.h>
#include<kern/mem/kheap.h>
//==================================================================================//
//============================== GIVEN FUNCTIONS ===================================//
//==================================================================================//
/******************************************************************************/
//TODO: [PROJECT'26.IM#5] IPC#2 - [0] GIVEN FUNCTIONS
//=============================
// [1] Allocate MailboxHandle:
//=============================
//Allocate MailboxHandle object from the local storage of the given env
//Return:
//	a) if found: new MailboxHandle object
//	b) else: NULL
struct MailboxHandle* allocate_mailbox_handle(struct Env* e)
{
	struct MailboxHandle* handle = LIST_FIRST(&(e->__fmbhl__));
	if (handle == NULL) return NULL;
	LIST_REMOVE(&(e->__fmbhl__), handle);
	return handle;
}
//===========================
// [2] Free MailboxHandle:
//===========================
//Free MailboxHandle object by adding it to the local storage of the given env
void free_mailbox_handle(struct Env* e, struct MailboxHandle* mailboxHandle)
{
	if (mailboxHandle == NULL) return ;
	memset(mailboxHandle, 0, sizeof(struct MailboxHandle));
	LIST_INSERT_HEAD(&(e->__fmbhl__), mailboxHandle);
}
/******************************************************************************/

//=====================================================================================//
//============================== REQUIRED FUNCTIONS ===================================//
//=====================================================================================//

/**********************/
/*Kernel IPC Functions*/
/**********************/
int ipc_create_env_mailbox(struct Env *e, uint32 mailboxSize)
{
    struct Mailbox *mb = kmalloc(sizeof(struct Mailbox));
    if (mb == NULL)
    {
        return E_NO_MEM;
    }
    uint8 *ptr = (uint8 *)mb;
    for (uint32 i = 0; i < sizeof(struct Mailbox); i++)
    {
        ptr[i] = 0;
    }
    mb->ownerID = e->env_id;
    LIST_INIT(&(mb->messages));
    mb->msgsCnt = 0;
    mb->msgsMaxCnt = mailboxSize;
    init_channel(&(mb->blockedSenders), "mailbox blocked senders");
    init_channel(&(mb->blockedReceivers), "mailbox blocked receivers");
    init_kspinlock(&(mb->lk), "mailbox lock");
    e->myMailBox = mb;

    return 0;
}
int ipc_delete_env_mailbox(struct Env *e)
{
	struct Mailbox *mb = e->myMailBox;
		if (mb == NULL)
		{
			return 0;
		}
		acquire_kspinlock(&(mb->lk));
		while (!LIST_EMPTY(&(mb->messages)))
		{
			struct Message *m = LIST_FIRST(&(mb->messages));
			LIST_REMOVE(&(mb->messages), m);
			kfree(m);
		}
		struct Env *sender = NULL;
		LIST_FOREACH(sender, &(mb->blockedSenders.queue), Env)
		{
			struct Mailbox *senderMb = sender->myMailBox;
			if (senderMb == NULL)
			{
				continue;
			}
			struct Message *inv = kmalloc(sizeof(struct Message));
			if (inv == NULL)
			{
				continue;
			}
			uint8 *ptr = (uint8 *)inv;

			for (int i = 0; i < sizeof(struct Message); i++)
			{
			    ptr[i] = 0;
			}
			inv->senderID = e->env_id;
			inv->receiverID = sender->env_id;
			inv->type = MSG_SEND_INV_MB;
			acquire_kspinlock(&(senderMb->lk));
			LIST_INSERT_TAIL(&(senderMb->messages), inv);
			senderMb->msgsCnt++;
			release_kspinlock(&(senderMb->lk));
		}
		wakeup_all(&(mb->blockedSenders));
		mb->msgsCnt = 0;
		mb->msgsMaxCnt = 0;
		mb->ownerID = 0;
		for (int i = 0; i < NAMELEN; i++)
		{
		    mb->name[i] = 0;
		}		release_kspinlock(&(mb->lk));
		e->myMailBox = NULL;
		kfree(mb);
		return 0;
}
int ipc_get_mailbox(uint32 mailboxHandle, struct Mailbox **mb, uint8 connectType)
{
	//TODO: [PROJECT'26.IM#5] IPC#2 - [5] ipc_get_mailbox
	//Your code is here
	//Comment the following line
	panic("ipc_get_mailbox() is not implemented yet...!!");

	/* Get a pointer to the mailbox object using the info from the given handle
	 * "mb" is a return param (passed by reference)
	 */
}

/*************************/
/*Kernel IPC System Calls*/
/*************************/
int sys_ipc_send(uint32 destMailboxHandle, struct Message *msg)
{
	struct Mailbox *mb = NULL;
		if (destMailboxHandle == 0)
		{
			struct Env *dest = NULL;
			if (envid2env(msg->receiverID, &dest, 0) != 0)
			{
				return E_MB_NOT_EXIST;
			}
			mb = dest->myMailBox;
			if (mb == NULL)
			{
				return E_MB_NOT_EXIST;
			}
		}
		else
		{
			int ret = ipc_get_mailbox(destMailboxHandle, &mb, MB_SENDER);
			if (ret != 0)
			{
				return ret;
			}
		}
		struct Message *kmsg = kmalloc(sizeof(struct Message));
		if (kmsg == NULL)
		{
			return E_NO_MEM;
		}
		memset(kmsg, 0, sizeof(struct Message));
		kmsg->senderID = msg->senderID;
		kmsg->receiverID = msg->receiverID;
		kmsg->type = msg->type;
		if (msg->type == MSG_DATA)
		{
			memcpy(kmsg->data, msg->data, msg->length);
			kmsg->length = msg->length;
		}
		acquire_kspinlock(&(mb->lk));
		while (mb->msgsMaxCnt != 0 && mb->msgsCnt == mb->msgsMaxCnt)
		{
			sleep(&(mb->blockedSenders), &(mb->lk));
		}
		if (mb->msgsMaxCnt == 0)
		{
			release_kspinlock(&(mb->lk));
			kfree(kmsg);
			return E_MB_NOT_EXIST;
		}
		LIST_INSERT_TAIL(&(mb->messages), kmsg);
		mb->msgsCnt++;
		wakeup_one(&(mb->blockedReceivers));
		release_kspinlock(&(mb->lk));
		return 0;
}
int sys_ipc_receive(uint32 srcMailboxHandle, struct Message *msg)
{
	struct Mailbox *mb = NULL;
		if (srcMailboxHandle == 0)
		{
			mb = get_cpu_proc()->myMailBox;
			if (mb == NULL)
			{
				return E_MB_NOT_EXIST;
			}
		}
		else
		{
			int ret = ipc_get_mailbox(srcMailboxHandle, &mb, MB_RECEIVER);
			if (ret != 0)
			{
				return ret;
			}
		}
		acquire_kspinlock(&(mb->lk));
		while (mb->msgsCnt == 0)
		{
			sleep(&(mb->blockedReceivers), &(mb->lk));
		}
		struct Message *kmsg = LIST_FIRST(&(mb->messages));
		LIST_REMOVE(&(mb->messages), kmsg);
		mb->msgsCnt--;
		if (mb->msgsCnt == 0)
		{
			wakeup_all(&(mb->blockedSenders));
		}
		else
		{
			wakeup_one(&(mb->blockedSenders));
		}
		release_kspinlock(&(mb->lk));
		msg->senderID = kmsg->senderID;
		msg->receiverID = kmsg->receiverID;
		msg->type = kmsg->type;
		if (kmsg->type == MSG_DATA)
		{
			memcpy(msg->data, kmsg->data, kmsg->length);
			msg->length = kmsg->length;
		}
		else
		{
			msg->length = 0;
		}
		kfree(kmsg);
		return 0;


}
int sys_ipc_create_mailbox(char *mailboxName)
{
	//TODO: [PROJECT'26.IM#5] IPC#2 - [1] sys_ipc_create_mailbox
	//Your code is here
	//Comment the following line
	panic("sys_ipc_create_mailbox() is not implemented yet...!!");
}

int sys_ipc_delete_mailbox(uint32 mailboxHandle)
{
	//TODO: [PROJECT'26.IM#5] IPC#2 - [2] sys_ipc_delete_mailbox
	//Your code is here
	//Comment the following line
	panic("sys_ipc_delete_mailbox() is not implemented yet...!!");
}

int sys_ipc_connect(uint32 ownerID, char *mailboxName, uint8 connectType)
{
	//TODO: [PROJECT'26.IM#5] IPC#2 - [3] sys_ipc_connect
	//Your code is here
	//Comment the following line
	panic("sys_ipc_connect() is not implemented yet...!!");
}

int sys_ipc_disconnect(uint32 mailboxHandle)
{
	//TODO: [PROJECT'26.IM#5] IPC#2 - [4] sys_ipc_disconnect
	//Your code is here
	//Comment the following line
	panic("sys_ipc_disconnect() is not implemented yet...!!");
}

int sys_ipc_broadcast(uint32 destMailboxHandle, struct Message *msg)
{
	//TODO: [PROJECT'26.IM#5] IPC#2 - [7] sys_ipc_broadcast
	//Your code is here
	//Comment the following line
	panic("sys_ipc_broadcast() is not implemented yet...!!");
}
