/* MATCHING TIER-1 GROUP TU (20 fns): puppet_advance_tracks_and_build_joint_matrices + anim_channel_block_tick + anim_entry_tick_flags_pushpull_climb_markers + rdPuppet_AddTrack + paged_file_cache_load + sub88_child_block_alloc_link + anim_channel_block_free + anim_slot_timed_progress_advance + anim_channel_reverse_start + anim_slot_instant_flag_set + anim_channel_entry_done + puppet_slot_key_reset + paged_file_cache_construct + record_drive_ring_close_pair + anim_entry_tile_byte_decrement + world_row_u16_scaled_address + puppet_track_record_ptr_by_key + sithThing_GetThingJointIndex + anim_channel_any_slot_flagged + paged_file_cache_slot_release
   union 0x410263a0..0x4102904c (11436 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_world_types.h"
#include "sith_types.h"
#include "f5_ovl_rs3d_types.h"
#include "types.h"

/* --- member 0 (head): puppet_advance_tracks_and_build_joint_matrices --- */
/* @rodata_f32 0x3db40000=kRodata_puppet_advance_tracks_and_build_joint_ma_0p0878906_f32,kRodata_puppet_advance_tracks_and_build_joint_ma_0p0878906_f32_b,kAnimChannel_JointRotQ12ToDegA,kAnimChannel_JointRotQ12ToDegB,kAnimChannel_JointRotQ12ToDegC 0x3f800000=kRodata_puppet_advance_tracks_and_build_joint_ma_one_f32,kRodata_puppet_advance_tracks_and_build_joint_ma_one_f32_d,kRodata_puppet_advance_tracks_and_build_joint_ma_one_f32_c,kRodata_puppet_advance_tracks_and_build_joint_ma_one_f32_e,kRodata_puppet_advance_tracks_and_build_joint_ma_one_f32_f,kRodata_puppet_advance_tracks_and_build_joint_ma_one_f32_b 0x3b800000=kAnimChannel_JointPosQ8ScaleA,kRodata_puppet_advance_tracks_and_build_joint_ma_0p00390625_f32,kRodata_puppet_advance_tracks_and_build_joint_ma_0p00390625_f32_d,kRodata_puppet_advance_tracks_and_build_joint_ma_0p00390625_f32_b,kRodata_puppet_advance_tracks_and_build_joint_ma_0p00390625_f32_c,kAnimChannel_JointPosQ8ScaleB,kAnimChannel_JointPosQ8ScaleC 0x3d800000=kRodata_puppet_advance_tracks_and_build_joint_ma_0p0625_f32 */


extern void matrix_scale_mul(void *, f32, f32, f32);
extern void quat_to_matrix_convert(void *, void *);
extern void quat_slerp_step(void *, void *, f32, void *);
extern void c_memcpy(void *, void *, s32);
extern void math_scalar_util_3(void *, void *, void *);
extern void vec3_cross_product(void *, void *, void *);
extern void euler_angles_deg_to_quat(void *, void *);
extern f32 rs3d_forward_then_store_trio(void *, void *, void *);
extern void rs3d_forward_then_zero_trio(void *, void *);
extern f32 wrap_angle_deg_to_signed_180(f32);
extern u32 world_ptr;
extern f32 kAnimChannel_IdentityQuat[];
extern u8 sithPuppet_animMatrixFrameSeq;
extern F5_PTR_CELL(s32) cur_actor_ptr;

extern void anim_entry_tick_flags_pushpull_climb_markers(Rs3dLoAnimChannelCtx *pCtx, s32 entryIdxWord, f32 timeAdvanceFloat);
extern void anim_channel_entry_done();
extern f32 frame_dt;
extern f32 float_fmod_wrap(f32, f32);
extern void mem_zero_dcache();
extern s32 input_held_buttons(s32);
extern void sithAnimate_FinishPushPullAnim(void);
extern void *sithPlayerControls_ProbeClimbSide(SithThing *, s32, s32 *);
extern void sithPlayerControls_SnapToClimbSurfacePlane(s32, s32);
extern s32 sithPlayerControls_CheckClimbForwardClearance(Rs3dLoClimbMarkerVecPad *);
extern s32 sithPlayerControls_UpdateClimbShimmy(s32);
extern s8 sithPuppet_PlayMode(SithThing *, s32, s32, f32);
extern s32 sithPuppet_PlayForceMoveMode(SithThing *, s32, s32, f32);
extern void sithPuppet_StopForceMove(SithThing *, s32);
extern u8 sithPlayerControls_bClimbHandToggle;
extern u8 g_sithPlayerControls_bPullingObject;
extern u32 g_sithPlayerControls_pPushPullPuppetTrack;
extern f32 g_player_stick_y;
extern u8 sithCamera_bCutsceneDisabled;
extern f32 sithPlayerControls_stickTiltMag;
extern u32 claimed_actor_pp;
extern void paged_file_cache_load();
extern void ring_head_update(LruRing *, u8);
extern void paged_file_cache_slot_release();
extern s32 free_extent_fits_any_test(s32, s32);
extern s32 heap_hdr_span_scan(s32, s32);
extern void ring_slot_stamp_set(LruRing *, u8);
extern void * heap_alloc(u32, u16);
extern void rom_block_read_wait(s32, s32, s32, s32);
extern void heap_free();
extern void anim_entry_tile_byte_decrement();
extern s32 ctrl_block_alloc_init(u32, s32, s32);
extern void *suballoc_handle_create(u32);
extern s32 drive_ring_post_open(void *, s32, s8 *, u32);
extern s32 drive_ring_active_slot;
extern s8 g_level_keys_res_name;
extern s8 g_level_koff_res_name;
extern int drive_ring_post_close();
extern void free_table_range_check(s32, u8, u8);
extern void ring_buf_byte_remove_first(s32, u8);

