#include "kheap.h"

#include <inc/memlayout.h>
#include <inc/dynamic_allocator.h>
#include <kern/conc/sleeplock.h>
#include <kern/proc/user_environment.h>
#include <kern/mem/memory_manager.h>
#include "../conc/kspinlock.h"
#include "../conc/ksemaphore.h"
#include <kern/cpu/cpu.h>
#define PERM_BUDDY 0x800
#define UNUSED    0
#define FREE      1
#define ALLOCATED 2

struct pagecase
{
    uint16 pages;
    uint8 state;
    int32 next;
} ;

static struct pagecase space[NUM_OF_KHEAP_PAGES];
static int32 Head = -1;
static struct kspinlock Lock;
/************************************************************************************/
//==================================================================================//
//============================== GIVEN FUNCTIONS ===================================//
//==================================================================================//
//TODO: [PROJECT'26.GM#2] KERNEL HEAP - [0] GIVEN FUNCTIONS
//==============================================
// [1] INITIALIZE KERNEL HEAP:
//==============================================
void kheap_init()
{
	//==================================================================================
	//DON'T CHANGE THESE LINES==========================================================
	//==================================================================================
	{
		buddy_init();
		set_kheap_strategy(KHP_PLACE_CUSTOMFIT);
		kheapPageAllocStart = KERNEL_HEAP_START;
		kheapPageAllocBreak = KERNEL_HEAP_START;

		init_kspinlock(&Lock, "kheapPage");
				Head = -1;
				memset(space, 0, sizeof(space));
	}
	//==================================================================================
	//==================================================================================
}
/************************************************************************************/

//==================================================================================//
//============================ REQUIRED FUNCTIONS ==================================//
//==================================================================================//
/**************************************************/
/* BLOCK ALLOCATOR */
/**************************************************/
void* create_buddy_space()
{
	//TODO: [PROJECT'26.GM#2] KERNEL HEAP - [4] create_buddy_space
	//Your code is here
	//Comment the following line
	//panic("create_buddy_space() not implemented");
	void *va =kmalloc(PAGE_SIZE);
		if(va==NULL)return NULL;

		uint32 *ptr_page_table=NULL;
		int ret= get_page_table(ptr_page_directory,(uint32)va,&ptr_page_table);
		if(ret != TABLE_IN_MEMORY || ptr_page_table==NULL){
			panic(" ");
		}

		if((ptr_page_table[PTX((uint32)va)] & PERM_PRESENT) == 0){
			panic(" ");
		}

		ptr_page_table[PTX((uint32)va)] |= PERM_BUDDY;
		return va;
}

void  delete_buddy_space(void *va)
{
	//TODO: [PROJECT'26.GM#2] KERNEL HEAP - [5] delete_buddy_space
	//Your code is here
	//Comment the following line
	//panic("delete_buddy_space() not implemented");
	if(va==NULL)panic(" ");

	uint32 va_page=ROUNDDOWN ((uint32)va,PAGE_SIZE);
	if(va_page<KERNEL_HEAP_START || va_page>= KERNEL_HEAP_MAX){
		panic(" ");
	}

	uint32 *ptr_page_table=NULL;
	int ret=get_page_table(ptr_page_directory,va_page,&ptr_page_table);
	if(ret != TABLE_IN_MEMORY || ptr_page_table==NULL){
		panic(" ");
	}

	if((ptr_page_table[PTX(va_page)]&PERM_PRESENT)==0){
		panic(" ");
	}

	ptr_page_table[PTX(va_page)] &= ~PERM_BUDDY;
	kfree((void*)va_page);

}

