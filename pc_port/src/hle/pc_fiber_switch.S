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
 * [pcWinDeploy] Windows x64 variant: args arrive in rcx(from)/rdx(to).
 * MS x64 ABI callee-saved set includes rdi/rsi and xmm6..xmm15, and NT
 * checks TEB StackBase (%gs:0x08) / StackLimit (%gs:0x10) on stack probes
 * and API calls. Layout (uint64_t[32] = 256 bytes):
 *   0..79:   rbx, rbp, rdi, rsi, r12, r13, r14, r15, rsp, rip (10 x 8B)
 *   80..95:  TEB StackBase (%gs:0x08), TEB StackLimit (%gs:0x10) (2 x 8B)
 *   96..255: xmm6..xmm15 (10 x 16B) */
#ifdef _WIN32
.text

.globl pc_fiber_switch
pc_fiber_switch:
    movq %rbx,   0(%rcx)
    movq %rbp,   8(%rcx)
    movq %rdi,  16(%rcx)
    movq %rsi,  24(%rcx)
    movq %r12,  32(%rcx)
    movq %r13,  40(%rcx)
    movq %r14,  48(%rcx)
    movq %r15,  56(%rcx)
    movq %rsp,  64(%rcx)
    leaq .Lfiber_resume(%rip), %rax
    movq %rax,  72(%rcx)
    movq %gs:0x08, %rax
    movq %rax,  80(%rcx)
    movq %gs:0x10, %rax
    movq %rax,  88(%rcx)
    movdqu %xmm6,   96(%rcx)
    movdqu %xmm7,  112(%rcx)
    movdqu %xmm8,  128(%rcx)
    movdqu %xmm9,  144(%rcx)
    movdqu %xmm10, 160(%rcx)
    movdqu %xmm11, 176(%rcx)
    movdqu %xmm12, 192(%rcx)
    movdqu %xmm13, 208(%rcx)
    movdqu %xmm14, 224(%rcx)
    movdqu %xmm15, 240(%rcx)

    movq   0(%rdx), %rbx
    movq   8(%rdx), %rbp
    movq  16(%rdx), %rdi
    movq  24(%rdx), %rsi
    movq  32(%rdx), %r12
    movq  40(%rdx), %r13
    movq  48(%rdx), %r14
    movq  56(%rdx), %r15
    movq  80(%rdx), %rax
    movq  %rax, %gs:0x08
    movq  88(%rdx), %rax
    movq  %rax, %gs:0x10
    movdqu  96(%rdx), %xmm6
    movdqu 112(%rdx), %xmm7
    movdqu 128(%rdx), %xmm8
    movdqu 144(%rdx), %xmm9
    movdqu 160(%rdx), %xmm10
    movdqu 176(%rdx), %xmm11
    movdqu 192(%rdx), %xmm12
    movdqu 208(%rdx), %xmm13
    movdqu 224(%rdx), %xmm14
    movdqu 240(%rdx), %xmm15
    movq  64(%rdx), %rsp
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
     * Windows args: %rcx = fn, %rdx = sp_top inside a 4 MiB aligned low-stack
     * slot [slot_base, slot_base + 0x400000). Update TEB StackBase/StackLimit
     * around the call so NT API / __chkstk probes stay valid. */
    pushq %rbx
    pushq %rbp
    pushq %r12
    pushq %r13
    movq %rsp, %rbp
    movq %gs:0x08, %r12
    movq %gs:0x10, %r13
    movq %rdx, %rax
    andq $-4194304, %rax         /* slot_base = sp_top & ~0x3FFFFF */
    leaq 0x400000(%rax), %rbx    /* StackBase = slot_base + 4 MiB */
    leaq 0x1000(%rax), %rax      /* StackLimit = slot_base + 4 KiB guard */
    movq %rbx, %gs:0x08
    movq %rax, %gs:0x10
    movq %rdx, %rsp
    subq $32, %rsp
    call *%rcx
    movq %r12, %gs:0x08
    movq %r13, %gs:0x10
    movq %rbp, %rsp
    popq %r13
    popq %r12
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
