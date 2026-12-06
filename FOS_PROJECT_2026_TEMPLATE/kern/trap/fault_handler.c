/*
 * fault_handler.c
 *
 *  Created on: Oct 12, 2022
 *      Author: HP
 */

#include "trap.h"
#include <kern/proc/user_environment.h>
#include <kern/cpu/sched.h>
#include <kern/cpu/cpu.h>
#include <kern/disk/pagefile_manager.h>
#include <kern/mem/memory_manager.h>
#include <kern/mem/kheap.h>
#include "inc/memlayout.h"

//2014 Test Free(): Set it to bypass the PAGE FAULT on an instruction with this length and continue executing the next one
// 0 means don't bypass the PAGE FAULT
uint8 bypassInstrLength = 0;

//===============================
// REPLACEMENT STRATEGIES
//===============================
//2020
void setPageReplacmentAlgorithmLRU(int LRU_TYPE) {
	assert(
			LRU_TYPE == PG_REP_LRU_TIME_APPROX || LRU_TYPE == PG_REP_LRU_LISTS_APPROX);
	_PageRepAlgoType = LRU_TYPE;
}
void setPageReplacmentAlgorithmCLOCK() {
	_PageRepAlgoType = PG_REP_CLOCK;
}
void setPageReplacmentAlgorithmFIFO() {
	_PageRepAlgoType = PG_REP_FIFO;
}
void setPageReplacmentAlgorithmModifiedCLOCK() {
	_PageRepAlgoType = PG_REP_MODIFIEDCLOCK;
}
/*2018*/void setPageReplacmentAlgorithmDynamicLocal() {
	_PageRepAlgoType = PG_REP_DYNAMIC_LOCAL;
}
/*2021*/void setPageReplacmentAlgorithmNchanceCLOCK(int PageWSMaxSweeps) {
	_PageRepAlgoType = PG_REP_NchanceCLOCK;
	page_WS_max_sweeps = PageWSMaxSweeps;
}
/*2024*/void setFASTNchanceCLOCK(bool fast) {
	FASTNchanceCLOCK = fast;
}
;
/*2025*/void setPageReplacmentAlgorithmOPTIMAL() {
	_PageRepAlgoType = PG_REP_OPTIMAL;
}
;

//2020
uint32 isPageReplacmentAlgorithmLRU(int LRU_TYPE) {
	return _PageRepAlgoType == LRU_TYPE ? 1 : 0;
}
uint32 isPageReplacmentAlgorithmCLOCK() {
	if (_PageRepAlgoType == PG_REP_CLOCK)
		return 1;
	return 0;
}
uint32 isPageReplacmentAlgorithmFIFO() {
	if (_PageRepAlgoType == PG_REP_FIFO)
		return 1;
	return 0;
}
uint32 isPageReplacmentAlgorithmModifiedCLOCK() {
	if (_PageRepAlgoType == PG_REP_MODIFIEDCLOCK)
		return 1;
	return 0;
}
/*2018*/uint32 isPageReplacmentAlgorithmDynamicLocal() {
	if (_PageRepAlgoType == PG_REP_DYNAMIC_LOCAL)
		return 1;
	return 0;
}
/*2021*/uint32 isPageReplacmentAlgorithmNchanceCLOCK() {
	if (_PageRepAlgoType == PG_REP_NchanceCLOCK)
		return 1;
	return 0;
}
/*2021*/uint32 isPageReplacmentAlgorithmOPTIMAL() {
	if (_PageRepAlgoType == PG_REP_OPTIMAL)
		return 1;
	return 0;
}

//===============================
// PAGE BUFFERING
//===============================
void enableModifiedBuffer(uint32 enableIt) {
	_EnableModifiedBuffer = enableIt;
}
uint8 isModifiedBufferEnabled() {
	return _EnableModifiedBuffer;
}

void enableBuffering(uint32 enableIt) {
	_EnableBuffering = enableIt;
}
uint8 isBufferingEnabled() {
	return _EnableBuffering;
}

