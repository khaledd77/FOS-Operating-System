/*
 * ipc.c
 *
 *  Created on: Sep 28, 2026
 *      Author: HP
 */
#include <kern/ipc/ipc.h>
static struct kspinlock mailbox_list_lock;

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
void ipc_init()
{
	LIST_INIT(&mailbox_list);
	init_kspinlock(&mailbox_list_lock, "mailbox list lock");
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
	//TODO: [PROJECT'26.IM#4] IPC#1 - [2] ipc_create_env_mailbox
	//Your code is here
	//Comment the following line
	warn("Not Implemented Yet!");

	//Note: this function already called in initialize_environment(...)
	return 0;
}
int ipc_delete_env_mailbox(struct Env *e)
{
	//TODO: [PROJECT'26.IM#4] IPC#1 - [3] ipc_delete_env_mailbox
	//Your code is here
	//Comment the following line
	panic("ipc_delete_env_mailbox() is not implemented yet...!!");
}
//==============================================================================================
//===================================ipc_get_mailbox============================================
//==============================================================================================
int ipc_get_mailbox(uint32 mailboxHandle, struct Mailbox **mb, uint8 connectType)
{
	//TODO: [PROJECT'26.IM#5] IPC#2 - [5] ipc_get_mailbox
	//Your code is here
	//Comment the following line
	//panic("ipc_get_mailbox() is not implemented yet...!!");

	/* Get a pointer to the mailbox object using the info from the given handle
	 * "mb" is a return param (passed by reference)
	 */
	struct Env* e = get_cpu_proc();
	acquire_kspinlock(&mailbox_list_lock);
	acquire_kspinlock(&e->mailboxHandles.handleslock);
	mailboxHandle = mailboxHandle | 0x80000000;
	bool found = 0;
	struct MailboxHandle* MLH;
	LIST_FOREACH(MLH, &e->mailboxHandles.mailbox_handles_list, MailboxHandle){
		if ((uint32)MLH == mailboxHandle){
			found = 1;
			break;
		}
	}
	if (!found){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_NOT_EXIST;
	}

	*mb = (struct Mailbox *)MLH->mailboxVA;
	if (connectType == MB_OWNER){
		if(e->env_id != (*mb)->ownerID){
			release_kspinlock(&e->mailboxHandles.handleslock);
			release_kspinlock(&mailbox_list_lock);
			return E_MB_INV_OWNER;
		}
	}
	else if (connectType == MB_SENDER){
		bool sender_found = 0;
		for (int s = 0; s < MB_MAX_SENDERS; s++){
			if ((*mb)->senders[s] == e->env_id){
				sender_found = 1;
				break;
			}
		}
		if (!sender_found){
			release_kspinlock(&e->mailboxHandles.handleslock);
			release_kspinlock(&mailbox_list_lock);
			return E_MB_INV_REQUEST;
		}
	}
	else if (connectType == MB_RECEIVER){
		bool receiver_found = 0;
		for(int r = 0; r < MB_MAX_RECEIVERS; r++){
			if ((*mb)->receivers[r] == e->env_id){
				receiver_found = 1;
				break;
			}
		}
		if (!receiver_found){
			release_kspinlock(&e->mailboxHandles.handleslock);
			release_kspinlock(&mailbox_list_lock);
			return E_MB_INV_REQUEST;
		}
	}
	else{
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_INV_REQUEST;
	}
	release_kspinlock(&e->mailboxHandles.handleslock);
	release_kspinlock(&mailbox_list_lock);
	return 0;
}

/*************************/
/*Kernel IPC System Calls*/
/*************************/
int sys_ipc_send(uint32 destMailboxHandle, struct Message *msg)
{
	//TODO: [PROJECT'26.IM#4] IPC#1 - [5] sys_ipc_send
	//Your code is here
	//Comment the following line
	panic("sys_ipc_send() is not implemented yet...!!");

}
int sys_ipc_receive(uint32 srcMailboxHandle, struct Message *msg)
{
	//TODO: [PROJECT'26.IM#4] IPC#1 - [7] sys_ipc_receive
	//Your code is here
	//Comment the following line
	panic("sys_ipc_receive() is not implemented yet...!!");
}

