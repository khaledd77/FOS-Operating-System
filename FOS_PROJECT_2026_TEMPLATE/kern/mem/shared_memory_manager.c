#include <inc/memlayout.h>
#include "shared_memory_manager.h"

#include <inc/mmu.h>
#include <inc/error.h>
#include <inc/string.h>
#include <inc/assert.h>
#include <inc/queue.h>
#include <inc/syscall.h>
#include <inc/environment_definitions.h>
#include <kern/cpu/cpu.h>
#include <kern/proc/user_environment.h>
#include "kheap.h"
#include "memory_manager.h"

void free_share(struct Share* ptrShare);
struct Share* alloc_share(int32 ownerID, char* shareName, uint32 size, uint8 isWritable);

/************************************************************************************/
//==================================================================================//
//============================== GIVEN FUNCTIONS ===================================//
//==================================================================================//
//TODO: [PROJECT'26.IM#6] SHARED MEMORY - [0] GIVEN FUNCTIONS
//===========================
// [1] INITIALIZE SHARES:
//===========================
//Initialize the list and the corresponding lock
void sharing_init()
{
#if USE_KHEAP
	LIST_INIT(&AllShares.shares_list) ;
	init_kspinlock(&AllShares.shareslock, "shares lock");
	//init_sleeplock(&AllShares.sharessleeplock, "shares sleep lock");
#else
	panic("not handled when KERN HEAP is disabled");
#endif
}
//===========================
// [2] Allocate ShareHandle:
//===========================
//Allocate ShareHandle object from the local storage of the given env
//Return:
//	a) if found: new ShareHandle object
//	b) else: NULL
struct ShareHandle* allocate_share_handle(struct Env* e)
{
	struct ShareHandle* handle = LIST_FIRST(&(e->__fshl__));
	if (handle == NULL) return NULL;
	LIST_REMOVE(&(e->__fshl__), handle);
	return handle;
}
//===========================
// [3] Free ShareHandle:
//===========================
//Free ShareHandle object by adding it to the local storage of the given env
void free_share_handle(struct Env* e, struct ShareHandle* shareHandle)
{
	if (shareHandle == NULL) return ;
	memset(shareHandle, 0, sizeof(struct ShareHandle));
	LIST_INSERT_HEAD(&(e->__fshl__), shareHandle);
}
//=========================
// [4] Find Share Object:
//=========================
//Search for the given shared object in the "shareHandles" of the owner env
//Return:
//	a) if found: ID of the shared object
//	b) else: E_SHARED_MEM_NOT_EXISTS
int find_share(int32 ownerID, char* name)
{
#if USE_KHEAP
	struct Env* ownerEnv;
	envid2env(ownerID, &ownerEnv, 0);

	int ret = E_SHARED_MEM_NOT_EXISTS;
	struct ShareHandle* shrHandle = NULL;
	acquire_kspinlock(&(ownerEnv->shareHandles.handleslock));
	{
		LIST_FOREACH(shrHandle, &(ownerEnv->shareHandles.share_handles_list), ShareHandle)
		{
			//cprintf("shared var name = %s compared with %s\n", name, shr->name);
			if(strcmp(name, shrHandle->name)==0)
			{
				//cprintf("%s found\n", name);
				ret = shrHandle->ID;
				break;
			}
		}
	}
	release_kspinlock(&(ownerEnv->shareHandles.handleslock));
	return ret;
#else
	panic("not handled when KERN HEAP is disabled");
#endif
}
/************************************************************************************/


//==================================================================================//
//============================ REQUIRED FUNCTIONS ==================================//
//==================================================================================//

//=====================================
// [1] Alloc & Initialize Share Object:
//=====================================
//Allocates a new shared object and initialize its member
//It dynamically creates the "framesStorage"
//Return: allocatedObject (pointer to struct Share) passed by reference
struct Share* alloc_share(int32 ownerID, char* shareName, uint32 size, uint8 isWritable)
{
	//TODO: [PROJECT'26.IM#6] SHARED MEMORY - [1] alloc_share
	//Your code is here
	//Comment the following line
	//panic("alloc_share() is not implemented yet...!!");
uint32 pages_needed28=ROUNDUP(size,PAGE_SIZE)/PAGE_SIZE;
	             struct Share*p6;
	                  p6=kmalloc(sizeof(struct Share));
if(p6==NULL){
	return NULL;
	}
	memset(p6,0,sizeof(struct Share));
	uint32 slo4t101;
	                          slo4t101=(sizeof(struct FrameInfo*));
p6->framesStorage=kmalloc(pages_needed28*slo4t101);
if(p6->framesStorage==NULL){
kfree(p6);
		return NULL;
}
memset(p6->framesStorage,0*0,pages_needed28*slo4t101);
p6->ownerID=ownerID;
p6->size=size;
p6->isWritable=isWritable;
p6->references=1;
p6->handle=NULL;
	strlcpy(p6->name,shareName,NAMELEN);
uint32 Ad14dr505=(uint32)p6 & 0x7FFFFFFF;
	p6->ID=(int32)Ad14dr505;