void puppet_advance_tracks_and_build_joint_matrices(Rs3dLoPuppetAdvanceEntry *pEntry, void *pBaseMtx)
{
  s32 any_active;
  s32 bUseQuatBlend;
  s32 bone_idx;
  Rs3dLoBoneNode *bones;
  Rs3dLoAnimHdr *hdr;
  PropInstHeader *out_node;
  s32 has_400;
  s32 prio_hi;
  s32 prio_lo;
  s32 i;
  s32 k;
  Rs3dLoChanState *ch;
  Rs3dLoAnimClip *clip;
  Vec3s *vecS16;
  s32 sh;
  Rs3dLoJointIdxPad ch_idx;
  F5Vec4fPadded q2;
  F5Vec4fPadded q1;
  F5Vec4fPadded q_out;
  F5Vec4fPadded q_slerp;
  F5Vec4fPadded q_base;
  F5Vec4fPadded q_base_neg;
  SithVec3Padded p;
  SithVec3Padded r;
  SithVec3Padded pos2;
  SithVec3Padded rot2;
  SithVec3Padded pos1;
  SithVec3Padded rot1;
  Rs3dLoAnimWeightPad w1;
  Rs3dLoAnimWeightPad w2;
  s32 track_bit;
  Rs3dLoQuat qs1[4];
  Rs3dLoQuat qs2[4];
  F5Vec3sPadded kf_tmp;
  Rs3dLoMtxF mat_tmp;
  s32 val;
  has_400 = 0;
  out_node = F5_PTR(GfxMatrixListNode, pEntry->list_pair12_ptr);
  any_active = 1;
  val = pEntry->owner_thing;
  if (out_node != NULL)
  {
    if (!(pEntry->flags_u8 & 0x40))
    {
      u16 type;
      Rs3dLoAnimState *state;
      hdr = F5_PTR(Rs3dLoAnimHdr, pEntry->anim_hdr_ptr);
      state = F5_PTR(Rs3dLoAnimState, pEntry->anim_state_ptr);
      bones = hdr->bones;
      type = hdr->key_type_packed & 0xFFF;
      if ((type == 0x19B) || (type == 0x1A1))
      {
        goto set_sp4D0;
      }
      if (type == 0x198)
      {
        goto set_sp4D0;
      }
      if (type == 0x19A)
      {
        goto set_sp4D0;
      }
      if (type == 0x199)
      {
        set_sp4D0:
        bUseQuatBlend = 1;

      }
      else
      {
        bUseQuatBlend = 0;
      }
      if (bUseQuatBlend != 0)
      {
        ch = state->chans;
        any_active = 0;
        i = 0;
        do
        {
          u32 f = ch->flags;
          i++;
          ch++;
          any_active += f != 0;
        }
        while (i < 4);
        if ((val != (*F5_PTR_GET(cur_actor_ptr, s32))) && (any_active == 0))
        {
          state = (void *) 0;
        }
      }
      if (((state != NULL) && (state->mode_code_u8 == 0)) && (any_active != 0))
      {
        ch = state->chans;
        i = 0;
        do
        {
          u32 flags = ch->flags;
          if (flags != 0)
          {
            s32 t;
            if (flags & 0x400)
            {
              has_400 = 1;
            }
            clip = F5_PTR(Rs3dLoAnimClip, ch->clip);
            for (t = 0; t < ((s32) clip->track_cnt); t++)
            {
              s32 *offs = F5_PTR(s32, clip->track_offs);
              s32 kidx;
              vecS16 = F5_PTR(struct sVec3s, clip->kf_base) + (offs[t] - offs[0]);
              bone_idx = (vecS16[1].x & 7) | ((vecS16[1].y & 7) * 8);
              kidx = (s32) ch->key_idx[bone_idx];
              sh = (vecS16[1].z & 3) == 3;
              while (kidx < ((((vecS16[0].x & 7) | ((vecS16[0].y & 7) * 8)) | ((vecS16[0].z & 3) << 6)) - 1))
              {
                if (((f32) ((((&vecS16[kidx << sh])[2].x & 7) | (((&vecS16[kidx << sh])[2].y & 7) * 8)) | (((&vecS16[kidx << sh])[2].z & 7) << 6))) <= ch->time)
                {
                  kidx++;
                }
                else
                {
                  break;
                }
              }

              ch->key_idx[bone_idx] = (u8) kidx;
            }

          }
          i++;
          ch++;
        }
        while (i < 4);
        for (k = 0; k < 4; k++)
        {
          ch_idx.v[k] = 0;
        }

        for (bone_idx = 0; bone_idx < ((s32) (hdr->flags_s16 & 0x3F)); bone_idx++)
        {
          Rs3dLoBoneNode *bn;
          s32 q1_cnt;
          s32 q2_cnt;
          f32 sum1 = 0.0f;
          f32 sum2 = 0.0f;
          prio_hi = 0;
          prio_lo = 0;
          pos2.z = 0.0f;
          pos2.y = 0.0f;
          pos2.x = 0.0f;
          pos1.z = 0.0f;
          pos1.y = 0.0f;
          pos1.x = 0.0f;
          bn = &bones[bone_idx];
          if (bUseQuatBlend != 0)
          {
            r.x = ((f32) ((s32) bn->rx)) * 0.087890625f;
            r.y = ((f32) ((s32) bn->ry)) * 0.087890625f;
            r.z = ((f32) ((s32) bn->rz)) * 0.087890625f;
            euler_angles_deg_to_quat(&r, &q_base);
            *((s32 *) (&q_base_neg.y)) = *((s32 *) (&q_base.y));
            *((s32 *) (&q_base_neg.z)) = *((s32 *) (&q_base.z));
            *((s32 *) (&q_base_neg.w)) = *((s32 *) (&q_base.w));
            q_base_neg.x = -q_base.x;
          }
          else
          {
            rot2.z = 0.0f;
            rot2.y = 0.0f;
            rot2.x = 0.0f;
            rot1.z = 0.0f;
            rot1.y = 0.0f;
            rot1.x = 0.0f;
          }
          ch = state->chans;
          i = 0;
          q1_cnt = 0;
          q2_cnt = 0;
          do
          {
            u32 flags = ch->flags;
            if (flags != 0)
            {
              s8 prio;
              s32 has_track;
              clip = F5_PTR(Rs3dLoAnimClip, ch->clip);
              if (clip->mask & bn->group_mask)
              {
                prio = ch->prio_b;
              }
              else
              {
                prio = ch->prio_a;
              }
              track_bit = (clip->bone_bits[bone_idx >> 5] & (1 << (bone_idx & 0x1F))) != 0;
              has_track = track_bit;
              if ((bone_idx == 0) && (flags & 0x400))
              {
                prio = ch->prio_b;
              }
              if (((((flags >> 1) ^ 1) & 1) | (prio < prio_lo)) || ((prio < prio_hi) & (sum1 >= 1.0f)))
              {
                if (has_track != 0)
                {
                  ch_idx.v[i]++;
                }
              }
              else
              {
                if (has_track == 0)
                {
                  p.x = (f32) ((s32) bn->px);
                  p.y = (f32) ((s32) bn->py);
                  p.z = (f32) ((s32) bn->pz);
                  r.x = (f32) ((s32) bn->rx);
                  r.y = (f32) ((s32) bn->ry);
                  r.z = (f32) ((s32) bn->rz);
                }
                else
                {
                  s8 cidx = ch_idx.v[i]++;
                  s32 *offs = F5_PTR(s32, clip->track_offs);
                  s32 kidx;
                  s32 idx;
                  s32 idx2;
                  Vec3s *vecS162;
                  f32 frac;
                  vecS16 = F5_PTR(struct sVec3s, clip->kf_base) + (offs[cidx] - offs[0]);
                  sh = (vecS16[1].z & 3) == 3;
                  kidx = (s32) ch->key_idx[bone_idx];
                  idx = ((kidx - 1) << sh) + 2;
                  idx2 = (kidx << sh) + 2;
                  vecS162 = vecS16;
                  if (kidx == ((((vecS16[0].x & 7) | ((vecS16[0].y & 7) * 8)) | ((vecS16[0].z & 3) << 6)) - 1))
                  {
                    if ((vecS16[1].z & 1) && (kidx != 0))
                    {
                      vecS162 = &vecS16[1];
                      p.x = (f32) (((s16) vecS16[idx].x) >> 3);
                      p.y = (f32) (((s16) vecS16[idx].y) >> 3);
                      p.z = (f32) (((s16) vecS16[idx].z) >> 3);
                    }
                    else
                    {
                      p.x = (f32) (((s16) vecS16[0].x) >> 3);
                      p.y = (f32) (((s16) vecS16[0].y) >> 3);
                      p.z = (f32) (((s16) vecS16[0].z) >> 3);
                    }
                    if ((vecS16[1].z & 2) && (kidx != 0))
                    {
                      r.x = (f32) ((((s16) vecS162[idx].x) >> 3) * 8);
                      r.y = (f32) ((((s16) vecS162[idx].y) >> 3) * 8);
                      r.z = (f32) ((((s16) vecS162[idx].z) >> 3) * 8);
                    }
                    else
                    {
                      r.x = (f32) ((((s16) vecS16[1].x) >> 3) * 8);
                      r.y = (f32) ((((s16) vecS16[1].y) >> 3) * 8);
                      r.z = (f32) ((((s16) vecS16[1].z) >> 3) * 8);
                    }
                  }
                  else
                    if (kidx == 0)
                  {
                    u16 k2x = vecS16[2].x;
                    u16 k2y = vecS16[2].y;
                    u16 k2z = vecS16[2].z;
                    frac = ch->time / ((f32) (((k2x & 7) | ((k2y & 7) * 8)) | ((k2z & 7) << 6)));
                    if (vecS16[1].z & 1)
                    {
                      vecS162 = &vecS16[1];
                      p.x = ((f32) (((s16) vecS16[0].x) >> 3)) + (((f32) ((((s16) k2x) - ((s16) vecS16[0].x)) >> 3)) * frac);
                      p.y = ((f32) (((s16) vecS16[0].y) >> 3)) + (((f32) ((((s16) k2y) - ((s16) vecS16[0].y)) >> 3)) * frac);
                      p.z = ((f32) (((s16) vecS16[0].z) >> 3)) + (((f32) ((((s16) k2z) - ((s16) vecS16[0].z)) >> 3)) * frac);
                    }
                    else
                    {
                      p.x = (f32) (((s16) vecS16[0].x) >> 3);
                      p.y = (f32) (((s16) vecS16[0].y) >> 3);
                      p.z = (f32) (((s16) vecS16[0].z) >> 3);
                    }
                    if (vecS16[1].z & 2)
                    {
                      kf_tmp.x = vecS16[1].x;
                      kf_tmp.y = vecS16[1].y;
                      kf_tmp.z = vecS16[1].z;
                      r.x = ((f32) ((((s16) ((u16)kf_tmp.x)) >> 3) * 8)) + (((f32) (((((s16) vecS162[2].x) - ((s16) ((u16)kf_tmp.x))) >> 3) * 8)) * frac);
                      r.y = ((f32) ((((s16) ((u16)kf_tmp.y)) >> 3) * 8)) + (((f32) (((((s16) vecS162[2].y) - ((s16) ((u16)kf_tmp.y))) >> 3) * 8)) * frac);
                      r.z = ((f32) ((((s16) ((u16)kf_tmp.z)) >> 3) * 8)) + (((f32) (((((s16) vecS162[2].z) - ((s16) ((u16)kf_tmp.z))) >> 3) * 8)) * frac);
                    }
                    else
                    {
                      r.x = (f32) ((((s16) vecS16[1].x) >> 3) * 8);
                      r.y = (f32) ((((s16) vecS16[1].y) >> 3) * 8);
                      r.z = (f32) ((((s16) vecS16[1].z) >> 3) * 8);
                    }
                  }
                  else
                  {
                    s32 t_start = ((vecS16[idx].x & 7) | ((vecS16[idx].y & 7) * 8)) | ((vecS16[idx].z & 7) << 6);
                    frac = (ch->time - ((f32) t_start)) / ((f32) ((((vecS16[idx2].x & 7) | ((vecS16[idx2].y & 7) * 8)) | ((vecS16[idx2].z & 7) << 6)) - t_start));
                    if (vecS16[1].z & 1)
                    {
                      vecS162 = &vecS16[1];
                      p.x = ((f32) (((s16) vecS16[idx].x) >> 3)) + (((f32) ((((s16) vecS16[idx2].x) - ((s16) vecS16[idx].x)) >> 3)) * frac);
                      p.y = ((f32) (((s16) vecS16[idx].y) >> 3)) + (((f32) ((((s16) vecS16[idx2].y) - ((s16) vecS16[idx].y)) >> 3)) * frac);
                      p.z = ((f32) (((s16) vecS16[idx].z) >> 3)) + (((f32) ((((s16) vecS16[idx2].z) - ((s16) vecS16[idx].z)) >> 3)) * frac);
                    }
                    else
                    {
                      p.x = (f32) (((s16) vecS16[0].x) >> 3);
                      p.y = (f32) (((s16) vecS16[0].y) >> 3);
                      p.z = (f32) (((s16) vecS16[0].z) >> 3);
                    }
                    if (vecS16[1].z & 2)
                    {
                      u16 rk1x = vecS162[idx].x;
                      r.x = ((f32) ((((s16) rk1x) >> 3) * 8)) + (((f32) ((((s16) vecS162[idx2].x - ((s16) rk1x)) >> 3) * 8)) * frac);
                      r.y = ((f32) ((((s16) vecS162[idx].y) >> 3) * 8)) + (((f32) ((((s16) vecS162[idx2].y - ((s16) vecS162[idx].y)) >> 3) * 8)) * frac);
                      r.z = ((f32) ((((s16) vecS162[idx].z) >> 3) * 8)) + (((f32) ((((s16) vecS162[idx2].z - ((s16) vecS162[idx].z)) >> 3) * 8)) * frac);
                    }
                    else
                    {
                      r.x = (f32) ((((s16) vecS16[1].x) >> 3) * 8);
                      r.y = (f32) ((((s16) vecS16[1].y) >> 3) * 8);
                      r.z = (f32) ((((s16) vecS16[1].z) >> 3) * 8);
                    }
                  }
                }
                p.x = (p.x - ((f32) ((s32) bn->px))) * F5_INV_FX8_F;
                p.y = (p.y - ((f32) ((s32) bn->py))) * F5_INV_FX8_F;
                p.z = (p.z - ((f32) ((s32) bn->pz))) * F5_INV_FX8_F;
                if (bUseQuatBlend == 0)
                {
                  r.x = wrap_angle_deg_to_signed_180((r.x - ((f32) ((s32) bn->rx))) * 0.087890625f);
                  r.y = wrap_angle_deg_to_signed_180((r.y - ((f32) ((s32) bn->ry))) * 0.087890625f);
                  r.z = wrap_angle_deg_to_signed_180((r.z - ((f32) ((s32) bn->rz))) * 0.087890625f);
                }
                else
                {
                  r.x *= 0.087890625f;
                  r.y *= 0.087890625f;
                  r.z *= 0.087890625f;
                }
                if ((ch->weight < 1.0f) && ((has_400 == 0) || (bone_idx != 0)))
                {
                  p.x *= ch->weight;
                  p.y *= ch->weight;
                  p.z *= ch->weight;
                  if (bUseQuatBlend == 0)
                  {
                    r.x *= ch->weight;
                    r.y *= ch->weight;
                    r.z *= ch->weight;
                  }
                }
                if (bone_idx == 0)
                {
                  u32 f = ch->flags;
                  if (f & 8)
                  {
                    if (f & 0x400)
                    {
                      p.x = (p.y = (p.z = 0.0f));
                    }
                  }
                }
                if (bUseQuatBlend != 0)
                {
                  euler_angles_deg_to_quat(&r, &q_out);
                  if (prio == prio_hi)
                  {
                    f32 w;
                    pos1.x += p.x;
                    pos1.y += p.y;
                    pos1.z += p.z;
                    w = ch->weight;
                    w1.v[q1_cnt] = w;
                    qs1[q1_cnt] = *((Rs3dLoQuat *) (&q_out));
                    q1_cnt++;
                    sum1 += w;
                  }
                  else
                    if (prio > prio_hi)
                  {
                    sum2 = sum1;
                    prio_lo = prio_hi;
                    pos2.x = pos1.x;
                    pos2.y = pos1.y;
                    pos2.z = pos1.z;
                    for (k = 0; k < q1_cnt; k++)
                    {
                      qs2[k] = qs1[k];
                      w2.v[k] = w1.v[k];
                    }

                    q2_cnt = q1_cnt;
                    pos1.x = p.x;
                    pos1.y = p.y;
                    pos1.z = p.z;
                    sum1 = ch->weight;
                    prio_hi = prio;
                    q1_cnt = 1;
                    qs1[0] = *((Rs3dLoQuat *) (&q_out));
                    w1.v[0] = sum1;
                  }
                  else
                    if (prio > prio_lo)
                  {
                    q2_cnt = 1;
                    prio_lo = prio;
                    pos2.x = p.x;
                    pos2.y = p.y;
                    pos2.z = p.z;
                    sum2 = ch->weight;
                    qs2[0] = *((Rs3dLoQuat *) (&q_out));
                    w2.v[0] = sum2;
                  }
                  else
                  {
                    f32 w;
                    pos2.x += p.x;
                    pos2.y += p.y;
                    pos2.z += p.z;
                    w = ch->weight;
                    w2.v[q2_cnt] = w;
                    qs2[q2_cnt] = *((Rs3dLoQuat *) (&q_out));
                    q2_cnt++;
                    sum2 += w;
                  }
                }
                else
                  if (prio == prio_hi)
                {
                  pos1.x += p.x;
                  pos1.y += p.y;
                  pos1.z += p.z;
                  rot1.x += r.x;
                  rot1.y += r.y;
                  rot1.z += r.z;
                  sum1 += ch->weight;
                }
                else
                  if (prio > prio_hi)
                {
                  sum2 = sum1;
                  prio_lo = prio_hi;
                  prio_hi = prio;
                  pos2.x = pos1.x;
                  pos2.y = pos1.y;
                  pos2.z = pos1.z;
                  rot2.x = rot1.x;
                  rot2.y = rot1.y;
                  rot2.z = rot1.z;
                  pos1.x = p.x;
                  pos1.y = p.y;
                  pos1.z = p.z;
                  rot1.x = r.x;
                  rot1.y = r.y;
                  rot1.z = r.z;
                  sum1 = ch->weight;
                }
                else
                  if (prio > prio_lo)
                {
                  prio_lo = prio;
                  pos2.x = p.x;
                  pos2.y = p.y;
                  pos2.z = p.z;
                  rot2.x = r.x;
                  rot2.y = r.y;
                  rot2.z = r.z;
                  sum2 = ch->weight;
                }
                else
                {
                  pos2.x += p.x;
                  pos2.y += p.y;
                  pos2.z += p.z;
                  rot2.x += r.x;
                  rot2.y += r.y;
                  rot2.z += r.z;
                  sum2 += ch->weight;
                }
              }
            }
            i++;
            ch++;
          }
          while (i < 4);
          if (bUseQuatBlend != 0)
          {
            f32 scale1;
            f32 scale2;
            if (sum1 < 1.0f)
            {
              if (sum2 != 0.0f)
              {
                if ((sum1 + sum2) < 1.0f)
                {
                  scale2 = 1.0f / (sum1 + sum2);
                  scale1 = scale2;
                }
                else
                  if ((sum1 + sum2) > 1.0f)
                {
                  scale1 = 1.0f;
                  scale2 = (1.0f - sum1) / sum2;
                }
                else
                {
                  scale2 = 1.0f;
                  scale1 = 1.0f;
                }
              }
              else
              {
                scale2 = 0.0f;
                scale1 = 1.0f / sum1;
              }
            }
            else
              if (sum1 > 1.0f)
            {
              scale2 = 0.0f;
              scale1 = 1.0f / sum1;
            }
            else
            {
              scale1 = 1.0f;
              scale2 = 0.0f;
            }
            if ((has_400 == 0) || (bone_idx != 0))
            {
              pos1.x *= scale1;
              pos1.y *= scale1;
              pos1.z *= scale1;
              pos1.x += pos2.x * scale2;
              pos1.y += pos2.y * scale2;
              pos1.z += pos2.z * scale2;
            }
            q1.y = (q1.z = (q1.w = 0.0f));
            q1.x = 1.0f;
            for (k = 0; k < q1_cnt; k++)
            {
              quat_slerp_step(kAnimChannel_IdentityQuat, &qs1[k], scale1 * w1.v[k], &q_slerp);
              vec3_cross_product(&q_slerp, &q1, &q1);
            }

            if ((sum2 > 0.0f) & (scale2 > 0.0f))
            {
              q2.y = (q2.z = (q2.w = 0.0f));
              q2.x = 1.0f;
              for (k = 0; k < q2_cnt; k++)
              {
                quat_slerp_step(kAnimChannel_IdentityQuat, &qs2[k], scale2 * w2.v[k], &q_slerp);
                vec3_cross_product(&q_slerp, &q2, &q2);
              }

              vec3_cross_product(&q2, &q1, &q1);
            }
            pos1.x += ((f32) ((s32) bn->px)) * F5_INV_FX8_F;
            pos1.y += ((f32) ((s32) bn->py)) * F5_INV_FX8_F;
            pos1.z += ((f32) ((s32) bn->pz)) * F5_INV_FX8_F;
            quat_to_matrix_convert(&q1, &F5_PTR(Rs3dLoBoneTransformNode, out_node->node84_or_entry84_array_ptr)[bone_idx].mtx);
            F5_PTR(Rs3dLoBoneTransformNode, out_node->node84_or_entry84_array_ptr)[bone_idx].mtx.rows[3].x = pos1.x;
            F5_PTR(Rs3dLoBoneTransformNode, out_node->node84_or_entry84_array_ptr)[bone_idx].mtx.rows[3].y = pos1.y;
            F5_PTR(Rs3dLoBoneTransformNode, out_node->node84_or_entry84_array_ptr)[bone_idx].mtx.rows[3].z = pos1.z;
          }
          else
          {
            f32 inv;
            if (sum1 > 1.0f)
            {
              inv = 1.0f / sum1;
              pos1.x *= inv;
              pos1.y *= inv;
              pos1.z *= inv;
              rot1.x *= inv;
              rot1.y *= inv;
              rot1.z *= inv;
            }
            if ((sum1 < 1.0f) & (sum2 > 0.0f))
            {
              f32 rem;
              if (sum2 > 1.0f)
              {
                inv = 1.0f / sum2;
                pos2.x *= inv;
                pos2.y *= inv;
                pos2.z *= inv;
                rot2.x *= inv;
                rot2.y *= inv;
                rot2.z *= inv;
              }
              rem = 1.0f - sum1;
              pos1.x += pos2.x * rem;
              pos1.y += pos2.y * rem;
              pos1.z += pos2.z * rem;
              rot1.x += rot2.x * rem;
              rot1.y += rot2.y * rem;
              rot1.z += rot2.z * rem;
            }
            rot1.x = wrap_angle_deg_to_signed_180(rot1.x);
            rot1.y = wrap_angle_deg_to_signed_180(rot1.y);
            rot1.z = wrap_angle_deg_to_signed_180(rot1.z);
            pos1.x += ((f32) ((s32) bn->px)) * F5_INV_FX8_F;
            pos1.y += ((f32) ((s32) bn->py)) * F5_INV_FX8_F;
            pos1.z += ((f32) ((s32) bn->pz)) * F5_INV_FX8_F;
            rot1.x += ((f32) ((s32) bn->rx)) * 0.087890625f;
            rot1.y += ((f32) ((s32) bn->ry)) * 0.087890625f;
            rot1.z += ((f32) ((s32) bn->rz)) * 0.087890625f;
            rs3d_forward_then_store_trio(&F5_PTR(Rs3dLoBoneTransformNode, out_node->node84_or_entry84_array_ptr)[bone_idx].mtx, &rot1, &pos1);
          }
          if ((F5_PTR(F5Vec3f, pEntry->f5_vec3f_array) != NULL) && (((F5_PTR(F5Vec3f, pEntry->f5_vec3f_array)[bone_idx].x != 0.0f) || (F5_PTR(F5Vec3f, pEntry->f5_vec3f_array)[bone_idx].y != 0.0f)) || (F5_PTR(F5Vec3f, pEntry->f5_vec3f_array)[bone_idx].z != 0.0f)))
          {
            rs3d_forward_then_zero_trio(&mat_tmp, &F5_PTR(F5Vec3f, pEntry->f5_vec3f_array)[bone_idx]);
            math_scalar_util_3(&F5_PTR(Rs3dLoBoneTransformNode, out_node->node84_or_entry84_array_ptr)[bone_idx].mtx, &mat_tmp, &F5_PTR(Rs3dLoBoneTransformNode, out_node->node84_or_entry84_array_ptr)[bone_idx].mtx);
          }
        }

      }
      else
      {
        c_memcpy(&F5_PTR(Rs3dLoBoneTransformNode, out_node->node84_or_entry84_array_ptr)->mtx, F5_PTR(u8, ((Rs3dLoInner1 *)((WorldCtx *)world_ptr)->mesh_mgr)->c_memcpy_u32) + (((u16)out_node->id) * 0x30), 0x30);
      }
      {
        Rs3dLoMtx4x3 *m0 = &F5_PTR(Rs3dLoBoneTransformNode, out_node->node84_or_entry84_array_ptr)->mtx;
        matrix_scale_mul(m0, 0.0625f, 0.0625f, 0.0625f);
        math_scalar_util_3(pBaseMtx, m0, m0);
      }
      pEntry->frame_seq = sithPuppet_animMatrixFrameSeq;
    }
  }
}
/* --- member 1: anim_channel_block_tick --- */
/* @rodata_f32 0x3f800000=kRodata_anim_channel_block_tick_one_f32 */

