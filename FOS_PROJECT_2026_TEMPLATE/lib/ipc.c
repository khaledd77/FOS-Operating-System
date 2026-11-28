/*
 * ipc.c
 *
 *  Created on: Sep 28, 2026
 *      Author: HP
 */
#include <inc/syscall.h>
#include <inc/lib.h>


/********************/
/*User IPC Functions*/
/********************/
int ipc_create_data_message(uint8 *data, uint16 length, struct Message* msg)
{
	//bytakd men 7agm elmessage
	if (length > MSG_MAX_SIZE)
		{
			msg->type = MSG_NULL;
			msg->length = 0;
			return E_MB_INV_MSG;
		}
	//lo 3da elvalidation hy3ml elmessage
		msg->type = MSG_DATA;
		msg->length = length;
		for (int i = 0; i < length; i++)
		{
		    msg->data[i] = data[i];
		}


	return 0;
}
int ipc_send(uint32 destMailboxHandle, struct Message *msg)
{
	//btakn en elmessage mesh null
	if (msg == NULL){
	        return E_MB_OPER_FAILED;
	    }
	//btakd mn 7agmha
	if (msg->length > MSG_MAX_SIZE ){
			return E_MB_OPER_FAILED;
		}
	//btakd en elmrsl ho el env elly oaaf 3leha
	if(msg->senderID != myEnv->env_id){
			return E_MB_OPER_FAILED;
	    }
	//bynady elfun & btakn men elly rg3th
		int aykalam = sys_ipc_send(destMailboxHandle, msg);
		if (aykalam != 0)
		{
			panic("ipc_send: sys_ipc_send failed with error %d", aykalam);
		}
		return 0;


}
int ipc_receive(uint32 srcMailboxHandle, struct Message *msg)
{
	//btakd enha mesh b null
	if (msg == NULL){
	      	return E_MB_OPER_FAILED;
	    }
	//btakd men el size
	if (msg->length > MSG_MAX_SIZE ){
			return E_MB_OPER_FAILED;
		}
	//other validations
	if (msg->receiverID != myEnv->env_id && msg->receiverID != UINT_MAX){
				return E_MB_OPER_FAILED;
			}
	//bynady el fun & ytakd men elly rg3th
		int ayhaga = sys_ipc_receive(srcMailboxHandle, msg);
		if (ayhaga != 0)
		{
			panic("ipc_receive: sys_ipc_receive failed with error %d", ayhaga);
		}
		return 0;


}
//==============================================================================================
//===================================ipc_broadcast==============================================
//==============================================================================================
int ipc_broadcast(uint32 destMailboxHandle, struct Message *msg)
{
	//TODO: [PROJECT'26.IM#5] IPC#2 - [6] ipc_broadcast
	//Your code is here
	//Comment the following line
	//panic("ipc_broadcast() is not implemented yet...!!");

	//UINT_MAX "for all"
	// do not be bigger that the message length
	// the current env must be the sender
	if (msg == NULL || msg->receiverID != UINT_MAX || msg->length > MSG_MAX_SIZE || msg->senderID != myEnv->env_id){
		return E_MB_OPER_FAILED;
	}
	int retur = sys_ipc_broadcast(destMailboxHandle, msg);
	if (retur < 0){
		panic("sys_ipc_broadcast() returned an error :(");
	}
	return retur;
}

/******************************************************************************/
//TODO: [PROJECT'26.IM#5] IPC#2 - [0] GIVEN FUNCTIONS
int ipc_create_mailbox(char *mailboxName)
{
	//panic("not implemented yet!");
	//1. If env list of handles is full, print error message and return E_MB_OPER_FAILED
	if (LIST_SIZE(&(myEnv->mailboxHandles.mailbox_handles_list)) == MB_MAX_HANDLES)
	{
		cprintf_colored(TEXT_ERROR_CLR, "[%d] run out of mailbox handles! can't create more\n", myEnv->env_id);
		return E_MB_OPER_FAILED;
	}
	//2. Call sys_ipc_create_mailbox()
	int ret = sys_ipc_create_mailbox(mailboxName);
	//3. If it returns error, return E_MB_OPER_FAILED. Else, return the value (i.e. mailboxHandle)
	if (ret < 0) return E_MB_OPER_FAILED;
	return ret;
}
int ipc_delete_mailbox(uint32 mailboxHandle)
{
	//panic("not implemented yet!");
	//1. Call sys_ipc_delete_mailbox()
	int ret = sys_ipc_delete_mailbox(mailboxHandle);
	//2. If it returns error, return E_MB_OPER_FAILED. Else, return 0
	if (ret < 0) return E_MB_OPER_FAILED;
	return 0;
}
int ipc_connect(uint32 ownerID, char *mailboxName, uint8 connectType)
{
	//panic("not implemented yet!");
	//1. If type = MB_OWNER, print error message and return E_MB_OPER_FAILED
	if (connectType == MB_OWNER)
	{
		cprintf_colored(TEXT_ERROR_CLR, "[%d] is already the owner of %x mailbox! can't connect to it\n", myEnv->env_id, mailboxName);
		return E_MB_OPER_FAILED;
	}
	//2. If env list of handles is full, print error message and return E_MB_OPER_FAILED
	if (LIST_SIZE(&(myEnv->mailboxHandles.mailbox_handles_list)) == MB_MAX_HANDLES)
	{
		cprintf_colored(TEXT_ERROR_CLR, "[%d] run out of mailbox handles! can't connect more\n", myEnv->env_id);
		return E_MB_OPER_FAILED;
	}
	//3. Call sys_ipc_connect()
	int ret = sys_ipc_connect(ownerID, mailboxName, connectType);
	//4. If it returns error, return E_MB_OPER_FAILED. Else, return the value (i.e. mailboxHandle)
	if (ret < 0) return E_MB_OPER_FAILED;
		return ret;
}

int ipc_disconnect(uint32 mailboxHandle)
{
	//panic("not implemented yet!");
	//1. Call sys_ipc_disconnect()
	int ret = sys_ipc_disconnect(mailboxHandle);
	//2. If it returns error, return E_MB_OPER_FAILED. Else, return 0
	if (ret < 0) return E_MB_OPER_FAILED;
	return 0;
}
/******************************************************************************/

/***********************/
/*User IPC System Calls*/
/***********************/
int sys_ipc_connect(uint32 ownerID, char *mailboxName, uint8 type)
{
	return syscall(SYS_ipc_connect, ownerID, (uint32)mailboxName, (uint32)type, 0, 0);
}
int sys_ipc_disconnect(uint32 mailboxHandle)
{
	return syscall(SYS_ipc_disconnect, mailboxHandle, 0, 0, 0, 0);
}
int sys_ipc_create_mailbox(char *mailboxName)
{
	return syscall(SYS_ipc_create_mailbox, (uint32)mailboxName, 0, 0, 0, 0);
}
int sys_ipc_delete_mailbox(uint32 mailboxHandle)
{
	return syscall(SYS_ipc_delete_mailbox, mailboxHandle, 0, 0, 0, 0);
}
int sys_ipc_send(uint32 destMailboxHandle, struct Message *msg)
{
	return syscall(SYS_ipc_send, destMailboxHandle, (uint32)msg, 0, 0, 0);
}
int sys_ipc_receive(uint32 srcMailboxHandle, struct Message *msg)
{
	return syscall(SYS_ipc_receive, srcMailboxHandle, (uint32)msg, 0, 0, 0);
}
int sys_ipc_broadcast(uint32 destMailboxHandle, struct Message *msg)
{
	return syscall(SYS_ipc_broadcast, destMailboxHandle, (uint32)msg, 0, 0, 0);
}
