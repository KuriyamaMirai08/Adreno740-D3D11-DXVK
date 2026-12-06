/*
 * Adreno 740 D3D11VA / DXVA2 Bitstream Synthesizer (H.264 / HEVC / VP9 / AV1)
 * SPDX-License-Identifier: AGPL-3.0-or-later
 *
 * Pure C99/C++17 header (ASan+UBSan host-testable, zero Windows-header deps).
 * Converts DXVA2 / D3D11VA PicParams + Qmatrix + SliceControl + Bitstream into
 * complete Annex-B (H.264/HEVC) or OBU/frame (AV1/VP9) bitstreams for Qualcomm
 * SM8550 Iris v3 HFI Gen2 (\\.\QcomIris).
 *
 * Also defines the exact #pragma pack(1) Microsoft DXVA binary ABI structs
 * matching Windows SDK / mingw-w64 <dxva.h> so compilation never breaks even on
 * older mingw-w64 sysroots that omit DXVA_PicParams_AV1 or HEVC extensions.
 */
#ifndef A740_DXVA_SYNTH_H
#define A740_DXVA_SYNTH_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * Exact #pragma pack(1) Microsoft DXVA Binary Structures (matching dxva.h)
 * ========================================================================= */
#pragma pack(push, 1)

typedef struct A740DxvaPicEntry {
    uint8_t bPicEntry;
} A740DxvaPicEntry;

typedef struct A740DxvaPicParamsH264 {
    uint16_t wFrameWidthInMbsMinus1;
    uint16_t wFrameHeightInMbsMinus1;
    A740DxvaPicEntry CurrPic;
    uint8_t  num_ref_frames;
    uint16_t wBitFields;
    uint8_t  bit_depth_luma_minus8;
    uint8_t  bit_depth_chroma_minus8;
    uint16_t Reserved16Bits;
    uint32_t StatusReportFeedbackNumber;
    A740DxvaPicEntry RefFrameList[16];
    int32_t  CurrFieldOrderCnt[2];
    int32_t  FieldOrderCntList[16][2];
    int8_t   pic_init_qs_minus26;
    int8_t   chroma_qp_index_offset;
    int8_t   second_chroma_qp_index_offset;
    uint8_t  ContinuationFlag;
    int8_t   pic_init_qp_minus26;
    uint8_t  num_ref_idx_l0_active_minus1;
    uint8_t  num_ref_idx_l1_active_minus1;
    uint8_t  Reserved8BitsA;
    uint16_t FrameNumList[16];
    uint32_t UsedForReferenceFlags;
    uint16_t NonExistingFrameFlags;
    uint16_t frame_num;
    uint8_t  log2_max_frame_num_minus4;
    uint8_t  pic_order_cnt_type;
    uint8_t  log2_max_pic_order_cnt_lsb_minus4;
    uint8_t  delta_pic_order_always_zero_flag;
    uint8_t  direct_8x8_inference_flag;
    uint8_t  entropy_coding_mode_flag;
    uint8_t  pic_order_present_flag;
    uint8_t  num_slice_groups_minus1;
    uint8_t  slice_group_map_type;
    uint8_t  deblocking_filter_control_present_flag;
    uint8_t  redundant_pic_cnt_present_flag;
    uint8_t  Reserved8BitsB;
    uint16_t slice_group_change_rate_minus1;
    uint8_t  SliceGroupMap[810];
} A740DxvaPicParamsH264;

typedef struct A740DxvaQmatrixH264 {
    uint8_t bScalingLists4x4[6][16];
    uint8_t bScalingLists8x8[2][64];
} A740DxvaQmatrixH264;

typedef struct A740DxvaSliceShort {
    uint32_t BSNALunitDataLocation;
    uint32_t SliceBytesInBuffer;
    uint16_t wBadSliceChopping;
} A740DxvaSliceShort;

typedef struct A740DxvaPicParamsHEVC {
    uint16_t PicWidthInMinCbsY;
    uint16_t PicHeightInMinCbsY;
    uint16_t wFormatAndSequenceInfoFlags;
    A740DxvaPicEntry CurrPic;
    uint8_t  sps_max_dec_pic_buffering_minus1;
    uint8_t  log2_min_luma_coding_block_size_minus3;
    uint8_t  log2_diff_max_min_luma_coding_block_size;
    uint8_t  log2_min_transform_block_size_minus2;
    uint8_t  log2_diff_max_min_transform_block_size;
    uint8_t  max_transform_hierarchy_depth_inter;
    uint8_t  max_transform_hierarchy_depth_intra;
    uint8_t  num_short_term_ref_pic_sets;
    uint8_t  num_long_term_ref_pics_sps;
    uint8_t  num_ref_idx_l0_default_active_minus1;
    uint8_t  num_ref_idx_l1_default_active_minus1;
    int8_t   init_qp_minus26;
    uint8_t  ucNumDeltaPocsOfRefRpsIdx;
    uint16_t wNumBitsForShortTermRPSInSlice;
    uint16_t ReservedBits2;
    uint32_t dwCodingParamToolFlags;
    uint32_t dwCodingSettingPicturePropertyFlags;
    int8_t   pps_cb_qp_offset;
    int8_t   pps_cr_qp_offset;
    uint8_t  num_tile_columns_minus1;
    uint8_t  num_tile_rows_minus1;
    uint16_t column_width_minus1[19];
    uint16_t row_height_minus1[21];
    uint8_t  diff_cu_qp_delta_depth;
    int8_t   pps_beta_offset_div2;
    int8_t   pps_tc_offset_div2;
    uint8_t  log2_parallel_merge_level_minus2;
    int32_t  CurrPicOrderCntVal;
    A740DxvaPicEntry RefPicList[15];
    uint8_t  ReservedBits5;
    int32_t  PicOrderCntValList[15];
    uint8_t  RefPicSetStCurrBefore[8];
    uint8_t  RefPicSetStCurrAfter[8];
    uint8_t  RefPicSetLtCurr[8];
    uint16_t ReservedBits6;
    uint16_t ReservedBits7;
    uint32_t StatusReportFeedbackNumber;
} A740DxvaPicParamsHEVC;

typedef struct A740DxvaQmatrixHEVC {
    uint8_t ucScalingLists0[6][16];
    uint8_t ucScalingLists1[6][64];
    uint8_t ucScalingLists2[6][64];
    uint8_t ucScalingLists3[2][64];
    uint8_t ucScalingListDCCoefSizeID2[6];
    uint8_t ucScalingListDCCoefSizeID3[2];
} A740DxvaQmatrixHEVC;

typedef struct A740DxvaPicParamsAV1Head {
    uint32_t width;
    uint32_t height;
    uint32_t max_width;
    uint32_t max_height;
    uint8_t  CurrPicTextureIndex;
    uint8_t  superres_denom;
    uint8_t  bitdepth;
    uint8_t  seq_profile;
    struct {
        uint8_t  cols;
        uint8_t  rows;
        uint16_t context_update_id;
        uint16_t widths[64];
        uint16_t heights[64];
    } tiles;
    uint32_t CodingParamToolFlags;
    uint8_t  FormatAndPictureInfoFlags;
    uint8_t  primary_ref_frame;
    uint8_t  order_hint;
    uint8_t  order_hint_bits;
} A740DxvaPicParamsAV1Head;

#pragma pack(pop)

/* =========================================================================
 * Bitstream Writer + Reader + RBSP Emulation Prevention
 * ========================================================================= */
typedef struct A740BitWriter {
    uint8_t *buf;
    size_t   cap;
    size_t   byte_pos;
    uint8_t  bit_pos; /* 0..7 bits already written into current byte */
    bool     overflow;
} A740BitWriter;

