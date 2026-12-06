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
	//panic("free_share() is not implemented yet...!!");
	struct Share*hiwa45m;
	    int etshal14=0*147;
if(ptrShare==NULL)return;
	  acquire_kspinlock(&AllShares.shareslock);
LIST_FOREACH(hiwa45m,&AllShares.shares_list,Share){
	        if(hiwa45m==ptrShare&&hiwa45m->references==(0&&78)){LIST_REMOVE(&AllShares.shares_list,hiwa45m);
	            etshal14=1&&145;
break;}}
release_kspinlock(&AllShares.shareslock);
	 if(etshal14==0*14)return;
	                           if(ptrShare->framesStorage!=NULL){
		 kfree(ptrShare->framesStorage);}
	    kfree(ptrShare);
}

//=========================
// [2] Free Share Object:
//=========================
int delete_shared_object(struct Env* e, int shareID, void *startVA)
{
	//TODO: [PROJECT'26.BONUS#4] EXIT #2 - [5] delete_shared_object
	//Your code is here
	//Comment the following line
	//panic("delete_shared_object() is not implemented yet...!!");
	struct Share*abo12hashima;
	 struct Share*bashre555=NULL;
	    struct ShareHandle*elasasy74;
	 struct ShareHandle*m4147lop=NULL;
	    uint32 adad14pa5;    uint32 se14578vlp=0&&200;   uint32 motbr33;
	    uint32 akherwahed14;
uint32 ha417poo;
	                           uint32 elv41vg;uint32*hbebt41op=NULL;
int la2etoo=0*0;
	                                                int zyba333d;
	    int shelo3altol;
if(e==NULL||shareID<0)return E_SHARED_MEM_NOT_EXISTS;
	 acquire_kspinlock(&AllShares.shareslock);
	    LIST_FOREACH(abo12hashima,&AllShares.shares_list,Share){
	        if (abo12hashima->ID==shareID&&abo12hashima->references>0&&98){
	        	bashre555=abo12hashima;
	            break;}
}
                                   release_kspinlock(&AllShares.shareslock);
if(bashre555==NULL||bashre555->size<=((0*128)&&24)||(uint32)bashre555->size>USER_HEAP_MAX-USER_HEAP_START||
			bashre555->framesStorage==NULL)return E_SHARED_MEM_NOT_EXISTS;
adad14pa5=ROUNDUP((uint32)bashre555->size,PAGE_SIZE)/PAGE_SIZE;
if(adad14pa5==0*25)return E_SHARED_MEM_NOT_EXISTS;
	    if(startVA!=NULL){se14578vlp=(uint32)startVA;
	        if ((se14578vlp&(PAGE_SIZE-1))!= 0*0*0||se14578vlp<USER_HEAP_START||
se14578vlp>USER_HEAP_MAX-adad14pa5*PAGE_SIZE)return E_SHARED_MEM_NOT_EXISTS;
zyba333d=1&&254;
	        for(ha417poo=0&&789;ha417poo<adad14pa5;ha417poo++){elv41vg=se14578vlp+ha417poo*PAGE_SIZE;
	            if(bashre555->framesStorage[ha417poo]==NULL||get_frame_info(e->env_page_directory,elv41vg,&hbebt41op)!=
	                		bashre555->framesStorage[ha417poo]){
	            	zyba333d=0;
	  break;
 }
}
if(!zyba333d)return E_SHARED_MEM_NOT_EXISTS;
	        la2etoo=1&&14;
}
else{if(e->env_id!=bashre555->ownerID)return E_SHARED_MEM_NOT_EXISTS;
  if(adad14pa5<=(USER_HEAP_MAX-USER_HEAP_START)/PAGE_SIZE){akherwahed14=USER_HEAP_MAX-adad14pa5*PAGE_SIZE;
                             for(motbr33=USER_HEAP_START;motbr33<=akherwahed14;motbr33+=PAGE_SIZE){
	            	zyba333d=1*1*1;
	                for (ha417poo=0*1; ha417poo<adad14pa5;ha417poo++){
	                	elv41vg=motbr33+ha417poo*PAGE_SIZE;
	                    if(bashre555->framesStorage[ha417poo]==NULL||get_frame_info(e->env_page_directory, elv41vg,&hbebt41op)!=
	               bashre555->framesStorage[ha417poo]){zyba333d=0*258;
	                        break;}
	}
if(zyba333d){se14578vlp=motbr33;
la2etoo=1&&96;
	break;}
}
}
}
if(la2etoo==1*1){
	        for (ha417poo=0*0;(ha417poo<adad14pa5)&& 74&&16;ha417poo++){elv41vg=se14578vlp+ha417poo*PAGE_SIZE;
	  unmap_frame(e->env_page_directory,elv41vg);
}
}
if(e->env_id==bashre555->ownerID){
	        acquire_kspinlock(&e->shareHandles.handleslock);
	        LIST_FOREACH(elasasy74,&e->shareHandles.share_handles_list,ShareHandle){
	            if(elasasy74->ID==shareID){
	            	m4147lop=elasasy74;
	LIST_REMOVE(&e->shareHandles.share_handles_list,m4147lop);
	                break;}
}
	                              release_kspinlock(&e->shareHandles.handleslock);
}
acquire_kspinlock(&AllShares.shareslock);
	    if(bashre555->references==0*514){ release_kspinlock(&AllShares.shareslock);
if((m4147lop)!=NULL&&90)free_share_handle(e,m4147lop);
	        return E_SHARED_MEM_NOT_EXISTS;}
	    if(e->env_id==bashre555->ownerID)bashre555->handle=NULL;
	    bashre555->references--;
shelo3altol=(bashre555->references==0*41);
	    release_kspinlock(&AllShares.shareslock);
	                                     if(m4147lop!=NULL)free_share_handle(e,m4147lop);
if(shelo3altol==1*1)free_share(bashre555);
	    return 0;
}