s32 anim_channel_block_tick(Rs3dLoAnimChannelCtx *animBlock) {
    f32 animProgressDec;
    f32 animProgressInc;
    s32 channelFlagsWord;
    s32 activeCount;
    u32 chanIdx;
    Rs3dLoAnimChannelBlockEntry *pChanState;

    activeCount = 0;
    if (animBlock->paused == 0) {
        chanIdx = 0;
        pChanState = animBlock->entries;
        do {
            if (pChanState->flags != 0) {
                anim_entry_tick_flags_pushpull_climb_markers(animBlock, chanIdx, frame_dt * (f32)pChanState->speed_scale);
                channelFlagsWord = pChanState->flags;
                activeCount += 1;
                if (channelFlagsWord & 4) {
                    animProgressInc = pChanState->blend_weight + (frame_dt * pChanState->blend_rate);
                    pChanState->blend_weight = animProgressInc;
                    if (animProgressInc >= 1.0f) {
                        pChanState->blend_weight = 1.0f;
                        pChanState->flags = channelFlagsWord & ~4;
                    }
                } else if (channelFlagsWord & 8) {
                    animProgressDec = pChanState->blend_weight - (frame_dt * pChanState->blend_rate);
                    pChanState->blend_weight = animProgressDec;
                    if (animProgressDec <= 0.0f) {
                        if (channelFlagsWord & 0x100) {
                            pChanState->flags = (channelFlagsWord & ~8) | 0x10;
                        } else {
                            anim_channel_entry_done(animBlock, chanIdx);
                        }
                    }
                }
            }
            chanIdx += 1;
            pChanState++;
        } while (chanIdx < 4U);
    }
    return activeCount;
}

