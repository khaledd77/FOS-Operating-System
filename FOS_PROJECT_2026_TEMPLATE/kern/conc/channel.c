/*
 * channel.c
 *
 *  Created on: Sep 22, 2024
 *      Author: HP
 */
#include "channel.h"
#include <kern/proc/user_environment.h>
#include <kern/cpu/sched.h>
#include <kern/cpu/cpu.h>
#include <inc/string.h>
#include <inc/disk.h>

/************************************************************************************/
//==================================================================================//
//============================== GIVEN FUNCTIONS ===================================//
//==================================================================================//
//TODO: [PROJECT'26.GM#4] BLOCKING - [0] GIVEN FUNCTIONS
//===============================
// 1) INITIALIZE THE CHANNEL:
//===============================
// initialize its lock & queue
void init_channel(struct Channel *chan, char *name)
{
	strcpy(chan->name, name);
	init_queue(&(chan->queue));
}
/************************************************************************************/

//=====================================================================================//
//============================== REQUIRED FUNCTIONS ===================================//
//=====================================================================================//
//===============================
// 2) SLEEP ON A GIVEN CHANNEL:
//===============================
// Atomically release lock and sleep on chan.
// Reacquires lock when awakened.
// Ref: xv6-x86 OS code
void sleep(struct Channel *chan, struct kspinlock* Slk)
{
	struct Env *CP =
			get_cpu_proc();
	                acquire_kspinlock            (&ProcessQueues.qlock);
	   release_kspinlock(Slk);
	                                    CP->env_status =
	                                    		   ENV_BLOCKED;
	 enqueue(&(chan->queue), CP);
	                                     sched();
	release_kspinlock(&ProcessQueues.qlock);
	        acquire_kspinlock(Slk);

}

//==================================================
// 3) WAKEUP ONE BLOCKED PROCESS ON A GIVEN CHANNEL:
//==================================================
// Wake up ONE process sleeping on chan.
// The qlock must be held.
// Ref: xv6-x86 OS code
// chan MUST be of type "struct Env_Queue" to hold the blocked processes
void wakeup_one(struct Channel *chan)
{
	bool IS_lock_held = holding_kspinlock(&ProcessQueues.qlock);
		if
		       (!IS_lock_held){acquire_kspinlock
			                               (&ProcessQueues.qlock);}

		     struct Env *Q =
		    		              dequeue(&(chan->queue));
	                      	if
		(Q != NULL){
			                                               sched_insert_ready(Q);
}

		if
(!IS_lock_held){release_kspinlock
			           (&ProcessQueues.qlock);
		}

}

//====================================================
// 4) WAKEUP ALL BLOCKED PROCESSES ON A GIVEN CHANNEL:
//====================================================
// Wake up all processes sleeping on chan.
// The queues lock must be held.
// Ref: xv6-x86 OS code
// chan MUST be of type "struct Env_Queue" to hold the blocked processes
void wakeup_all(struct Channel *ch)
{
	                                           bool IS_lock_held =
			 holding_kspinlock(&ProcessQueues.qlock);
	    if (!IS_lock_held){                            acquire_kspinlock
	    	                        (&ProcessQueues.qlock);


	    }

	    while
	    	(queue_size(&(ch->queue)) > 0){struct Env *Q =
	    			dequeue(&(ch->queue))

					;
	        sched_insert_ready

			(Q);
	                                                         }

	    if
		(!IS_lock_held){        release_kspinlock(&ProcessQueues.qlock);
	    }
}
