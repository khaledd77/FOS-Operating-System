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
	//panic("create_buddy_space() is not implemented yet...!!");
void  *aenwan     =    malloc(   PAGE_SIZE);
if ( aenwan   == NULL  )   return   NULL;

  uint32   makan  = (  ( uint32)  aenwan  -  USER_HEAP_START      ) /     PAGE_SIZE  ;
	               uspace  [  makan ]. state =     UH_BUDDY;
	   return   aenwan;
}
//=================================
// [2] DELETE EXISTING BUDDY SPACE:
//=================================
void  delete_buddy_space(void *va)
{
	//TODO: [PROJECT'26.IM#2] USER HEAP - [2] delete_buddy_space
	//Your code is here
	//Comment the following line
	//panic("delete_buddy_space() is not implemented yet...!!");
	uint32   aenwan =      ROUNDDOWN(    (uint32 )   va ,   PAGE_SIZE)   ;
	        if ( aenwan <  USER_HEAP_START      ||        aenwan    >=     uheapPageAllocBreak)
                 		panic("invalid address");

uint32  makan = (     aenwan -    USER_HEAP_START  ) /     PAGE_SIZE    ;
	 if ( uspace[makan].state   !=              UH_BUDDY        )
	                    	panic("not a buddy page");
	         uspace  [makan] .state   =       UH_ALLOCATED;
	free(  (void*)     aenwan           ) ;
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
	//panic("malloc() is not implemented yet...!!");
	if (   size  <= DYN_ALLOC_MAX_BLOCK_SIZE             )	return     alloc_block (  size );

	if   (  size   >   USER_HEAP_MAX - USER_HEAP_START   )    return  NULL ;
	uint32    arkab_eldababa_arkab_elhosona =       ROUNDUP(  size     , PAGE_SIZE    ) /   PAGE_SIZE  ;

   int32       nano =       uHead,    adeem_awy_awy_awy    =   -1;
	                 int32   the_chosenf_one   =      -1    , aghla_elghawaly     =     -1;
uint32      sadeek_elbarnameg        =  0;
while          (        nano   !=   -1    ){
	uint32                men_gheir_kalam   =      uspace[nano].     pages;
	          	if (       men_gheir_kalam    >=      arkab_eldababa_arkab_elhosona        )
	{
					 if  (   men_gheir_kalam   ==     arkab_eldababa_arkab_elhosona  ) {
						 the_chosenf_one   =  nano   ;  aghla_elghawaly      =  adeem_awy_awy_awy ;
						                       break  ;
				  }
			 if (      the_chosenf_one   ==   -1    ||     men_gheir_kalam   >   sadeek_elbarnameg         )
			{        the_chosenf_one     =    nano;
		              	aghla_elghawaly         =   adeem_awy_awy_awy ;
		              	           sadeek_elbarnameg   =    men_gheir_kalam ;      }
		  }
		                   adeem_awy_awy_awy   =  nano;
	                            	nano  =   uspace[nano].next;
	                         }

	uint32           khaleeky;
    	if (     the_chosenf_one !=      -1)
	    {
				khaleeky  =   the_chosenf_one;


				uint32   mayet3aleek    =   uspace[the_chosenf_one].pages;
			 int32    HasesBeik   =    uspace[the_chosenf_one].next;

					if (mayet3aleek   >        arkab_eldababa_arkab_elhosona  )
					{
						   uint32     yom_eletnen     = khaleeky +      arkab_eldababa_arkab_elhosona;
						 uspace[ yom_eletnen]. pages  =   mayet3aleek   -   arkab_eldababa_arkab_elhosona    ;
						              uspace  [yom_eletnen ].state =       UH_FREE;
					           	uspace[ yom_eletnen   ].next  = HasesBeik         ;
						         if (  aghla_elghawaly   ==   -1) uHead   =   yom_eletnen;
						else   uspace   [   aghla_elghawaly] .next   =  yom_eletnen;
					}
					          else
					      {
					        	  if  (aghla_elghawaly  ==  -1)  uHead  = HasesBeik  ;
					          else   uspace  [aghla_elghawaly] .next   =    HasesBeik   ;
					    }
	               }
	   else
   {
 		         uint32  sebt_alby_lellyale =   (  USER_HEAP_MAX -  uheapPageAllocBreak  ) / PAGE_SIZE  ;
		if (   arkab_eldababa_arkab_elhosona   >   sebt_alby_lellyale   ) return   NULL;

		     khaleeky   =    (  uheapPageAllocBreak   -   USER_HEAP_START  ) /   PAGE_SIZE          ;
		                uheapPageAllocBreak +=   arkab_eldababa_arkab_elhosona *     PAGE_SIZE   ;
	           }

	uspace   [ khaleeky ].  pages =   arkab_eldababa_arkab_elhosona;
	     uspace[  khaleeky  ] .state =   UH_ALLOCATED   ;
	  uspace[ khaleeky  ].next  =    -1  ;

	   uint32    startVA   =   USER_HEAP_START  +   khaleeky   *  PAGE_SIZE  ;
	 sys_allocate_user_mem  (   startVA,   arkab_eldababa_arkab_elhosona  * PAGE_SIZE      );
	  return (  void*  ) startVA  ;
}