	return p6;
}


//=========================
// [2] Create Share Object:
//=========================
int create_shared_object(int32 ownerID, char* shareName, uint32 size, uint8 isWritable, void* virtual_address)
{
	//TODO: [PROJECT'26.IM#6] SHARED MEMORY - [4] create_shared_object
	//Your code is here
	//Comment the following line
	//panic("create_shared_object() is not implemented yet...!!");

	struct Env* myenv = get_cpu_proc(); //The calling environment
if(shareName==NULL||size==0*0)return E_NO_SHARE;
if(find_share(ownerID,shareName)!=E_SHARED_MEM_NOT_EXISTS){
return E_SHARED_MEM_EXISTS;}
struct Share *mox=alloc_share(ownerID,shareName,size,isWritable);
	if(mox==NULL)return E_NO_SHARE;
struct ShareHandle *mk57=allocate_share_handle(myenv);
	if(mk57==NULL){
	                                           kfree(mox->framesStorage);
	                                      kfree(mox);
return E_NO_SHARE_HANDLE;}
int r136=0;
uint32 pages_need69=ROUNDUP(size,PAGE_SIZE)/PAGE_SIZE;
	for(uint32 haso0ny14=0;haso0ny14<pages_need69;haso0ny14++){
struct FrameInfo*frame = NULL;
int r136=allocate_frame(&frame);
	if(r136<0){for(uint32 j=0;j<haso0ny14;j++){
uint32 elvv=(uint32)virtual_address+j*PAGE_SIZE;
		unmap_frame(myenv->env_page_directory,elvv);
}
			                                       free_share_handle(myenv,mk57);
			            kfree(mox->            framesStorage);
	kfree(mox);return E_NO_SHARE;
}
	uint32 elvv=(uint32)virtual_address+haso0ny14*PAGE_SIZE;
r136=map_frame(myenv->env_page_directory,frame, elvv,PERM_WRITEABLE | PERM_USER);
		              if(r136<0){
		free_frame(frame);
		for(uint32 j=0;j<haso0ny14;j++){
uint32 elvv=(uint32)virtual_address+j*PAGE_SIZE;
			unmap_frame(myenv->env_page_directory,elvv);
}
free_share_handle(myenv,mk57);
                                                		kfree(mox->framesStorage);
		kfree(mox);
		                         return E_NO_SHARE;
		}
mox->framesStorage[haso0ny14]=frame;
	}
	 strlcpy(mk57->name,shareName,NAMELEN);
	                             mk57->ID = mox->ID;mox->handle=mk57;
 acquire_kspinlock(&myenv->shareHandles.handleslock);LIST_INSERT_HEAD(&myenv->shareHandles.share_handles_list, mk57);
	 release_kspinlock(&myenv->shareHandles.handleslock);
acquire_kspinlock(&AllShares.shareslock);
	                 LIST_INSERT_HEAD(&AllShares.shares_list,mox);
	                 release_kspinlock(&AllShares.shareslock);
	   return mox->ID;

}