/**************************************************/
/* PAGE ALLOCATOR */
/**************************************************/
void* kmalloc(unsigned int size)
{
	//TODO: [PROJECT'26.GM#2] KERNEL HEAP - [6] kmalloc
	//Your code is here
	//Comment the following line
	//kpanic_into_prompt("kmalloc() is not implemented yet...!!");
	if (size == 0)
			return NULL;

		if (size <= DYN_ALLOC_MAX_BLOCK_SIZE)
		{
			return alloc_block(size);
		}
		uint32 requiredPages = ROUNDUP((uint32)size , PAGE_SIZE)/PAGE_SIZE;
		acquire_kspinlock(&Lock);

		int32 cur = Head;
		int32 prev = -1;
		int32 chosenArea = -1;
		int32 chosenPrev = -1;
		uint32 largestArea = 0;

		while (cur != -1)
		{
			if (cur < 0 || cur >= NUM_OF_KHEAP_PAGES)
			{
				release_kspinlock(&Lock);
				return NULL;
			}

			if (space[cur].state == FREE && space[cur].pages >= requiredPages)
			{
				uint32 curPages = space[cur].pages;
				if (curPages == requiredPages)
				{
					chosenArea = cur;
					chosenPrev = prev;
					break;
				}
				if (chosenArea == -1 ||curPages > largestArea)
				{
					chosenArea = cur;
					chosenPrev = prev;
					largestArea = curPages;
				}
			}

			prev = cur;
			cur = space[cur].next;
		}

		uint32 allocI;
		if (chosenArea != -1)
		{
			allocI = (uint32) chosenArea;
			uint32 blockPages = space[chosenArea].pages;
			int32 nextBlock = space[chosenArea].next;

			if (blockPages > requiredPages)
			{
				uint32 remainderI =allocI + requiredPages;
				space[remainderI].pages =blockPages - requiredPages;
				space[remainderI].state =	FREE;
				space[remainderI].next = nextBlock;

				if (chosenPrev == -1)	Head = remainderI;
				else space[chosenPrev].next =remainderI;
			}
			else
			{
				if (chosenPrev == -1)Head = nextBlock;
				else space[chosenPrev].next = nextBlock;

			}

			space[allocI].pages = requiredPages;
			space[allocI].state =ALLOCATED;
			space[allocI].next = -1;
		}


		else
		{
			if (kheapPageAllocBreak < KERNEL_HEAP_START ||kheapPageAllocBreak > KERNEL_HEAP_MAX ||
				((kheapPageAllocBreak - KERNEL_HEAP_START)% PAGE_SIZE) != 0)
			{
				release_kspinlock(&Lock);
				return NULL;
			}

			uint32 availablePages =	(KERNEL_HEAP_MAX - kheapPageAllocBreak) / PAGE_SIZE;
			if (requiredPages > availablePages)
			{
				release_kspinlock(&Lock);
				return NULL;
			}

			allocI = (kheapPageAllocBreak - KERNEL_HEAP_START) / PAGE_SIZE;

			if (allocI >= NUM_OF_KHEAP_PAGES ||requiredPages > NUM_OF_KHEAP_PAGES - allocI)
			{
				release_kspinlock(&Lock);
				return NULL;
			}
			kheapPageAllocBreak += requiredPages * PAGE_SIZE;

			space[allocI].pages = requiredPages;
			space[allocI].state =ALLOCATED;
			space[allocI].next = -1;
		}

		uint32 startVA =KERNEL_HEAP_START + allocI * PAGE_SIZE;
		for (uint32 i = 0; i < requiredPages; i++)
		{
			struct FrameInfo *frame = NULL;
			allocate_frame(&frame);
			map_frame(ptr_page_directory,frame,startVA + i * PAGE_SIZE,PERM_WRITEABLE);
			frame->va = startVA + i * PAGE_SIZE;
		}
		release_kspinlock(&Lock);
		return (void*) startVA;
	}


	/*EFFICIENT IMPLEMENTATION ~O(#FREE BLOCKS + #ALLOCATED PAGES) IS REQUIRED */