/* --- member 2: anim_entry_tick_flags_pushpull_climb_markers --- */
/* @rodata_f32 0xbd4ccccd=kRodata_anim_entry_tick_flags_pushpull_climb_mar_neg_0p05_f32 0x3d4ccccd=kRodata_anim_entry_tick_flags_pushpull_climb_mar_0p05_f32 0x3f800000=kRodata_anim_entry_tick_flags_pushpull_climb_mar_one_f32,kRodata_anim_entry_tick_flags_pushpull_climb_mar_one_f32_b 0x3e4ccccd=kRodata_anim_entry_tick_flags_pushpull_climb_mar_0p2_f32 0x3e800000=kRodata_anim_entry_tick_flags_pushpull_climb_mar_quarter_f32 */


static inline void fade_entry(Rs3dLoAnimChannelCtx *ctx, s32 idx, f32 blend_dur) {
    Rs3dLoAnimChannelBlockEntry *e = &F5_PTR(Rs3dLoAnimChannelBlockEntry, ctx->entries)[idx];
    SithThing *act = F5_PTR(void, F5_PTR(SithWpNode, ctx->wp_node)->null_u32);
    if (blend_dur <= 0.0f) {
        blend_dur = 1.0f;
    }
    if (e->flags != 0) {
        u8 *e0 = (u8 *)F5_PTR(void, act->pSubE0);
        if (e0 != NULL && (s8)e0[2] == idx) {
            e0[3] = 0;
        }
        e->flags = (e->flags & ~4) | 8;
        e->blend_rate = 1.0f / blend_dur;
    }
}