//==============================
// [3] Get Info of Share Object:
//==============================
int get_share_info(int32 ownerID, char* shareName, int *size)
{
	//TODO: [PROJECT'26.IM#6] SHARED MEMORY - [2] get_share_info
	//Your code is here
	//Comment the following line
	//panic("get_share_info() is not implemented yet...!!");
	if(size==NULL)return E_SHARED_MEM_NOT_EXISTS;
*size=0;
	if(shareName==NULL)return E_SHARED_MEM_NOT_EXISTS;
	                                            struct Env*e=NULL;


	                                            if(envid2env(ownerID,&e,0)!=0||e==NULL){
	return E_SHARED_MEM_NOT_EXISTS;
}
int el178idx=find_share(ownerID,shareName);
	if(el178idx==E_SHARED_MEM_NOT_EXISTS){
		return E_SHARED_MEM_NOT_EXISTS;
	}
	int final_rturn41=E_SHARED_MEM_NOT_EXISTS;
	int sheren58yahbby=0*0;
struct Share*p67=NULL;
	                        acquire_kspinlock(&AllShares.shareslock);
LIST_FOREACH(p67,&AllShares.shares_list,Share){
if(p67->ID==el178idx){

	sheren58yahbby=p67->size;
final_rturn41=p67->ID;
			break;
}
}
	release_kspinlock(&AllShares.shareslock);
if(final_rturn41==E_SHARED_MEM_NOT_EXISTS)return E_SHARED_MEM_NOT_EXISTS;
*size=sheren58yahbby;
	                                                   return final_rturn41;

}

//======================
// [4] Get Share Object:
//======================
int get_shared_object(int shareID, void* virtual_address)
{
	//TODO: [PROJECT'26.IM#6] SHARED MEMORY - [6] get_shared_object
	//Your code is here
	//Comment the following line
	//panic("get_shared_object() is not implemented yet...!!");

	struct Env* myenv = get_cpu_proc(); //The calling environment
	uint32 kiwy=0*98;
	struct Share*itfound64=NULL;
	if(shareID<0)return E_SHARED_MEM_NOT_EXISTS;
itfound64=(struct Share*)((uint32)shareID|0x80000000);
kiwy=(uint32)itfound64;
if(kiwy<KERNEL_HEAP_START||kiwy>KERNEL_HEAP_MAX-sizeof(struct Share)||kheap_physical_address((uint32)&itfound64->ID)==0)return E_SHARED_MEM_NOT_EXISTS;
if(itfound64->ID!=shareID &&(1*24))return E_SHARED_MEM_NOT_EXISTS;
	                     acquire_kspinlock(&AllShares.shareslock);
itfound64->references++;
	                                       release_kspinlock(&AllShares.shareslock);
uint32 meh12tagpages=ROUNDUP(itfound64->size,PAGE_SIZE)/PAGE_SIZE;
	int resres=0;
	int rrww19=PERM_USER |((itfound64->isWritable == 1) ? PERM_WRITEABLE:0);
	for(uint32 alby41p=0;alby41p<meh12tagpages;alby41p++){
		struct FrameInfo*frame=itfound64->framesStorage[alby41p];
		if(frame==NULL){for(uint32 j=0;j<alby41p;j++){uint32 vvv=(uint32)virtual_address+j*PAGE_SIZE;
		    unmap_frame(myenv->env_page_directory,vvv);
}
acquire_kspinlock(&AllShares.shareslock);
			                            itfound64->references--;
release_kspinlock(&AllShares.shareslock);
			return E_SHARED_MEM_NOT_EXISTS;
}
                              resres=map_frame(myenv->env_page_directory,frame,(uint32)virtual_address+alby41p*PAGE_SIZE,rrww19);
if(resres<0){for(uint32 j=0;j<alby41p;j++){
uint32 vvv=(uint32)virtual_address+j*PAGE_SIZE;
		                                	unmap_frame(myenv->env_page_directory,vvv);
}
acquire_kspinlock(&AllShares.shareslock);
itfound64->references--;
                                                                release_kspinlock(&AllShares.shareslock);
		                                 return E_SHARED_MEM_NOT_EXISTS;
}
}
	return 0;
}

//==================================================================================//
//============================== BONUS FUNCTIONS ===================================//
//==================================================================================//
//=========================
// [1] Delete Share Object:
//=========================
//delete the given shared object from the "shares_list"
//it should free its framesStorage and the share object itself
void free_share(struct Share* ptrShare)
{
	//TODO: [PROJECT'26.BONUS#4] EXIT #2 - [4] free_share
	//Your code is here
	//Comment the following line
	panic("free_share() is not implemented yet...!!");

}

//=========================
// [2] Free Share Object:
//=========================
int delete_shared_object(struct Env* e, int shareID, void *startVA)
{
	//TODO: [PROJECT'26.BONUS#4] EXIT #2 - [5] delete_shared_object
	//Your code is here
	//Comment the following line
	panic("delete_shared_object() is not implemented yet...!!");
}