static inline void a740_bw_init(A740BitWriter *bw, uint8_t *buf, size_t cap) {
    bw->buf      = buf;
    bw->cap      = cap;
    bw->byte_pos = 0u;
    bw->bit_pos  = 0u;
    bw->overflow = false;
    if (buf && cap > 0u)
        buf[0] = 0u;
}

static inline void a740_bw_bit(A740BitWriter *bw, uint32_t bit) {
    if (bw->overflow || !bw->buf || bw->byte_pos >= bw->cap) {
        bw->overflow = true;
        return;
    }
    if (bit & 1u)
        bw->buf[bw->byte_pos] |= (uint8_t)(1u << (7u - bw->bit_pos));
    bw->bit_pos++;
    if (bw->bit_pos == 8u) {
        bw->bit_pos = 0u;
        bw->byte_pos++;
        if (bw->byte_pos < bw->cap)
            bw->buf[bw->byte_pos] = 0u;
    }
}

static inline void a740_bw_bits(A740BitWriter *bw, uint32_t val, unsigned nbits) {
    for (unsigned i = nbits; i > 0u; i--)
        a740_bw_bit(bw, (val >> (i - 1u)) & 1u);
}

static inline void a740_bw_ue(A740BitWriter *bw, uint32_t val) {
    uint32_t code = val + 1u;
    unsigned len  = 0u;
    for (uint32_t t = code; t > 0u; t >>= 1)
        len++;
    if (len > 1u)
        a740_bw_bits(bw, 0u, len - 1u);
    a740_bw_bits(bw, code, len);
}

static inline void a740_bw_se(A740BitWriter *bw, int32_t val) {
    uint32_t code = (val <= 0) ? (uint32_t)(-2 * (int64_t)val)
                               : (uint32_t)(2 * (int64_t)val - 1);
    a740_bw_ue(bw, code);
}

static inline void a740_bw_rbsp_trailing(A740BitWriter *bw) {
    a740_bw_bit(bw, 1u);
    while (bw->bit_pos != 0u && !bw->overflow)
        a740_bw_bit(bw, 0u);
}

static inline size_t a740_bw_bytes(const A740BitWriter *bw) {
    if (bw->overflow)
        return 0u;
    return bw->byte_pos + (bw->bit_pos ? 1u : 0u);
}

/* Minimal Exp-Golomb reader to extract pps_id from an existing slice NALU */
typedef struct A740BitReader {
    const uint8_t *buf;
    size_t         len;
    size_t         byte_pos;
    uint8_t        bit_pos;
    uint8_t        zeros; /* consecutive 0x00 bytes seen for EPB skipping */
} A740BitReader;

static inline bool a740_br_bit(A740BitReader *br, uint32_t *out) {
    if (br->bit_pos == 0u) {
        /* Skip RBSP emulation prevention byte 0x03 after 0x00 0x00 */
        if (br->zeros >= 2u && br->byte_pos < br->len && br->buf[br->byte_pos] == 0x03u) {
            br->byte_pos++;
            br->zeros = 0u;
        }
        if (br->byte_pos >= br->len)
            return false;
    }
    uint8_t b = br->buf[br->byte_pos];
    *out = (uint32_t)((b >> (7u - br->bit_pos)) & 1u);
    br->bit_pos++;
    if (br->bit_pos == 8u) {
        br->bit_pos = 0u;
        br->byte_pos++;
        if (b == 0x00u)
            br->zeros = (br->zeros < 2u) ? (uint8_t)(br->zeros + 1u) : 2u;
        else
            br->zeros = 0u;
    }
    return true;
}

static inline bool a740_br_ue(A740BitReader *br, uint32_t *out) {
    unsigned lz = 0u;
    uint32_t bit = 0u;
    while (lz < 31u) {
        if (!a740_br_bit(br, &bit))
            return false;
        if (bit)
            break;
        lz++;
    }
    if (lz >= 31u)
        return false;
    uint32_t val = 1u;
    for (unsigned i = 0u; i < lz; i++) {
        if (!a740_br_bit(br, &bit))
            return false;
        val = (val << 1) | bit;
    }
    *out = val - 1u;
    return true;
}

/* Emit Annex-B 4-byte start code + NAL header + emulation-prevented RBSP */
static inline bool a740_dxva_emit_annexb_nalu(
    uint8_t *out, size_t out_cap, size_t *pos,
    const uint8_t *nal_hdr, size_t hdr_len,
    const uint8_t *rbsp, size_t rbsp_len)
{
    if (!out || !pos || !nal_hdr || hdr_len == 0u || (!rbsp && rbsp_len > 0u))
        return false;
    if (*pos + 4u + hdr_len > out_cap)
        return false;
    out[(*pos)++] = 0x00u;
    out[(*pos)++] = 0x00u;
    out[(*pos)++] = 0x00u;
    out[(*pos)++] = 0x01u;
    for (size_t i = 0u; i < hdr_len; i++)
        out[(*pos)++] = nal_hdr[i];

    unsigned zeros = 0u;
    for (size_t i = 0u; i < rbsp_len; i++) {
        uint8_t b = rbsp[i];
        if (zeros == 2u && b <= 0x03u) {
            if (*pos >= out_cap)
                return false;
            out[(*pos)++] = 0x03u;
            zeros = 0u;
        }
        if (*pos >= out_cap)
            return false;
        out[(*pos)++] = b;
        zeros = (b == 0x00u) ? (zeros < 2u ? zeros + 1u : 2u) : 0u;
    }
    return true;
}

static inline bool a740_dxva_emit_slice_annexb(
    uint8_t *out, size_t out_cap, size_t *pos,
    const uint8_t *slice, size_t slice_len)
{
    if (!out || !pos || !slice || slice_len == 0u)
        return false;
    /* Normalize 3-byte start code (00 00 01) -> 4-byte (00 00 00 01), keep 4-byte,
     * or prepend 00 00 00 01 to bare NALUs. */
    if (slice_len >= 4u && slice[0] == 0u && slice[1] == 0u && slice[2] == 0u && slice[3] == 1u) {
        if (*pos + slice_len > out_cap)
            return false;
        memcpy(out + *pos, slice, slice_len);
        *pos += slice_len;
        return true;
    }
    if (slice_len >= 3u && slice[0] == 0u && slice[1] == 0u && slice[2] == 1u) {
        if (*pos + 1u + slice_len > out_cap)
            return false;
        out[(*pos)++] = 0x00u;
        memcpy(out + *pos, slice, slice_len);
        *pos += slice_len;
        return true;
    }
    if (*pos + 4u + slice_len > out_cap)
        return false;
    out[(*pos)++] = 0x00u;
    out[(*pos)++] = 0x00u;
    out[(*pos)++] = 0x00u;
    out[(*pos)++] = 0x01u;
    memcpy(out + *pos, slice, slice_len);
    *pos += slice_len;
    return true;
}

/* =========================================================================
 * Annex-B Parameter Set Detection & Slice PPS ID Extraction
 * ========================================================================= */
static inline bool a740_dxva_h264_has_sps_pps(const uint8_t *bs, size_t len) {
    bool has_sps = false, has_pps = false;
    for (size_t i = 0u; i + 3u < len; i++) {
        size_t sc = 0u;
        if (bs[i] == 0u && bs[i + 1u] == 0u && bs[i + 2u] == 1u) {
            sc = 3u;
        } else if (i + 4u < len && bs[i] == 0u && bs[i + 1u] == 0u && bs[i + 2u] == 0u && bs[i + 3u] == 1u) {
            sc = 4u;
        }
        if (sc > 0u) {
            uint8_t nal_type = bs[i + sc] & 0x1Fu;
            if (nal_type == 7u) has_sps = true;
            if (nal_type == 8u) has_pps = true;
            if (has_sps && has_pps) return true;
            i += sc;
        }
    }
    return false;
}