void setModifiedBufferLength(uint32 length) {
	_ModifiedBufferLength = length;
}
uint32 getModifiedBufferLength() {
	return _ModifiedBufferLength;
}

//===============================
// FAULT HANDLERS
//===============================

//==================
// [0] INIT HANDLER:
//==================
void fault_handler_init() {
	//setPageReplacmentAlgorithmLRU(PG_REP_LRU_LISTS_APPROX);
	setPageReplacmentAlgorithmFIFO();
}
//==================
// [1] MAIN HANDLER:
//==================
/*2022*/
uint32 last_eip = 0;
uint32 before_last_eip = 0;
uint32 last_fault_va = 0;
uint32 before_last_fault_va = 0;
int8 num_repeated_fault = 0;
extern uint32 sys_calculate_free_frames();

struct Env* last_faulted_env = NULL;
void fault_handler(struct Trapframe *tf) {
	/******************************************************/
	// Read processor's CR2 register to find the faulting address
	uint32 fault_va = rcr2();
	//cprintf("************Faulted VA = %x************\n", fault_va);
	//	print_trapframe(tf);
	/******************************************************/

	//If same fault va for 3 times, then panic
	//UPDATE: 3 FAULTS MUST come from the same environment (or the kernel)
	struct Env* cur_env = get_cpu_proc();

	if (last_fault_va == fault_va && last_faulted_env == cur_env) {
		num_repeated_fault++;
		if (num_repeated_fault == 3) {
			print_trapframe

			(tf);
			panic(
					"Failed to handle fault! fault @ at va = %x from eip = %x causes va (%x) to be faulted for 3 successive times\n",
					before_last_fault_va, before_last_eip, fault_va);
		}
	} else {
		before_last_fault_va = last_fault_va;
		before_last_eip = last_eip;
		num_repeated_fault = 0;
	}
	last_eip = (uint32) tf->tf_eip;
	last_fault_va =

	fault_va;
	last_faulted_env = cur_env;
	/******************************************************/

	//2017: Check stack overflow for Kernel
	int userTrap = 0;
	if ((tf->tf_cs & 3) == 3) {
		userTrap = 1;
	}

	if (!userTrap) {
		struct CpuInfo* c = mycpu();	//cprintf("trap from KERNEL\n");
		if (cur_env
				&& fault_va
						>= (uint32) cur_env->kstack&& fault_va < (uint32)cur_env->kstack + PAGE_SIZE)
			panic("User Kernel Stack: overflow exception!");
		else if (fault_va
				>= (uint32) c->stack&& fault_va < (uint32)c->stack + PAGE_SIZE)
			panic("Sched Kernel Stack of CPU #%d: overflow exception!",
					c - cpus);
#if USE_KHEAP
		if (fault_va >= KERNEL_HEAP_MAX)
			panic("Kernel: heap overflow exception!");
#endif
	}
	//2017: Check stack underflow for User
	else {
		//cprintf("trap from USER\n");
		if

		(fault_va >= USTACKTOP &&

		fault_va < USER_TOP)
			panic("User: stack underflow exception!");
	}

	//get a pointer to the environment that caused the fault at runtime
	struct Env* faulted_env = cur_env;
	if

	(faulted_env == NULL) {
		cprintf("\nFaulted VA = %x\n", fault_va);
		print_trapframe(tf);
		panic("faulted env == NULL!");
	}
	//check the faulted address, is it a table or not ?
	//If the directory entry of the faulted address is NOT PRESENT then
	if ((faulted_env->env_page_directory[PDX(fault_va)] & PERM_PRESENT)
			!= PERM_PRESENT) {
		// we have a table fault =============================================================
		//		cprintf("[%s] user TABLE fault va %08x\n", curenv->prog_name, fault_va);
		//		print_trapframe(tf);

		faulted_env->tableFaultsCounter++;

		//cprintf("table fault @va = %x, from env %s - %d\n", fault_va, faulted_env->prog_name, faulted_env->env_id);
		//print_trapframe(tf);

		table_fault_handler(faulted_env, fault_va);
	} else {
		if (userTrap)
		{
			//TODO: [PROJECT'26.GM#3] FAULT HANDLER I - [11] Check for invalid pointers
			//(e.g. pointing to unmarked user heap page, kernel or wrong access rights),
			//your code is here
			uint32 p142pre;
					    uint32 khat221 = tf->tf_err;

		if(fault_va >= KERNEL_BASE) {
						env_exit();
				}else if(fault_va>=USER_HEAP_START && fault_va<USER_HEAP_MAX) {
		p142pre=pt_get_page_permissions(
			faulted_env->env_page_directory, fault_va);

						if
						(!(p142pre & PERM_UHPAGE)){
							env_exit();
						}

						// Check access rights only if page is present
				if(khat221 & 1){
							if((khat221 & 4)&&!(p142pre & PERM_USER)){
								env_exit();
				}

							if((khat221 & 2) && !(p142pre &
							PERM_WRITEABLE)) {
								env_exit();
							}
						}
					} else{
						p142pre=pt_get_page_permissions(
								faulted_env->env_page_directory, fault_va);

						// Check access rights only if page is present
						if(khat221&1){
							if((khat221&4)&&!(p142pre &
							PERM_USER)) {
								env_exit();
							}

					if((khat221&2)
								&&!(p142pre & PERM_WRITEABLE)) {
								env_exit();
		}
						}
					}

				}

		/*2022: Check if fault due to Access Rights */
		int perms = pt_get_page_permissions(faulted_env->env_page_directory,
				fault_va);
		if (perms & PERM_PRESENT)
			panic(
					"Page @va=%x is exist! page fault due to violation of ACCESS RIGHTS\n",
					fault_va);
		/*============================================================================================*/

		// we have normal page fault =============================================================
		faulted_env->pageFaultsCounter++;

//		cprintf("[%08s] user PAGE fault va %08x\n", faulted_env->prog_name, fault_va);
//		cprintf("\nPage working set BEFORE fault handler...\n");
//		env_page_ws_print(faulted_env);
		//int ffb = sys_calculate_free_frames();

		if (isBufferingEnabled()) {
			__page_fault_handler_with_buffering(faulted_env, fault_va);
		} else {
			page_fault_handler(faulted_env, fault_va);
		}

		//2026: IF SUCCESSFULLY HANDLE THE FAULT, RESET THE REPETITION VALUE (Bug is handled el7 :))
		//To avoid considering 3 successive SUCCESSFUL faults on same page as an error
		{
			num_repeated_fault = 0;
			last_eip = 0;
			before_last_eip = 0;
			last_fault_va = 0;
			before_last_fault_va = 0;
		}
//		cprintf("\nPage working set AFTER fault handler...\n");
//		env_page_ws_print(faulted_env);
		//		int ffa = sys_calculate_free_frames();
		//		cprintf("fault handling @%x: difference in free frames (after - before = %d)\n", fault_va, ffa - ffb);
	}

	/*************************************************************/
	//Refresh the TLB cache
	tlbflush();
	/*************************************************************/
}

