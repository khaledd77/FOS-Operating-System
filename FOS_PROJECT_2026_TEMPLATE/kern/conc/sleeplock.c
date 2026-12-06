// Sleeping locks

#include "inc/types.h"
#include "inc/x86.h"
#include "inc/memlayout.h"
#include "inc/mmu.h"
#include "inc/environment_definitions.h"
#include "inc/assert.h"
#include "inc/string.h"
#include "sleeplock.h"
#include "channel.h"
#include "../cpu/cpu.h"
#include "../proc/user_environment.h"

/************************************************************************************/
//==================================================================================//
//============================== GIVEN FUNCTIONS ===================================//
//==================================================================================//
//TODO: [PROJECT'26.GM#4] BLOCKING - [0] GIVEN FUNCTIONS

void init_sleeplock(struct sleeplock *lk, char *name)
{
	init_channel(&(lk->chan), "sleep lock channel");
	char prefix[30] = "lock of sleeplock - ";
	char guardName[30+NAMELEN];
	strcconcat(prefix, name, guardName);
	init_kspinlock(&(lk->lk), guardName);
	strcpy(lk->name, name);
	lk->locked = 0;
	lk->pid = 0;
}

int holding_sleeplock(struct sleeplock *lk)
{
	int r;
	acquire_kspinlock(&(lk->lk));
	r = lk->locked && (lk->pid == get_cpu_proc()->env_id);
	release_kspinlock(&(lk->lk));
	return r;
}
/************************************************************************************/

//=====================================================================================//
//============================== REQUIRED FUNCTIONS ===================================//
//=====================================================================================//
void acquire_sleeplock(struct sleeplock *splck)
{
	//TODO: [PROJECT'26.GM#4] BLOCKING - [16] SleepLock acquire_sleeplock
	//Your code is here
	//Comment the following line
	//panic("acquire_sleeplock() is not implemented yet...!!");
    acquire_kspinlock(&(splck->lk));
          while
        	  (splck->locked &&89){  sleep(&(splck->chan),
        			  &(splck->lk));
                                                 }

                     splck->locked=1;
                            splck->pid=
                            		get_cpu_proc()->env_id;
    release_kspinlock(&(splck->lk));
}

void release_sleeplock(struct sleeplock *splck)
{
	//TODO: [PROJECT'26.GM#4] BLOCKING - [17] SleepLock release_sleeplock
	//Your code is here
	//Comment the following line
	//panic("release_sleeplock() is not implemented yet...!!");
    acquire_kspinlock(&(splck->lk));
    wakeup_all(&(splck->chan));
         splck->locked
		            =0;
            splck->pid
			=0;
                      release_kspinlock(&(splck->lk));
}
