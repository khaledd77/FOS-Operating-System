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
bool kheap_lock_held()
{
	return holding_kspinlock(&Lock);
}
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
void *elthabat=kmalloc          (PAGE_SIZE                          ) ;
	if (elthabat                ==NULL) return NULL   ;

		                                                                     uint32 *habeby_ya_mostama3=NULL;
	int elmorshedy= get_page_table(     ptr_page_directory,(uint32)elthabat,&habeby_ya_mostama3     ) ;
		if(elmorshedy!=TABLE_IN_MEMORY|| habeby_ya_mostama3==            NULL        )
		                                                                                 {
panic(" ");
		          }

		                      if          ((habeby_ya_mostama3[PTX     ( (uint32)elthabat)]&PERM_PRESENT) ==0)
		                             {
			panic(" ");
}

habeby_ya_mostama3[PTX(          (uint32)elthabat)]|=PERM_BUDDY          ;
		                                                      return elthabat           ;
}

void  delete_buddy_space(void *va)
{
	//TODO: [PROJECT'26.GM#2] KERNEL HEAP - [5] delete_buddy_space
	//Your code is here
	//Comment the following line
	//panic("delete_buddy_space() not implemented");
if                    (va== NULL )                                                      panic(" ")       ;

	uint32    Elbadla_we_elfostan=              ROUNDDOWN (         (uint32)va,      PAGE_SIZE)        ;
	if(Elbadla_we_elfostan<KERNEL_HEAP_START||Elbadla_we_elfostan>=                           KERNEL_HEAP_MAX)
{
	                                                 panic(" ");
	                   }

uint32 *Nabara=                                                                                  NULL;
	           int Helw_3al_helween=get_page_table(        ptr_page_directory,          Elbadla_we_elfostan,&Nabara);
if(Helw_3al_helween!=TABLE_IN_MEMORY||Nabara==NULL)
	                                                                                                          {
		                                               panic(" ");
                                                                    }

if((Nabara[PTX(                                        Elbadla_we_elfostan)]&PERM_PRESENT)==    0)
                                                                   {
panic(" ");
}

	Nabara[PTX(Elbadla_we_elfostan)        ]                                      &=~PERM_BUDDY;
	                                         kfree(         (void*)Elbadla_we_elfostan)                                            ;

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
	                                       if(size==0)
			                                                               return NULL;

		                      if(size<=DYN_ALLOC_MAX_BLOCK_SIZE)
		{
return alloc_block(size);
		                                                 }
uint32 arkab_eldababa_arkab_elhosona=ROUNDUP((uint32)size                     ,PAGE_SIZE)/PAGE_SIZE      ;
		                                               acquire_kspinlock(&Lock                      );

int32 nano=Head;
		                                                                    int32 adeem_awy_awy_awy=-1;
		                        int32 the_chosenf_one=                                                   -1;
int32 aghla_elghawaly=      -1;
		                                              uint32 sadeek_elbarnameg=0                       ;

		                         while (nano != -1)
{
			if(nano <                                          0 ||nano>=NUM_OF_KHEAP_PAGES )
			{
				                             release_kspinlock(&Lock        )                 ;
return NULL;
}

if(space[nano].state==FREE&&space[nano].pages>=arkab_eldababa_arkab_elhosona)
			                                                                            {
uint32 men_gheir_kalam=space[nano].pages;
				if(men_gheir_kalam                                              == arkab_eldababa_arkab_elhosona)
				{
					                                    the_chosenf_one=nano;
	aghla_elghawaly=adeem_awy_awy_awy;
					                       break;
}
				if (the_chosenf_one == -1||men_gheir_kalam>              sadeek_elbarnameg)
				{
					the_chosenf_one=                        nano;
aghla_elghawaly=adeem_awy_awy_awy;
					                         sadeek_elbarnameg=men_gheir_kalam;
				                                                                      }
			}

			adeem_awy_awy_awy=nano;
			nano=space[nano].next;
		}

uint32 khaleeky;
		if                     (the_chosenf_one != -1)
		                {
			khaleeky =(uint32)the_chosenf_one;
			uint32                             mayet3aleek=space[the_chosenf_one].pages;
			              int32 HasesBeik=                                   space[the_chosenf_one].next;

if (mayet3aleek>arkab_eldababa_arkab_elhosona)
			                                                                              {
				    uint32 yom_eletnen=khaleeky + arkab_eldababa_arkab_elhosona ;
	space[yom_eletnen].pages =mayet3aleek -arkab_eldababa_arkab_elhosona;
				               space[yom_eletnen].state =	FREE;
				space[yom_eletnen].next =   HasesBeik;

if(aghla_elghawaly==-1)	Head = yom_eletnen;
				                           else space[aghla_elghawaly].next =yom_eletnen;
			                     }
			else
			                                        {
				                                         if (aghla_elghawaly == -1)Head=HasesBeik;
	else space[aghla_elghawaly].next=HasesBeik;

			}

			                              space[khaleeky].pages=arkab_eldababa_arkab_elhosona;
space[khaleeky].state=ALLOCATED;
			space[khaleeky].next            =-1 ;
}


		else
		{
	if (kheapPageAllocBreak<KERNEL_HEAP_START ||kheapPageAllocBreak> KERNEL_HEAP_MAX ||((kheapPageAllocBreak-KERNEL_HEAP_START)% PAGE_SIZE)  !=0)
	{
				         release_kspinlock(&Lock);
				return NULL;
			                                             }

			uint32 sebt_alby_lellyale=                  (KERNEL_HEAP_MAX-kheapPageAllocBreak)/PAGE_SIZE;
			if(arkab_eldababa_arkab_elhosona >sebt_alby_lellyale)
			                                                                              {
				release_kspinlock(&Lock                                              );
				return                                            NULL;
		}

khaleeky =(kheapPageAllocBreak-KERNEL_HEAP_START)/                                      PAGE_SIZE;

	if (khaleeky>=NUM_OF_KHEAP_PAGES||arkab_eldababa_arkab_elhosona>NUM_OF_KHEAP_PAGES-  khaleeky     )
			                                                                                       {
				                  release_kspinlock(&Lock                 )                          ;
		return NULL;
}
	kheapPageAllocBreak+=arkab_eldababa_arkab_elhosona*          PAGE_SIZE;

			       space[khaleeky].pages            =            arkab_eldababa_arkab_elhosona;
	space[khaleeky].state                 =ALLOCATED;
			                                            space[khaleeky].next =-1                  ;
		}

		                   uint32 bakteb_aghany=KERNEL_HEAP_START +              khaleeky *PAGE_SIZE;
for(uint32 nafasy_taweel =0; nafasy_taweel<   arkab_eldababa_arkab_elhosona; nafasy_taweel          ++)
		                                                                                          {
			                            struct FrameInfo *frame =NULL;
	allocate_frame(                                                &frame);
			map_frame(ptr_page_directory,        frame,bakteb_aghany      +nafasy_taweel *PAGE_SIZE,PERM_WRITEABLE);
frame->va = bakteb_aghany                 + nafasy_taweel*PAGE_SIZE;
		                            }
		release_kspinlock(          &Lock                     );
		                                return (void*)bakteb_aghany  ;
	                                                                         }


	/*EFFICIENT IMPLEMENTATION ~O(#FREE BLOCKS + #ALLOCATED PAGES) IS REQUIRED */



