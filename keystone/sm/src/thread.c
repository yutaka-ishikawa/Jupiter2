//******************************************************************************
// Copyright (c) 2018, The Regents of the University of California (Regents).
// All Rights Reserved. See LICENSE for license details.
//------------------------------------------------------------------------------
#include <sbi/riscv_asm.h>
#include <sbi/sbi_console.h>
#include "thread.h"

void switch_vector_enclave(void){
  csr_write(mtvec, &trap_vector_enclave);
}

void switch_vector_host(void){
  csr_write(mtvec, &_trap_handler);
}

void swap_prev_mstatus(struct thread_state* thread, struct sbi_trap_regs* regs, uintptr_t current_mstatus) {
  //Time interrupts can occur in either user mode or supervisor mode
  uintptr_t mstatus_mask = MSTATUS_SIE | MSTATUS_SPIE | MSTATUS_SPP |
                            MSTATUS_MPP | MSTATUS_FS | MSTATUS_SUM |
                            MSTATUS_MXR;

  uintptr_t tmp = thread->prev_mstatus;
  thread->prev_mstatus = (current_mstatus & ~mstatus_mask) | (current_mstatus & mstatus_mask);
  regs->mstatus = (current_mstatus & ~mstatus_mask) | tmp;
}

#ifdef KEYSTONE_QEMU_EPM_POOL
/* RV64D, SM built with the integer calling convention. Exchange all FP
 * registers even when the incoming context has FS=Off. Restore the live
 * FS bits before swap_prev_smode_csrs snapshots the outgoing sstatus. */
static void
swap_fp(struct thread_state *thread)
{
    unsigned long status = csr_read_set(mstatus, MSTATUS_FS);
    unsigned long old;

    asm volatile("fscsr %0, %1" : "=r"(old) : "r"(thread->fcsr) : "memory");
    thread->fcsr = old;
#define SWAP_FP(n) \
    asm volatile("ld %0, %1\n\t" \
		 "fsd f" #n ", %1\n\t" \
		 "fmv.d.x f" #n ", %0" \
		 : "=&r"(old), "+m"(thread->fp[n]) : : "memory")
    SWAP_FP(0);
    SWAP_FP(1);
    SWAP_FP(2);
    SWAP_FP(3);
    SWAP_FP(4);
    SWAP_FP(5);
    SWAP_FP(6);
    SWAP_FP(7);
    SWAP_FP(8);
    SWAP_FP(9);
    SWAP_FP(10);
    SWAP_FP(11);
    SWAP_FP(12);
    SWAP_FP(13);
    SWAP_FP(14);
    SWAP_FP(15);
    SWAP_FP(16);
    SWAP_FP(17);
    SWAP_FP(18);
    SWAP_FP(19);
    SWAP_FP(20);
    SWAP_FP(21);
    SWAP_FP(22);
    SWAP_FP(23);
    SWAP_FP(24);
    SWAP_FP(25);
    SWAP_FP(26);
    SWAP_FP(27);
    SWAP_FP(28);
    SWAP_FP(29);
    SWAP_FP(30);
    SWAP_FP(31);
#undef SWAP_FP
    csr_write(mstatus, status);
}
#endif

/* Swaps the entire s-mode visible state, general registers and then csrs */
void swap_prev_state(struct thread_state* thread, struct sbi_trap_regs* regs, int return_on_resume)
{
  int i;

  uintptr_t* prev = (uintptr_t*) &thread->prev_state;
  for(i=0; i<32; i++)
  {
    /* swap state */
    uintptr_t tmp = prev[i];
    prev[i] = ((unsigned long *)regs)[i];
    ((unsigned long *)regs)[i] = tmp;
  }

  prev[0] = !return_on_resume;

#ifdef KEYSTONE_QEMU_EPM_POOL
    swap_fp(thread);
#endif
  swap_prev_smode_csrs(thread);

  return;
}

/* Swaps all s-mode csrs defined in 1.10 standard */
/* TODO: Right now we are only handling the ones that our test
   platforms support. Realistically we should have these behind
   defines for extensions (ex: N extension)*/
void swap_prev_smode_csrs(struct thread_state*
thread){

  uintptr_t tmp;

#define LOCAL_SWAP_CSR(csrname) \
  tmp = thread->prev_csrs.csrname;                 \
  thread->prev_csrs.csrname = csr_read(csrname);   \
  csr_write(csrname, tmp);

  LOCAL_SWAP_CSR(sstatus);
  // These only exist with N extension.
  //LOCAL_SWAP_CSR(sedeleg);
  //LOCAL_SWAP_CSR(sideleg);
  LOCAL_SWAP_CSR(sie);
  LOCAL_SWAP_CSR(stvec);
  LOCAL_SWAP_CSR(scounteren);
  LOCAL_SWAP_CSR(sscratch);
  LOCAL_SWAP_CSR(sepc);
  LOCAL_SWAP_CSR(scause);
  LOCAL_SWAP_CSR(stval);
  LOCAL_SWAP_CSR(sip);
  LOCAL_SWAP_CSR(satp);

#undef LOCAL_SWAP_CSR
}

void swap_prev_mepc(struct thread_state* thread, struct sbi_trap_regs* regs, uintptr_t current_mepc)
{
  uintptr_t tmp = thread->prev_mepc;
  thread->prev_mepc = current_mepc;
  regs->mepc = tmp;
}


void clean_state(struct thread_state *state)
{
    int i;
    uintptr_t *prev;

    prev = (uintptr_t *)&state->prev_state;
#ifdef KEYSTONE_K3_PMP_N_REG
    state->enclave_timer_deadline = ~(u64)0;
#ifdef KEYSTONE_QEMU_EPM_POOL
    for (i = 0; i < 32; i++) {
	state->fp[i] = 0;
    }
    state->fcsr = 0;
#endif
#endif
    for (i = 1; i < 32; i++) {
	prev[i] = 0;
    }
    state->prev_mpp = -1;
    clean_smode_csrs(state);
}

void clean_smode_csrs(struct thread_state* state){

  state->prev_csrs.sstatus = 0;

  // We can't read these or set these from M-mode?
  state->prev_csrs.sedeleg = 0;
  state->prev_csrs.sideleg = 0;

  state->prev_csrs.sie = 0;
  state->prev_csrs.stvec = 0;
  // For now we take whatever the OS was doing
  state->prev_csrs.scounteren = csr_read(scounteren);
  state->prev_csrs.sscratch = 0;
  state->prev_csrs.sepc = 0;
  state->prev_csrs.scause = 0;
  state->prev_csrs.stval = 0;
  state->prev_csrs.sip = 0;
  state->prev_csrs.satp = 0;

}
