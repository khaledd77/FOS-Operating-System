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
#include <kern/mem/kheap.h>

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
//lazem lazem lazem ykon fe lock fo mailbox list :) :) :) :)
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
	//btakd en elmailbox mesh b null
    struct Mailbox *MBX = kmalloc(sizeof(struct Mailbox));
    if (MBX == NULL)
    {
        return E_NO_MEM;
    }
    //bsfr elmailbox bit by bit
    uint8 *ptr = (uint8 *)MBX;
    for (uint32 i = 0; i < sizeof(struct Mailbox); i++)
    {
        ptr[i] = 0;
    }
    //b make el mail box
    MBX->ownerID = e->env_id;
    //b intialize el list bta3t elmessages
    LIST_INIT(&(MBX->messages));
    MBX->msgsCnt = 0;
    MBX->msgsMaxCnt = mailboxSize;
    init_channel(&(MBX->blockedSenders), "mailbox blocked senders");
    init_channel(&(MBX->blockedReceivers), "mailbox blocked receivers");
    init_kspinlock(&(MBX->lk), "mailbox lock");
    e->myMailBox = MBX;

    return 0;
}
int ipc_delete_env_mailbox(struct Env *e)
{
	struct Mailbox *Mbox = e->myMailBox;
		if (Mbox == NULL)
		{
			return 0;
		}
		//bft7 critical section 3lshan m7dsh y3dl ona bms7
		acquire_kspinlock(&(Mbox->lk));
		//bmshy b loop obms7 message by message
		while (!LIST_EMPTY(&(Mbox->messages)))
		{
			struct Message *m = LIST_FIRST(&(Mbox->messages));
			LIST_REMOVE(&(Mbox->messages), m);
			kfree(m);
		}
		//bnlf 3la el senders elly mstnyeen 3lshan n3rfhm enh hytms7
		struct Env *sender = NULL;
		LIST_FOREACH(sender, &(Mbox->blockedSenders.queue), Env)
		{
			//fe kl mra bgeb el sender elly 3leh eldor
			struct Mailbox *sndrMbox = sender->myMailBox;
			//lo kan b null b skip
			if (sndrMbox == NULL)
			{
				continue;
			}
			//lo msh b null hf3tlh message for warning
			struct Message *mssg = kmalloc(sizeof(struct Message));
			//lo fshl 7agz elresala b skip
			if (mssg == NULL)
			{
				continue;
			}
			//bsfr elmessage bit by bit
			uint8 *ptr = (uint8 *)mssg;

			for (int i = 0; i < sizeof(struct Message); i++)
			{
			    ptr[i] = 0;
			}
			//b assign data to message
			mssg->senderID = e->env_id;
			mssg->receiverID = sender->env_id;
			mssg->type = MSG_SEND_INV_MB;
			//bft7 critical section 3lshan ab3t
			acquire_kspinlock(&(sndrMbox->lk));
			//b7t elmessage fe a5r el list
			LIST_INSERT_TAIL(&(sndrMbox->messages), mssg);
			//bzod elcounter b 1
			sndrMbox->msgsCnt++;
			release_kspinlock(&(sndrMbox->lk));
		}
		//bs7y kol elly naym
		wakeup_all(&(Mbox->blockedSenders));
		//bsfr kol el elements
		Mbox->msgsCnt = 0;
		Mbox->msgsMaxCnt = 0;
		Mbox->ownerID = 0;
		//bsfr el name
		for (int i = 0; i < NAMELEN; i++)
		{
			Mbox->name[i] = 0;
		}		release_kspinlock(&(Mbox->lk));
		e->myMailBox = NULL;
		kfree(Mbox);
		return 0;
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
	// get the current env to work with and work on and work
	struct Env* e = get_cpu_proc();
	// make the MSB to be 1
	mailboxHandle = mailboxHandle | 0x80000000;
	bool found = 0;
	struct MailboxHandle* MLH;
	// make a loop to ataked en alhandel mogod
	LIST_FOREACH(MLH, &e->mailboxHandles.mailbox_handles_list, MailboxHandle){
		if ((uint32)MLH == mailboxHandle){
			found = 1;
			break;
		}
	}
	if (!found){
		return E_MB_NOT_EXIST;
	}

	// take EL mailbox
	*mb = (struct Mailbox *)MLH->mailboxVA;
	// ataked mn kol el connections
	if (connectType == MB_OWNER){
		if(e->env_id != (*mb)->ownerID){
			return E_MB_INV_OWNER;
		}
	}
	else if (connectType == MB_SENDER){
		if (e->env_id != (*mb)->ownerID){   // el owner momken ekon k sender
			bool sender_found = 0;
			for (int s = 0; s < MB_MAX_SENDERS; s++){
				if ((*mb)->senders[s] == e->env_id){
					sender_found = 1;
					break;
				}
			}
			if (!sender_found){
				return E_MB_INV_REQUEST;
			}
		}
	}
	else if (connectType == MB_RECEIVER){
		if (e->env_id != (*mb)->ownerID){   // el owner momken ekon k receiver
			bool receiver_found = 0;
			for(int r = 0; r < MB_MAX_RECEIVERS; r++){
				if ((*mb)->receivers[r] == e->env_id){
					receiver_found = 1;
					break;
				}
			}
			if (!receiver_found){
				return E_MB_INV_REQUEST;
			}
		}
	}
	else{
		return E_MB_INV_REQUEST;
	}
	return 0;
}
/*************************/
/*Kernel IPC System Calls*/
/*************************/
int sys_ipc_send(uint32 destMailboxHandle, struct Message *msg)
{
	struct Mailbox *MilBx = NULL;
	//lo el handle b zero hst5dm el receiverId 3ltol
		if (destMailboxHandle == 0)
		{
			struct Env *dest = NULL;
			//b7awl ageb el environment w lw msh mogoda hrg3 error
			if (envid2env(msg->receiverID, &dest, 0) != 0)
			{
				return E_MB_NOT_EXIST;
			}
			//b5zn el mailbox bta3 elenvironment elly gbtha
			MilBx = dest->myMailBox;
			//lw b null hrg3 error
			if (MilBx == NULL)
			{
				return E_MB_NOT_EXIST;
			}
		}
		else
		{
			//bgeb elmail box by using handle ,b7dd elsl7yat eny hbaa sender
			int hamada = ipc_get_mailbox(destMailboxHandle, &MilBx, MB_SENDER);
			//lw mnf3tsh mrg3t error hrg3 elerror da
			if (hamada != 0)
			{
				return hamada;
			}
		}
		//kda 5lst el steps to get mailbox elly hb3tlw el message

		//h7gz mkan lymessage w lw fshl hrg3 error
		struct Message *kmssg = kmalloc(sizeof(struct Message));
		if (kmssg == NULL)
		{
			return E_NO_MEM;
		}
		//hsfr elmessage bit by bit
		uint8 *ptr = (uint8 *)kmssg;
		for (uint8 i = 0; i < sizeof(struct Message); i++)
		{
		    ptr[i] = 0;
		}
		//complete message data
		kmssg->senderID = msg->senderID;
		kmssg->receiverID = msg->receiverID;
		kmssg->type = msg->type;
		//lw elmessage mn no3 data h copy eldata bta3tha
		if (msg->type == MSG_DATA)
		{
			for (int i = 0; i < msg->length; i++)
			{
				kmssg->data[i] = msg->data[i];
			}
			kmssg->length = msg->length;
		}
		//hft7 critical section 3lshan ab3t elmessage
		acquire_kspinlock(&(MilBx->lk));
		//lw el message arrive to max h sleep l7d myfda mkan
		while (MilBx->msgsMaxCnt != 0 && MilBx->msgsCnt == MilBx->msgsMaxCnt)
		{
			sleep(&(MilBx->blockedSenders), &(MilBx->lk));
		}
		//lw elmail box etms7 or invalid hrg3 error
		if (MilBx->msgsMaxCnt == 0)
		{
			release_kspinlock(&(MilBx->lk));
			kfree(kmssg);
			return E_MB_NOT_EXIST;
		}
		//h7t elmessage fe a5r el list
		LIST_INSERT_TAIL(&(MilBx->messages), kmssg);
		//hzod elcounter
		MilBx->msgsCnt++;
		//hs7y wahd men elly mstnyen
		wakeup_one(&(MilBx->blockedReceivers));
		release_kspinlock(&(MilBx->lk));
		return 0;
}
int sys_ipc_receive(uint32 srcMailboxHandle, struct Message *msg)
{

	struct Mailbox *MBXX = NULL;
	//lw el handle b zero h receive mn elmailbox bta3 el environment
		if (srcMailboxHandle == 0)
		{
			//el fun btgeb el env el7alya
			MBXX = get_cpu_proc()->myMailBox;
			if (MBXX == NULL)
			{
				return E_MB_NOT_EXIST;
			}
		}
		else
		{
			//bgeb el mailbox by handle and set permission to receiver
			int Abdo = ipc_get_mailbox(srcMailboxHandle, &MBXX, MB_RECEIVER);
			if (Abdo != 0)
			{
				return Abdo;
			}
		}
		// bft7 critical section
		acquire_kspinlock(&(MBXX->lk));
		//lw mfesh messages bsleep l7d mytb3t
		while (MBXX->msgsCnt == 0)
		{
			sleep(&(MBXX->blockedReceivers), &(MBXX->lk));
		}
		//ba5d awl message fe el list
		struct Message *kmmsg = LIST_FIRST(&(MBXX->messages));
		//bmsh elmessage elly 5tha
		LIST_REMOVE(&(MBXX->messages), kmmsg);
		// bshel mn el counter 1
		MBXX->msgsCnt--;
		//lw mfesh message b3d elly s7btha hs7y kol elly naym
		if (MBXX->msgsCnt == 0)
		{
			wakeup_all(&(MBXX->blockedSenders));
		}
		//8er kda bs7y wahd bs
		else
		{
			wakeup_one(&(MBXX->blockedSenders));
		}
		//b copy el kernel message to el user message
		release_kspinlock(&(MBXX->lk));
		msg->senderID = kmmsg->senderID;
		msg->receiverID = kmmsg->receiverID;
		msg->type = kmmsg->type;
		//lw mn no3 data bcopy eldata
		if (kmmsg->type == MSG_DATA)
		{
			for (int i = 0; i < kmmsg->length; i++)
			{
			    msg->data[i] = kmmsg->data[i];
			}
			msg->length = kmmsg->length;
		}
		else
		{
			msg->length = 0;
		}
		kfree(kmmsg);
		return 0;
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

	// get the current env to work with and work on and work :) :)
	struct Env* e = get_cpu_proc();
	acquire_kspinlock(&mailbox_list_lock);   // catch the lock for mailbox list that has been made up
	acquire_kspinlock(&e->mailboxHandles.handleslock);    // catch the lock for mailbox handles list
	bool found = 0;
	// make sure that the mailbox is heeeeeeeeeere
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
	// handle the error of max mail box size
	uint32 size_mailbox = LIST_SIZE(&mailbox_list);
	if (size_mailbox >= MB_MAX_LIST_SIZE){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_LIST_FULL;
	}
	// handle the error of max mail box handles size
	uint32 size_mailboxhandles = LIST_SIZE(&e->mailboxHandles.mailbox_handles_list);
	if (size_mailboxhandles >= MB_MAX_HANDLES){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_HANDLES_FULL;
	}

	// make a new handle
	struct MailboxHandle* new_handle = allocate_mailbox_handle(e);
	if (new_handle == NULL){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_HANDLES_FULL;
	}
	// make the new mail box
	struct Mailbox* new_mailbox = alloc_block(sizeof(struct Mailbox));
	if (new_mailbox == NULL)
		{
			free_mailbox_handle(e, new_handle);
			release_kspinlock(&e->mailboxHandles.handleslock);
			release_kspinlock(&mailbox_list_lock);
			return E_NO_MEM;
		}

	// init all there variables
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
	// make the MSB to be 0
	return ((uint32)new_handle & 0x7FFFFFFF);
}

