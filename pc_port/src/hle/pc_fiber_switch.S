/* pc_fiber_switch.S — 16-instruction x86-64 SysV ABI cooperative fiber switch.
 *
 * All guest threads in virtual discrete-event mode execute cooperatively on one
 * host OS thread (strictly one guest thread owns the token at any instant, just
 * like the single R4300i CPU). Each guest fiber runs on its own <2 GiB mmap'd
 * stack in [0x20000000, 0x30000000), eliminating kernel futex/pthread context
 * switches (~22 us -> ~4 ns per switch).
 *
 * Context layout (pc_fiber_ctx_t = uint64_t[8]):
 *   0: rbx   8: rbp  16: r12  24: r13
 *   32: r14  40: r15  48: rsp  56: rip
 *
 * [pcWinDeploy] Windows x64 variant: args arrive in rcx(from)/rdx(to) and
 * the callee-saved set additionally includes rdi/rsi, so the WIN32 ctx is
 * 10 slots: rbx,rbp,rdi,rsi,r12,r13,r14,r15,rsp,rip. The trampoline and
 * run-on-stack helpers reserve the 32-byte Windows shadow space before
 * their calls (rsp stays 16B aligned entering the call, so the callee
 * sees the ABI-standard rsp%16==8). Semantics otherwise identical.
 */
#ifdef _WIN32
.text

.globl pc_fiber_switch
pc_fiber_switch:
    movq %rbx,  0(%rcx)
    movq %rbp,  8(%rcx)
    movq %rdi, 16(%rcx)
    movq %rsi, 24(%rcx)
    movq %r12, 32(%rcx)
    movq %r13, 40(%rcx)
    movq %r14, 48(%rcx)
    movq %r15, 56(%rcx)
    movq %rsp, 64(%rcx)
    leaq .Lfiber_resume(%rip), %rax
    movq %rax, 72(%rcx)

    movq  0(%rdx), %rbx
    movq  8(%rdx), %rbp
    movq 16(%rdx), %rdi
    movq 24(%rdx), %rsi
    movq 32(%rdx), %r12
    movq 40(%rdx), %r13
    movq 48(%rdx), %r14
    movq 56(%rdx), %r15
    movq 64(%rdx), %rsp
    jmpq *72(%rdx)
.Lfiber_resume:
    ret

.globl pc_fiber_trampoline_asm
pc_fiber_trampoline_asm:
    /* Entered via jmpq from pc_fiber_switch with %rsp 16-byte aligned and
     * %r12 = reg_t *r. Windows: first arg goes in %rcx; reserve the
     * 32-byte shadow space so %rsp is 16B aligned at the call. */
    movq %r12, %rcx
    subq $32, %rsp
    call pc_fiber_entry_c
    ud2

.globl pc_fiber_run_on_stack_asm
pc_fiber_run_on_stack_asm:
    /* void pc_fiber_run_on_stack_asm(void (*fn)(void), void *sp_top_16aligned)
     * Windows args: %rcx = fn, %rdx = sp_top. Entry rsp%16==8. */
    pushq %rbx
    pushq %rbp
    movq %rsp, %rbp
    movq %rdx, %rsp
    subq $32, %rsp
    call *%rcx
    movq %rbp, %rsp
    popq %rbp
    popq %rbx
    ret

#else
.text

.globl pc_fiber_switch
.type pc_fiber_switch, @function
.p2align 4
pc_fiber_switch:
    movq %rbx,  0(%rdi)
    movq %rbp,  8(%rdi)
    movq %r12, 16(%rdi)
    movq %r13, 24(%rdi)
    movq %r14, 32(%rdi)
    movq %r15, 40(%rdi)
    movq %rsp, 48(%rdi)
    leaq .Lfiber_resume(%rip), %rax
    movq %rax, 56(%rdi)

    movq  0(%rsi), %rbx
    movq  8(%rsi), %rbp
    movq 16(%rsi), %r12
    movq 24(%rsi), %r13
    movq 32(%rsi), %r14
    movq 40(%rsi), %r15
    movq 48(%rsi), %rsp
    jmpq *56(%rsi)
.Lfiber_resume:
    ret
.size pc_fiber_switch, .-pc_fiber_switch

.globl pc_fiber_trampoline_asm
.type pc_fiber_trampoline_asm, @function
.p2align 4
pc_fiber_trampoline_asm:
    /* Entered via jmpq from pc_fiber_switch with %rsp 16-byte aligned and
     * %r12 = reg_t *r. The call pushes 8 bytes, so pc_fiber_entry_c enters
     * with %rsp % 16 == 8 per SysV x86-64 ABI. */
    movq %r12, %rdi
    call pc_fiber_entry_c
    ud2
.size pc_fiber_trampoline_asm, .-pc_fiber_trampoline_asm

.globl pc_fiber_run_on_stack_asm
.type pc_fiber_run_on_stack_asm, @function
.p2align 4
pc_fiber_run_on_stack_asm:
    /* void pc_fiber_run_on_stack_asm(void (*fn)(void), void *sp_top_16aligned) */
    pushq %rbx
    movq %rsp, %rbx
    movq %rsi, %rsp
    call *%rdi
    movq %rbx, %rsp
    popq %rbx
    ret
.size pc_fiber_run_on_stack_asm, .-pc_fiber_run_on_stack_asm

.section .note.GNU-stack,"",@progbits
#endif
