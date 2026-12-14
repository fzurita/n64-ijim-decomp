/* ==================================================================
 * [pw509] pw509_math_scalar_util_3_canarylog — LOG-AND-CONTINUE
 * TRANSCRIPTION of the ROM's own lifted math_scalar_util_3 body.
 * GENERATOR: gen_pw509_scalar3_body.py (canaryLogContinuePW509 lane
 *   scripts dir; the directory path literal is deliberately NOT spelled
 *   with its lane-suffix inside src/ -- CAPPROV-UNKNOWN-CAPTURE-ROOT law,
 *   goldDepthYZ / lx506 precedent.  Full provenance:
 *   docs/canaryLogContinuePW509_impl_2026-11-27.md)
 * SOURCE   : gen/recomp/ijim_game.c lines 491875..492405
 * SOURCE SHA256: 1439d60d941fc10eb6c28013325de124be364828debe26f113731fcdff11eb07
 * CANARY STATEMENTS CONVERTED: 126 (NAN_CHECK(x)==assert(x==x) -> PW509_REC(x)==non-fatal record of x!=x)
 * TRANSFORMS: (1) NAN_CHECK(x) -> PW509_REC(x)  (2) rename signature.
 * NOTHING ELSE.  Every op, operand order, store, cache op and
 * ijim_cpu_block_charge is the corpus's own text, verbatim.  The
 * recording macro (defined in main.c) evaluates the operand ONCE and,
 * iff NaN, records the stringified expression + bits and CONTINUES.
 * RUNTIME-GATED by getenv("IJIM_PW509_CANARYLOG") in the
 * --wrap=math_scalar_util_3 seam; DEFAULT OFF => this body is never called.
 * DECLARED NOT SHIPPABLE AS DEFAULT pending owner ruling on item #4.
 * ================================================================== */