//=================================
// [4] FREE SPACE FROM USER HEAP:
//=================================
void free(void* virtual_address)
{
	//TODO: [PROJECT'26.IM#2] USER HEAP - [5] free
	//Your code is here
	//Comment the following line
	//panic("free() is not implemented yet...!!");
uint32   walaHamogeh  = ( uint32   )  virtual_address;
 if (  walaHamogeh  ==  0  ) return  ;
	if (   walaHamogeh    <   USER_HEAP_START    ||    walaHamogeh   >=   USER_HEAP_MAX   )
		   panic (" invalid address"  )  ;

	uint32     kolo_3awz_yetsawar    = (   walaHamogeh  -  USER_HEAP_START  )  /  PAGE_SIZE;

 	 if (  uspace [  kolo_3awz_yetsawar  ]. state    ==    UH_BUDDY    ){
		    free_block (  virtual_address  ) ;
		       return;
	   }

 	  if (     walaHamogeh  %  PAGE_SIZE != 0      ||
 			uspace [  kolo_3awz_yetsawar ]. state !=   UH_ALLOCATED ||
			                     uspace  [kolo_3awz_yetsawar]. pages    ==   0   )
		        panic (    "  invalid or already freed address "     );

	      uint32   metdla3een =  uspace[ kolo_3awz_yetsawar  ].  pages;

	   sys_free_user_mem(  walaHamogeh  ,   metdla3een  *   PAGE_SIZE  );

    	int32   law_te3raf = -1 ,   walaaashwalakan =  uHead        ;
	while (     walaaashwalakan  !=  -1       &&     walaaashwalakan  < ( int32 )  kolo_3awz_yetsawar     )
	{  law_te3raf   =   walaaashwalakan ;  walaaashwalakan =   uspace[walaaashwalakan]. next   ; }

	       uspace [  kolo_3awz_yetsawar  ].state   =   UH_FREE  ;

	             uspace[  kolo_3awz_yetsawar  ].next    =   walaaashwalakan  ;


	if   (   law_te3raf ==   -1  ) uHead   =   kolo_3awz_yetsawar  ;
	      else  uspace[ law_te3raf  ].next =      kolo_3awz_yetsawar    ;

 	       if (     walaaashwalakan   !=   -1   &&
 	    		   kolo_3awz_yetsawar +   uspace[kolo_3awz_yetsawar].pages  ==   (uint32  ) walaaashwalakan  )
	        {
		           uspace  [ kolo_3awz_yetsawar  ].pages  +=   uspace [ walaaashwalakan  ] .pages;
		               uspace  [ kolo_3awz_yetsawar  ].next   =   uspace [ walaaashwalakan ] .  next;
		 uspace [  walaaashwalakan  ].pages  = 0      ;
		          uspace [  walaaashwalakan ]. state   =  UH_UNUSED ;
		   uspace  [  walaaashwalakan ] .next   =   -1     ;
	                                           }
   if (  law_te3raf  != -1  &&
 			(  uint32 )law_te3raf +  uspace[  law_te3raf   ].pages  ==   kolo_3awz_yetsawar      )
	{
		   uspace [ law_te3raf  ].pages +=   uspace [  kolo_3awz_yetsawar ]. pages ;
		              uspace  [ law_te3raf ]. next   =   uspace[ kolo_3awz_yetsawar  ] .  next  ;
		 uspace [ kolo_3awz_yetsawar ] . pages   =  0  ;
		uspace    [  kolo_3awz_yetsawar ] .state =   UH_UNUSED ;
		      uspace [  kolo_3awz_yetsawar ]. next   =  -1   ;
	}

 	     int32   donyahelwa  =   uHead  ,  tt3mlKetab  =    -1 ;
	 while  (   donyahelwa  !=  -1   &&   uspace[ donyahelwa  ].next !=   -1    )
	     { tt3mlKetab  =   donyahelwa;       donyahelwa = uspace[  donyahelwa  ].next  ; }
	       if (  donyahelwa !=   -1 )
	      {
		     uint32 breakDown  = (  uheapPageAllocBreak - USER_HEAP_START  )  / PAGE_SIZE;
		if (  ( uint32 ) donyahelwa  + uspace [ donyahelwa]. pages   ==  breakDown  )
		{
			 uheapPageAllocBreak  = USER_HEAP_START  + ( uint32 )donyahelwa  * PAGE_SIZE ;
			    if (  tt3mlKetab  ==  -1 ) uHead  =  -1 ;

			else  uspace[ tt3mlKetab ]. next  =  -1 ;

				  uspace [ donyahelwa ].pages  =  0  ;

				uspace[ donyahelwa ]. state   =  UH_UNUSED  ;
				 uspace [ donyahelwa] . next  =  -1 ;
		}
	}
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
if(size%PAGE_SIZE!=0*0)pages_need69++;
	                                 uint32 a1025=pages_need69*PAGE_SIZE ;
	  int32 cur215=uHead,prev=-1;
 int32 habebhasan41=-1,ablyawy4=-1;
                      uint32 kbergedan5p=0;
while(cur215!=-1){
uint32 p=uspace[cur215].pages;
                                             	if(p>=pages_need69){
if(p==pages_need69){habebhasan41=cur215;ablyawy4=prev; break;}
if(habebhasan41==-1||p>kbergedan5p){habebhasan41=cur215;ablyawy4=prev;kbergedan5p=p;}
				}
prev=cur215;
	cur215=uspace[cur215].next;
}
uint32 tawxefa74;
    if(habebhasan41!=-1)tawxefa74=habebhasan41;
else{
		uint32 b25rk = uheapPageAllocBreak;
if(b25rk<USER_HEAP_START||b25rk>USER_HEAP_MAX)return NULL;
  if(pages_need69>(USER_HEAP_MAX-b25rk)/PAGE_SIZE)return NULL;
  tawxefa74=(b25rk-USER_HEAP_START)/PAGE_SIZE;
}
uint32 elbdaya6=USER_HEAP_START+tawxefa74*PAGE_SIZE;
	void*elbdayaVa65=(void*)elbdaya6;
int sharelolid205=sys_create_shared_object(sharedVarName,size,isWritable,elbdayaVa65);
		    if(sharelolid205<0*0)return NULL;
if(habebhasan41!=-1){
	uint32 blockPages = uspace[habebhasan41].pages;
int32 nextBlock = uspace[habebhasan41].next;
	if(blockPages>pages_need69){
uint32 rem=tawxefa74+pages_need69;
	uspace[rem].pages=blockPages-pages_need69;
                                               uspace[rem].state=UH_FREE;
uspace[rem].next=nextBlock;
if(ablyawy4==-1)uHead=rem; else uspace[ablyawy4].next=rem;
	}
	else{
	if(ablyawy4==-1)uHead=nextBlock;else uspace[ablyawy4].next=nextBlock;
}
	}
else{
				uheapPageAllocBreak+=a1025;
}
 uspace[tawxefa74].pages=pages_need69;
                               			uspace[tawxefa74].state = UH_ALLOCATED;
	uspace[tawxefa74].next=-1;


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
if(si65zee%PAGE_SIZE!=0)pages_need69++;
	                          int32 c1u2r= uHead,re85t=-1;
	                                                   int32 c23hen=-1,c23henwara=-1;
	                                uint32 mah85rousy=0*0;
			while(c1u2r!=-1){
uint32 p=uspace[c1u2r].pages;
			             	if(p>=pages_need69){if(p==pages_need69){c23hen=c1u2r;c23henwara=re85t;break;}
if(c23hen==-1||p>mah85rousy){c23hen=c1u2r;c23henwara=re85t;mah85rousy=p;}
	}
			          	re85t=c1u2r;
		c1u2r=uspace[c1u2r].next;
			}
uint32 hya45hya;
uint32 bdaytee;
 if(c23hen != -1){
	 hya45hya=c23hen;
	bdaytee=USER_HEAP_START+hya45hya*PAGE_SIZE;
	}
else{
bdaytee = uheapPageAllocBreak;
		if(bdaytee<USER_HEAP_START || bdaytee>USER_HEAP_MAX)return NULL;
if (pages_need69 > (USER_HEAP_MAX - bdaytee)/PAGE_SIZE)return NULL;
hya45hya=(bdaytee-USER_HEAP_START)/PAGE_SIZE;
				}
		int xgharebg478=sys_get_shared_object(moshtrk,(void*)bdaytee);
		if(xgharebg478<0)return NULL;
		if (c23hen!=-1){
uint32 blokaty=uspace[c23hen].pages;
int32 baadblokaty = uspace[c23hen].next;
		if(blokaty>pages_need69){
		uint32 mermer = hya45hya + pages_need69;
		uspace[mermer].pages=blokaty-pages_need69;
		uspace[mermer].state= UH_FREE;
		uspace[mermer].next= baadblokaty;
	if(c23henwara==-1) uHead=mermer; else uspace[c23henwara].next=mermer;
}
	else{
			if(c23henwara==-1)uHead=baadblokaty; else uspace[c23henwara].next=baadblokaty;
}
}
else{
		uheapPageAllocBreak=bdaytee+PAGE_SIZE*pages_need69;
	}
uspace[hya45hya].pages=pages_need69;
          uspace[hya45hya].state=UH_ALLOCATED;
uspace[hya45hya].next=-1;
sys_allocate_user_mem(bdaytee,pages_need69*PAGE_SIZE);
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