//==============================================================================================
//===================================sys_ipc_delete_mailbox=====================================
//==============================================================================================
int sys_ipc_delete_mailbox(uint32 mailboxHandle)   // :( :(
{
	//TODO: [PROJECT'26.IM#5] IPC#2 - [2] sys_ipc_delete_mailbox
	//Your code is here
	//Comment the following line
	//panic("sys_ipc_delete_mailbox() is not implemented yet...!!");

	// get the current env to work with and work on and work :) :) :)
	struct Env* e = get_cpu_proc();
	acquire_kspinlock(&mailbox_list_lock);
	acquire_kspinlock(&e->mailboxHandles.handleslock);
	// make the MSB to be 1
	// chick if the handle is herrrrre :>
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
	// get the main box by this function
	int rt =ipc_get_mailbox(mailboxHandle, &ML, MB_OWNER);
	if (rt != 0){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return rt;
	}

	// this env lazem lazem tokon the owner to delete as create
	if (e->env_id != ML->ownerID){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_INV_OWNER;
	}

	// catch the lock of the getten mail box to make changes in it
	acquire_kspinlock(&ML->lk);

	// remove the massages from the ML
	struct Message* m;
	while ((m = LIST_FIRST(&ML->messages)) != NULL){
		LIST_REMOVE(&ML->messages, m);
		kfree(m);
		ML->msgsCnt -= 1;
	}

	// remove the handles of envs in the senders array
	for (int i = 0; i < MB_MAX_SENDERS; i++){
		if (!ML->senders[i]){
			continue;
		}
		struct Env* env = NULL;
		int retur = envid2env(ML->senders[i], &env, 0 ); // get the obj of the env by its ID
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

	// remove the handles of envs in the receivers array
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

	// wakeup the envs in the blocked senders
	struct Env* env = NULL;
	LIST_FOREACH(env, &ML->blockedSenders.queue, Env){
		struct Message* wakeup_message;
		wakeup_message = kmalloc(sizeof(struct Message)); // no sleep the alarm is ring (make the massage of the wakeup)
		if (wakeup_message == NULL) continue;
		// init the variables of the massage
		memset(wakeup_message, 0, sizeof(struct Message));
		wakeup_message->type = MSG_SEND_INV_MB;
		acquire_kspinlock(&env->myMailBox->lk);
		LIST_INSERT_TAIL(&env->myMailBox->messages, wakeup_message);
		env->myMailBox->msgsCnt += 1;
		release_kspinlock(&env->myMailBox->lk);
	}
	wakeup_all(&ML->blockedSenders);

	// wakeup the envs in the blocked receivers
	env = NULL;
	LIST_FOREACH(env, &ML->blockedReceivers.queue, Env){
		struct Message* wakeup_message;
		wakeup_message = kmalloc(sizeof(struct Message));
		if (wakeup_message == NULL) continue;
		memset(wakeup_message, 0, sizeof(struct Message));
	    wakeup_message->type = MSG_RCV_INV_MB;
		acquire_kspinlock(&env->myMailBox->lk);
		LIST_INSERT_TAIL(&env->myMailBox->messages, wakeup_message);
		env->myMailBox->msgsCnt += 1;
		release_kspinlock(&env->myMailBox->lk);
	}
	wakeup_all(&ML->blockedReceivers);

	// remove that handle and the mailbox from the lists
	LIST_REMOVE(&mailbox_list, ML);
	LIST_REMOVE(&e->mailboxHandles.mailbox_handles_list, MLH);
	free_mailbox_handle(e, MLH);
	release_kspinlock(&ML->lk);
	memset(ML, 0, sizeof(struct Mailbox));
	// remove it form the memory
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

	// get the current env to work with and work on and work :) :) :) :)
	struct Env* e = get_cpu_proc();
	acquire_kspinlock(&mailbox_list_lock);
	acquire_kspinlock(&e->mailboxHandles.handleslock);
	bool found = 0;
	// get the mailbox by its ownerID an its name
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
	int last_s = -1;
	int last_r = -1;
	// chick if this env is connect before
	bool sender_receiver_found = 0;
	for (int i = 0; i < MB_MAX_SENDERS; i++){
		if (ML->senders[i] == e->env_id){
			sender_receiver_found = 1;
			break;
		}
		if (ML->senders[i] == 0){
			last_s = i; // get the idx to the of free in senders array
		}
	}
	if (!sender_receiver_found){
		for (int i = 0; i < MB_MAX_RECEIVERS; i++){
			if (ML->receivers[i] == e->env_id){
				sender_receiver_found = 1;
				break;
			}
			if (ML->receivers[i] == 0){
				last_r = i; // get the idx to the of free in receivers array
			}
		}
	}
	if (sender_receiver_found){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_ENV_CONNECTED;
	}
	// if list is mallian
	if ((connectType == MB_SENDER && last_s == -1) ||
	    (connectType == MB_RECEIVER && last_r == -1)){
	    release_kspinlock(&e->mailboxHandles.handleslock);
	    release_kspinlock(&mailbox_list_lock);
	    return E_MB_LIST_FULL;
	}
	// chick the handle list if it is full
	uint32 size_mailboxhandles = LIST_SIZE(&e->mailboxHandles.mailbox_handles_list);
	if (size_mailboxhandles >= MB_MAX_HANDLES){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_HANDLES_FULL;
	}
	struct MailboxHandle* new_handle = allocate_mailbox_handle(e);  // get a new handle form the free handles
	if (new_handle == NULL){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_HANDLES_FULL;
	}
	// but the sender in sender list
	if (connectType == MB_SENDER){
		ML->senders[last_s] = e->env_id;
	}
	// but the receiver in receiver list
	if (connectType == MB_RECEIVER){
		ML->receivers[last_r] = e->env_id;
	}
	//init the variables of the handle
	new_handle->mailboxVA = (uint32)ML;
	new_handle->connectionType = connectType ;
	LIST_INSERT_TAIL(&e->mailboxHandles.mailbox_handles_list, new_handle);  // ass the handle to handles list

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

	// get the current env to work with and work on and work :) :) :) :) :)
	struct Env* e = get_cpu_proc();
	acquire_kspinlock(&mailbox_list_lock);
	acquire_kspinlock(&e->mailboxHandles.handleslock);
	mailboxHandle = mailboxHandle | 0x80000000;
	// yaa handle enta mogood?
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
	int rt =ipc_get_mailbox(mailboxHandle, &ML, connectType); // get the  mailbox :|
	if (rt != 0){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return rt;
	}
	// the env must not be the owner
	if (connectType == MB_OWNER || e->env_id == ML->ownerID){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_INV_REQUEST;
	}

	bool sender_found = 0;
	bool receiver_found = 0;
	// if it is sender remove it if it found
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
	// if it is receiver remove it if it found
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
	// remove the handle from handles list
	LIST_REMOVE(&e->mailboxHandles.mailbox_handles_list, MLH);
	free_mailbox_handle(e,  MLH); // return it to the free handles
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
	//panic("sys_ipc_broadcast() is not implemented yet...!!");

	// get the current env to work with and work on and work :) :) :) :) :)
	struct Env* e = get_cpu_proc();
	acquire_kspinlock(&mailbox_list_lock);
	acquire_kspinlock(&e->mailboxHandles.handleslock);
	// chick if the handle ---found---
	destMailboxHandle = destMailboxHandle | 0x80000000;
	bool found = 0;
	struct MailboxHandle* MLH;
	LIST_FOREACH(MLH, &e->mailboxHandles.mailbox_handles_list, MailboxHandle){
		if ((uint32)MLH == destMailboxHandle){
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

	// only the receiver can not send ;|
	if (connectType == MB_RECEIVER){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return E_MB_INV_REQUEST;
	}


	int rt =ipc_get_mailbox(destMailboxHandle, &ML, connectType); // get the mail box
	if (rt != 0){
		release_kspinlock(&e->mailboxHandles.handleslock);
		release_kspinlock(&mailbox_list_lock);
		return rt;
	}

	int ret = 0;  // the count of the faild  send
	for (int i = 0; i < MB_MAX_RECEIVERS; i++){
		if (!ML->receivers[i]){ // no id there
			continue;
		}
		struct Env* env = NULL;
		int retur = envid2env(ML->receivers[i], &env, 0 );
		if (retur < 0){ // error
			continue;
		}
		// catch the lock of the local mailbox
		acquire_kspinlock(&env->myMailBox->lk);
		if (env->myMailBox->msgsCnt == env->myMailBox->msgsMaxCnt){ // has the max num of massages
			ret += 1;
			release_kspinlock(&env->myMailBox->lk);
			continue;
		}
		struct Message* new_msg = kmalloc(sizeof(struct Message)); // allocat the massage in the memory
		if(new_msg == NULL){
			ret += 1;
			release_kspinlock(&env->myMailBox->lk);
			continue;
		}
		// init the message variables
		memset(new_msg, 0, sizeof(struct Message));
		new_msg->senderID = e->env_id;
		new_msg->receiverID = env->env_id;
		new_msg->type = msg->type;
		if (msg->type == MSG_DATA){
			new_msg->length = msg->length;
			memcpy(new_msg->data, msg->data, msg->length);
		}
		LIST_INSERT_TAIL(&env->myMailBox->messages, new_msg); // add the message to the list of mailbox meassages
		env->myMailBox->msgsCnt += 1;
		wakeup_one(&env->myMailBox->blockedReceivers); //as it put in privite mail box
		release_kspinlock(&env->myMailBox->lk);
	}

	release_kspinlock(&e->mailboxHandles.handleslock);
	release_kspinlock(&mailbox_list_lock);
	return ret;
}

//for env_free delete the owned mailboxes of ENV e
void del_ML_env_free(struct Env *e){
	acquire_kspinlock(&mailbox_list_lock);
	acquire_kspinlock(&e->mailboxHandles.handleslock);
	struct MailboxHandle* MLH = LIST_FIRST(&e->mailboxHandles.mailbox_handles_list);
	while(MLH != NULL){
		struct MailboxHandle* next_MLH =  LIST_NEXT(MLH);
		if (MLH->connectionType != MB_OWNER){
			MLH = next_MLH;
			continue;
		}
		struct Mailbox* ML;
		ML = (struct Mailbox *)MLH->mailboxVA;
		acquire_kspinlock(&ML->lk);
		struct Message* m;
		while ((m = LIST_FIRST(&ML->messages)) != NULL){
			LIST_REMOVE(&ML->messages, m);
			kfree(m);
			ML->msgsCnt -= 1;
		}
		for (int i = 0; i < MB_MAX_SENDERS; i++){
			if (!ML->senders[i])
				continue;
			struct Env* env = NULL;
			int retur = envid2env(ML->senders[i], &env, 0 );
			if (retur < 0)
				continue;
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
			if (!ML->receivers[i])
				continue;
			struct Env* env = NULL;
			int retur = envid2env(ML->receivers[i], &env, 0 );
			if (retur < 0)
						continue;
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
			wakeup_message = kmalloc(sizeof(struct Message));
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
			wakeup_message = kmalloc(sizeof(struct Message));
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
		MLH = next_MLH;
	}
	release_kspinlock(&e->mailboxHandles.handleslock);
	release_kspinlock(&mailbox_list_lock);
}