//==============================================================================================
//===================================sys_ipc_create_mailbox=====================================
//==============================================================================================
int sys_ipc_create_mailbox(char *mailboxName)
{
	//TODO: [PROJECT'26.IM#5] IPC#2 - [1] sys_ipc_create_mailbox
	//Your code is here
	//Comment the following line
	//panic("sys_ipc_create_mailbox() is not implemented yet...!!");
	struct Env* e = get_cpu_proc();
	acquire_kspinlock(&mailbox_list_lock);
	acquire_kspinlock(&e->mailboxHandles.handleslock);
	bool found = 0;
	struct Mailbox* ML;
	LIST_FOREACH(ML, &mailbox_list, Mailbox){
		if(((ML->ownerID == e->env_id)) && (((!strcmp(ML->name, mailboxName))))){
			found = 1;
			break;
		}
	}
	if(found){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_EXIST;
	}
	uint32 size_mailbox = LIST_SIZE(&mailbox_list);
	if (size_mailbox >= MB_MAX_LIST_SIZE){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_LIST_FULL;
	}
	uint32 size_mailboxhandles = LIST_SIZE(&e->mailboxHandles.mailbox_handles_list);
	if (size_mailboxhandles >= MB_MAX_HANDLES){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_HANDLES_FULL;
	}

	struct MailboxHandle* new_handle = allocate_mailbox_handle(e);
	if (new_handle == NULL){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_HANDLES_FULL;
	}
	struct Mailbox* new_mailbox = alloc_block(sizeof(struct Mailbox));
	if (new_mailbox == NULL)
		{
			release_kspinlock(&e->mailboxHandles.handleslock);
			free_mailbox_handle(e, new_handle);
			release_kspinlock(&mailbox_list_lock);
			return E_NO_MEM;
		}

	memset(new_mailbox, 0, sizeof(struct Mailbox));
	new_mailbox->ownerID = e->env_id;
	strcpy(new_mailbox->name, mailboxName);
	new_mailbox->msgsCnt = 0;
	new_mailbox->msgsMaxCnt = MB_MAX_MESSAGES;
	init_channel(&new_mailbox->blockedSenders, "BS");
	init_channel(&new_mailbox->blockedReceivers, "BR");
	LIST_INIT(&new_mailbox->messages);
	init_kspinlock(&new_mailbox->lk, "mailbox");

	new_handle->mailboxVA = (uint32)new_mailbox;
	new_handle->connectionType = MB_OWNER ;

	LIST_INSERT_TAIL(&mailbox_list, new_mailbox);
	LIST_INSERT_TAIL(&(e->mailboxHandles.mailbox_handles_list), new_handle);

	release_kspinlock(&e->mailboxHandles.handleslock);
	release_kspinlock(&mailbox_list_lock);
	return ((uint32)new_handle & 0x7FFFFFFF);
}