static inline uint32_t a740_dxva_h264_peek_slice_pps_id(const uint8_t *slice, size_t len) {
    size_t off = 0u;
    if (len >= 4u && slice[0] == 0u && slice[1] == 0u && slice[2] == 0u && slice[3] == 1u)
        off = 4u;
    else if (len >= 3u && slice[0] == 0u && slice[1] == 0u && slice[2] == 1u)
        off = 3u;
    if (off + 2u > len)
        return 0u;
    uint8_t nal_type = slice[off] & 0x1Fu;
    if (nal_type < 1u || nal_type > 5u)
        return 0u;
    A740BitReader br = { slice + off + 1u, len - off - 1u, 0u, 0u, 0u };
    uint32_t first_mb = 0u, slice_type = 0u, pps_id = 0u;
    if (a740_br_ue(&br, &first_mb) && a740_br_ue(&br, &slice_type) && a740_br_ue(&br, &pps_id)) {
        if (pps_id <= 255u)
            return pps_id;
    }
    return 0u;
}

static inline bool a740_dxva_hevc_has_vps_sps_pps(const uint8_t *bs, size_t len) {
    bool has_vps = false, has_sps = false, has_pps = false;
    for (size_t i = 0u; i + 4u < len; i++) {
        size_t sc = 0u;
        if (bs[i] == 0u && bs[i + 1u] == 0u && bs[i + 2u] == 1u) {
            sc = 3u;
        } else if (i + 5u < len && bs[i] == 0u && bs[i + 1u] == 0u && bs[i + 2u] == 0u && bs[i + 3u] == 1u) {
            sc = 4u;
        }
        if (sc > 0u) {
            uint8_t nal_type = (uint8_t)((bs[i + sc] >> 1) & 0x3Fu);
            if (nal_type == 32u) has_vps = true;
            if (nal_type == 33u) has_sps = true;
            if (nal_type == 34u) has_pps = true;
            if (has_vps && has_sps && has_pps) return true;
            i += sc;
        }
    }
    return false;
}

static inline uint32_t a740_dxva_hevc_peek_slice_pps_id(const uint8_t *slice, size_t len) {
    size_t off = 0u;
    if (len >= 4u && slice[0] == 0u && slice[1] == 0u && slice[2] == 0u && slice[3] == 1u)
        off = 4u;
    else if (len >= 3u && slice[0] == 0u && slice[1] == 0u && slice[2] == 1u)
        off = 3u;
    if (off + 3u > len)
        return 0u;
    uint8_t nal_type = (uint8_t)((slice[off] >> 1) & 0x3Fu);
    if (nal_type > 21u)
        return 0u;
    A740BitReader br = { slice + off + 2u, len - off - 2u, 0u, 0u, 0u };
    uint32_t first_slice = 0u, no_output = 0u, pps_id = 0u;
    if (!a740_br_bit(&br, &first_slice))
        return 0u;
    if (nal_type >= 16u && nal_type <= 23u) {
        if (!a740_br_bit(&br, &no_output))
            return 0u;
    }
    if (a740_br_ue(&br, &pps_id) && pps_id <= 63u)
        return pps_id;
    return 0u;
}

/* =========================================================================
 * H.264 Annex-B SPS + PPS + Slice Synthesizer
 * ========================================================================= */
static inline void a740_dxva_write_h264_scaling_list(
    A740BitWriter *bw, const uint8_t *list, unsigned count)
{
    int32_t last_scale = 8;
    for (unsigned i = 0u; i < count; i++) {
        int32_t target = (int32_t)list[i];
        if (target == 0)
            target = 16; /* prevent accidental fallback-to-default sentinel */
        int32_t delta = (target - last_scale + 256) % 256;
        if (delta > 127)
            delta -= 256;
        a740_bw_se(bw, delta);
        last_scale = target;
    }
}