void anim_entry_tick_flags_pushpull_climb_markers(Rs3dLoAnimChannelCtx *pCtx, s32 entryIdxWord, f32 timeAdvanceFloat) {
    Rs3dLoClimbMarkerVecPad actorPosVec;
    Rs3dLoClimbMarkerVecPad actorRefPosVec;
    s32 surfSideCodeWord;
    Rs3dLoAnimChannelBlockEntry *e = &F5_PTR(Rs3dLoAnimChannelBlockEntry, pCtx->entries)[entryIdxWord];
    s32 flags = e->flags;
    s32 val = 0;
    s32 val2 = 0;
    f32 t;
    f32 dur;

    if (flags & 0x10) {
        return;
    }

    t = e->prev_time + timeAdvanceFloat;
    dur = (f32)F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr)->duration_frames;
    e->cur_time = t;
    if (t >= dur) {
        if (flags & 0x4000) {
            SithThing *act = F5_PTR(void, F5_PTR(SithWpNode, pCtx->wp_node)->null_u32);
            u8 *e0 = (u8 *)F5_PTR(void, act->pSubE0);
            if ((s8)e0[2] == entryIdxWord && !(flags & 8)) {
                e0[3] = 0;
                sithPuppet_PlayForceMoveMode(act, 3, 0, 0.25f);
            }
            val = 1;
            e->cur_time = (f32)F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr)->duration_frames;
        } else if (flags & 0x1000) {
            SithThing *act = F5_PTR(void, F5_PTR(SithWpNode, pCtx->wp_node)->null_u32);
            u8 byteVal = act->moveStatusU.moveStatus;
            s32 dir = -1;
            if ((u32)(byteVal - 0x16) < 2) {
                dir = (byteVal == 0x16) ? 1 : 2;
            }
            if (dir > 0) {
                if (dir == 1) {
                    if (g_player_stick_y < 0.0f) {
                        sithPlayerControls_stickTiltMag = 0.0f;
                    }
                } else {
                    if (g_player_stick_y > 0.0f) {
                        sithPlayerControls_stickTiltMag = 0.0f;
                    }
                }
                if (sithPlayerControls_stickTiltMag != 0.0f) {
                    actorRefPosVec.x = act->pos.x;
                    actorRefPosVec.y = act->pos.y;
                    actorRefPosVec.z = act->pos.z;
                    actorPosVec.x = act->orient.rvec.z;
                    actorPosVec.y = act->orient.lvec.z;
                    actorPosVec.z = act->orient.uvec.z;
                    if (dir == 1) {
                        act->pos.x = act->forceMoveStartPos.x + actorPosVec.x * 0.05f;
                        act->pos.y = act->forceMoveStartPos.y + actorPosVec.y * 0.05f;
                        act->pos.z = act->forceMoveStartPos.z + actorPosVec.z * 0.05f;
                    } else {
                        act->pos.x = act->forceMoveStartPos.x + actorPosVec.x * -0.05f;
                        act->pos.y = act->forceMoveStartPos.y + actorPosVec.y * -0.05f;
                        act->pos.z = act->forceMoveStartPos.z + actorPosVec.z * -0.05f;
                    }
                    if (sithPlayerControls_ProbeClimbSide(act, dir, &surfSideCodeWord) == 0) {
                        sithPlayerControls_stickTiltMag = 0.0f;
                    }
                    act->pos.x = actorRefPosVec.x;
                    act->pos.y = actorRefPosVec.y;
                    act->pos.z = actorRefPosVec.z;
                }
                if (sithPlayerControls_stickTiltMag == 0.0f) {
                    u16 halfVal = F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr)->duration_frames;
                    e->flags |= 0x10;
                    e->cur_time = (f32)halfVal;
                    sithPuppet_StopForceMove(act, 1);
                    act->moveStatusU.moveStatus = SITHPLAYERMOVE_CLIMBIDLE;
                    act->movesizeU.movesize_s = 0xA3;
                    sithPuppet_PlayMode(act, 0x22, 0, 0.25f);
                    sithPlayerControls_SnapToClimbSurfacePlane(2, 0);
                } else {
                    sithPlayerControls_bClimbHandToggle ^= 1;
                    e->flags &= ~0x1000;
                    F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr)->duration_frames *= 2;
                }
            }
        } else if (flags & 0x2000) {
            e->cur_time = dur;
            fade_entry(pCtx, entryIdxWord, 0.2f);
            e->flags |= 0x10;
            if (e->null != 0) {
                ((void (*)(Rs3dLoPuppetTarget *, s32, u8))(u32)e->null)(F5_PTR(void, F5_PTR(SithWpNode, pCtx->wp_node)->null_u32), entryIdxWord, 0);
                e->null = 0;
            }
        } else if (flags & 0x20) {
            if ((flags & 0x400) && sithPlayerControls_stickTiltMag != 0.0f && sithPlayerControls_UpdateClimbShimmy(entryIdxWord) != 0) {
                sithPlayerControls_bClimbHandToggle ^= 1;
                val2 = (s32)(e->cur_time / dur);
                e->cur_time = float_fmod_wrap(e->cur_time, dur);
                mem_zero_dcache(&e->zero_dcache_u8, *F5_PTR(u16, F5_PTR(SithWpNode, pCtx->wp_node)->node_hdr_view.flags_u32) & 0x3F);
            } else {
                val = 1;
                e->cur_time = (f32)F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr)->duration_frames;
            }
        } else if (flags & 0x40) {
            SithThing *act = F5_PTR(void, F5_PTR(SithWpNode, pCtx->wp_node)->null_u32);
            if ((u32)(act->moveStatusU.moveStatus - 7) < 2) {
                sithAnimate_FinishPushPullAnim();
                actorRefPosVec.x = act->orient.rvec.y;
                actorRefPosVec.y = act->orient.lvec.y;
                actorRefPosVec.z = act->orient.uvec.y;
                if (act->moveStatusU.moveStatus == SITHPLAYERMOVE_PULLING) {
                    actorRefPosVec.x = -actorRefPosVec.x;
                    actorRefPosVec.y = -actorRefPosVec.y;
                    actorRefPosVec.z = -actorRefPosVec.z;
                    g_sithPlayerControls_bPullingObject = 1;
                }
                if (!(*((s32 *)claimed_actor_pp) & 0x40000000) || (act->flags2U.flags2_s & SITH_AF_CONTROLSDISABLED) || !(input_held_buttons(0) & B_BUTTON) || sithPlayerControls_CheckClimbForwardClearance(&actorRefPosVec) == 0) {
                    e->flags = (e->flags & ~0x50) | 0x20;
                    if (act->moveStatusU.moveStatus == SITHPLAYERMOVE_PULLING) {
                        F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr)->duration_frames = 0xA8;
                    } else {
                        F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr)->duration_frames = 0x96;
                    }
                } else {
                    u16 halfVal = F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr)->duration_frames;
                    g_sithPlayerControls_pPushPullPuppetTrack = (u32)e;
                    e->flags |= 0x10;
                    e->cur_time = (f32)halfVal;
                    sithCamera_bCutsceneDisabled = 0;
                }
                g_sithPlayerControls_bPullingObject = 0;
            } else {
                e->cur_time = dur;
                e->flags = flags | 0x10;
            }
        } else if (flags & 0x80) {
            e->cur_time = dur;
            fade_entry(pCtx, entryIdxWord, 0.25f);
            e->flags |= 0x10;
        } else {
            val2 = (s32)(t / dur);
            e->cur_time = float_fmod_wrap(t, dur);
            mem_zero_dcache(&e->zero_dcache_u8, *F5_PTR(u16, F5_PTR(SithWpNode, pCtx->wp_node)->node_hdr_view.flags_u32) & 0x3F);
        }
    }

    post_cb:
    if (e->null != 0) {
        Rs3dLoAnimMarkerSub *s5c = F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr);
        u8 cnt = s5c->marker_count;
        if (cnt != 0) {
            u32 i = 0;
            if (val2 == 0) {
                while (((e->marker_sub_ptr != 0) & (i < cnt)) && !(e->cur_time < (f32)F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr)->count_u8[i])) {
                    if (e->prev_time < (f32)F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr)->count_u8[i] || e->prev_time == 0.0f) {
                        ((void (*)(Rs3dLoPuppetTarget *, s32, u8))(u32)e->null)(F5_PTR(void, F5_PTR(SithWpNode, pCtx->wp_node)->null_u32), entryIdxWord, F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr)->f60_u8[i]);
                    }
                    i++;
                }
            } else if (val2 >= 2) {
                while ((e->marker_sub_ptr != 0) & (i < cnt)) {
                    ((void (*)(Rs3dLoPuppetTarget *, s32, u8))(u32)e->null)(F5_PTR(void, F5_PTR(SithWpNode, pCtx->wp_node)->null_u32), entryIdxWord, F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr)->f60_u8[i]);
                    i++;
                }
            } else {
                while ((e->marker_sub_ptr != 0) & (i < cnt)) {
                    if (e->prev_time < (f32)F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr)->count_u8[i] || (f32)F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr)->count_u8[i] <= e->cur_time) {
                        ((void (*)(Rs3dLoPuppetTarget *, s32, u8))(u32)e->null)(F5_PTR(void, F5_PTR(SithWpNode, pCtx->wp_node)->null_u32), entryIdxWord, F5_PTR(Rs3dLoAnimMarkerSub, e->marker_sub_ptr)->f60_u8[i]);
                    }
                    i++;
                }
            }
        }
    }

    if (val != 0) {
        anim_channel_entry_done(pCtx, entryIdxWord);
        return;
    }
    e->prev_time = e->cur_time;
}
/* --- member 3: rdPuppet_AddTrack --- */

