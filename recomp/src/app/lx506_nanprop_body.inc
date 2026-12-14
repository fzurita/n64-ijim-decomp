/* ==================================================================
 * [lx506] lx506_mtx_inverse_3x3_nanprop — VENDOR-FAITHFUL SILENT-NaN
 * TRANSCRIPTION of the ROM's own lifted mtx_inverse_3x3 body.
 * GENERATOR: gen_nanprop_body.py (nanPropagateProbeLX506 lane scripts
 *   dir; the directory path literal is deliberately NOT spelled with
 *   its lane-suffix inside src/ -- CAPPROV-UNKNOWN-CAPTURE-ROOT law,
 *   goldDepthYZ precedent.  Full provenance:
 *   docs/nanPropagateProbeLX506_impl_2026-11-27.md)
 * SOURCE   : gen/recomp/ijim_game.c lines 804818..805309
 * SOURCE SHA256: 1439d60d941fc10eb6c28013325de124be364828debe26f113731fcdff11eb07
 * CANARY STATEMENTS REMOVED: 117 (NAN_CHECK(x) == assert(x == x), side-effect-free)
 * TRANSFORMS: (1) delete NAN_CHECK statements  (2) rename signature.
 * NOTHING ELSE.  Every op, operand order, store, cache op and
 * ijim_cpu_block_charge is the corpus's own text, verbatim.
 * RUNTIME-GATED by getenv("IJIM_LX506_NANPROP") in the KQ502
 * --wrap=mtx_inverse_3x3 seam; DEFAULT OFF => this body is never called.
 * DECLARED NOT SHIPPABLE AS DEFAULT pending owner ruling on item #4.
 * ================================================================== */