static inline size_t a740_dxva_synth_h264(
    const A740DxvaPicParamsH264 *pp,
    const A740DxvaQmatrixH264   *qm,
    const A740DxvaSliceShort    *slices,
    size_t                       num_slices,
    const uint8_t               *bs,
    size_t                       bs_len,
    uint32_t                     coded_width,
    uint32_t                     coded_height,
    uint8_t                     *out,
    size_t                       out_cap)
{
    if (!bs || bs_len == 0u || !out || out_cap == 0u)
        return 0u;

    /* Passthrough if bitstream already contains Annex-B SPS + PPS */
    if (!pp || a740_dxva_h264_has_sps_pps(bs, bs_len)) {
        if (bs_len > out_cap)
            return 0u;
        memcpy(out, bs, bs_len);
        return bs_len;
    }

    const uint16_t bf                = pp->wBitFields;
    const uint32_t mbaff             = (bf >> 1) & 1u;
    const uint32_t sep_color_plane   = (bf >> 2) & 1u;
    const uint32_t chroma_fmt_idc    = (bf >> 4) & 3u;
    const uint32_t constrained_intra = (bf >> 7) & 1u;
    const uint32_t weighted_pred     = (bf >> 8) & 1u;
    const uint32_t weighted_bipred   = (bf >> 9) & 3u;
    const uint32_t frame_mbs_only    = (bf >> 12) & 1u;
    const uint32_t transform_8x8     = (bf >> 13) & 1u;

    const bool has_qm = (qm != NULL);
    const bool need_pps_ext = (transform_8x8 != 0u) || has_qm ||
                              (pp->second_chroma_qp_index_offset != pp->chroma_qp_index_offset);

    uint32_t profile_idc = 77u; /* Main */
    if (pp->bit_depth_luma_minus8 > 0u || pp->bit_depth_chroma_minus8 > 0u)
        profile_idc = 110u; /* High 10 */
    else if (chroma_fmt_idc == 2u)
        profile_idc = 122u; /* High 4:2:2 */
    else if (chroma_fmt_idc == 3u)
        profile_idc = 244u; /* High 4:4:4 */
    else if (need_pps_ext)
        profile_idc = 100u; /* High */

    /* Peek active pps_id from first slice so synthesized PPS always matches */
    uint32_t pps_id = 0u;
    if (slices && num_slices > 0u &&
        slices[0].BSNALunitDataLocation < bs_len &&
        slices[0].SliceBytesInBuffer > 0u &&
        (size_t)slices[0].BSNALunitDataLocation + (size_t)slices[0].SliceBytesInBuffer <= bs_len) {
        pps_id = a740_dxva_h264_peek_slice_pps_id(
            bs + slices[0].BSNALunitDataLocation, slices[0].SliceBytesInBuffer);
    } else {
        pps_id = a740_dxva_h264_peek_slice_pps_id(bs, bs_len);
    }

    size_t pos = 0u;

    /* ---- Synthesize H.264 SPS (NAL type 7) ---- */
    uint8_t sps_rbsp[128];
    A740BitWriter bw;
    a740_bw_init(&bw, sps_rbsp, sizeof(sps_rbsp));

    a740_bw_bits(&bw, profile_idc, 8u);
    a740_bw_bits(&bw, 0u, 8u);    /* constraint_set0..5_flags + reserved_zero_2bits */
    a740_bw_bits(&bw, 51u, 8u);   /* level_idc = 5.1 */
    a740_bw_ue(&bw, 0u);          /* seq_parameter_set_id */

    if (profile_idc == 100u || profile_idc == 110u ||
        profile_idc == 122u || profile_idc == 244u) {
        a740_bw_ue(&bw, chroma_fmt_idc);
        if (chroma_fmt_idc == 3u)
            a740_bw_bit(&bw, sep_color_plane);
        a740_bw_ue(&bw, pp->bit_depth_luma_minus8);
        a740_bw_ue(&bw, pp->bit_depth_chroma_minus8);
        a740_bw_bit(&bw, 0u); /* qpprime_y_zero_transform_bypass_flag */
        a740_bw_bit(&bw, 0u); /* seq_scaling_matrix_present_flag (lists placed in PPS) */
    }

    a740_bw_ue(&bw, pp->log2_max_frame_num_minus4);
    a740_bw_ue(&bw, pp->pic_order_cnt_type);
    if (pp->pic_order_cnt_type == 0u) {
        a740_bw_ue(&bw, pp->log2_max_pic_order_cnt_lsb_minus4);
    } else if (pp->pic_order_cnt_type == 1u) {
        a740_bw_bit(&bw, pp->delta_pic_order_always_zero_flag ? 1u : 0u);
        a740_bw_se(&bw, 0);
        a740_bw_se(&bw, 0);
        a740_bw_ue(&bw, 0u);
    }

    a740_bw_ue(&bw, pp->num_ref_frames);
    a740_bw_bit(&bw, 0u); /* gaps_in_frame_num_value_allowed_flag */
    a740_bw_ue(&bw, pp->wFrameWidthInMbsMinus1);
    uint32_t pic_h_map_units_m1 = pp->wFrameHeightInMbsMinus1;
    if (!frame_mbs_only && pic_h_map_units_m1 >= 1u)
        pic_h_map_units_m1 = ((pic_h_map_units_m1 + 1u) / 2u) - 1u;
    a740_bw_ue(&bw, pic_h_map_units_m1);
    a740_bw_bit(&bw, frame_mbs_only);
    if (!frame_mbs_only)
        a740_bw_bit(&bw, mbaff);
    a740_bw_bit(&bw, pp->direct_8x8_inference_flag ? 1u : 0u);

    uint32_t mb_w = ((uint32_t)pp->wFrameWidthInMbsMinus1 + 1u) * 16u;
    uint32_t mb_h = ((uint32_t)pp->wFrameHeightInMbsMinus1 + 1u) * 16u;
    uint32_t crop_unit_x = (chroma_fmt_idc == 1u || chroma_fmt_idc == 2u) ? 2u : 1u;
    uint32_t crop_unit_y = ((chroma_fmt_idc == 1u) ? 2u : 1u) * (2u - frame_mbs_only);
    uint32_t crop_r = (coded_width > 0u && coded_width < mb_w)
                        ? ((mb_w - coded_width) / crop_unit_x) : 0u;
    uint32_t crop_b = (coded_height > 0u && coded_height < mb_h)
                        ? ((mb_h - coded_height) / crop_unit_y) : 0u;
    if (crop_r > 0u || crop_b > 0u) {
        a740_bw_bit(&bw, 1u);
        a740_bw_ue(&bw, 0u);
        a740_bw_ue(&bw, crop_r);
        a740_bw_ue(&bw, 0u);
        a740_bw_ue(&bw, crop_b);
    } else {
        a740_bw_bit(&bw, 0u);
    }
    a740_bw_bit(&bw, 0u); /* vui_parameters_present_flag */
    a740_bw_rbsp_trailing(&bw);

    size_t sps_len = a740_bw_bytes(&bw);
    const uint8_t sps_hdr[1] = { 0x67u };
    if (sps_len == 0u || !a740_dxva_emit_annexb_nalu(out, out_cap, &pos, sps_hdr, 1u, sps_rbsp, sps_len))
        return 0u;

    /* ---- Synthesize H.264 PPS (NAL type 8) ---- */
    uint8_t pps_rbsp[512];
    a740_bw_init(&bw, pps_rbsp, sizeof(pps_rbsp));

    a740_bw_ue(&bw, pps_id);
    a740_bw_ue(&bw, 0u); /* seq_parameter_set_id */
    a740_bw_bit(&bw, pp->entropy_coding_mode_flag ? 1u : 0u);
    a740_bw_bit(&bw, pp->pic_order_present_flag ? 1u : 0u);
    a740_bw_ue(&bw, 0u); /* num_slice_groups_minus1 */
    a740_bw_ue(&bw, pp->num_ref_idx_l0_active_minus1);
    a740_bw_ue(&bw, pp->num_ref_idx_l1_active_minus1);
    a740_bw_bit(&bw, weighted_pred);
    a740_bw_bits(&bw, weighted_bipred, 2u);
    a740_bw_se(&bw, pp->pic_init_qp_minus26);
    a740_bw_se(&bw, pp->pic_init_qs_minus26);
    a740_bw_se(&bw, pp->chroma_qp_index_offset);
    a740_bw_bit(&bw, pp->deblocking_filter_control_present_flag ? 1u : 0u);
    a740_bw_bit(&bw, constrained_intra);
    a740_bw_bit(&bw, pp->redundant_pic_cnt_present_flag ? 1u : 0u);

    if (need_pps_ext) {
        a740_bw_bit(&bw, transform_8x8);
        a740_bw_bit(&bw, has_qm ? 1u : 0u);
        if (has_qm) {
            for (unsigned i = 0u; i < 6u; i++) {
                a740_bw_bit(&bw, 1u);
                a740_dxva_write_h264_scaling_list(&bw, qm->bScalingLists4x4[i], 16u);
            }
            if (transform_8x8) {
                for (unsigned i = 0u; i < 2u; i++) {
                    a740_bw_bit(&bw, 1u);
                    a740_dxva_write_h264_scaling_list(&bw, qm->bScalingLists8x8[i], 64u);
                }
            }
        }
        a740_bw_se(&bw, pp->second_chroma_qp_index_offset);
    }
    a740_bw_rbsp_trailing(&bw);

    size_t pps_len = a740_bw_bytes(&bw);
    const uint8_t pps_hdr[1] = { 0x68u };
    if (pps_len == 0u || !a740_dxva_emit_annexb_nalu(out, out_cap, &pos, pps_hdr, 1u, pps_rbsp, pps_len))
        return 0u;

    /* ---- Emit slices using DXVA_Slice_H264_Short ---- */
    if (slices && num_slices > 0u) {
        size_t emitted = 0u;
        for (size_t i = 0u; i < num_slices; i++) {
            size_t loc = slices[i].BSNALunitDataLocation;
            size_t sln = slices[i].SliceBytesInBuffer;
            if (sln == 0u || loc > bs_len || sln > bs_len - loc)
                continue;
            if (!a740_dxva_emit_slice_annexb(out, out_cap, &pos, bs + loc, sln))
                return 0u;
            emitted++;
        }
        if (emitted == 0u)
            return 0u;
    } else {
        if (!a740_dxva_emit_slice_annexb(out, out_cap, &pos, bs, bs_len))
            return 0u;
    }

    return pos;
}

/* =========================================================================
 * HEVC Annex-B VPS + SPS + PPS + Slice Synthesizer
 * ========================================================================= */
static inline void a740_dxva_write_hevc_ptl(A740BitWriter *bw, uint32_t profile_idc) {
    a740_bw_bits(bw, 0u, 2u); /* general_profile_space */
    a740_bw_bit(bw, 0u);      /* general_tier_flag */
    a740_bw_bits(bw, profile_idc, 5u);
    uint32_t compat = (profile_idc < 32u) ? (1u << (31u - profile_idc)) : 0u;
    a740_bw_bits(bw, compat, 32u);
    a740_bw_bit(bw, 1u);      /* general_progressive_source_flag */
    a740_bw_bit(bw, 0u);      /* general_interlaced_source_flag */
    a740_bw_bit(bw, 1u);      /* general_non_packed_constraint_flag */
    a740_bw_bit(bw, 1u);      /* general_frame_only_constraint_flag */
    a740_bw_bits(bw, 0u, 32u);
    a740_bw_bits(bw, 0u, 12u); /* 44 reserved zero bits */
    a740_bw_bits(bw, 153u, 8u); /* general_level_idc = Level 5.1 (5.1 * 30) */
}