//==============================================================================================
//===================================sys_ipc_delete_mailbox=====================================
//==============================================================================================
int sys_ipc_delete_mailbox(uint32 mailboxHandle)
{
	//TODO: [PROJECT'26.IM#5] IPC#2 - [2] sys_ipc_delete_mailbox
	//Your code is here
	//Comment the following line
	//panic("sys_ipc_delete_mailbox() is not implemented yet...!!");
	struct Env* e = get_cpu_proc();
	acquire_kspinlock(&mailbox_list_lock);
	acquire_kspinlock(&e->mailboxHandles.handleslock);
	mailboxHandle = mailboxHandle | 0x80000000;
	bool found = 0;
	struct MailboxHandle* MLH;
	LIST_FOREACH(MLH, &e->mailboxHandles.mailbox_handles_list, MailboxHandle){
		if ((uint32)MLH == mailboxHandle){
			found = 1;
			break;
		}
	}
	if (!found){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_NOT_EXIST;
	}

	struct Mailbox *ML;

	release_kspinlock(&e->mailboxHandles.handleslock);
	release_kspinlock(&mailbox_list_lock);
	int rt =ipc_get_mailbox(mailboxHandle, &ML, MB_OWNER);
	if (rt != 0){
		return rt;
	}
	acquire_kspinlock(&mailbox_list_lock);
	acquire_kspinlock(&e->mailboxHandles.handleslock);
	found = 0;
	LIST_FOREACH(MLH, &e->mailboxHandles.mailbox_handles_list, MailboxHandle){
		if ((uint32)MLH == mailboxHandle){
			found = 1;
			break;
		}
	}
	if (!found){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_NOT_EXIST;
	}

	if (e->env_id != ML->ownerID){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_INV_OWNER;
	}

	acquire_kspinlock(&ML->lk);

	struct Message* m;
	while ((m = LIST_FIRST(&ML->messages)) != NULL){
		LIST_REMOVE(&ML->messages, m);
		free_block(m);
		ML->msgsCnt -= 1;
	}

	for (int i = 0; i < MB_MAX_SENDERS; i++){
		if (!ML->senders[i]){
			continue;
		}
		struct Env* env = NULL;
		int retur = envid2env(ML->senders[i], &env, 0 );
		if (retur < 0){
			continue;
		}
		struct MailboxHandle* remove_MLH;
		LIST_FOREACH(remove_MLH, &env->mailboxHandles.mailbox_handles_list, MailboxHandle){
			if (remove_MLH->mailboxVA == (uint32)ML){
				LIST_REMOVE(&env->mailboxHandles.mailbox_handles_list, remove_MLH);
				free_mailbox_handle(env, remove_MLH);
				break;
			}
		}

	}

	for (int i = 0; i < MB_MAX_RECEIVERS; i++){
		if (!ML->receivers[i]){
			continue;
		}
		struct Env* env = NULL;
		int retur = envid2env(ML->receivers[i], &env, 0 );
		if (retur < 0){
					continue;
		}
		struct MailboxHandle* remove_MLH;
		LIST_FOREACH(remove_MLH, &env->mailboxHandles.mailbox_handles_list, MailboxHandle){
			if (remove_MLH->mailboxVA == (uint32)ML){
				LIST_REMOVE(&env->mailboxHandles.mailbox_handles_list, remove_MLH);
				free_mailbox_handle(env, remove_MLH);
				break;
			}
		}
	}



	struct Env* env = NULL;
	LIST_FOREACH(env, &ML->blockedSenders.queue, Env){
		struct Message* wakeup_message;
		wakeup_message = alloc_block(sizeof(struct Message));
		if (wakeup_message == NULL) continue;
		memset(wakeup_message, 0, sizeof(struct Message));
		wakeup_message->type = MSG_SEND_INV_MB;
		acquire_kspinlock(&env->myMailBox->lk);
		LIST_INSERT_TAIL(&env->myMailBox->messages, wakeup_message);
		env->myMailBox->msgsCnt += 1;
		release_kspinlock(&env->myMailBox->lk);
	}
	wakeup_all(&ML->blockedSenders);

	env = NULL;
	LIST_FOREACH(env, &ML->blockedReceivers.queue, Env){
		struct Message* wakeup_message;
		wakeup_message = alloc_block(sizeof(struct Message));
		if (wakeup_message == NULL) continue;
		memset(wakeup_message, 0, sizeof(struct Message));
	    wakeup_message->type = MSG_RCV_INV_MB;
		acquire_kspinlock(&env->myMailBox->lk);
		LIST_INSERT_TAIL(&env->myMailBox->messages, wakeup_message);
		env->myMailBox->msgsCnt += 1;
		release_kspinlock(&env->myMailBox->lk);
	}
	wakeup_all(&ML->blockedReceivers);

	LIST_REMOVE(&mailbox_list, ML);
	LIST_REMOVE(&e->mailboxHandles.mailbox_handles_list, MLH);
	free_mailbox_handle(e, MLH);
	release_kspinlock(&ML->lk);
	memset(ML, 0, sizeof(struct Mailbox));
	free_block(ML);

	release_kspinlock(&e->mailboxHandles.handleslock);
	release_kspinlock(&mailbox_list_lock);
	return 0;
}
//==============================================================================================
//===================================sys_ipc_connect============================================
//==============================================================================================
int sys_ipc_connect(uint32 ownerID, char *mailboxName, uint8 connectType)
{
	//TODO: [PROJECT'26.IM#5] IPC#2 - [3] sys_ipc_connect
	//Your code is here
	//Comment the following line
	//panic("sys_ipc_connect() is not implemented yet...!!");
	struct Env* e = get_cpu_proc();
	acquire_kspinlock(&mailbox_list_lock);
	acquire_kspinlock(&e->mailboxHandles.handleslock);
	bool found = 0;
	struct Mailbox* ML;
	LIST_FOREACH(ML, &mailbox_list, Mailbox){
		if(((ML->ownerID == ownerID)) && (((!strcmp(ML->name, mailboxName))))){
			found = 1;
			break;
		}
	}
	if(!found){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_NOT_EXIST;
	}

	if (connectType == MB_OWNER || e->env_id == ownerID){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_INV_REQUEST;
	}
	int last_s = 0;
	int last_r = 0;
	bool sender_receiver_found = 0;
	for (int i = 0; i < MB_MAX_SENDERS; i++){
		if (ML->senders[i] == e->env_id){
			sender_receiver_found = 1;
			break;
		}
		if (ML->senders[i] == 0){
			last_s = i;
		}
	}
	if (!sender_receiver_found){
		for (int i = 0; i < MB_MAX_RECEIVERS; i++){
			if (ML->receivers[i] == e->env_id){
				sender_receiver_found = 1;
				break;
			}
			if (ML->receivers[i] == 0){
				last_r = i;
			}
		}
	}
	if (sender_receiver_found){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_ENV_CONNECTED;
	}
	uint32 size_mailboxhandles = LIST_SIZE(&e->mailboxHandles.mailbox_handles_list);
	if (size_mailboxhandles >= MB_MAX_HANDLES){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_HANDLES_FULL;
	}
	struct MailboxHandle* new_handle = allocate_mailbox_handle(e);
	if (new_handle == NULL){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_HANDLES_FULL;
	}
	if (connectType == MB_SENDER){
		ML->senders[last_s] = e->env_id;
	}
	if (connectType == MB_RECEIVER){
		ML->receivers[last_r] = e->env_id;
	}
	new_handle->mailboxVA = (uint32)ML;
	new_handle->connectionType = connectType ;
	LIST_INSERT_TAIL(&e->mailboxHandles.mailbox_handles_list, new_handle);

	release_kspinlock(&e->mailboxHandles.handleslock);
	release_kspinlock(&mailbox_list_lock);
	return ((uint32)new_handle & 0x7FFFFFFF);
}
//==============================================================================================
//===================================sys_ipc_disconnect=========================================
//==============================================================================================
int sys_ipc_disconnect(uint32 mailboxHandle)
{
	//TODO: [PROJECT'26.IM#5] IPC#2 - [4] sys_ipc_disconnect
	//Your code is here
	//Comment the following line
	//panic("sys_ipc_disconnect() is not implemented yet...!!");

	struct Env* e = get_cpu_proc();
	acquire_kspinlock(&mailbox_list_lock);
	acquire_kspinlock(&e->mailboxHandles.handleslock);
	mailboxHandle = mailboxHandle | 0x80000000;
	bool found = 0;
	struct MailboxHandle* MLH;
	LIST_FOREACH(MLH, &e->mailboxHandles.mailbox_handles_list, MailboxHandle){
		if ((uint32)MLH == mailboxHandle){
			found = 1;
			break;
		}
	}
	if (!found){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_NOT_EXIST;
	}

	uint8 connectType = MLH->connectionType;
	struct Mailbox *ML;

	release_kspinlock(&e->mailboxHandles.handleslock);
	release_kspinlock(&mailbox_list_lock);
	int rt =ipc_get_mailbox(mailboxHandle, &ML, connectType);
	if (rt != 0){
		return rt;
	}
	acquire_kspinlock(&mailbox_list_lock);
	acquire_kspinlock(&e->mailboxHandles.handleslock);
	found = 0;
	LIST_FOREACH(MLH, &e->mailboxHandles.mailbox_handles_list, MailboxHandle){
		if ((uint32)MLH == mailboxHandle){
			found = 1;
			break;
		}
	}
	if (!found){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_NOT_EXIST;
	}

	if (connectType == MB_OWNER || e->env_id == ML->ownerID){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_INV_REQUEST;
	}

	bool sender_found = 0;
	bool receiver_found = 0;

	if (connectType == MB_SENDER){
		for (int i = 0; i < MB_MAX_SENDERS; i++){
			if (ML->senders[i] == e->env_id){
				sender_found = 1;
				ML->senders[i] = 0;
				break;
			}
		}
		if (!sender_found){
			release_kspinlock(&e->mailboxHandles.handleslock);
			release_kspinlock(&mailbox_list_lock);
			return E_MB_INV_REQUEST;
		}
	}

	if (connectType == MB_RECEIVER){
		for (int i = 0; i < MB_MAX_RECEIVERS; i++){
			if (ML->receivers[i] == e->env_id){
				receiver_found = 1;
				ML->receivers[i] = 0;
				break;
			}
		}
		if (!receiver_found){
			release_kspinlock(&e->mailboxHandles.handleslock);
			release_kspinlock(&mailbox_list_lock);
			return E_MB_INV_REQUEST;
		}
	}

	LIST_REMOVE(&e->mailboxHandles.mailbox_handles_list, MLH);
	free_mailbox_handle(e,  MLH);
	release_kspinlock(&e->mailboxHandles.handleslock);
	release_kspinlock(&mailbox_list_lock);
	return 0;
}
//==============================================================================================
//===================================sys_ipc_broadcast==========================================
//==============================================================================================
int sys_ipc_broadcast(uint32 destMailboxHandle, struct Message *msg)
{
	//TODO: [PROJECT'26.IM#5] IPC#2 - [7] sys_ipc_broadcast
	//Your code is here
	//Comment the following line
	panic("sys_ipc_broadcast() is not implemented yet...!!");
}