//=========================
// [2] TABLE FAULT HANDLER:
//=========================
void table_fault_handler(struct Env * curenv, uint32 fault_va) {
	//cprintf("table_fault_handler @%x\n", fault_va);
	//panic("table_fault_handler() is not implemented yet...!!");
	//Check if it's a stack page
	uint32* ptr_table;
#if USE_KHEAP
	{
		ptr_table = create_page_table(curenv->env_page_directory,
				(uint32) fault_va);
	}
#else
	{
		__static_cpt(curenv->env_page_directory, (uint32)fault_va, &ptr_table);
	}
#endif
}

//=========================
// [3] PAGE FAULT HANDLER:
//=========================
/* Calculate the number of page faults according th the OPTIMAL replacement strategy
 * Given:
 * 	1. Initial Working Set List (that the process started with)
 * 	2. Max Working Set Size
 * 	3. Page References List (contains the stream of referenced VAs till the process finished)
 *
 * 	IMPORTANT: This function SHOULD NOT change any of the given lists
 */
int get_optimal_num_faults(struct WS_List *initWorkingSet, int maxWSSize,
		struct PageRef_List *pageReferences) {
	panic("get_optimal_num_faults() is not implemented yet...!!");

}

static void my_function_move_active_tail_to_second(struct Env * env) {

	struct WorkingSetElement *LST_ELEMNT = LIST_LAST(
			&env->page_WS_active_list);
	if (LST_ELEMNT != NULL) {
		LIST_REMOVE(&(env->page_WS_active_list), LST_ELEMNT);
		pt_set_page_permissions(env->env_page_directory,
				LST_ELEMNT->virtual_address, 0, PERM_PRESENT);
		LIST_INSERT_HEAD(&(env->page_WS_second_list), LST_ELEMNT);
	}

}