static inline void a740_dxva_write_hevc_scaling_list_data(
    A740BitWriter *bw, const A740DxvaQmatrixHEVC *qm)
{
    for (unsigned size_id = 0u; size_id < 4u; size_id++) {
        unsigned step = (size_id == 3u) ? 3u : 1u;
        for (unsigned mat_id = 0u; mat_id < 6u; mat_id += step) {
            a740_bw_bit(bw, 1u); /* scaling_list_pred_mode_flag = explicit */
            const uint8_t *list = NULL;
            unsigned count = (size_id == 0u) ? 16u : 64u;
            int32_t next_coef = 8;
            if (size_id == 0u) {
                list = qm->ucScalingLists0[mat_id];
            } else if (size_id == 1u) {
                list = qm->ucScalingLists1[mat_id];
            } else if (size_id == 2u) {
                list = qm->ucScalingLists2[mat_id];
                int32_t dc = (int32_t)qm->ucScalingListDCCoefSizeID2[mat_id];
                if (dc < 1) dc = 16;
                a740_bw_se(bw, dc - 8);
                next_coef = dc;
            } else {
                unsigned idx3 = (mat_id == 0u) ? 0u : 1u;
                list = qm->ucScalingLists3[idx3];
                int32_t dc = (int32_t)qm->ucScalingListDCCoefSizeID3[idx3];
                if (dc < 1) dc = 16;
                a740_bw_se(bw, dc - 8);
                next_coef = dc;
            }
            for (unsigned i = 0u; i < count; i++) {
                int32_t target = (int32_t)list[i];
                if (target < 1) target = 16;
                int32_t delta = (target - next_coef + 256) % 256;
                if (delta > 127)
                    delta -= 256;
                a740_bw_se(bw, delta);
                next_coef = target;
            }
        }
    }
}