void kfree(void* virtual_address)
{
	//TODO: [PROJECT'26.GM#2] KERNEL HEAP - [7] kfree
	//Your code is here
	//Comment the following line
	//panic("kfree() not implemented");
if(virtual_address==NULL)          return ;

uint32 walaHamogeh=(uint32)virtual_address;
if(walaHamogeh<KERNEL_HEAP_START||      walaHamogeh>=KERNEL_HEAP_MAX)
			                                                          panic("Invalid virtual address");

uint32 kolo_3awz_yetsawar=ROUNDDOWN(walaHamogeh            , PAGE_SIZE );
		                                  uint32 *the_duke_of_el3abassya=NULL;
int elde2e2a_el78ig=get_page_table(ptr_page_directory,         kolo_3awz_yetsawar,&the_duke_of_el3abassya ) ;

if(elde2e2a_el78ig!=TABLE_IN_MEMORY||the_duke_of_el3abassya==NULL    )
panic("Page table does not exist");

		   if((the_duke_of_el3abassya[PTX(kolo_3awz_yetsawar)] & PERM_PRESENT)==0) panic("Page is not mapped");

	if (the_duke_of_el3abassya[PTX(kolo_3awz_yetsawar)]&PERM_BUDDY)
		                                                                      {
	free_block(virtual_address);
			                      return;
		                                                                       }




if (walaHamogeh % PAGE_SIZE != 0)
panic("Page allocation address is not aligned");

uint32 bonbon=(walaHamogeh-KERNEL_HEAP_START)/PAGE_SIZE;
acquire_kspinlock(&Lock);
		if(bonbon>=NUM_OF_KHEAP_PAGES||space[bonbon].state!=ALLOCATED||space[bonbon].pages    == 0)
	{
			release_kspinlock(   &Lock   );
			panic("Invalid or already freed");
		    }

uint32 metdla3een=space[bonbon].pages;
if (metdla3een>NUM_OF_KHEAP_PAGES-bonbon)
	{
			   release_kspinlock(    &Lock    );
			   panic("Invalid allocation size");
		   }

		                                int32 law_te3raf=-1;
 int32 walaaashwalakan=Head;
		 while(walaaashwalakan!=-1 &&walaaashwalakan<(int32)bonbon)
	{
law_te3raf=walaaashwalakan;
			walaaashwalakan=space[walaaashwalakan].next;
		                               }

	if(law_te3raf!=-1 && (uint32)law_te3raf +space[law_te3raf].pages> bonbon)
{
		        release_kspinlock(&Lock);
		        panic("Overlapping free area");
		    }

		        if(walaaashwalakan!=-1 &&bonbon+metdla3een >(uint32)walaaashwalakan)
		        {
			release_kspinlock(&Lock);
			panic("Overlapping free area");
		        }

		for(uint32 ana_mesh_merta7=0; ana_mesh_merta7<metdla3een; ana_mesh_merta7++)
	{
			     uint32 mengherhesab=walaHamogeh+ana_mesh_merta7*PAGE_SIZE;
			uint32 *yeblik=NULL;
			struct FrameInfo *frame=get_frame_info(   ptr_page_directory,mengherhesab,&yeblik);
			if (frame==NULL)
		{
				release_kspinlock(            &Lock);
				                  panic("Frame does not exist");
			}
frame->va= 0;
			unmap_frame(ptr_page_directory ,mengherhesab);
		}
		space[bonbon].pages =metdla3een;
	space[bonbon].state= FREE;
		space[bonbon].next    = walaaashwalakan;

if(law_te3raf==-1)
			Head =bonbon;
		else
	space[law_te3raf].next=bonbon;

		if          (walaaashwalakan!=-1&&bonbon+     space[bonbon].pages==(uint32)walaaashwalakan)
		{
	space[bonbon].pages +=space[walaaashwalakan].pages;
		space[bonbon].next= space[walaaashwalakan].next;
		space[walaaashwalakan].pages= 0;
			   space[walaaashwalakan].state =UNUSED;
			space[walaaashwalakan].next =-1;
}

		if (law_te3raf!=-1 && (uint32)law_te3raf+ space[law_te3raf].pages== bonbon)
		{
			space[law_te3raf].pages+=space[bonbon].pages;
		space[law_te3raf].next=space[bonbon].next;
	space[bonbon].pages=0;
			    space[bonbon].state =          UNUSED;
		space[bonbon].next=-1;
		                             }

		int32 donyahelwa =Head;
		int32 tt3mlKetab= -1;
		while   (donyahelwa !=-1 && space[donyahelwa].next!=-1)
		{
			tt3mlKetab=donyahelwa;
			donyahelwa=      space[donyahelwa].next;
		}
	if (donyahelwa!=-1)
		{
			uint32 breakDown=(kheapPageAllocBreak- KERNEL_HEAP_START)/ PAGE_SIZE ;

		if((uint32)donyahelwa+space[donyahelwa].pages==breakDown)
			{
	kheapPageAllocBreak=KERNEL_HEAP_START +(uint32)donyahelwa*PAGE_SIZE;

				if(tt3mlKetab == -1)
					                                                            Head = -1;
		else
					space[tt3mlKetab].next=-1;

				                                    space[donyahelwa].pages= 0;
	space[donyahelwa].state=UNUSED;
				                    space[donyahelwa].next=-1;
			                      }
		}
release_kspinlock(       &Lock);

	/*EFFICIENT IMPLEMENTATION ~O(#FREE BLOCKS + #FREED PAGES) IS REQUIRED */

}

