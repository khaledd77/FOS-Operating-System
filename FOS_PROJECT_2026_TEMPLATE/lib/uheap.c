#include <inc/lib.h>
#define UH_UNUSED     0
#define UH_FREE       1
#define UH_ALLOCATED  2
#define UH_BUDDY      3

struct upage
{
	uint32 pages;
	uint32 state;
	int32  next;
};

static struct upage uspace[NUM_OF_UHEAP_PAGES];
static int32 uHead = -1;

/************************************************************************************/
//==================================================================================//
//============================== GIVEN FUNCTIONS ===================================//
//==================================================================================//
//TODO: [PROJECT'26.IM#2] USER HEAP - [0] GIVEN FUNCTION
int __firstTimeFlag = 1;
void uheap_init()
{
	if(__firstTimeFlag)
	{
		buddy_init();
		uheapPlaceStrategy = sys_get_uheap_strategy();
		uheapPageAllocStart = USER_HEAP_START;
		uheapPageAllocBreak = USER_HEAP_START;
		__firstTimeFlag = 0;
	}
}
/************************************************************************************/

//==================================================================================//
//============================ REQUIRED FUNCTIONS ==================================//
//==================================================================================//

/**************************************************/
/* BLOCK ALLOCATOR */
/**************************************************/
//=================================
// [1] CREATE NEW BUDDY SPACE:
//=================================
void* create_buddy_space()
{
	//TODO: [PROJECT'26.IM#2] USER HEAP - [1] create_buddy_space
	//Your code is here
	//Comment the following line
	panic("create_buddy_space() is not implemented yet...!!");
}
//=================================
// [2] DELETE EXISTING BUDDY SPACE:
//=================================
void  delete_buddy_space(void *va)
{
	//TODO: [PROJECT'26.IM#2] USER HEAP - [2] delete_buddy_space
	//Your code is here
	//Comment the following line
	panic("delete_buddy_space() is not implemented yet...!!");
}

/**************************************************/
/* PAGE ALLOCATOR */
/**************************************************/
//=================================
// [3] ALLOCATE SPACE IN USER HEAP:
//=================================

void* malloc(uint32 size)
{
	//==============================================================
	//DON'T CHANGE THIS CODE========================================
	uheap_init();
	if (size == 0) return NULL ;
	//==============================================================
	//TODO: [PROJECT'26.IM#2] USER HEAP - [3] malloc
	//Your code is here
	//Comment the following line
	panic("malloc() is not implemented yet...!!");
}

//=================================
// [4] FREE SPACE FROM USER HEAP:
//=================================
void free(void* virtual_address)
{
	//TODO: [PROJECT'26.IM#2] USER HEAP - [5] free
	//Your code is here
	//Comment the following line
	panic("free() is not implemented yet...!!");

}

//=================================
// [5] ALLOCATE SHARED VARIABLE:
//=================================
void* smalloc(char *sharedVarName, uint32 size, uint8 isWritable)
{
	//==============================================================
	//DON'T CHANGE THIS CODE========================================
	uheap_init();
	//==============================================================

	//TODO: [PROJECT'26.IM#6] SHARED MEMORY - [3] smalloc
	//Your code is here
	//Comment the following line
	//panic("smalloc() is not implemented yet...!!");
	if (size==0||sharedVarName==NULL)return NULL;
	uint32 pages_need69=size/PAGE_SIZE;
if (size % PAGE_SIZE != 0)pages_need69++;
	       uint32 a1025 =pages_need69*PAGE_SIZE ;
	       int32 cur215 = uHead, prev = -1;
	 int32 chosen = -1, chosenPrev = -1;
                      uint32 largest = 0;
while (cur215 != -1){
	uint32 p = uspace[cur215].pages;
	if (p >= pages_need69)
	{
	if (p==pages_need69){chosen=cur215;chosenPrev=prev; break;}
	if (chosen==-1||p>largest){chosen=cur215;chosenPrev=prev;largest=p;}
				}
prev = cur215;
	cur215 = uspace[cur215].next;
	}
uint32 allocI;
    if(chosen != -1)allocI=chosen;
else{
		uint32 b25rk = uheapPageAllocBreak;
if(b25rk<USER_HEAP_START||b25rk>USER_HEAP_MAX)return NULL;
  if(pages_need69>(USER_HEAP_MAX-b25rk)/PAGE_SIZE)return NULL;
			allocI = (b25rk - USER_HEAP_START) / PAGE_SIZE;
}
uint32 elbdaya6=USER_HEAP_START+allocI*PAGE_SIZE;
	void*elbdayaVa65=(void*)elbdaya6;
int sharelolid205=sys_create_shared_object(sharedVarName,size,isWritable,elbdayaVa65);
		    if(sharelolid205<0)return NULL;
if(chosen != -1){
	uint32 blockPages = uspace[chosen].pages;
int32 nextBlock = uspace[chosen].next;
	if(blockPages>pages_need69){
uint32 rem = allocI + pages_need69;
	uspace[rem].pages = blockPages - pages_need69;
uspace[rem].state=UH_FREE;
uspace[rem].next=nextBlock;
if(chosenPrev==-1)uHead=rem; else uspace[chosenPrev].next=rem;
	}
	else{
	if(chosenPrev==-1)uHead=nextBlock; else uspace[chosenPrev].next=nextBlock;
}
	}
else{
				uheapPageAllocBreak += a1025;
}
 uspace[allocI].pages = pages_need69;
                               			uspace[allocI].state = UH_ALLOCATED;
	uspace[allocI].next  = -1;


	    sys_allocate_user_mem(elbdaya6, a1025);
		return elbdayaVa65;
}