static inline size_t a740_dxva_synth_hevc(
    const A740DxvaPicParamsHEVC *pp,
    const A740DxvaQmatrixHEVC   *qm,
    const A740DxvaSliceShort    *slices,
    size_t                       num_slices,
    const uint8_t               *bs,
    size_t                       bs_len,
    uint32_t                     coded_width,
    uint32_t                     coded_height,
    uint8_t                     *out,
    size_t                       out_cap)
{
    if (!bs || bs_len == 0u || !out || out_cap == 0u)
        return 0u;

    /* Passthrough if bitstream already carries Annex-B VPS + SPS + PPS */
    if (!pp || a740_dxva_hevc_has_vps_sps_pps(bs, bs_len)) {
        if (bs_len > out_cap)
            return 0u;
        memcpy(out, bs, bs_len);
        return bs_len;
    }

    const uint16_t fsi              = pp->wFormatAndSequenceInfoFlags;
    const uint32_t chroma_fmt_idc   = (fsi >> 0) & 3u;
    const uint32_t sep_color_plane  = (fsi >> 2) & 1u;
    const uint32_t bd_luma_m8       = (fsi >> 3) & 7u;
    const uint32_t bd_chroma_m8     = (fsi >> 6) & 7u;
    const uint32_t log2_max_poc_m4  = (fsi >> 9) & 15u;
    const uint32_t no_reorder       = (fsi >> 13) & 1u;

    const uint32_t cpt              = pp->dwCodingParamToolFlags;
    const uint32_t scaling_en       = (cpt >> 0) & 1u;
    const uint32_t amp_en           = (cpt >> 1) & 1u;
    const uint32_t sao_en           = (cpt >> 2) & 1u;
    const uint32_t pcm_en           = (cpt >> 3) & 1u;
    const uint32_t pcm_bd_luma_m1   = (cpt >> 4) & 15u;
    const uint32_t pcm_bd_chroma_m1 = (cpt >> 8) & 15u;
    const uint32_t pcm_min_cb_m3    = (cpt >> 12) & 3u;
    const uint32_t pcm_diff_cb      = (cpt >> 14) & 3u;
    const uint32_t pcm_lf_dis       = (cpt >> 16) & 1u;
    const uint32_t ltrp_present     = (cpt >> 17) & 1u;
    const uint32_t sps_tmvp_en      = (cpt >> 18) & 1u;
    const uint32_t strong_smooth    = (cpt >> 19) & 1u;
    const uint32_t dep_slices_en    = (cpt >> 20) & 1u;
    const uint32_t out_flag_pres    = (cpt >> 21) & 1u;
    const uint32_t extra_sh_bits    = (cpt >> 22) & 7u;
    const uint32_t sign_hiding_en   = (cpt >> 25) & 1u;
    const uint32_t cabac_init_pres  = (cpt >> 26) & 1u;

    const uint32_t csp              = pp->dwCodingSettingPicturePropertyFlags;
    const uint32_t constr_intra     = (csp >> 0) & 1u;
    const uint32_t xform_skip_en    = (csp >> 1) & 1u;
    const uint32_t cu_qp_delta_en   = (csp >> 2) & 1u;
    const uint32_t slice_ch_qp_pres = (csp >> 3) & 1u;
    const uint32_t weighted_pred    = (csp >> 4) & 1u;
    const uint32_t weighted_bipred  = (csp >> 5) & 1u;
    const uint32_t transquant_byp   = (csp >> 6) & 1u;
    const uint32_t tiles_en         = (csp >> 7) & 1u;
    const uint32_t wpp_en           = (csp >> 8) & 1u;
    const uint32_t uniform_tiles    = (csp >> 9) & 1u;
    const uint32_t lf_across_tiles  = (csp >> 10) & 1u;
    const uint32_t lf_across_slices = (csp >> 11) & 1u;
    const uint32_t db_override_en   = (csp >> 12) & 1u;
    const uint32_t db_disabled      = (csp >> 13) & 1u;
    const uint32_t lists_mod_pres   = (csp >> 14) & 1u;
    const uint32_t sh_ext_pres      = (csp >> 15) & 1u;

    const uint32_t profile_idc = (bd_luma_m8 > 0u || bd_chroma_m8 > 0u) ? 2u : 1u; /* Main10 : Main */
    const uint32_t max_dpb_m1  = pp->sps_max_dec_pic_buffering_minus1;
    const uint32_t max_reorder = no_reorder ? 0u : max_dpb_m1;

    /* Peek active pps_id from first slice */
    uint32_t pps_id = 0u;
    if (slices && num_slices > 0u &&
        slices[0].BSNALunitDataLocation < bs_len &&
        slices[0].SliceBytesInBuffer > 0u &&
        (size_t)slices[0].BSNALunitDataLocation + (size_t)slices[0].SliceBytesInBuffer <= bs_len) {
        pps_id = a740_dxva_hevc_peek_slice_pps_id(
            bs + slices[0].BSNALunitDataLocation, slices[0].SliceBytesInBuffer);
    } else {
        pps_id = a740_dxva_hevc_peek_slice_pps_id(bs, bs_len);
    }

    size_t pos = 0u;
    A740BitWriter bw;

    /* ---- Synthesize HEVC VPS (NAL type 32 -> 0x40 0x01) ---- */
    uint8_t vps_rbsp[64];
    a740_bw_init(&bw, vps_rbsp, sizeof(vps_rbsp));
    a740_bw_bits(&bw, 0u, 4u);       /* vps_video_parameter_set_id */
    a740_bw_bit(&bw, 1u);            /* vps_base_layer_internal_flag */
    a740_bw_bit(&bw, 1u);            /* vps_base_layer_available_flag */
    a740_bw_bits(&bw, 0u, 6u);       /* vps_max_layers_minus1 */
    a740_bw_bits(&bw, 0u, 3u);       /* vps_max_sub_layers_minus1 */
    a740_bw_bit(&bw, 1u);            /* vps_temporal_id_nesting_flag */
    a740_bw_bits(&bw, 0xFFFFu, 16u); /* vps_reserved_0xffff_16bits */
    a740_dxva_write_hevc_ptl(&bw, profile_idc);
    a740_bw_bit(&bw, 0u);            /* vps_sub_layer_ordering_info_present_flag */
    a740_bw_ue(&bw, max_dpb_m1);
    a740_bw_ue(&bw, max_reorder);
    a740_bw_ue(&bw, 0u);             /* vps_max_latency_increase_plus1 */
    a740_bw_bits(&bw, 0u, 6u);       /* vps_max_layer_id */
    a740_bw_ue(&bw, 0u);             /* vps_num_layer_sets_minus1 */
    a740_bw_bit(&bw, 0u);            /* vps_timing_info_present_flag */
    a740_bw_bit(&bw, 0u);            /* vps_extension_flag */
    a740_bw_rbsp_trailing(&bw);

    size_t vps_len = a740_bw_bytes(&bw);
    const uint8_t vps_hdr[2] = { 0x40u, 0x01u };
    if (vps_len == 0u || !a740_dxva_emit_annexb_nalu(out, out_cap, &pos, vps_hdr, 2u, vps_rbsp, vps_len))
        return 0u;

    /* ---- Synthesize HEVC SPS (NAL type 33 -> 0x42 0x01) ---- */
    uint8_t sps_rbsp[1536];
    a740_bw_init(&bw, sps_rbsp, sizeof(sps_rbsp));
    a740_bw_bits(&bw, 0u, 4u); /* sps_video_parameter_set_id */
    a740_bw_bits(&bw, 0u, 3u); /* sps_max_sub_layers_minus1 */
    a740_bw_bit(&bw, 1u);      /* sps_temporal_id_nesting_flag */
    a740_dxva_write_hevc_ptl(&bw, profile_idc);
    a740_bw_ue(&bw, 0u);       /* sps_seq_parameter_set_id */
    a740_bw_ue(&bw, chroma_fmt_idc);
    if (chroma_fmt_idc == 3u)
        a740_bw_bit(&bw, sep_color_plane);

    uint32_t min_cb_log2 = (uint32_t)pp->log2_min_luma_coding_block_size_minus3 + 3u;
    if (min_cb_log2 > 6u) min_cb_log2 = 6u;
    uint32_t pic_w = (uint32_t)pp->PicWidthInMinCbsY  << min_cb_log2;
    uint32_t pic_h = (uint32_t)pp->PicHeightInMinCbsY << min_cb_log2;
    a740_bw_ue(&bw, pic_w);
    a740_bw_ue(&bw, pic_h);

    uint32_t sub_w = (chroma_fmt_idc == 1u || chroma_fmt_idc == 2u) ? 2u : 1u;
    uint32_t sub_h = (chroma_fmt_idc == 1u) ? 2u : 1u;
    uint32_t conf_r = (coded_width > 0u && coded_width < pic_w) ? ((pic_w - coded_width) / sub_w) : 0u;
    uint32_t conf_b = (coded_height > 0u && coded_height < pic_h) ? ((pic_h - coded_height) / sub_h) : 0u;
    if (conf_r > 0u || conf_b > 0u) {
        a740_bw_bit(&bw, 1u);
        a740_bw_ue(&bw, 0u);
        a740_bw_ue(&bw, conf_r);
        a740_bw_ue(&bw, 0u);
        a740_bw_ue(&bw, conf_b);
    } else {
        a740_bw_bit(&bw, 0u);
    }

    a740_bw_ue(&bw, bd_luma_m8);
    a740_bw_ue(&bw, bd_chroma_m8);
    a740_bw_ue(&bw, log2_max_poc_m4);
    a740_bw_bit(&bw, 0u); /* sps_sub_layer_ordering_info_present_flag */
    a740_bw_ue(&bw, max_dpb_m1);
    a740_bw_ue(&bw, max_reorder);
    a740_bw_ue(&bw, 0u);  /* sps_max_latency_increase_plus1 */
    a740_bw_ue(&bw, pp->log2_min_luma_coding_block_size_minus3);
    a740_bw_ue(&bw, pp->log2_diff_max_min_luma_coding_block_size);
    a740_bw_ue(&bw, pp->log2_min_transform_block_size_minus2);
    a740_bw_ue(&bw, pp->log2_diff_max_min_transform_block_size);
    a740_bw_ue(&bw, pp->max_transform_hierarchy_depth_inter);
    a740_bw_ue(&bw, pp->max_transform_hierarchy_depth_intra);

    a740_bw_bit(&bw, scaling_en);
    if (scaling_en) {
        a740_bw_bit(&bw, qm ? 1u : 0u); /* sps_scaling_list_data_present_flag */
        if (qm)
            a740_dxva_write_hevc_scaling_list_data(&bw, qm);
    }
    a740_bw_bit(&bw, amp_en);
    a740_bw_bit(&bw, sao_en);
    a740_bw_bit(&bw, pcm_en);
    if (pcm_en) {
        a740_bw_bits(&bw, pcm_bd_luma_m1, 4u);
        a740_bw_bits(&bw, pcm_bd_chroma_m1, 4u);
        a740_bw_ue(&bw, pcm_min_cb_m3);
        a740_bw_ue(&bw, pcm_diff_cb);
        a740_bw_bit(&bw, pcm_lf_dis);
    }

    uint32_t n_st_rps = pp->num_short_term_ref_pic_sets;
    if (n_st_rps > 64u) n_st_rps = 64u;
    a740_bw_ue(&bw, n_st_rps);
    for (uint32_t i = 0u; i < n_st_rps; i++) {
        if (i > 0u)
            a740_bw_bit(&bw, 0u); /* inter_ref_pic_set_prediction_flag */
        a740_bw_ue(&bw, 0u);      /* num_negative_pics */
        a740_bw_ue(&bw, 0u);      /* num_positive_pics */
    }

    a740_bw_bit(&bw, ltrp_present);
    if (ltrp_present) {
        uint32_t n_lt = pp->num_long_term_ref_pics_sps;
        if (n_lt > 32u) n_lt = 32u;
        a740_bw_ue(&bw, n_lt);
        for (uint32_t i = 0u; i < n_lt; i++) {
            a740_bw_bits(&bw, 0u, log2_max_poc_m4 + 4u);
            a740_bw_bit(&bw, 0u);
        }
    }
    a740_bw_bit(&bw, sps_tmvp_en);
    a740_bw_bit(&bw, strong_smooth);
    a740_bw_bit(&bw, 0u); /* vui_parameters_present_flag */
    a740_bw_bit(&bw, 0u); /* sps_extension_present_flag */
    a740_bw_rbsp_trailing(&bw);

    size_t sps_len = a740_bw_bytes(&bw);
    const uint8_t sps_hdr[2] = { 0x42u, 0x01u };
    if (sps_len == 0u || !a740_dxva_emit_annexb_nalu(out, out_cap, &pos, sps_hdr, 2u, sps_rbsp, sps_len))
        return 0u;

    /* ---- Synthesize HEVC PPS (NAL type 34 -> 0x44 0x01) ---- */
    uint8_t pps_rbsp[256];
    a740_bw_init(&bw, pps_rbsp, sizeof(pps_rbsp));
    a740_bw_ue(&bw, pps_id);
    a740_bw_ue(&bw, 0u); /* pps_seq_parameter_set_id */
    a740_bw_bit(&bw, dep_slices_en);
    a740_bw_bit(&bw, out_flag_pres);
    a740_bw_bits(&bw, extra_sh_bits, 3u);
    a740_bw_bit(&bw, sign_hiding_en);
    a740_bw_bit(&bw, cabac_init_pres);
    a740_bw_ue(&bw, pp->num_ref_idx_l0_default_active_minus1);
    a740_bw_ue(&bw, pp->num_ref_idx_l1_default_active_minus1);
    a740_bw_se(&bw, pp->init_qp_minus26);
    a740_bw_bit(&bw, constr_intra);
    a740_bw_bit(&bw, xform_skip_en);
    a740_bw_bit(&bw, cu_qp_delta_en);
    if (cu_qp_delta_en)
        a740_bw_ue(&bw, pp->diff_cu_qp_delta_depth);
    a740_bw_se(&bw, pp->pps_cb_qp_offset);
    a740_bw_se(&bw, pp->pps_cr_qp_offset);
    a740_bw_bit(&bw, slice_ch_qp_pres);
    a740_bw_bit(&bw, weighted_pred);
    a740_bw_bit(&bw, weighted_bipred);
    a740_bw_bit(&bw, transquant_byp);
    a740_bw_bit(&bw, tiles_en);
    a740_bw_bit(&bw, wpp_en);
    if (tiles_en) {
        uint32_t cols_m1 = pp->num_tile_columns_minus1;
        uint32_t rows_m1 = pp->num_tile_rows_minus1;
        if (cols_m1 > 19u) cols_m1 = 19u;
        if (rows_m1 > 21u) rows_m1 = 21u;
        a740_bw_ue(&bw, cols_m1);
        a740_bw_ue(&bw, rows_m1);
        a740_bw_bit(&bw, uniform_tiles);
        if (!uniform_tiles) {
            for (uint32_t c = 0u; c < cols_m1; c++)
                a740_bw_ue(&bw, pp->column_width_minus1[c]);
            for (uint32_t r = 0u; r < rows_m1; r++)
                a740_bw_ue(&bw, pp->row_height_minus1[r]);
        }
        a740_bw_bit(&bw, lf_across_tiles);
    }
    a740_bw_bit(&bw, lf_across_slices);

    const uint32_t db_ctrl_pres = (db_override_en || db_disabled ||
                                   pp->pps_beta_offset_div2 != 0 ||
                                   pp->pps_tc_offset_div2 != 0) ? 1u : 0u;
    a740_bw_bit(&bw, db_ctrl_pres);
    if (db_ctrl_pres) {
        a740_bw_bit(&bw, db_override_en);
        a740_bw_bit(&bw, db_disabled);
        if (!db_disabled) {
            a740_bw_se(&bw, pp->pps_beta_offset_div2);
            a740_bw_se(&bw, pp->pps_tc_offset_div2);
        }
    }
    a740_bw_bit(&bw, 0u); /* pps_scaling_list_data_present_flag */
    a740_bw_bit(&bw, lists_mod_pres);
    a740_bw_ue(&bw, pp->log2_parallel_merge_level_minus2);
    a740_bw_bit(&bw, sh_ext_pres);
    a740_bw_bit(&bw, 0u); /* pps_extension_present_flag */
    a740_bw_rbsp_trailing(&bw);

    size_t pps_len = a740_bw_bytes(&bw);
    const uint8_t pps_hdr[2] = { 0x44u, 0x01u };
    if (pps_len == 0u || !a740_dxva_emit_annexb_nalu(out, out_cap, &pos, pps_hdr, 2u, pps_rbsp, pps_len))
        return 0u;

    /* ---- Emit slices using DXVA_Slice_HEVC_Short ---- */
    if (slices && num_slices > 0u) {
        size_t emitted = 0u;
        for (size_t i = 0u; i < num_slices; i++) {
            size_t loc = slices[i].BSNALunitDataLocation;
            size_t sln = slices[i].SliceBytesInBuffer;
            if (sln == 0u || loc > bs_len || sln > bs_len - loc)
                continue;
            if (!a740_dxva_emit_slice_annexb(out, out_cap, &pos, bs + loc, sln))
                return 0u;
            emitted++;
        }
        if (emitted == 0u)
            return 0u;
    } else {
        if (!a740_dxva_emit_slice_annexb(out, out_cap, &pos, bs, bs_len))
            return 0u;
    }

    return pos;
}