s32 rdPuppet_AddTrack(RdPuppet *puppet, RdKeyframeHdr *keyframe, s32 high_pri, s32 low_pri) {
    u32 i;
    RdPuppetTrack *tr;

    if (keyframe->mode_code_u8 == 0) {
        return -1;
    }
    paged_file_cache_load(F5_PTR(void, F5_PTR(WorldCtx, world_ptr)->paged_cache), keyframe);
    for (i = 0; i < 4; i++) {
        if (!puppet->tracks[i].flags || (puppet->tracks[i].flags & 0x8000)) {
            break;
        }
    }
    if (i >= 4) {
        for (i = 0; i < 4; i++) {
            if ((puppet->tracks[i].flags & 8) && !(puppet->tracks[i].flags & 0x140)) {
                anim_channel_entry_done(puppet, i);
                break;
            }
        }
    }
    if (i >= 4) {
        return -1;
    }
    tr = &puppet->tracks[i];
    tr->fps = keyframe->fps;
    tr->high_pri = high_pri;
    tr->low_pri = low_pri;
    F5_PTR_STORE(&(tr->u16_array), u16, (u16 *)keyframe);
    F5_PTR_STORE(&(tr->track_state), u16, 0);
    mem_zero_dcache(tr->flags_u8, (*(F5_PTR_LOAD((u32)puppet->flags_u32, u16))) & 0x3F);
    tr->cur_frame = 0;
    tr->prev_frame = 0;
    tr->flags = 3;
    return i;
}
/* --- member 4: paged_file_cache_load --- */


