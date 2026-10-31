/*
 * dynamic_allocator.c
 *
 *  Created on: Sep 21, 2023
 *      Author: HP
 */
#include <inc/assert.h>
#include <inc/string.h>
#include "../inc/dynamic_allocator.h"

/************************************************************************************/
//==================================================================================//
//============================== GIVEN FUNCTIONS ===================================//
//==================================================================================//
//TODO: [PROJECT'26.GM#1] DYNAMIC ALLOCATOR - [0] GIVEN FUNCTIONS
//==================================
// [1] INITIALIZE BUDDY FREE LISTS:
//==================================
void buddy_init()
{
	//panic("buddy_init is not implemented yet");

	for (int l = BUDDY_LOWER_LEVEL; l <= BUDDY_UPPER_LEVEL; ++l)
	{
		LIST_INIT(&(freeBlockLists[l]));
	}
}
//====================================
// [2] PRINT SIZE OF FREE LISTS:
//====================================
void PrintFreeBlockLists()
{
	for (int i = BUDDY_LOWER_LEVEL; i <= BUDDY_UPPER_LEVEL; ++i)
	{
		cprintf("Level#%d: %d\n", i, LIST_SIZE(&freeBlockLists[i]));
	}
}
/************************************************************************************/

//==================================================================================//
//============================ REQUIRED FUNCTIONS ==================================//
//==================================================================================//
//===========================
// [1] GET BLOCK SIZE:
//===========================
__inline__ uint32 get_block_size(void *va)
{
	//TODO: [PROJECT'26.GM#1] DYNAMIC ALLOCATOR - [1] get_block_size
	//Your code is here
	//Comment the following line
	//panic("get_block_size() not implemented");
	struct BlockMetaData *curr_block = (struct BlockMetaData*) ((uint8*)va - META_DATA_SIZE);
	uint32 ana_esmy_size = BLOCK_SIZE(curr_block->level);
	return ana_esmy_size;

}
//===========================
// [2] ALLOCATE BLOCK:
//===========================
void *get_hole(int level)
{
	if (level == (BUDDY_UPPER_LEVEL + 1)){
		return (struct BlockMetaData *) create_buddy_space();
	}

	if (!LIST_SIZE(&freeBlockLists[level])){
		struct BlockMetaData *hole = get_hole(level+1);
		if (hole == NULL) return NULL;

		struct BlockMetaData *splited_Block1 = hole;
		struct BlockMetaData *splited_Block2 = (struct BlockMetaData *)((uint8*)hole + (1 << level));
		splited_Block1->level = level;
		splited_Block2->level = level;
		splited_Block1->is_free = 1;
		splited_Block2->is_free = 1;
		LIST_INSERT_TAIL(&freeBlockLists[level], splited_Block1);
		LIST_INSERT_TAIL(&freeBlockLists[level], splited_Block2);
	}

	struct BlockMetaData *taken_hole = LIST_FIRST(&freeBlockLists[level]);
	LIST_REMOVE(&freeBlockLists[level], taken_hole);
	taken_hole->is_free = 0;
	return taken_hole;
}

void *alloc_block(uint32 requiredSize)
{
	//TODO: [PROJECT'26.GM#1] DYNAMIC ALLOCATOR - [2] alloc_block
	//Your code is here
	//Comment the following line
	//panic("alloc_block() not implemented");

	if (!requiredSize) return NULL;

	uint32 real_size = requiredSize + META_DATA_SIZE;

	//loop to get the level
	int level = -1;
	for (int i = BUDDY_LOWER_LEVEL; i <= BUDDY_UPPER_LEVEL; ++i){
		if ((1<<i) >= real_size){
			level = i;
			break;
		}
	}
	if (level == -1) return NULL;
	struct BlockMetaData *hole = get_hole(level);
	if (hole == NULL) return NULL;
	void *va = (uint8*)hole + META_DATA_SIZE;
	return va;
}

//===================================================
// [3] FREE BLOCK WITH COALESCING:
//===================================================
void free_block(void *va)
{
	//TODO: [PROJECT'26.GM#1] DYNAMIC ALLOCATOR - [3] free_block
	//Your code is here
	//Comment the following line
	//panic("free_block() not implemented");

	// Need to check whether the input address is valid or not but have to wait until create buddy space is implemented
	struct BlockMetaData *curr_block = (struct BlockMetaData*) ((uint8*)va - META_DATA_SIZE);
	if(curr_block->is_free == 1) {
		return;
	}
	curr_block->is_free = 1;
	LIST_INSERT_HEAD(&freeBlockLists[curr_block->level], curr_block);
	while(1) {
		uint32 addrs = (uint32)curr_block;
		struct BlockMetaData *buddy = (struct BlockMetaData *)(addrs ^ BLOCK_SIZE(curr_block->level));
		uint32 lowadd;
		if((uint32)buddy < (uint32)curr_block) {
			lowadd = (uint32)buddy;
		} else {
			lowadd = (uint32)curr_block;
		}
		if(buddy->is_free == 1 && buddy->level == curr_block->level) {
			if(buddy->level == 11 && curr_block->level == 11) {
				LIST_REMOVE(&freeBlockLists[curr_block->level], buddy);
				LIST_REMOVE(&freeBlockLists[curr_block->level], curr_block);
				delete_buddy_space(lowadd); // need to make sure whether it wants the address starting from the meta
				break;
			}
			LIST_REMOVE(&freeBlockLists[curr_block->level], buddy);
			LIST_REMOVE(&freeBlockLists[curr_block->level], curr_block);
			curr_block = (struct BlockMetaData*)lowadd;
			curr_block->level = curr_block->level + 1;
			curr_block->is_free = 1;
			LIST_INSERT_HEAD(&freeBlockLists[curr_block->level], curr_block);

		} else {
			break;
		}
	}
}

//=================================================================================//
//============================== BONUS FUNCTION ===================================//
//=================================================================================//

//===========================
// [1] REALLOCATE BLOCK:
//===========================
void *realloc_block(void* va, uint32 newSize)
{
	//TODO: [PROJECT'26.BONUS#1] KERNEL REALLOC - realloc_block
	//Your code is here
	//Comment the following line
	panic("realloc_block() Not implemented yet");
}