static __attribute__((noinline)) void lx506_mtx_inverse_3x3_nanprop(uint8_t* rdram, recomp_context* ctx) {
    ijim_cpu_block_charge(75u, 0x400220FCu); /*[ax237-blkchg mtx_inverse_3x3]*/
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    // 0x400220FC: mfc0        $at, Status
    ctx->r1 = cop0_status_read(ctx);
    // 0x40022100: lui         $t0, 0x400
    ctx->r8 = S32(0X400 << 16);
    // 0x40022104: or          $at, $at, $t0
    ctx->r1 = ctx->r1 | ctx->r8;
    // 0x40022108: mtc0        $at, Status
    cop0_status_write(ctx, ctx->r1);    // 0x4002210C: nop

    // 0x40022110: nop

    // 0x40022114: lwc1        $f4, 0x10($a1)
    ctx->f4.u32l = MEM_W(ctx->r5, 0X10);
    // 0x40022118: lwc1        $f8, 0x20($a1)
    ctx->f8.u32l = MEM_W(ctx->r5, 0X20);
    // 0x4002211C: lwc1        $f5, 0x14($a1)
    IJIM_F32_VIEW(ctx, 5) = MEM_W(ctx->r5, 0X14);
    // 0x40022120: mul.s       $f9, $f4, $f8
    CHECK_FR(ctx, 9);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 8);
    
    ctx->f9.fl = MUL_S(ctx->f4.fl, ctx->f8.fl);
    // 0x40022124: lwc1        $f7, 0x1C($a1)
    IJIM_F32_VIEW(ctx, 7) = MEM_W(ctx->r5, 0X1C);
    // 0x40022128: lwc1        $f3, 0xC($a1)
    IJIM_F32_VIEW(ctx, 3) = MEM_W(ctx->r5, 0XC);
    // 0x4002212C: mul.s       $f19, $f7, $f5
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 7);
    CHECK_FR(ctx, 5);
    
    ctx->f19.fl = MUL_S(ctx->f7.fl, ctx->f5.fl);
    // 0x40022130: sub.s       $f9, $f9, $f19
    CHECK_FR(ctx, 9);
    CHECK_FR(ctx, 9);
    CHECK_FR(ctx, 19);
    
    ctx->f9.fl = ctx->f9.fl - ctx->f19.fl;
    // 0x40022134: mul.s       $f11, $f3, $f7
    CHECK_FR(ctx, 11);
    CHECK_FR(ctx, 3);
    CHECK_FR(ctx, 7);
    
    ctx->f11.fl = MUL_S(ctx->f3.fl, ctx->f7.fl);
    // 0x40022138: lwc1        $f6, 0x18($a1)
    ctx->f6.u32l = MEM_W(ctx->r5, 0X18);
    // 0x4002213C: lwc1        $f0, 0x0($a1)
    ctx->f0.u32l = MEM_W(ctx->r5, 0X0);
    // 0x40022140: mul.s       $f19, $f6, $f4
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 4);
    
    ctx->f19.fl = MUL_S(ctx->f6.fl, ctx->f4.fl);
    // 0x40022144: sub.s       $f11, $f11, $f19
    CHECK_FR(ctx, 11);
    CHECK_FR(ctx, 11);
    CHECK_FR(ctx, 19);
    
    ctx->f11.fl = ctx->f11.fl - ctx->f19.fl;
    // 0x40022148: mul.s       $f10, $f6, $f5
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 5);
    
    ctx->f10.fl = MUL_S(ctx->f6.fl, ctx->f5.fl);
    // 0x4002214C: nop

    // 0x40022150: mul.s       $f19, $f3, $f8
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 3);
    CHECK_FR(ctx, 8);
    
    ctx->f19.fl = MUL_S(ctx->f3.fl, ctx->f8.fl);
    // 0x40022154: sub.s       $f10, $f10, $f19
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 19);
    
    ctx->f10.fl = ctx->f10.fl - ctx->f19.fl;
    // 0x40022158: lwc1        $f1, 0x4($a1)
    IJIM_F32_VIEW(ctx, 1) = MEM_W(ctx->r5, 0X4);
    // 0x4002215C: mul.s       $f19, $f0, $f9
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 9);
    
    ctx->f19.fl = MUL_S(ctx->f0.fl, ctx->f9.fl);
    // 0x40022160: lwc1        $f2, 0x8($a1)
    ctx->f2.u32l = MEM_W(ctx->r5, 0X8);
    // 0x40022164: mul.s       $f21, $f1, $f10
    CHECK_FR(ctx, 21);
    CHECK_FR(ctx, 1);
    CHECK_FR(ctx, 10);
    
    ctx->f21.fl = MUL_S(ctx->f1.fl, ctx->f10.fl);
    // 0x40022168: lui         $at, 0x4002
    ctx->r1 = S32(0X4002 << 16);
    // 0x4002216C: ori         $at, $at, 0x1A80
    ctx->r1 = ctx->r1 | 0X1A80;
    // 0x40022170: lwc1        $f12, 0x0($at)
    ctx->f12.u32l = MEM_W(ctx->r1, 0X0);
    // 0x40022174: add.s       $f19, $f19, $f21
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 21);
    
    ctx->f19.fl = ctx->f19.fl + ctx->f21.fl;
    // 0x40022178: mul.s       $f21, $f2, $f11
    CHECK_FR(ctx, 21);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 11);
    
    ctx->f21.fl = MUL_S(ctx->f2.fl, ctx->f11.fl);
    // 0x4002217C: add.s       $f19, $f19, $f21
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 21);
    
    ctx->f19.fl = ctx->f19.fl + ctx->f21.fl;
    // 0x40022180: div.s       $f12, $f12, $f19
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 19);
    
    ctx->f12.fl = DIV_S(ctx->f12.fl, ctx->f19.fl);
    // 0x40022184: mul.s       $f13, $f12, $f9
    CHECK_FR(ctx, 13);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 9);
    
    ctx->f13.fl = MUL_S(ctx->f12.fl, ctx->f9.fl);
    // 0x40022188: nop

    // 0x4002218C: mul.s       $f14, $f12, $f10
    CHECK_FR(ctx, 14);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 10);
    
    ctx->f14.fl = MUL_S(ctx->f12.fl, ctx->f10.fl);
    // 0x40022190: nop

    // 0x40022194: mul.s       $f16, $f12, $f11
    CHECK_FR(ctx, 16);
    CHECK_FR(ctx, 12);
    CHECK_FR(ctx, 11);
    
    ctx->f16.fl = MUL_S(ctx->f12.fl, ctx->f11.fl);
    // 0x40022198: nop

    // 0x4002219C: mul.s       $f9, $f7, $f2
    CHECK_FR(ctx, 9);
    CHECK_FR(ctx, 7);
    CHECK_FR(ctx, 2);
    
    ctx->f9.fl = MUL_S(ctx->f7.fl, ctx->f2.fl);
    // 0x400221A0: nop

    // 0x400221A4: mul.s       $f19, $f1, $f8
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 1);
    CHECK_FR(ctx, 8);
    
    ctx->f19.fl = MUL_S(ctx->f1.fl, ctx->f8.fl);
    // 0x400221A8: sub.s       $f9, $f9, $f19
    CHECK_FR(ctx, 9);
    CHECK_FR(ctx, 9);
    CHECK_FR(ctx, 19);
    
    ctx->f9.fl = ctx->f9.fl - ctx->f19.fl;
    // 0x400221AC: mul.s       $f9, $f9, $f12
    CHECK_FR(ctx, 9);
    CHECK_FR(ctx, 9);
    CHECK_FR(ctx, 12);
    
    ctx->f9.fl = MUL_S(ctx->f9.fl, ctx->f12.fl);
    // 0x400221B0: nop

    // 0x400221B4: mul.s       $f11, $f0, $f8
    CHECK_FR(ctx, 11);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 8);
    
    ctx->f11.fl = MUL_S(ctx->f0.fl, ctx->f8.fl);
    // 0x400221B8: nop

    // 0x400221BC: mul.s       $f19, $f6, $f2
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 2);
    
    ctx->f19.fl = MUL_S(ctx->f6.fl, ctx->f2.fl);
    // 0x400221C0: sub.s       $f11, $f11, $f19
    CHECK_FR(ctx, 11);
    CHECK_FR(ctx, 11);
    CHECK_FR(ctx, 19);
    
    ctx->f11.fl = ctx->f11.fl - ctx->f19.fl;
    // 0x400221C4: mul.s       $f11, $f11, $f12
    CHECK_FR(ctx, 11);
    CHECK_FR(ctx, 11);
    CHECK_FR(ctx, 12);
    
    ctx->f11.fl = MUL_S(ctx->f11.fl, ctx->f12.fl);
    // 0x400221C8: nop

    // 0x400221CC: mul.s       $f17, $f6, $f1
    CHECK_FR(ctx, 17);
    CHECK_FR(ctx, 6);
    CHECK_FR(ctx, 1);
    
    ctx->f17.fl = MUL_S(ctx->f6.fl, ctx->f1.fl);
    // 0x400221D0: nop

    // 0x400221D4: mul.s       $f19, $f0, $f7
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 7);
    
    ctx->f19.fl = MUL_S(ctx->f0.fl, ctx->f7.fl);
    // 0x400221D8: sub.s       $f17, $f17, $f19
    CHECK_FR(ctx, 17);
    CHECK_FR(ctx, 17);
    CHECK_FR(ctx, 19);
    
    ctx->f17.fl = ctx->f17.fl - ctx->f19.fl;
    // 0x400221DC: mul.s       $f17, $f17, $f12
    CHECK_FR(ctx, 17);
    CHECK_FR(ctx, 17);
    CHECK_FR(ctx, 12);
    
    ctx->f17.fl = MUL_S(ctx->f17.fl, ctx->f12.fl);
    // 0x400221E0: addiu       $t0, $zero, 0xF
    ctx->r8 = ADD32(0, 0XF);
    // 0x400221E4: mul.s       $f10, $f1, $f5
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 1);
    CHECK_FR(ctx, 5);
    
    ctx->f10.fl = MUL_S(ctx->f1.fl, ctx->f5.fl);
    // 0x400221E8: nor         $t0, $t0, $zero
    ctx->r8 = ~(ctx->r8 | 0);
    // 0x400221EC: mul.s       $f19, $f4, $f2
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 2);
    
    ctx->f19.fl = MUL_S(ctx->f4.fl, ctx->f2.fl);
    // 0x400221F0: sub.s       $f10, $f10, $f19
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 19);
    
    ctx->f10.fl = ctx->f10.fl - ctx->f19.fl;
    // 0x400221F4: mul.s       $f10, $f10, $f12
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 10);
    CHECK_FR(ctx, 12);
    
    ctx->f10.fl = MUL_S(ctx->f10.fl, ctx->f12.fl);
    // 0x400221F8: addi        $t1, $a0, 0xF
    ctx->r9 = ADD32(ctx->r4, 0XF);
    // 0x400221FC: mul.s       $f15, $f3, $f2
    CHECK_FR(ctx, 15);
    CHECK_FR(ctx, 3);
    CHECK_FR(ctx, 2);
    
    ctx->f15.fl = MUL_S(ctx->f3.fl, ctx->f2.fl);
    // 0x40022200: and         $t1, $t1, $t0
    ctx->r9 = ctx->r9 & ctx->r8;
    // 0x40022204: mul.s       $f19, $f0, $f5
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 5);
    
    ctx->f19.fl = MUL_S(ctx->f0.fl, ctx->f5.fl);
    // 0x40022208: sub.s       $f15, $f15, $f19
    CHECK_FR(ctx, 15);
    CHECK_FR(ctx, 15);
    CHECK_FR(ctx, 19);
    
    ctx->f15.fl = ctx->f15.fl - ctx->f19.fl;
    // 0x4002220C: mul.s       $f15, $f15, $f12
    CHECK_FR(ctx, 15);
    CHECK_FR(ctx, 15);
    CHECK_FR(ctx, 12);
    
    ctx->f15.fl = MUL_S(ctx->f15.fl, ctx->f12.fl);
    // 0x40022210: cache       0x0D, 0x0($t1)
    recomp_cache_op(ctx, (uint32_t)ADD32(ctx->r9, (int32_t)(int16_t)46080), 13);
    // 0x40022214: mul.s       $f18, $f0, $f4
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 4);
    
    ctx->f18.fl = MUL_S(ctx->f0.fl, ctx->f4.fl);
    // 0x40022218: andi        $t0, $a0, 0xF
    ctx->r8 = ctx->r4 & 0XF;
    // 0x4002221C: mul.s       $f19, $f3, $f1
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 3);
    CHECK_FR(ctx, 1);
    
    ctx->f19.fl = MUL_S(ctx->f3.fl, ctx->f1.fl);
    // 0x40022220: sub.s       $f18, $f18, $f19
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 19);
    
    ctx->f18.fl = ctx->f18.fl - ctx->f19.fl;
    // 0x40022224: mul.s       $f18, $f18, $f12
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 18);
    CHECK_FR(ctx, 12);
    
    ctx->f18.fl = MUL_S(ctx->f18.fl, ctx->f12.fl);
    // 0x40022228: bne         $t0, $zero, L_4002223C
    if (ctx->r8 != 0) {
    ijim_cpu_block_charge(1u, 0x4002222Cu); /*[ax237-blkchg mtx_inverse_3x3]*/
        // 0x4002222C: cache       0x0D, 0x10($t1)
        recomp_cache_op(ctx, (uint32_t)ADD32(ctx->r9, (int32_t)(int16_t)46080), 13);
            goto L_4002223C;
    }
    ijim_cpu_block_charge(4u, 0x4002222Cu); /*[ax237-blkchg mtx_inverse_3x3]*/
    // 0x4002222C: cache       0x0D, 0x10($t1)
    recomp_cache_op(ctx, (uint32_t)ADD32(ctx->r9, (int32_t)(int16_t)46080), 13);
    // 0x40022230: cache       0x0D, 0x20($t1)
    recomp_cache_op(ctx, (uint32_t)ADD32(ctx->r9, (int32_t)(int16_t)46080), 13);
    // 0x40022234: nop

    // 0x40022238: nop