static __attribute__((noinline)) void pw509_math_scalar_util_3_canarylog(uint8_t* rdram, recomp_context* ctx) {
    ijim_cpu_block_charge(135u, 0x40021D2Cu); /*[ax237-blkchg math_scalar_util_3]*/
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x40021D2C: addiu       $sp, $sp, -0x10
    ctx->r29 = ADD32(ctx->r29, -0X10);
    // 0x40021D30: swc1        $f20, 0x0($sp)
    ijim_exec_st32((ctx->r29) + (0X0), (ctx->f20.u32l)); /*[tj16-st32]*/
    // 0x40021D34: swc1        $f22, 0x4($sp)
    ijim_exec_st32((ctx->r29) + (0X4), (ctx->f22.u32l)); /*[tj16-st32]*/
    // 0x40021D38: swc1        $f24, 0x8($sp)
    ijim_exec_st32((ctx->r29) + (0X8), (ctx->f24.u32l)); /*[tj16-st32]*/
    // 0x40021D3C: swc1        $f26, 0xC($sp)
    ijim_exec_st32((ctx->r29) + (0XC), (ctx->f26.u32l)); /*[tj16-st32]*/
    // 0x40021D40: mfc0        $at, Status
    ctx->r1 = cop0_status_read(ctx);
    // 0x40021D44: lui         $t0, 0x400
    ctx->r8 = S32(0X400 << 16);
    // 0x40021D48: or          $at, $at, $t0
    ctx->r1 = ctx->r1 | ctx->r8;
    // 0x40021D4C: mtc0        $at, Status
    cop0_status_write(ctx, ctx->r1);    // 0x40021D50: nop

    // 0x40021D54: nop

    // 0x40021D58: lwc1        $f0, 0x0($a0)
    ctx->f0.u32l = MEM_W(ctx->r4, 0X0);
    // 0x40021D5C: lwc1        $f1, 0x4($a0)
    IJIM_F32_VIEW(ctx, 1) = MEM_W(ctx->r4, 0X4);
    // 0x40021D60: lwc1        $f2, 0x8($a0)
    ctx->f2.u32l = MEM_W(ctx->r4, 0X8);
    // 0x40021D64: lwc1        $f3, 0xC($a0)
    IJIM_F32_VIEW(ctx, 3) = MEM_W(ctx->r4, 0XC);
    // 0x40021D68: lwc1        $f4, 0x10($a0)
    ctx->f4.u32l = MEM_W(ctx->r4, 0X10);
    // 0x40021D6C: lwc1        $f5, 0x14($a0)
    IJIM_F32_VIEW(ctx, 5) = MEM_W(ctx->r4, 0X14);
    // 0x40021D70: lwc1        $f6, 0x18($a0)
    ctx->f6.u32l = MEM_W(ctx->r4, 0X18);
    // 0x40021D74: lwc1        $f7, 0x1C($a0)
    IJIM_F32_VIEW(ctx, 7) = MEM_W(ctx->r4, 0X1C);
    // 0x40021D78: lwc1        $f8, 0x20($a0)
    ctx->f8.u32l = MEM_W(ctx->r4, 0X20);
    // 0x40021D7C: lwc1        $f18, 0x24($a0)
    ctx->f18.u32l = MEM_W(ctx->r4, 0X24);
    // 0x40021D80: lwc1        $f19, 0x28($a0)
    IJIM_F32_VIEW(ctx, 19) = MEM_W(ctx->r4, 0X28);
    // 0x40021D84: lwc1        $f20, 0x2C($a0)
    ctx->f20.u32l = MEM_W(ctx->r4, 0X2C);
    // 0x40021D88: lwc1        $f9, 0x0($a1)
    IJIM_F32_VIEW(ctx, 9) = MEM_W(ctx->r5, 0X0);
    // 0x40021D8C: lwc1        $f10, 0x4($a1)
    ctx->f10.u32l = MEM_W(ctx->r5, 0X4);
    // 0x40021D90: lwc1        $f11, 0x8($a1)
    IJIM_F32_VIEW(ctx, 11) = MEM_W(ctx->r5, 0X8);
    // 0x40021D94: lwc1        $f12, 0xC($a1)
    ctx->f12.u32l = MEM_W(ctx->r5, 0XC);
    // 0x40021D98: lwc1        $f13, 0x10($a1)
    IJIM_F32_VIEW(ctx, 13) = MEM_W(ctx->r5, 0X10);
    // 0x40021D9C: lwc1        $f14, 0x14($a1)
    ctx->f14.u32l = MEM_W(ctx->r5, 0X14);
    // 0x40021DA0: lwc1        $f15, 0x18($a1)
    IJIM_F32_VIEW(ctx, 15) = MEM_W(ctx->r5, 0X18);
    // 0x40021DA4: lwc1        $f16, 0x1C($a1)
    ctx->f16.u32l = MEM_W(ctx->r5, 0X1C);
    // 0x40021DA8: lwc1        $f17, 0x20($a1)
    IJIM_F32_VIEW(ctx, 17) = MEM_W(ctx->r5, 0X20);
    // 0x40021DAC: lwc1        $f21, 0x24($a1)
    IJIM_F32_VIEW(ctx, 21) = MEM_W(ctx->r5, 0X24);
    // 0x40021DB0: lwc1        $f22, 0x28($a1)
    ctx->f22.u32l = MEM_W(ctx->r5, 0X28);
    // 0x40021DB4: lwc1        $f23, 0x2C($a1)
    IJIM_F32_VIEW(ctx, 23) = MEM_W(ctx->r5, 0X2C);
    // 0x40021DB8: mul.s       $f24, $f0, $f9
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 9);
    PW509_REC(ctx->f0.fl); PW509_REC(ctx->f9.fl); 
    ctx->f24.fl = MUL_S(ctx->f0.fl, ctx->f9.fl);
    // 0x40021DBC: nop

    // 0x40021DC0: mul.s       $f25, $f1, $f12
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 1);
    CHECK_FR(ctx, 12);
    PW509_REC(ctx->f1.fl); PW509_REC(ctx->f12.fl); 
    ctx->f25.fl = MUL_S(ctx->f1.fl, ctx->f12.fl);
    // 0x40021DC4: nop

    // 0x40021DC8: mul.s       $f26, $f2, $f15
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 15);
    PW509_REC(ctx->f2.fl); PW509_REC(ctx->f15.fl); 
    ctx->f26.fl = MUL_S(ctx->f2.fl, ctx->f15.fl);
    // 0x40021DCC: add.s       $f24, $f24, $f25
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 25);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f25.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f25.fl;
    // 0x40021DD0: add.s       $f24, $f24, $f26
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 26);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f26.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f26.fl;
    // 0x40021DD4: mul.s       $f25, $f0, $f10
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 10);
    PW509_REC(ctx->f0.fl); PW509_REC(ctx->f10.fl); 
    ctx->f25.fl = MUL_S(ctx->f0.fl, ctx->f10.fl);
    // 0x40021DD8: swc1        $f24, 0x0($a2)
    ijim_exec_st32((ctx->r6) + (0X0), (ctx->f24.u32l)); /*[tj16-st32]*/
    // 0x40021DDC: mul.s       $f26, $f1, $f13
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 1);
    CHECK_FR(ctx, 13);
    PW509_REC(ctx->f1.fl); PW509_REC(ctx->f13.fl); 
    ctx->f26.fl = MUL_S(ctx->f1.fl, ctx->f13.fl);
    // 0x40021DE0: nop

    // 0x40021DE4: mul.s       $f27, $f2, $f16
    CHECK_FR(ctx, 27);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 16);
    PW509_REC(ctx->f2.fl); PW509_REC(ctx->f16.fl); 
    ctx->f27.fl = MUL_S(ctx->f2.fl, ctx->f16.fl);
    // 0x40021DE8: add.s       $f25, $f25, $f26
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 26);
    PW509_REC(ctx->f25.fl); PW509_REC(ctx->f26.fl); 
    ctx->f25.fl = ctx->f25.fl + ctx->f26.fl;
    // 0x40021DEC: add.s       $f25, $f25, $f27
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 27);
    PW509_REC(ctx->f25.fl); PW509_REC(ctx->f27.fl); 
    ctx->f25.fl = ctx->f25.fl + ctx->f27.fl;
    // 0x40021DF0: mul.s       $f24, $f0, $f11
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 11);
    PW509_REC(ctx->f0.fl); PW509_REC(ctx->f11.fl); 
    ctx->f24.fl = MUL_S(ctx->f0.fl, ctx->f11.fl);
    // 0x40021DF4: swc1        $f25, 0x4($a2)
    ijim_exec_st32((ctx->r6) + (0X4), (IJIM_F32_VIEW(ctx, 25))); /*[tj16-st32]*/
    // 0x40021DF8: mul.s       $f25, $f1, $f14
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 1);
    CHECK_FR(ctx, 14);
    PW509_REC(ctx->f1.fl); PW509_REC(ctx->f14.fl); 
    ctx->f25.fl = MUL_S(ctx->f1.fl, ctx->f14.fl);
    // 0x40021DFC: nop

    // 0x40021E00: mul.s       $f26, $f2, $f17
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 17);
    PW509_REC(ctx->f2.fl); PW509_REC(ctx->f17.fl); 
    ctx->f26.fl = MUL_S(ctx->f2.fl, ctx->f17.fl);
    // 0x40021E04: add.s       $f24, $f24, $f25
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 25);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f25.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f25.fl;
    // 0x40021E08: add.s       $f24, $f24, $f26
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 26);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f26.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f26.fl;
    // 0x40021E0C: swc1        $f24, 0x8($a2)
    ijim_exec_st32((ctx->r6) + (0X8), (ctx->f24.u32l)); /*[tj16-st32]*/
    // 0x40021E10: mul.s       $f24, $f3, $f9
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 3);
    CHECK_FR(ctx, 9);
    PW509_REC(ctx->f3.fl); PW509_REC(ctx->f9.fl); 
    ctx->f24.fl = MUL_S(ctx->f3.fl, ctx->f9.fl);
    // 0x40021E14: nop

    // 0x40021E18: mul.s       $f25, $f4, $f12
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 12);
    PW509_REC(ctx->f4.fl); PW509_REC(ctx->f12.fl); 
    ctx->f25.fl = MUL_S(ctx->f4.fl, ctx->f12.fl);
    // 0x40021E1C: nop

    // 0x40021E20: mul.s       $f26, $f5, $f15
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 5);
    CHECK_FR(ctx, 15);
    PW509_REC(ctx->f5.fl); PW509_REC(ctx->f15.fl); 
    ctx->f26.fl = MUL_S(ctx->f5.fl, ctx->f15.fl);
    // 0x40021E24: add.s       $f24, $f24, $f25
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 25);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f25.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f25.fl;
    // 0x40021E28: add.s       $f24, $f24, $f26
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 26);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f26.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f26.fl;
    // 0x40021E2C: mul.s       $f25, $f3, $f10
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 3);
    CHECK_FR(ctx, 10);
    PW509_REC(ctx->f3.fl); PW509_REC(ctx->f10.fl); 
    ctx->f25.fl = MUL_S(ctx->f3.fl, ctx->f10.fl);
    // 0x40021E30: swc1        $f24, 0xC($a2)
    ijim_exec_st32((ctx->r6) + (0XC), (ctx->f24.u32l)); /*[tj16-st32]*/
    // 0x40021E34: mul.s       $f26, $f4, $f13
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 13);
    PW509_REC(ctx->f4.fl); PW509_REC(ctx->f13.fl); 
    ctx->f26.fl = MUL_S(ctx->f4.fl, ctx->f13.fl);
    // 0x40021E38: nop

    // 0x40021E3C: mul.s       $f27, $f5, $f16
    CHECK_FR(ctx, 27);
    CHECK_FR(ctx, 5);
    CHECK_FR(ctx, 16);
    PW509_REC(ctx->f5.fl); PW509_REC(ctx->f16.fl); 
    ctx->f27.fl = MUL_S(ctx->f5.fl, ctx->f16.fl);
    // 0x40021E40: add.s       $f25, $f25, $f26
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 26);
    PW509_REC(ctx->f25.fl); PW509_REC(ctx->f26.fl); 
    ctx->f25.fl = ctx->f25.fl + ctx->f26.fl;
    // 0x40021E44: add.s       $f25, $f25, $f27
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 27);
    PW509_REC(ctx->f25.fl); PW509_REC(ctx->f27.fl); 
    ctx->f25.fl = ctx->f25.fl + ctx->f27.fl;
    // 0x40021E48: mul.s       $f24, $f3, $f11
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 3);
    CHECK_FR(ctx, 11);
    PW509_REC(ctx->f3.fl); PW509_REC(ctx->f11.fl); 
    ctx->f24.fl = MUL_S(ctx->f3.fl, ctx->f11.fl);
    // 0x40021E4C: swc1        $f25, 0x10($a2)
    ijim_exec_st32((ctx->r6) + (0X10), (IJIM_F32_VIEW(ctx, 25))); /*[tj16-st32]*/
    // 0x40021E50: mul.s       $f25, $f4, $f14
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 14);
    PW509_REC(ctx->f4.fl); PW509_REC(ctx->f14.fl); 
    ctx->f25.fl = MUL_S(ctx->f4.fl, ctx->f14.fl);
    // 0x40021E54: nop

    // 0x40021E58: mul.s       $f26, $f5, $f17
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 5);
    CHECK_FR(ctx, 17);
    PW509_REC(ctx->f5.fl); PW509_REC(ctx->f17.fl); 
    ctx->f26.fl = MUL_S(ctx->f5.fl, ctx->f17.fl);
    // 0x40021E5C: add.s       $f24, $f24, $f25
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 25);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f25.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f25.fl;
    // 0x40021E60: add.s       $f24, $f24, $f26
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 26);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f26.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f26.fl;
    // 0x40021E64: swc1        $f24, 0x14($a2)
    ijim_exec_st32((ctx->r6) + (0X14), (ctx->f24.u32l)); /*[tj16-st32]*/
    // 0x40021E68: mul.s       $f24, $f6, $f9
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 9);
    PW509_REC(ctx->f6.fl); PW509_REC(ctx->f9.fl); 
    ctx->f24.fl = MUL_S(ctx->f6.fl, ctx->f9.fl);
    // 0x40021E6C: nop

    // 0x40021E70: mul.s       $f25, $f7, $f12
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 7);
    CHECK_FR(ctx, 12);
    PW509_REC(ctx->f7.fl); PW509_REC(ctx->f12.fl); 
    ctx->f25.fl = MUL_S(ctx->f7.fl, ctx->f12.fl);
    // 0x40021E74: nop

    // 0x40021E78: mul.s       $f26, $f8, $f15
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 15);
    PW509_REC(ctx->f8.fl); PW509_REC(ctx->f15.fl); 
    ctx->f26.fl = MUL_S(ctx->f8.fl, ctx->f15.fl);
    // 0x40021E7C: add.s       $f24, $f24, $f25
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 25);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f25.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f25.fl;
    // 0x40021E80: add.s       $f24, $f24, $f26
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 26);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f26.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f26.fl;
    // 0x40021E84: mul.s       $f25, $f6, $f10
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 10);
    PW509_REC(ctx->f6.fl); PW509_REC(ctx->f10.fl); 
    ctx->f25.fl = MUL_S(ctx->f6.fl, ctx->f10.fl);
    // 0x40021E88: swc1        $f24, 0x18($a2)
    ijim_exec_st32((ctx->r6) + (0X18), (ctx->f24.u32l)); /*[tj16-st32]*/
    // 0x40021E8C: mul.s       $f26, $f7, $f13
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 7);
    CHECK_FR(ctx, 13);
    PW509_REC(ctx->f7.fl); PW509_REC(ctx->f13.fl); 
    ctx->f26.fl = MUL_S(ctx->f7.fl, ctx->f13.fl);
    // 0x40021E90: nop

    // 0x40021E94: mul.s       $f27, $f8, $f16
    CHECK_FR(ctx, 27);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 16);
    PW509_REC(ctx->f8.fl); PW509_REC(ctx->f16.fl); 
    ctx->f27.fl = MUL_S(ctx->f8.fl, ctx->f16.fl);
    // 0x40021E98: add.s       $f25, $f25, $f26
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 26);
    PW509_REC(ctx->f25.fl); PW509_REC(ctx->f26.fl); 
    ctx->f25.fl = ctx->f25.fl + ctx->f26.fl;
    // 0x40021E9C: add.s       $f25, $f25, $f27
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 27);
    PW509_REC(ctx->f25.fl); PW509_REC(ctx->f27.fl); 
    ctx->f25.fl = ctx->f25.fl + ctx->f27.fl;
    // 0x40021EA0: mul.s       $f24, $f6, $f11
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 11);
    PW509_REC(ctx->f6.fl); PW509_REC(ctx->f11.fl); 
    ctx->f24.fl = MUL_S(ctx->f6.fl, ctx->f11.fl);
    // 0x40021EA4: swc1        $f25, 0x1C($a2)
    ijim_exec_st32((ctx->r6) + (0X1C), (IJIM_F32_VIEW(ctx, 25))); /*[tj16-st32]*/
    // 0x40021EA8: mul.s       $f25, $f7, $f14
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 7);
    CHECK_FR(ctx, 14);
    PW509_REC(ctx->f7.fl); PW509_REC(ctx->f14.fl); 
    ctx->f25.fl = MUL_S(ctx->f7.fl, ctx->f14.fl);
    // 0x40021EAC: nop

    // 0x40021EB0: mul.s       $f26, $f8, $f17
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 17);
    PW509_REC(ctx->f8.fl); PW509_REC(ctx->f17.fl); 
    ctx->f26.fl = MUL_S(ctx->f8.fl, ctx->f17.fl);
    // 0x40021EB4: add.s       $f24, $f24, $f25
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 25);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f25.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f25.fl;
    // 0x40021EB8: add.s       $f24, $f24, $f26
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 26);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f26.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f26.fl;
    // 0x40021EBC: swc1        $f24, 0x20($a2)
    ijim_exec_st32((ctx->r6) + (0X20), (ctx->f24.u32l)); /*[tj16-st32]*/
    // 0x40021EC0: mul.s       $f24, $f0, $f21
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 21);
    PW509_REC(ctx->f0.fl); PW509_REC(ctx->f21.fl); 
    ctx->f24.fl = MUL_S(ctx->f0.fl, ctx->f21.fl);
    // 0x40021EC4: nop

    // 0x40021EC8: mul.s       $f25, $f1, $f22
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 1);
    CHECK_FR(ctx, 22);
    PW509_REC(ctx->f1.fl); PW509_REC(ctx->f22.fl); 
    ctx->f25.fl = MUL_S(ctx->f1.fl, ctx->f22.fl);
    // 0x40021ECC: nop

    // 0x40021ED0: mul.s       $f26, $f2, $f23
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 23);
    PW509_REC(ctx->f2.fl); PW509_REC(ctx->f23.fl); 
    ctx->f26.fl = MUL_S(ctx->f2.fl, ctx->f23.fl);
    // 0x40021ED4: add.s       $f24, $f24, $f25
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 25);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f25.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f25.fl;
    // 0x40021ED8: add.s       $f24, $f24, $f26
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 26);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f26.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f26.fl;
    // 0x40021EDC: add.s       $f24, $f24, $f18
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 18);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f18.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f18.fl;
    // 0x40021EE0: mul.s       $f25, $f3, $f21
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 3);
    CHECK_FR(ctx, 21);
    PW509_REC(ctx->f3.fl); PW509_REC(ctx->f21.fl); 
    ctx->f25.fl = MUL_S(ctx->f3.fl, ctx->f21.fl);
    // 0x40021EE4: swc1        $f24, 0x24($a2)
    ijim_exec_st32((ctx->r6) + (0X24), (ctx->f24.u32l)); /*[tj16-st32]*/
    // 0x40021EE8: mul.s       $f26, $f4, $f22
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 22);
    PW509_REC(ctx->f4.fl); PW509_REC(ctx->f22.fl); 
    ctx->f26.fl = MUL_S(ctx->f4.fl, ctx->f22.fl);
    // 0x40021EEC: nop

    // 0x40021EF0: mul.s       $f27, $f5, $f23
    CHECK_FR(ctx, 27);
    CHECK_FR(ctx, 5);
    CHECK_FR(ctx, 23);
    PW509_REC(ctx->f5.fl); PW509_REC(ctx->f23.fl); 
    ctx->f27.fl = MUL_S(ctx->f5.fl, ctx->f23.fl);
    // 0x40021EF4: add.s       $f25, $f25, $f26
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 26);
    PW509_REC(ctx->f25.fl); PW509_REC(ctx->f26.fl); 
    ctx->f25.fl = ctx->f25.fl + ctx->f26.fl;
    // 0x40021EF8: add.s       $f25, $f25, $f27
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 27);
    PW509_REC(ctx->f25.fl); PW509_REC(ctx->f27.fl); 
    ctx->f25.fl = ctx->f25.fl + ctx->f27.fl;
    // 0x40021EFC: add.s       $f25, $f25, $f19
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 19);
    PW509_REC(ctx->f25.fl); PW509_REC(ctx->f19.fl); 
    ctx->f25.fl = ctx->f25.fl + ctx->f19.fl;
    // 0x40021F00: mul.s       $f24, $f6, $f21
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 21);
    PW509_REC(ctx->f6.fl); PW509_REC(ctx->f21.fl); 
    ctx->f24.fl = MUL_S(ctx->f6.fl, ctx->f21.fl);
    // 0x40021F04: swc1        $f25, 0x28($a2)
    ijim_exec_st32((ctx->r6) + (0X28), (IJIM_F32_VIEW(ctx, 25))); /*[tj16-st32]*/
    // 0x40021F08: mul.s       $f25, $f7, $f22
    CHECK_FR(ctx, 25);
    CHECK_FR(ctx, 7);
    CHECK_FR(ctx, 22);
    PW509_REC(ctx->f7.fl); PW509_REC(ctx->f22.fl); 
    ctx->f25.fl = MUL_S(ctx->f7.fl, ctx->f22.fl);
    // 0x40021F0C: nop

    // 0x40021F10: mul.s       $f26, $f8, $f23
    CHECK_FR(ctx, 26);
    CHECK_FR(ctx, 8);
    CHECK_FR(ctx, 23);
    PW509_REC(ctx->f8.fl); PW509_REC(ctx->f23.fl); 
    ctx->f26.fl = MUL_S(ctx->f8.fl, ctx->f23.fl);
    // 0x40021F14: add.s       $f24, $f24, $f25
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 25);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f25.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f25.fl;
    // 0x40021F18: add.s       $f24, $f24, $f26
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 26);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f26.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f26.fl;
    // 0x40021F1C: add.s       $f24, $f24, $f20
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 24);
    CHECK_FR(ctx, 20);
    PW509_REC(ctx->f24.fl); PW509_REC(ctx->f20.fl); 
    ctx->f24.fl = ctx->f24.fl + ctx->f20.fl;
    // 0x40021F20: swc1        $f24, 0x2C($a2)
    ijim_exec_st32((ctx->r6) + (0X2C), (ctx->f24.u32l)); /*[tj16-st32]*/
    // 0x40021F24: nor         $t0, $t0, $t0
    ctx->r8 = ~(ctx->r8 | ctx->r8);
    // 0x40021F28: and         $at, $at, $t0
    ctx->r1 = ctx->r1 & ctx->r8;
    // 0x40021F2C: mtc0        $at, Status
    cop0_status_write(ctx, ctx->r1);    // 0x40021F30: nop

    // 0x40021F34: nop

    // 0x40021F38: lwc1        $f20, 0x0($sp)
    ctx->f20.u32l = MEM_W(ctx->r29, 0X0);
    // 0x40021F3C: lwc1        $f22, 0x4($sp)
    ctx->f22.u32l = MEM_W(ctx->r29, 0X4);
    // 0x40021F40: lwc1        $f24, 0x8($sp)
    ctx->f24.u32l = MEM_W(ctx->r29, 0X8);
    // 0x40021F44: lwc1        $f26, 0xC($sp)
    ctx->f26.u32l = MEM_W(ctx->r29, 0XC);
    // 0x40021F48: jr          $ra
    // 0x40021F4C: addiu       $sp, $sp, 0x10
    ctx->r29 = ADD32(ctx->r29, 0X10);
    return;
    // 0x40021F4C: addiu       $sp, $sp, 0x10
    ctx->r29 = ADD32(ctx->r29, 0X10);
;}