//========================================
// [6] SHARE ON ALLOCATED SHARED VARIABLE:
//========================================
void* sget(int32 ownerEnvID, char *sharedVarName)
{
	//==============================================================
	//DON'T CHANGE THIS CODE========================================
	uheap_init();
	//==============================================================

	//TODO: [PROJECT'26.IM#6] SHARED MEMORY - [5] sget
	//Your code is here
	//Comment the following line
	//panic("sget() is not implemented yet...!!");
	if (ownerEnvID==0||sharedVarName==NULL)return NULL;
		int si65zee=0;
		int moshtrk=sys_get_share_info(ownerEnvID,sharedVarName,&si65zee);
	if(moshtrk<0)return NULL;
		                    if(si65zee<=0)return NULL;
	uint32 pages_need69=si65zee/PAGE_SIZE;
		          if(si65zee % PAGE_SIZE != 0)pages_need69++;
	int32 c1u2r= uHead,re85t=-1;
	int32 c23hen=-1,c23henwara=-1;
	uint32 largest=0;
			while (c1u2r!=-1){
				uint32 p=uspace[c1u2r].pages;
				if (p>= pages_need69){if(p == pages_need69){c23hen=c1u2r;c23henwara=re85t; break;}
				if (c23hen==-1 || p>largest){c23hen=c1u2r;c23henwara=re85t;largest=p;}
	}
			          	re85t=c1u2r;
		c1u2r=uspace[c1u2r].next;
			}
uint32 allocI;
uint32 bdaytee;
 if(c23hen != -1){
	allocI =c23hen;
	bdaytee = USER_HEAP_START + allocI * PAGE_SIZE;
	}
else{
bdaytee = uheapPageAllocBreak;
		if (bdaytee<USER_HEAP_START || bdaytee>USER_HEAP_MAX)return NULL;
if (pages_need69 > (USER_HEAP_MAX - bdaytee)/PAGE_SIZE)return NULL;
		allocI=(bdaytee-USER_HEAP_START)/PAGE_SIZE;
				}
		int x=sys_get_shared_object(moshtrk,(void*)bdaytee);
		if(x<0)return NULL;
		if (c23hen != -1){
uint32 blokaty=uspace[c23hen].pages;
int32 baadblokaty = uspace[c23hen].next;
		if(blokaty>pages_need69){
		uint32 mermer = allocI + pages_need69;
		uspace[mermer].pages=blokaty-pages_need69;
		uspace[mermer].state= UH_FREE;
		uspace[mermer].next= baadblokaty;
	if(c23henwara==-1) uHead=mermer; else uspace[c23henwara].next=mermer;
}
	else{
			if(c23henwara==-1) uHead=baadblokaty; else uspace[c23henwara].next=baadblokaty;
}
	}
else{
		uheapPageAllocBreak=bdaytee+PAGE_SIZE*pages_need69;
	}
	uspace[allocI].pages = pages_need69;
	uspace[allocI].state = UH_ALLOCATED;
	uspace[allocI].next=-1;
	sys_allocate_user_mem(bdaytee, pages_need69 * PAGE_SIZE);
	return(void*)bdaytee;
}


//==================================================================================//
//============================== BONUS FUNCTIONS ===================================//
//==================================================================================//
//=================================
// FREE SHARED VARIABLE:
//=================================
void sfree(void* virtual_address)
{
	//TODO: [PROJECT'26.BONUS#4] EXIT #2 - [3] Free Shared Variables (sfree)
	//Your code is here
	//Comment the following line
	panic("sfree() is not implemented yet...!!");
}