L_4002223C:
    ijim_cpu_block_charge(40u, 0x4002223Cu); /*[ax237-blkchg mtx_inverse_3x3]*/
    // 0x4002223C: swc1        $f13, 0x0($a0)
    ijim_exec_st32((ctx->r4) + (0X0), (IJIM_F32_VIEW(ctx, 13))); /*[tj16-st32]*/
    // 0x40022240: swc1        $f9, 0x4($a0)
    ijim_exec_st32((ctx->r4) + (0X4), (IJIM_F32_VIEW(ctx, 9))); /*[tj16-st32]*/
    // 0x40022244: swc1        $f10, 0x8($a0)
    ijim_exec_st32((ctx->r4) + (0X8), (ctx->f10.u32l)); /*[tj16-st32]*/
    // 0x40022248: swc1        $f14, 0xC($a0)
    ijim_exec_st32((ctx->r4) + (0XC), (ctx->f14.u32l)); /*[tj16-st32]*/
    // 0x4002224C: swc1        $f11, 0x10($a0)
    ijim_exec_st32((ctx->r4) + (0X10), (IJIM_F32_VIEW(ctx, 11))); /*[tj16-st32]*/
    // 0x40022250: swc1        $f15, 0x14($a0)
    ijim_exec_st32((ctx->r4) + (0X14), (IJIM_F32_VIEW(ctx, 15))); /*[tj16-st32]*/
    // 0x40022254: swc1        $f16, 0x18($a0)
    ijim_exec_st32((ctx->r4) + (0X18), (ctx->f16.u32l)); /*[tj16-st32]*/
    // 0x40022258: swc1        $f17, 0x1C($a0)
    ijim_exec_st32((ctx->r4) + (0X1C), (IJIM_F32_VIEW(ctx, 17))); /*[tj16-st32]*/
    // 0x4002225C: swc1        $f18, 0x20($a0)
    ijim_exec_st32((ctx->r4) + (0X20), (ctx->f18.u32l)); /*[tj16-st32]*/
    // 0x40022260: lwc1        $f0, 0x24($a1)
    ctx->f0.u32l = MEM_W(ctx->r5, 0X24);
    // 0x40022264: lwc1        $f1, 0x28($a1)
    IJIM_F32_VIEW(ctx, 1) = MEM_W(ctx->r5, 0X28);
    // 0x40022268: mul.s       $f3, $f0, $f13
    CHECK_FR(ctx, 3);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 13);
    
    ctx->f3.fl = MUL_S(ctx->f0.fl, ctx->f13.fl);
    // 0x4002226C: lwc1        $f2, 0x2C($a1)
    ctx->f2.u32l = MEM_W(ctx->r5, 0X2C);
    // 0x40022270: mul.s       $f19, $f1, $f9
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 1);
    CHECK_FR(ctx, 9);
    
    ctx->f19.fl = MUL_S(ctx->f1.fl, ctx->f9.fl);
    // 0x40022274: add.s       $f3, $f3, $f19
    CHECK_FR(ctx, 3);
    CHECK_FR(ctx, 3);
    CHECK_FR(ctx, 19);
    
    ctx->f3.fl = ctx->f3.fl + ctx->f19.fl;
    // 0x40022278: mul.s       $f19, $f2, $f10
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 10);
    
    ctx->f19.fl = MUL_S(ctx->f2.fl, ctx->f10.fl);
    // 0x4002227C: add.s       $f3, $f3, $f19
    CHECK_FR(ctx, 3);
    CHECK_FR(ctx, 3);
    CHECK_FR(ctx, 19);
    
    ctx->f3.fl = ctx->f3.fl + ctx->f19.fl;
    // 0x40022280: neg.s       $f3, $f3
    CHECK_FR(ctx, 3);
    CHECK_FR(ctx, 3);
    
    ctx->f3.fl = -ctx->f3.fl;
    // 0x40022284: mul.s       $f5, $f0, $f14
    CHECK_FR(ctx, 5);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 14);
    
    ctx->f5.fl = MUL_S(ctx->f0.fl, ctx->f14.fl);
    // 0x40022288: swc1        $f3, 0x24($a0)
    ijim_exec_st32((ctx->r4) + (0X24), (IJIM_F32_VIEW(ctx, 3))); /*[tj16-st32]*/
    // 0x4002228C: mul.s       $f19, $f1, $f11
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 1);
    CHECK_FR(ctx, 11);
    
    ctx->f19.fl = MUL_S(ctx->f1.fl, ctx->f11.fl);
    // 0x40022290: add.s       $f5, $f5, $f19
    CHECK_FR(ctx, 5);
    CHECK_FR(ctx, 5);
    CHECK_FR(ctx, 19);
    
    ctx->f5.fl = ctx->f5.fl + ctx->f19.fl;
    // 0x40022294: mul.s       $f19, $f2, $f15
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 15);
    
    ctx->f19.fl = MUL_S(ctx->f2.fl, ctx->f15.fl);
    // 0x40022298: add.s       $f5, $f5, $f19
    CHECK_FR(ctx, 5);
    CHECK_FR(ctx, 5);
    CHECK_FR(ctx, 19);
    
    ctx->f5.fl = ctx->f5.fl + ctx->f19.fl;
    // 0x4002229C: neg.s       $f5, $f5
    CHECK_FR(ctx, 5);
    CHECK_FR(ctx, 5);
    
    ctx->f5.fl = -ctx->f5.fl;
    // 0x400222A0: mul.s       $f4, $f0, $f16
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 0);
    CHECK_FR(ctx, 16);
    
    ctx->f4.fl = MUL_S(ctx->f0.fl, ctx->f16.fl);
    // 0x400222A4: swc1        $f5, 0x28($a0)
    ijim_exec_st32((ctx->r4) + (0X28), (IJIM_F32_VIEW(ctx, 5))); /*[tj16-st32]*/
    // 0x400222A8: mul.s       $f19, $f1, $f17
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 1);
    CHECK_FR(ctx, 17);
    
    ctx->f19.fl = MUL_S(ctx->f1.fl, ctx->f17.fl);
    // 0x400222AC: add.s       $f4, $f4, $f19
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 19);
    
    ctx->f4.fl = ctx->f4.fl + ctx->f19.fl;
    // 0x400222B0: mul.s       $f19, $f2, $f18
    CHECK_FR(ctx, 19);
    CHECK_FR(ctx, 2);
    CHECK_FR(ctx, 18);
    
    ctx->f19.fl = MUL_S(ctx->f2.fl, ctx->f18.fl);
    // 0x400222B4: add.s       $f4, $f4, $f19
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 19);
    
    ctx->f4.fl = ctx->f4.fl + ctx->f19.fl;
    // 0x400222B8: neg.s       $f4, $f4
    CHECK_FR(ctx, 4);
    CHECK_FR(ctx, 4);
    
    ctx->f4.fl = -ctx->f4.fl;
    // 0x400222BC: mfc0        $at, Status
    ctx->r1 = cop0_status_read(ctx);
    // 0x400222C0: lui         $t0, 0x400
    ctx->r8 = S32(0X400 << 16);
    // 0x400222C4: nor         $t0, $t0, $t0
    ctx->r8 = ~(ctx->r8 | ctx->r8);
    // 0x400222C8: and         $at, $at, $t0
    ctx->r1 = ctx->r1 & ctx->r8;
    // 0x400222CC: mtc0        $at, Status
    cop0_status_write(ctx, ctx->r1);    // 0x400222D0: nop

    // 0x400222D4: nop

    // 0x400222D8: jr          $ra
    // 0x400222DC: swc1        $f4, 0x2C($a0)
    ijim_exec_st32((ctx->r4) + (0X2C), (ctx->f4.u32l)); /*[tj16-st32]*/
    return;
    // 0x400222DC: swc1        $f4, 0x2C($a0)
    ijim_exec_st32((ctx->r4) + (0X2C), (ctx->f4.u32l)); /*[tj16-st32]*/
;}
