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
	if   (va == NULL)
		   {
	   return 0;
	}
	       struct BlockMetaData *WHATISLOVE=(struct BlockMetaData*)((uint8*)           va-META_DATA_SIZE);
uint32     ana_esmy_size                                            =BLOCK_SIZE(WHATISLOVE->level)  ;
	                return   ana_esmy_size;

}
//===========================
// [2] ALLOCATE BLOCK:
//===========================
void *GetHomeForData_PLZ(int level)
{
	if(level==(BUDDY_UPPER_LEVEL+1)    )
	{
		return(struct BlockMetaData *)                                            create_buddy_space() ;
	}

	if(!LIST_SIZE(&freeBlockLists[level])){
		struct BlockMetaData*My_data_has_hole=                GetHomeForData_PLZ(level+1);
		if                                    (My_data_has_hole ==NULL) return NULL;

		struct BlockMetaData *shaqa_raqam_1=My_data_has_hole ;
		struct BlockMetaData *shaqa_raqam_2=(struct BlockMetaData *)   ((uint8*)My_data_has_hole   + (((1 <<     level))));
		                                                shaqa_raqam_1->level=level;
shaqa_raqam_2->level=level;
		                       shaqa_raqam_1->is_free=1;
		                                                  shaqa_raqam_2->is_free=1;
		LIST_INSERT_TAIL(&freeBlockLists[level],shaqa_raqam_1) ;
LIST_INSERT_TAIL(&freeBlockLists[level]                          ,shaqa_raqam_2) ;
	}


          struct BlockMetaData *shaqa_maskona=    LIST_FIRST(&freeBlockLists[level]);
     LIST_REMOVE(&freeBlockLists[level],shaqa_maskona);
                                                   shaqa_maskona->is_free=                    0; shaqa_maskona->is_free=0;
                                    return shaqa_maskona;
}

void *alloc_block(uint32 requiredSize)
{
	//TODO: [PROJECT'26.GM#1] DYNAMIC ALLOCATOR - [2] alloc_block
	//Your code is here
	//Comment the following line
	//panic("alloc_block() not implemented");

	if (!requiredSize) return                                                         NULL;

uint32 real_size=     requiredSize+META_DATA_SIZE;
	//loop to get the level
	int level= -1                                                              ;
	for (int korbag=BUDDY_LOWER_LEVEL; korbag<=             BUDDY_UPPER_LEVEL; ((++korbag))){
		if ((1<<korbag)>=                                                                     real_size)
{
			level=korbag;
			break;
		                                         }
	}
	if          (level==-1) return NULL ;
struct BlockMetaData *shaqa =GetHomeForData_PLZ(level)  ;
	//If there is no "shaqa"
if(shaqa==NULL)                                                                   return NULL;
	void *makan_ELshaqa =(uint8*)shaqa +META_DATA_SIZE;
return                                                        makan_ELshaqa;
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

	if(        va == NULL            )
	                                                                                         {
		return;
	}
	  struct BlockMetaData *HOSSAM_HASSAN =(struct BlockMetaData*)((uint8*)va -META_DATA_SIZE);
	if (HOSSAM_HASSAN->level<BUDDY_LOWER_LEVEL||HOSSAM_HASSAN->level>BUDDY_UPPER_LEVEL)
	{
		return;
	          }
	   if(HOSSAM_HASSAN->is_free ==1)
	             {
		return       ;
	      }
	              HOSSAM_HASSAN->is_free=1;
	 LIST_INSERT_HEAD(&freeBlockLists[HOSSAM_HASSAN->level] ,HOSSAM_HASSAN);
	while(1) {
		uint32 elmawke3=(uint32)HOSSAM_HASSAN;
	struct BlockMetaData *DANNADAM=(struct BlockMetaData *)(elmawke3^get_block_size((uint8*)HOSSAM_HASSAN+META_DATA_SIZE));
		           uint32 MostafaZico;
		if((uint32)DANNADAM<(uint32)HOSSAM_HASSAN)
		{
			MostafaZico=(uint32)DANNADAM;
		}           else {
		MostafaZico=(uint32)HOSSAM_HASSAN;
		}
if(DANNADAM->is_free==1&&DANNADAM->level==HOSSAM_HASSAN->level) {
			if(DANNADAM->level==11&&HOSSAM_HASSAN->level==11)
			{
				      LIST_REMOVE(&freeBlockLists[   HOSSAM_HASSAN->level],DANNADAM);
				LIST_REMOVE(&freeBlockLists[HOSSAM_HASSAN->level    ],HOSSAM_HASSAN);
				                            delete_buddy_space( (void*)MostafaZico);
				    break       ;
	}
			LIST_REMOVE                                             (&freeBlockLists[HOSSAM_HASSAN->level],DANNADAM);
			                 LIST_REMOVE(&freeBlockLists[HOSSAM_HASSAN          -> level],HOSSAM_HASSAN);
  HOSSAM_HASSAN=(struct BlockMetaData*)   MostafaZico          ;
			HOSSAM_HASSAN->level=HOSSAM_HASSAN->level+1;
			HOSSAM_HASSAN->  is_free  =  1;
	LIST_INSERT_HEAD  (&freeBlockLists   [HOSSAM_HASSAN -> level]  , HOSSAM_HASSAN);

		}
else
		{
			break   ;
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