unsigned int kheap_physical_address(unsigned int virtual_address)
{
	//TODO: [PROJECT'26.GM#2] KERNEL HEAP - [8] kheap_physical_address
	//Comment the following line
    //panic("kheap_virtual_address() is not implemented yet...!!");

	uint32 *habib_alby_elnano = NULL;
	if

(get_page_table

			        (ptr_page_directory,

			                           virtual_address, &


			habib_alby_elnano) == TABLE_NOT_EXIST


			||                          habib_alby_elnano == NULL)
	{
				         return 0;
		}

	              uint32 elmtdl3a          =          habib_alby_elnano[PTX(virtual_address)];

	if (


			(elmtdl3a & PERM_PRESENT) == 0)
		return                     0;

	                      return
	                    		  (elmtdl3a       &
	                    				              0xFFFFF000)
													  |
	              (virtual_address & 0xFFF);


	/*EFFICIENT IMPLEMENTATION ~O(1) IS REQUIRED */
}

unsigned int kheap_virtual_address(unsigned int physical_address)
{
	//TODO: [PROJECT'26.GM#2] KERNEL HEAP - [9] kheap_virtual_address
	//Comment the following line
	//panic("kheap_virtual_address() is not implemented yet...!!");

	                                             if
(


		physical_address

		                                 >= number_of_frames *
PAGE_SIZE

)             return
		                                                         0;

	                             uint32 eyad_elmogy =
                                  to_frame_info(physical_address)->
                                                                         va;
	                                                if (eyad_elmogy == 0){
	      return                                                                                0;
	}

	return                                               eyad_elmogy
			+

		(
			                                        physical_address
& 0xFFF);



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
	//panic("krealloc() is not implemented yet...!!");
	uint32 howa_dahh= (uint32)virtual_address;

                              if (

                            	                     virtual_address == NULL
)

return

	    		                                        kmalloc(new_size);
if
(                    new_size ==0)

{
	kfree

			(virtual_address);
			                                      return NULL;
		}
		if

(howa_dahh < KERNEL_HEAP_START

		|| howa_dahh >= KERNEL_HEAP_MAX)
{

			           panic("Invalid virtual address");
		}
uint32 oh_hey_hey3 = ROUNDDOWN(howa_dahh, PAGE_SIZE);
		                                         uint32 *ptr_page_table = NULL;
int kotomoto =
		              get_page_table(        ptr_page_directory,      oh_hey_hey3, &                  ptr_page_table);
		if (kotomoto != TABLE_IN_MEMORY ||

				            ptr_page_table == NULL
	|| (ptr_page_table[PTX(oh_hey_hey3)]
					   & PERM_PRESENT) == 0)
			                                            panic("Unmapped virtual address");
uint32 shark_eltank_el8laba = 0;
                  		if(

                  				(ptr_page_table[PTX(oh_hey_hey3)] & PERM_BUDDY) != 0){
uint32 adema_khales = get_block_size(virtual_address);
		if (adema_khales <= META_DATA_SIZE)panic("Corrupted buddy block");
		shark_eltank_el8laba = adema_khales - META_DATA_SIZE;

		               if (new_size <= DYN_ALLOC_MAX_BLOCK_SIZE)
                                                                		{
uint32 re = new_size + META_DATA_SIZE;
	                                    		if (re <= adema_khales && re > (adema_khales >> 1))
{
		return

			 	                    virtual_address;
			                                                          			}


                                                                	                                      	}
		}
			else
			{
if (howa_dahh
		                                                  % PAGE_SIZE
	!= 0)
				                         panic
	("Unaligned page allocation address");

                uint32 essam_elnemrxostora =

                		(howa_dahh - KERNEL_HEAP_START)
		                                                                / PAGE_SIZE;

acquire_kspinlock(&Lock);
			if
(essam_elnemrxostora >= NUM_OF_KHEAP_PAGES
					                                                || space[essam_elnemrxostora].state != ALLOCATED
			|| space[essam_elnemrxostora].pages == 0)
	{
release_kspinlock(&Lock);
				                                              panic
		("Invalid or freed page allocation");
					}
                                                               uint32 ga3for_el3omda =
		                     space[essam_elnemrxostora].pages;
shark_eltank_el8laba =
	 	ga3for_el3omda*                     PAGE_SIZE;
	                         if (new_size > DYN_ALLOC_MAX_BLOCK_SIZE)
{
    uint32 haram_aleky_baa = ROUNDUP
                                                  (new_size, PAGE_SIZE) / PAGE_SIZE;

	if (haram_aleky_baa == ga3for_el3omda)
			                         {
release_kspinlock(&Lock);
			return
					                                      virtual_address;
				}
if

                 (haram_aleky_baa <                            ga3for_el3omda)
	  {
uint32 kfaya_ya_logy = essam_elnemrxostora + haram_aleky_baa;
			                         space[essam_elnemrxostora].pages
= haram_aleky_baa;


space[kfaya_ya_logy].pages =
		ga3for_el3omda - haram_aleky_baa;
	                              space[kfaya_ya_logy].state =
	                            		                  ALLOCATED;
space[kfaya_ya_logy].next = -1;

			                                release_kspinlock(&Lock);
			kfree((void *)
(howa_dahh + haram_aleky_baa*
							                                                         PAGE_SIZE));
			return virtual_address;
			}


uint32 sauce_extra = haram_aleky_baa - ga3for_el3omda;
											uint32
											ablkash_gelo = essam_elnemrxostora + ga3for_el3omda;
	int batalgeloo = 0;

int32 shtoor = -1;
	                   int32
					   haifa_wahbe = Head;
while (haifa_wahbe != -1                      && haifa_wahbe
		             < (int32)ablkash_gelo)
{
				shtoor = haifa_wahbe;
				                                         haifa_wahbe =
				                		 space[haifa_wahbe].next;
	}

  if (haifa_wahbe == (int32)ablkash_gelo &&
		                                     space[haifa_wahbe].state
		== FREE &&                 space[haifa_wahbe].pages
		                                                                           >= sauce_extra)
{
 uint32 kebda_eskndrany9                                        = space[haifa_wahbe].pages
		                        - sauce_extra;
			                                       int32 wlahy_t3bt_awy = space[haifa_wahbe].next;

             space[haifa_wahbe].pages
                                                 = 0;
		                  space[haifa_wahbe].state
						                                         = UNUSED;
space[haifa_wahbe].next
                                                                               = -1;

if (kebda_eskndrany9 > 0)
			  {
			             uint32 bastrma_kiry
						                                       = ablkash_gelo + sauce_extra;
 space[bastrma_kiry].pages
= kebda_eskndrany9;
				                       space[bastrma_kiry].state
	= FREE;
				space[bastrma_kiry].next
				                                           = wlahy_t3bt_awy;

				                                                            if (shtoor == -1)
Head = (int32)bastrma_kiry;
 else
			                        space[shtoor].next =
(int32)bastrma_kiry;
	}
  else
		 {
			                                     if (shtoor == -1)

			                                    	 Head = wlahy_t3bt_awy;
			                                            else
			space[shtoor].next
= wlahy_t3bt_awy;
												}

batalgeloo = 1;
	}

			            else if

(howa_dahh + ga3for_el3omda * PAGE_SIZE

		                                                                == kheapPageAllocBreak)
			{
                                                       uint32 bravo_alek =
             (KERNEL_HEAP_MAX - kheapPageAllocBreak) / PAGE_SIZE;
if
                        (sauce_extra <= bravo_alek && ablkash_gelo + sauce_extra <= NUM_OF_KHEAP_PAGES)
	                          		{
kheapPageAllocBreak += sauce_extra * PAGE_SIZE;
			                                                                  batalgeloo = 1;
	}
	}

if (batalgeloo==1)
                                                          		    {
			             uint32 ana_ebdatet5= howa_dahh + ga3for_el3omda * PAGE_SIZE;
			     for (uint32 liverpool= 0;        liverpool <                             sauce_extra;
			            		                                                    liverpool++)
	{
struct FrameInfo *frame
                                                                                = NULL;
			                               allocate_frame(&frame);
map_frame
(ptr_page_directory,                frame, ana_ebdatet5 +
		                                               liverpool * PAGE_SIZE, PERM_WRITEABLE);
	                               frame->va = ana_ebdatet5 + liverpool * PAGE_SIZE;
			}

	space[essam_elnemrxostora].pages
	                                                               = haram_aleky_baa;
		                                                                                        	release_kspinlock(&Lock);


return virtual_address;
	}
	                                          }

release_kspinlock(&Lock);
	                                                		}


	void *gdeda_awy_awy = kmalloc(new_size);
	                        		if (gdeda_awy_awy == NULL)
	                                                                            	return NULL;

uint32 msh_aslya_deh =
		                          (shark_eltank_el8laba < new_size) ?


					                                              shark_eltank_el8laba : new_size;
		    memcpy(gdeda_awy_awy, virtual_address, msh_aslya_deh);

		    kfree(virtual_address);
			                                               return
			                                            		                     gdeda_awy_awy;

}