/* =========================================================================
 * AV1 Sequence Header OBU Detection & Synthesizer + VP9 Passthrough
 * ========================================================================= */
static inline bool a740_dxva_av1_has_seq_hdr(const uint8_t *bs, size_t len) {
    size_t pos = 0u;
    while (pos < len) {
        uint8_t hdr = bs[pos++];
        if (hdr & 0x80u) /* obu_forbidden_bit must be 0 */
            return false;
        uint8_t obu_type = (uint8_t)((hdr >> 3) & 0x0Fu);
        bool has_ext     = ((hdr >> 2) & 1u) != 0u;
        bool has_size    = ((hdr >> 1) & 1u) != 0u;
        if (obu_type == 1u) /* OBU_SEQUENCE_HEADER */
            return true;
        if (has_ext) {
            if (pos >= len) return false;
            pos++;
        }
        if (!has_size)
            return false;
        uint64_t obu_size = 0u;
        unsigned shift = 0u;
        bool leb_ok = false;
        for (unsigned i = 0u; i < 8u && pos < len; i++) {
            uint8_t b = bs[pos++];
            obu_size |= ((uint64_t)(b & 0x7Fu)) << shift;
            shift += 7u;
            if ((b & 0x80u) == 0u) {
                leb_ok = true;
                break;
            }
        }
        if (!leb_ok || obu_size > (uint64_t)(len - pos))
            return false;
        pos += (size_t)obu_size;
    }
    return false;
}

static inline unsigned a740_dxva_bits_needed_u32(uint32_t v) {
    unsigned n = 1u;
    while (n < 16u && (1u << n) <= v)
        n++;
    return n;
}