void paged_file_cache_load(Rs3dLoPagedAnimCacheMgr *cache, Rs3dLoPagedAnimItem *item) {
    s32 idx = item - F5_PTR(Rs3dLoPagedAnimItem, ((WorldCtx *)world_ptr)->puppet_tracks);
    u32 slot = cache->idx_to_slot[idx];
    s32 pages;
    s32 s;
    u32 addr;

    if (slot != 0xFF) {
        cache->refcnt[slot]++;
        ring_head_update(cache->lru_ring, slot);
        return;
    }

    pages = (item->byte_count + 0xFF) >> 8;
    while (!free_extent_fits_any_test(cache->free_tbl, pages) || cache->slot_count == 0x40) {
        s32 i;
        for (i = F5_PTR(LruRing, cache->lru_ring)->count - 1; i >= 0; i--) {
            slot = F5_PTR(u8, F5_PTR(LruRing, cache->lru_ring)->items)[i];
            if (cache->refcnt[slot] == 0) {
                paged_file_cache_slot_release(cache, slot);
                break;
            }
        }
    }

    slot = 0;
    if (cache->bits[0] & 1) {
        do {
            slot++;
        } while (slot < 0x40 && (cache->bits[slot >> 5] & (1 << (slot & 0x1F))));
    }

    s = heap_hdr_span_scan(cache->free_tbl, pages);
    cache->bits[slot >> 5] |= (1 << (slot & 0x1F));
    cache->span_start[slot] = s;
    cache->span_pages[slot] = pages;
    cache->slot_to_idx[slot] = idx;
    cache->refcnt[slot] = 1;
    cache->idx_to_slot[idx] = slot;
    cache->slot_count++;
    ring_slot_stamp_set(cache->lru_ring, slot);

    F5_PTR_STORE(&(item->hdr_ptr), F5_PTR_CELL(u32), heap_alloc(item->hdr_words << 2, 0));
    rom_block_read_wait(cache->hdr_rom_handle, item->rom_off_words << 2, item->hdr_words << 2, (s32)F5_PTR(u32, item->hdr_ptr));
    {
        u32 off = *F5_PTR(u32, item->hdr_ptr) * 6;
        addr = cache->data_base + (s << 8);
        rom_block_read_wait(cache->data_rom_handle, off, item->byte_count, addr);
    }
    item->cache_addr = addr;
}
/* --- member 5: sub88_child_block_alloc_link --- */

void sub88_child_block_alloc_link(int owner_rec)

{
  int *child_block;
  
  child_block = (int *)heap_alloc(0x198,0);
  mem_zero_dcache(child_block,0x198);
  *child_block = owner_rec;
  F5_PTR_STORE((owner_rec + 4), int, child_block);
  return;
}

/* --- member 6: anim_channel_block_free --- */

void anim_channel_block_free(SithPuppetOwnerHdr *owner_ptr) {
    s32 i;
    RdPuppet *p = F5_PTR_LOAD(&owner_ptr->puppet, RdPuppet);
    if (p != 0) {
        for (i = 0; i < 4; i++) {
            RdPuppetTrack *tr = &p->tracks[i];
            if (tr->flags != 0) {
                anim_entry_tile_byte_decrement(((WorldCtx *)world_ptr)->paged_cache, tr->u16_array);
            }
        }
        heap_free(owner_ptr->puppet);
        owner_ptr->puppet = 0;
    }
}

/* --- member 7: anim_slot_timed_progress_advance --- */
/* @rodata_f32 0x3f800000=duration_dividend_cell,kRodata_anim_slot_timed_progress_advance_one_f32_b,kRodata_anim_slot_timed_progress_advance_one_f32 */


void anim_slot_timed_progress_advance(Rs3dLoAnimChannelCtx *animParentPtr, s32 animSlotIndex, f32 durationSeconds) {
    Rs3dLoAnimProgressSlot *p = ((Rs3dLoAnimProgressSlot *)&animParentPtr->entries[animSlotIndex]);
    p->flags = (p->flags & ~8) | 6;
    if (durationSeconds > 0.0f) {
        p->rate = 1.0f / durationSeconds;
    } else {
        p->rate = 1.0f;
    }
    p->progress += frame_dt * p->rate;
    if (p->progress >= 1.0f) {
        p->progress = 1.0f;
        p->flags &= ~4;
    }
}

/* --- member 8: anim_channel_reverse_start --- */
/* @rodata_f32 0x3f800000=kRodata_anim_channel_reverse_start_one_f32 */

void anim_channel_reverse_start(F5_PTR_CELL(void) *animChannelCtxPtrWord, s32 animChannelIndex, f32 animRateFloat)
{
  void *animChannelSlotPtr;
  s8 *linkedChannelBasePtr;
  void *followerRecPtrWord;
  animChannelSlotPtr = (void *) (((unsigned char *) animChannelCtxPtrWord) + ((animChannelIndex * 0x64) + 4));
  linkedChannelBasePtr = ((s8 *) (F5_PTR_LOAD((((s8 *) (F5_PTR_LOAD(animChannelCtxPtrWord, void))) + 0x20), void))) + 0xE0;
  if (((SithPuppetAnimTrack *)((s8 *)animChannelSlotPtr - 4))->flags_u32_field_4 != 0)
  {
    followerRecPtrWord = F5_PTR_LOAD(linkedChannelBasePtr, SithPuppetSubSlot);
    if (followerRecPtrWord != NULL)
    {
      if (((SithPuppetSubSlot *)followerRecPtrWord)->cur_track_slot == animChannelIndex)
      {
        ((SithPuppetSubSlot *)followerRecPtrWord)->event_slot_id_word = 0;
      }
    }
    ((SithPuppetAnimTrack *)((s8 *)animChannelSlotPtr - 4))->flags_u32_field_4 = (((SithPuppetAnimTrack *)((s8 *)animChannelSlotPtr - 4))->flags_u32_field_4 & (~4)) | 8;
    ((SithPuppetAnimTrack *)((s8 *)animChannelSlotPtr - 4))->invAnimRate = 1.0f;
    if (animRateFloat > 0.0f)
    {
      ((SithPuppetAnimTrack *)((s8 *)animChannelSlotPtr - 4))->invAnimRate = (f32) (1.0f / animRateFloat);
    }
  }
}
/* --- member 9: anim_slot_instant_flag_set --- */
/* @rodata_f32 0x3f800000=kRodata_anim_slot_instant_flag_set_one_f32 */

void anim_slot_instant_flag_set(s32 entryBaseWord, s32 slotIndexWord)
{
  int entryOffsetWord;
  void *entryPtr;
  entryOffsetWord = (slotIndexWord * 0x64) - -4;
  entryPtr = F5_PTR(void, entryBaseWord + entryOffsetWord);
  *((s32 *) entryPtr) = (s32) (((*((s32 *) entryPtr)) | 2) & (~0x10));
  ((SithPuppetAnimTrack *)((s8 *)entryPtr - 4))->weight = (f32) (1.0f);
}
/* --- member 10: anim_channel_entry_done --- */