void page_fault_handler(struct Env * faulted_env, uint32 fault_va) {
#if USE_KHEAP
	struct WorkingSetElement *victimWSElement = NULL;
	uint32 activeWSSize = LIST_SIZE(&(faulted_env->page_WS_active_list));
	uint32 secondWSSize = LIST_SIZE(&(faulted_env->page_WS_second_list));
#else
	int iWS
	=faulted_env->page_last_WS_index;
	uint32 activeWSSize
	= env_page_ws_get_size(faulted_env);
#endif
	if (activeWSSize + secondWSSize < (faulted_env->page_WS_max_size)) {
		if (isPageReplacmentAlgorithmFIFO()) {
			//TODO: [PROJECT'26.GM#3] FAULT HANDLER I - [12] Placement
			//Your code is here
			//Comment the following line
			// panic("page_fault_handler().FIFO PLACEMENT is not implemented yet...!!");

			uint32 m125v35 = ROUNDDOWN(fault_va, PAGE_SIZE);
			struct FrameInfo *f84m31;

			if (allocate_frame(&f84m31) == 0) {
				if (map_frame(faulted_env->env_page_directory, f84m31, m125v35,
				PERM_USER | PERM_WRITEABLE) == 0) {

					if (pf_read_env_page(faulted_env,
							(void*) m125v35 ) == E_PAGE_NOT_EXIST_IN_PF) {

						if (m125v35 >= USTACKBOTTOM && m125v35  < USTACKTOP) {

						} else if (m125v35 >= USER_HEAP_START && m125v35  < USER_HEAP_MAX) {

						} else {
							unmap_frame(faulted_env->env_page_directory,m125v35);
							env_exit();

						}

						//pf_add_empty_env_page(faulted_env, fault_va, 1);
						memset((void*) m125v35, 0, PAGE_SIZE);

					}

					struct WorkingSetElement *Khaled_new_working_set =
							env_page_ws_list_create_element(faulted_env, m125v35);
					if(faulted_env->page_last_WS_element != NULL)
				        LIST_INSERT_BEFORE(&(faulted_env->page_WS_active_list),
				        		faulted_env->page_last_WS_element, Khaled_new_working_set);
					else
					 LIST_INSERT_TAIL(&(faulted_env->page_WS_active_list),
							Khaled_new_working_set);

					if((LIST_SIZE(&(faulted_env->page_WS_active_list)) == faulted_env->page_WS_max_size)&&(faulted_env->page_last_WS_element==NULL))
						faulted_env->page_last_WS_element = LIST_FIRST(
								&(faulted_env->page_WS_active_list));

				} else {

					free_frame(f84m31);

				}

			}

		} else if (isPageReplacmentAlgorithmLRU(PG_REP_LRU_LISTS_APPROX)) {
			//TODO: [PROJECT'26.IM#1] FAULT HANDLER II - [2] LRU Placement
			//Your code is here
			//Comment the following line
			uint32 va = ROUNDDOWN(fault_va, PAGE_SIZE);
			struct WorkingSetElement* found_elemnt = NULL;
			struct WorkingSetElement* ws;

			LIST_FOREACH(ws, &(faulted_env->page_WS_second_list),
					WorkingSetElement) {

				if (ROUNDDOWN(ws->virtual_address,PAGE_SIZE) == va) {

					found_elemnt = ws;
					break;

				}

			}

			unsigned int max_active = faulted_env->page_WS_max_size
					- faulted_env->page_2nd_WS_size;

			if (found_elemnt != NULL) {

				LIST_REMOVE(&(faulted_env->page_WS_second_list), found_elemnt);
				pt_set_page_permissions(faulted_env->env_page_directory, va,
				PERM_PRESENT, 0);

				LIST_INSERT_HEAD(&(faulted_env->page_WS_active_list),
						found_elemnt);

				if (max_active < LIST_SIZE(&(faulted_env->page_WS_active_list))) {

					my_function_move_active_tail_to_second(faulted_env);
				}

			} else {

				va = ROUNDDOWN(fault_va, PAGE_SIZE);
				struct FrameInfo *frame;

				if (allocate_frame(&frame) == 0) {
					if (map_frame(faulted_env->env_page_directory, frame, va,
					PERM_USER | PERM_WRITEABLE) == 0) {

						if (pf_read_env_page(faulted_env,
								(void*) va) == E_PAGE_NOT_EXIST_IN_PF) {

							if (va >= USTACKBOTTOM && va < USTACKTOP) {

							} else if (va >= USER_HEAP_START
									&& va < USER_HEAP_MAX) {

							} else {
								unmap_frame(faulted_env->env_page_directory,
										va);
								env_exit();

							}

							//pf_add_empty_env_page(faulted_env, fault_va, 1);
							memset((void*) va, 0, PAGE_SIZE);

						}

						struct WorkingSetElement *new_working_set =
								env_page_ws_list_create_element(faulted_env,
										va);
						LIST_INSERT_HEAD(&(faulted_env->page_WS_active_list),
								new_working_set);

						if (max_active
								< LIST_SIZE(&(faulted_env->page_WS_active_list))) {

							my_function_move_active_tail_to_second(faulted_env);
						}

					} else {

						free_frame(frame);
					}

				}

				//panic("page_fault_handler().LRU PLACEMENT is not implemented yet...!!");
			}
		}
	}

	else {
		if (isPageReplacmentAlgorithmFIFO()) {
			//TODO: [PROJECT'26.IM#1] FAULT HANDLER II - [1] FIFO Replacement
			//Your code is here
			//Comment the following line

			struct WorkingSetElement* vict = faulted_env->page_last_WS_element;

			uint32 page_permissions = pt_get_page_permissions(
					faulted_env->env_page_directory, vict->virtual_address);
			uint32 *ptr_page_table;

			struct FrameInfo * frame;
			if (page_permissions & PERM_MODIFIED) {

				pf_update_env_page(faulted_env, vict->virtual_address,
						get_frame_info(faulted_env->env_page_directory,
								vict->virtual_address, &ptr_page_table));

			}
			unmap_frame(faulted_env->env_page_directory, vict->virtual_address);

			uint32 va = ROUNDDOWN(fault_va, PAGE_SIZE);

			if (allocate_frame(&frame) == 0) {

				if (map_frame(faulted_env->env_page_directory, frame, va,
				PERM_USER | PERM_WRITEABLE) == 0) {

					if (pf_read_env_page(faulted_env,
							(void*) va) == E_PAGE_NOT_EXIST_IN_PF) {

						if (va >= USTACKBOTTOM && va < USTACKTOP) {
						} else if (va >= USER_HEAP_START && va < USER_HEAP_MAX) {
						} else {
							unmap_frame(faulted_env->env_page_directory, va);
							env_exit();
						}

						//pf_add_empty_env_page(faulted_env, fault_va, 1);
						memset((void*) va, 0, PAGE_SIZE);

					}

					struct WorkingSetElement *new_working_sett =
							env_page_ws_list_create_element(faulted_env, va);

					struct WorkingSetElement* add_next = LIST_NEXT((vict));

					LIST_INSERT_BEFORE(&(faulted_env->page_WS_active_list),
							vict, new_working_sett);
					LIST_REMOVE(&(faulted_env->page_WS_active_list), vict);
					kfree(vict);

					if (add_next != NULL) {

						faulted_env->page_last_WS_element = add_next;
					} else {

						faulted_env->page_last_WS_element = LIST_FIRST(
								&(faulted_env->page_WS_active_list));
					}

				} else {

					free_frame(frame);

				}

			}

			//panic("page_fault_handler().FIFO REPLACEMENT is not implemented yet...!!");
		} else if (isPageReplacmentAlgorithmLRU(PG_REP_LRU_LISTS_APPROX)) {
			//TODO: [PROJECT'26.IM#1] FAULT HANDLER II - [3] LRU Replacement
			//Your code is here
			//Comment the following line

			uint32 va = ROUNDDOWN(fault_va, PAGE_SIZE);
			unsigned int max_active = faulted_env->page_WS_max_size
					- faulted_env->page_2nd_WS_size;

			struct WorkingSetElement* found_elemnt = NULL;
			struct WorkingSetElement* ws;

			LIST_FOREACH(ws, &(faulted_env->page_WS_second_list),
					WorkingSetElement) {

				if (ROUNDDOWN(ws->virtual_address,PAGE_SIZE) == va) {

					found_elemnt = ws;
					break;
				}

			}

			if (found_elemnt != NULL) {

				LIST_REMOVE(&(faulted_env->page_WS_second_list), found_elemnt);
				pt_set_page_permissions(faulted_env->env_page_directory, va,
				PERM_PRESENT, 0);

				LIST_INSERT_HEAD(&(faulted_env->page_WS_active_list),
						found_elemnt);

				if (max_active < LIST_SIZE(&(faulted_env->page_WS_active_list))) {

					my_function_move_active_tail_to_second(faulted_env);
				}

			} else {

				struct WorkingSetElement*victim = LIST_LAST(
						&faulted_env->page_WS_second_list);
				uint32 page_permissions = pt_get_page_permissions(
						faulted_env->env_page_directory,
						victim->virtual_address);
				uint32 * ptr_page_table;
				if (page_permissions & PERM_MODIFIED) {

					pf_update_env_page(faulted_env, victim->virtual_address,
							get_frame_info(faulted_env->env_page_directory,
									victim->virtual_address, &ptr_page_table));

				}

				unmap_frame(faulted_env->env_page_directory,
						victim->virtual_address);

				LIST_REMOVE(&(faulted_env->page_WS_second_list), victim);
				kfree(victim);
				my_function_move_active_tail_to_second(faulted_env);

				struct FrameInfo *frame;

				if (allocate_frame(&frame) == 0) {
					if (map_frame(faulted_env->env_page_directory, frame, va,
					PERM_USER | PERM_WRITEABLE) == 0) {

						if (pf_read_env_page(faulted_env,
								(void*) va) == E_PAGE_NOT_EXIST_IN_PF) {

							if (va >= USTACKBOTTOM && va < USTACKTOP) {

							} else if (va >= USER_HEAP_START
									&& va < USER_HEAP_MAX) {

							} else {
								unmap_frame(faulted_env->env_page_directory,
										va);
								env_exit();

							}

							//pf_add_empty_env_page(faulted_env, fault_va, 1);
							memset((void*) va, 0, PAGE_SIZE);

						}

						struct WorkingSetElement *new_working_set =
								env_page_ws_list_create_element(faulted_env,
										va);
						LIST_INSERT_HEAD(&(faulted_env->page_WS_active_list),
								new_working_set);

					} else {

						free_frame(frame);

					}

				}

			}

			//panic("page_fault_handler().LRU REPLACEMENT is not implemented yet...!!");
		}
	}

}

void __page_fault_handler_with_buffering(struct Env * curenv, uint32 fault_va) {
	panic("this function is not required...!!");
}