static inline size_t a740_dxva_synth_av1(
    const A740DxvaPicParamsAV1Head *pp,
    const uint8_t                  *bs,
    size_t                          bs_len,
    uint8_t                        *out,
    size_t                          out_cap)
{
    if (!bs || bs_len == 0u || !out || out_cap == 0u)
        return 0u;

    /* Passthrough if bitstream already contains an OBU_SEQUENCE_HEADER */
    if (!pp || a740_dxva_av1_has_seq_hdr(bs, bs_len)) {
        if (bs_len > out_cap)
            return 0u;
        memcpy(out, bs, bs_len);
        return bs_len;
    }

    uint32_t max_w = pp->max_width  ? pp->max_width  : pp->width;
    uint32_t max_h = pp->max_height ? pp->max_height : pp->height;
    if (max_w == 0u || max_h == 0u) {
        if (bs_len > out_cap)
            return 0u;
        memcpy(out, bs, bs_len);
        return bs_len;
    }

    const uint32_t cf  = pp->CodingParamToolFlags;
    const uint8_t  ff  = pp->FormatAndPictureInfoFlags;
    const uint32_t use_128_sb         = (cf >> 0) & 1u;
    const uint32_t intra_edge_filter  = (cf >> 1) & 1u;
    const uint32_t interintra         = (cf >> 2) & 1u;
    const uint32_t masked_comp        = (cf >> 3) & 1u;
    const uint32_t warped_motion      = (cf >> 4) & 1u;
    const uint32_t dual_filter        = (cf >> 5) & 1u;
    const uint32_t jnt_comp           = (cf >> 6) & 1u;
    const uint32_t screen_tools       = (cf >> 7) & 1u;
    const uint32_t integer_mv         = (cf >> 8) & 1u;
    const uint32_t cdef_en            = (cf >> 9) & 1u;
    const uint32_t restoration_en     = (cf >> 10) & 1u;
    const uint32_t film_grain_en      = (cf >> 11) & 1u;
    const uint32_t filter_intra       = (cf >> 15) & 1u;
    const uint32_t superres_en        = (cf >> 21) & 1u;
    const uint32_t enable_ref_mvs     = (cf >> 25) & 1u;

    const uint32_t sub_x              = (ff >> 4) & 1u;
    const uint32_t sub_y              = (ff >> 5) & 1u;
    const uint32_t mono_chrome        = (ff >> 6) & 1u;
    const uint32_t seq_profile        = pp->seq_profile & 7u;
    const uint32_t enable_order_hint  = (pp->order_hint_bits > 0u) ? 1u : 0u;
    const uint32_t order_hint_m1      = enable_order_hint ? ((uint32_t)(pp->order_hint_bits - 1u) & 7u) : 0u;

    uint32_t w_m1 = max_w - 1u;
    uint32_t h_m1 = max_h - 1u;
    unsigned w_bits = a740_dxva_bits_needed_u32(w_m1);
    unsigned h_bits = a740_dxva_bits_needed_u32(h_m1);

    uint8_t seq_payload[32];
    A740BitWriter bw;
    a740_bw_init(&bw, seq_payload, sizeof(seq_payload));

    a740_bw_bits(&bw, seq_profile, 3u);
    a740_bw_bit(&bw, 0u);  /* still_picture */
    a740_bw_bit(&bw, 0u);  /* reduced_still_picture_header */
    a740_bw_bit(&bw, 0u);  /* timing_info_present_flag */
    a740_bw_bit(&bw, 0u);  /* initial_display_delay_present_flag */
    a740_bw_bits(&bw, 0u, 5u);   /* operating_points_cnt_minus_1 */
    a740_bw_bits(&bw, 0u, 12u);  /* operating_point_idc[0] */
    a740_bw_bits(&bw, 13u, 5u);  /* seq_level_idx[0] = 5.1 */
    a740_bw_bit(&bw, 0u);        /* seq_tier[0] */

    a740_bw_bits(&bw, w_bits - 1u, 4u);
    a740_bw_bits(&bw, h_bits - 1u, 4u);
    a740_bw_bits(&bw, w_m1, w_bits);
    a740_bw_bits(&bw, h_m1, h_bits);
    a740_bw_bit(&bw, 0u); /* frame_id_numbers_present_flag */

    a740_bw_bit(&bw, use_128_sb);
    a740_bw_bit(&bw, filter_intra);
    a740_bw_bit(&bw, intra_edge_filter);
    a740_bw_bit(&bw, interintra);
    a740_bw_bit(&bw, masked_comp);
    a740_bw_bit(&bw, warped_motion);
    a740_bw_bit(&bw, dual_filter);
    a740_bw_bit(&bw, enable_order_hint);
    if (enable_order_hint) {
        a740_bw_bit(&bw, jnt_comp);
        a740_bw_bit(&bw, enable_ref_mvs);
    }
    a740_bw_bit(&bw, 0u); /* seq_choose_screen_content_tools */
    a740_bw_bit(&bw, screen_tools);
    if (screen_tools) {
        a740_bw_bit(&bw, 0u); /* seq_choose_integer_mv */
        a740_bw_bit(&bw, integer_mv);
    }
    if (enable_order_hint)
        a740_bw_bits(&bw, order_hint_m1, 3u);

    a740_bw_bit(&bw, superres_en);
    a740_bw_bit(&bw, cdef_en);
    a740_bw_bit(&bw, restoration_en);

    /* color_config() (AV1 spec §5.5.2) */
    uint32_t high_bd = (pp->bitdepth > 8u) ? 1u : 0u;
    a740_bw_bit(&bw, high_bd);
    if (seq_profile == 2u && high_bd)
        a740_bw_bit(&bw, (pp->bitdepth >= 12u) ? 1u : 0u);
    if (seq_profile != 1u)
        a740_bw_bit(&bw, mono_chrome);
    a740_bw_bit(&bw, 0u); /* color_description_present_flag */
    if (mono_chrome) {
        a740_bw_bit(&bw, 0u); /* color_range */
    } else {
        a740_bw_bit(&bw, 0u); /* color_range */
        uint32_t eff_sub_x = (seq_profile == 0u) ? 1u : (seq_profile == 1u ? 0u : sub_x);
        uint32_t eff_sub_y = (seq_profile == 0u) ? 1u : (seq_profile == 1u ? 0u : sub_y);
        if (seq_profile == 2u && pp->bitdepth >= 12u) {
            a740_bw_bit(&bw, sub_x);
            if (sub_x)
                a740_bw_bit(&bw, sub_y);
        }
        if (eff_sub_x && eff_sub_y)
            a740_bw_bits(&bw, 0u, 2u); /* chroma_sample_position = CSP_UNKNOWN */
        a740_bw_bit(&bw, 0u); /* separate_uv_delta_q */
    }
    a740_bw_bit(&bw, film_grain_en);
    a740_bw_rbsp_trailing(&bw);

    size_t seq_len = a740_bw_bytes(&bw);
    if (seq_len == 0u || seq_len >= 128u || (2u + seq_len + bs_len) > out_cap)
        return 0u;

    /* OBU header: forbidden=0, type=1 (OBU_SEQUENCE_HEADER), ext=0, has_size=1 -> 0x0A */
    out[0] = 0x0Au;
    out[1] = (uint8_t)seq_len; /* single-byte LEB128 since seq_len < 128 */
    memcpy(out + 2u, seq_payload, seq_len);
    memcpy(out + 2u + seq_len, bs, bs_len);
    return 2u + seq_len + bs_len;
}

static inline size_t a740_dxva_synth_vp9(
    const uint8_t *bs, size_t bs_len, uint8_t *out, size_t out_cap)
{
    if (!bs || bs_len == 0u || !out || bs_len > out_cap)
        return 0u;
    memcpy(out, bs, bs_len);
    return bs_len;
}

/* =========================================================================
 * P010 / NV12 Iris Row Byte Stride Helper
 * ========================================================================= */
static inline uint32_t a740_d11_iris_row_bytes(
    uint32_t reported_width, uint32_t tex_w, uint32_t out_h,
    uint32_t out_bytes, bool is_p010)
{
    uint32_t bpp_y = is_p010 ? 2u : 1u;
    uint32_t min_row_bytes = tex_w * bpp_y;
    uint32_t stride = reported_width;
    if (stride == 0u) {
        uint32_t align = is_p010 ? 256u : 128u;
        stride = (min_row_bytes + (align - 1u)) & ~(align - 1u);
    } else if (is_p010 && stride < min_row_bytes) {
        /* Handle Iris KMD reporting aligned pixel width instead of byte stride for P010 */
        uint32_t doubled = stride * 2u;
        uint32_t total_rows = out_h + ((out_h + 1u) / 2u);
        if (total_rows == 0u || out_bytes == 0u ||
            (size_t)doubled * (size_t)total_rows <= (size_t)out_bytes) {
            stride = doubled;
        }
    }
    return stride;
}

#ifdef __cplusplus
}
#endif

#endif /* A740_DXVA_SYNTH_H */