void kfree(void* virtual_address)
{
	//TODO: [PROJECT'26.GM#2] KERNEL HEAP - [7] kfree
	//Your code is here
	//Comment the following line
	//panic("kfree() not implemented");
	if (virtual_address == NULL)return;

		uint32 va = (uint32)virtual_address;
		if (va < KERNEL_HEAP_START || va >= KERNEL_HEAP_MAX)
			panic("Invalid virtual address");

		uint32 startPage = ROUNDDOWN(va, PAGE_SIZE);
		uint32 *ptr_page_table = NULL;
		int ret = get_page_table(ptr_page_directory, startPage, &ptr_page_table);

		if (ret != TABLE_IN_MEMORY || ptr_page_table == NULL)
			panic("Page table does not exist");

		if ((ptr_page_table[PTX(startPage)] & PERM_PRESENT) == 0)
			panic("Page is not mapped");

		if (ptr_page_table[PTX(startPage)] & PERM_BUDDY)
		{
			free_block(virtual_address);
			return;
		}




		if (va % PAGE_SIZE != 0)
			panic("Page allocation address is not aligned");

		uint32 index = (va - KERNEL_HEAP_START) / PAGE_SIZE;
		acquire_kspinlock(&Lock);
		if (index >= NUM_OF_KHEAP_PAGES ||space[index].state != ALLOCATED ||space[index].pages == 0)
		{
			release_kspinlock(&Lock);
			panic("Invalid or already freed");
		}

		uint32 pages = space[index].pages;
		if (pages > NUM_OF_KHEAP_PAGES - index)
		{
			release_kspinlock(&Lock);
			panic("Invalid allocation size");
		}

		int32 prev = -1;
		int32 cur = Head;
		while (cur != -1 && cur < (int32)index)
		{
			prev = cur;
			cur = space[cur].next;
		}

		if (prev != -1 && (uint32)prev + space[prev].pages > index){
		        release_kspinlock(&Lock);
		        panic("Overlapping free area");
		    }

		if (cur != -1 && index + pages > (uint32)cur){
			release_kspinlock(&Lock);
			panic("Overlapping free area");
		}

		for (uint32 i = 0; i < pages; i++)
		{
			uint32 curVA = va + i * PAGE_SIZE;
			uint32 *curTable = NULL;
			struct FrameInfo *frame =get_frame_info(ptr_page_directory, curVA, &curTable);
			if (frame == NULL)
			{
				release_kspinlock(&Lock);
				panic("Frame does not exist");
			}
			frame->va = 0;
			unmap_frame(ptr_page_directory, curVA);
		}
		space[index].pages = pages;
		space[index].state = FREE;
		space[index].next = cur;

		if (prev == -1)
			Head = index;
		else
			space[prev].next = index;

		if (cur != -1 && index + space[index].pages == (uint32)cur)
		{
			space[index].pages += space[cur].pages;
			space[index].next = space[cur].next;
			space[cur].pages = 0;
			space[cur].state = UNUSED;
			space[cur].next = -1;
		}

		if (prev != -1 && (uint32)prev + space[prev].pages == index)
		{
			space[prev].pages += space[index].pages;
			space[prev].next = space[index].next;
			space[index].pages = 0;
			space[index].state = UNUSED;
			space[index].next = -1;
		}

		int32 end = Head;
		int32 endPrev = -1;
		while (end != -1 && space[end].next != -1)
		{
			endPrev = end;
			end = space[end].next;
		}
		if (end != -1)
		{
			uint32 breakI =(kheapPageAllocBreak - KERNEL_HEAP_START) / PAGE_SIZE;

			if ((uint32)end + space[end].pages == breakI)
			{
				kheapPageAllocBreak =KERNEL_HEAP_START + (uint32)end * PAGE_SIZE;

				if (endPrev == -1)
					Head = -1;
				else
					space[endPrev].next = -1;

				space[end].pages = 0;
				space[end].state = UNUSED;
				space[end].next = -1;
			}
		}
		release_kspinlock(&Lock);

	/*EFFICIENT IMPLEMENTATION ~O(#FREE BLOCKS + #FREED PAGES) IS REQUIRED */

}

unsigned int kheap_physical_address(unsigned int virtual_address)
{
	//TODO: [PROJECT'26.GM#2] KERNEL HEAP - [8] kheap_physical_address
	//Comment the following line
    //panic("kheap_virtual_address() is not implemented yet...!!");

	uint32 *ptr_page_table = NULL;
	if (get_page_table(ptr_page_directory, virtual_address, &ptr_page_table) == TABLE_NOT_EXIST
					|| ptr_page_table == NULL){
				         return 0;
					}

	uint32 pte = ptr_page_table[PTX(virtual_address)];

	if ((pte & PERM_PRESENT) == 0)return 0;

	return (pte & 0xFFFFF000) | (virtual_address & 0xFFF);


	/*EFFICIENT IMPLEMENTATION ~O(1) IS REQUIRED */
}

unsigned int kheap_virtual_address(unsigned int physical_address)
{
	//TODO: [PROJECT'26.GM#2] KERNEL HEAP - [9] kheap_virtual_address
	//Comment the following line
	//panic("kheap_virtual_address() is not implemented yet...!!");

	if (physical_address >= number_of_frames * PAGE_SIZE)return 0;

	uint32 heapVa = to_frame_info(physical_address)->va;
	if (heapVa == 0){
	      return 0;
	}

	return heapVa + (physical_address & 0xFFF);



	/*EFFICIENT IMPLEMENTATION ~O(1) IS REQUIRED */
}

//=================================================================================//
//============================== BONUS FUNCTION ===================================//
//=================================================================================//
// krealloc():

//	Attempts to resize the allocated space at "virtual_address" to "new_size" bytes,
//	possibly moving it in the heap.
//	If successful, returns the new virtual_address, in which case the old virtual_address must no longer be accessed.
//	On failure, returns a null pointer, and the old virtual_address remains valid.

//	A call with virtual_address = null is equivalent to kmalloc().
//	A call with new_size = zero is equivalent to kfree().
void *krealloc(void *virtual_address, uint32 new_size)
{
	//TODO: [PROJECT'26.BONUS#1] KERNEL REALLOC - krealloc
	//Your code is here
	//Comment the following line
	panic("krealloc() is not implemented yet...!!");
}