void anim_channel_entry_done(F5_PTR_CELL(void) *channelArrayPtr, s32 channelIndexArg) {
    s32 (*entryDoneCallback)(void *, s32, s32);
    s32 entryFlagsWord;
    void *channelEntryPtr;
    void *ownerSubRecPtr;
    void *owner20;

    channelEntryPtr = (void *)((u8 *)channelArrayPtr + ((channelIndexArg * 0x64) + 4));
    entryFlagsWord = (s32)((RdPuppetTrack *)channelEntryPtr)->flags;
    owner20 = (F5_PTR_LOAD(((s8 *)(F5_PTR_LOAD(channelArrayPtr, void)) + 0x20), void));
    if ((entryFlagsWord != 0) && !(entryFlagsWord & 0x8000)) {
        ownerSubRecPtr = F5_PTR_LOAD(&((SithThing *)owner20)->pSubE0, void);
        if (ownerSubRecPtr != NULL) {
            if (((SithPuppetSubSlot *)ownerSubRecPtr)->cur_track_slot == channelIndexArg) {
                ((SithPuppetSubSlot *)ownerSubRecPtr)->event_slot_id_word = 0;
            }
        }
        anim_entry_tile_byte_decrement(F5_PTR(WorldCtx, world_ptr)->paged_cache, (s32)((RdPuppetTrack *)channelEntryPtr)->u16_array);
        { typedef s32 (*_f5_fn_t)(void *, s32, s32); entryDoneCallback = F5_FPTR_LOAD(&((RdPuppetTrack *)channelEntryPtr)->done_callback, _f5_fn_t); }
        ((RdPuppetTrack *)channelEntryPtr)->flags = ((RdPuppetTrack *)channelEntryPtr)->flags | 0x8000;
        if (entryDoneCallback != NULL) {
            entryDoneCallback((F5_PTR_LOAD(((s8 *)(F5_PTR_LOAD(channelArrayPtr, void)) + 0x20), void)), channelIndexArg, 0);
        }
        if (((RdPuppetTrack *)channelEntryPtr)->flags & 0x8000) {
            ((RdPuppetTrack *)channelEntryPtr)->flags = 0;
        }
    }
}
/* --- member 11: puppet_slot_key_reset --- */


void puppet_slot_key_reset(Rs3dLoAnimChannelDoneObj *puppetObjPtrWord, s32 slotIndexValue) {
    Rs3dLoAnimSlotKeyElem *animSlotKeyElem = &puppetObjPtrWord->elems[slotIndexValue];
    f32 z = 0.0f;
    mem_zero_dcache(animSlotKeyElem->zero_dcache_u8, *F5_PTR_LOAD((u32)puppetObjPtrWord->hdr, u16) & 0x3F);
    animSlotKeyElem->flags = 3;
    animSlotKeyElem->cur_time = z;
    animSlotKeyElem->prev_time = z;
}
/* --- member 12: paged_file_cache_construct --- */


Rs3dLoPagedCacheObj *paged_file_cache_construct(s32 cachePageCountArg) {
    u32 sz = (cachePageCountArg << 8) + 0x470;
    Rs3dLoPagedCacheObj *obj = (Rs3dLoPagedCacheObj *)heap_alloc(sz, 0);
    u32 i;

    mem_zero_dcache(obj, sz);
    obj->ctrl_block = ctrl_block_alloc_init(0x10, cachePageCountArg, -1);
    for (i = 0; i < 0x300; i++) {
        obj->idx_to_slot[i] = 0xFF;
    }
    for (i = 0; i < 0x40; i++) {
        obj->slot_to_idx[i] = 0xFFFF;
    }
    obj->suballoc_handle = suballoc_handle_create(0x40);
    obj->data_base = (u32)(obj + 1);
    obj->data_rom_handle = drive_ring_post_open(NULL, drive_ring_active_slot, &g_level_keys_res_name, 0);
    obj->hdr_rom_handle = drive_ring_post_open(NULL, drive_ring_active_slot, &g_level_koff_res_name, 0);
    return obj;
}
/* --- member 13: record_drive_ring_close_pair --- */

void record_drive_ring_close_pair(Rs3dLoPagedCacheObj *cache)
{
  drive_ring_post_close(cache->data_rom_handle);
  drive_ring_post_close(cache->hdr_rom_handle);
}

/* --- member 14: anim_entry_tile_byte_decrement --- */

void anim_entry_tile_byte_decrement(Rs3dLoPagedCacheObj *cache, s32 track_ptr)
{
  s32 track_idx = ((track_ptr - (s32)((WorldCtx *)world_ptr)->puppet_tracks) * (-0x49249249)) >> 3;
  cache->refs[cache->idx_to_slot[track_idx]]--;
}

/* --- member 15: world_row_u16_scaled_address --- */

u32 world_row_u16_scaled_address(u8 *row_base, s32 row_offset, s32 col_index)
{
  u8 rowByteVal;
  s32 scale_off;
  scale_off = col_index * 2;
  rowByteVal = row_base[row_offset];
  return ((WorldCtx *)world_ptr)->ptry_entries + ((u32)(*(u16 *)((((u32)rowByteVal * 0xa8) + ((WorldCtx *)world_ptr)->psub_table) + scale_off)) * 4);
}

/* --- member 16: puppet_track_record_ptr_by_key --- */

u32 puppet_track_record_ptr_by_key(s32 entry_index)
{
  WorldCtx *world = (WorldCtx *)world_ptr;
  return world->puppet_tracks + (F5_PTR(s16, world->kmap_indices)[entry_index] * 0x38);
}

/* --- member 17: sithThing_GetThingJointIndex --- */

s32 sithThing_GetThingJointIndex(s32 containerPtrWord, u32 targetKeyValue) {
    u16 *entry_base;
    u16 *entry_walk_ptr;
    s32 match_idx;
    u16 *hdr;
    u16 *header_ptr;
    s32 count;

    header_ptr = F5_PTR_LOAD((containerPtrWord + 0x88), u16);
    do {
        match_idx = 0;
        hdr = header_ptr;
        if ((targetKeyValue != 0x3F) && (header_ptr != (u16 *)0)) {
            count = *hdr & 0x3F;
            entry_base = hdr + 0x11;
            if (count != 0) {
                entry_walk_ptr = entry_base;
                do {
                    if ((*entry_walk_ptr & 0x3F) == targetKeyValue) {
                        if (header_ptr) {
                            return match_idx;
                        } else {
                            return match_idx;
                        }
                    }
                    match_idx += 1;
                    entry_walk_ptr += 0xB;
                } while (match_idx < count);
            }
        }
    } while (0);
    return 0;
}

/* --- member 18: anim_channel_any_slot_flagged --- */

u32 anim_channel_any_slot_flagged(Rs3dLoAnimChannelCtx *owner)
{
  Rs3dLoAnimChannelBlockEntry *slot = owner->entries;
  s32 slot_idx;

  if (owner->paused == 0) {
    slot_idx = 0;
    do {
      slot_idx++;
      if ((slot->flags != 0) && (F5_PTR(u8, slot->marker_sub_ptr)[2] != '\0')) {
        return 1;
      }
      slot++;
    } while (slot_idx < 4);
  }
  return 0;
}

/* --- member 19: paged_file_cache_slot_release --- */


void paged_file_cache_slot_release(Rs3dLoPagedAnimCacheMgr *obj, u32 idx) {
    u32 val;
    SithThingMeshHeader *tbl;
    SithThingMeshHeader *ent;

    obj->bits[idx >> 5] ^= (1 << (idx & 0x1F));
    val = obj->slot_to_idx[idx];
    obj->idx_to_slot[val] = 0xFF;
    obj->slot_to_idx[idx] = 0xFFFF;
    free_table_range_check(obj->free_tbl, obj->span_start[idx], obj->span_pages[idx]);
    ring_buf_byte_remove_first(((s32)F5_PTR(LruRing, obj->lru_ring)), idx);
    --obj->slot_count;
    ent = &((SithThingMeshHeader *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->puppet_tracks), void)))[val];
    heap_free((F5_PTR_LOAD(&ent->v_x, void)));
    F5_PTR_STORE(&ent->v_x, void, NULL);
}