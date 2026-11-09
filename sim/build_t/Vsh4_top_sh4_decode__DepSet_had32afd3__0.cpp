// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_top.h for the primary calling header

#include "Vsh4_top__pch.h"
#include "Vsh4_top__Syms.h"
#include "Vsh4_top_sh4_decode.h"

VL_INLINE_OPT void Vsh4_top_sh4_decode___ico_sequent__TOP__sh4_top__DOT__core__DOT__dec__0(Vsh4_top_sh4_decode* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+          Vsh4_top_sh4_decode___ico_sequent__TOP__sh4_top__DOT__core__DOT__dec__0\n"); );
    // Body
    vlSelf->__PVT__s[0U] = 0U;
    vlSelf->__PVT__s[1U] = 0U;
    vlSelf->__PVT__s[2U] = 0U;
    vlSelf->__PVT__s[3U] = 0U;
    vlSelf->__PVT__s[4U] = 0U;
    vlSelf->__PVT__s[4U] = (0xa0000U | (0xf1ffffU & 
                                        vlSelf->__PVT__s[4U]));
    if ((0x8000U & vlSelf->__PVT__d[4U])) {
        if ((0x4000U & vlSelf->__PVT__d[4U])) {
            if ((0x2000U & vlSelf->__PVT__d[4U])) {
                if ((0x1000U & vlSelf->__PVT__d[4U])) {
                    vlSelf->__PVT__s[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[3U] = (0x80U | 
                                            vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x807fffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | (0xff800000U 
                                               & (0x800000U 
                                                  | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__3) 
                                                     << 0x18U))));
                    vlSelf->__PVT__s[3U] = (0x8000U 
                                            | vlSelf->__PVT__s[3U]);
                    if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                        vlSelf->__PVT__s[3U] = (0x29U 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__s[3U]));
                        vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__36) 
                                                   << 0x1fU));
                        vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__36) 
                                                      >> 1U)));
                        vlSelf->__PVT__s[3U] = (0x100000U 
                                                | (0xffc0ffffU 
                                                   & vlSelf->__PVT__s[3U]));
                    } else {
                        vlSelf->__PVT__s[3U] = ((0xffffffc0U 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((1U 
                                                    & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                                    ? 0x28U
                                                    : 0x27U));
                        vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                                & vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[4U] = (8U 
                                                | (0xffffe0U 
                                                   & vlSelf->__PVT__s[4U]));
                        vlSelf->__PVT__s[3U] = ((0xffc0ffffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__37) 
                                                   << 0x10U));
                    }
                } else if ((1U & vlSelf->__PVT__d[0U])) {
                    vlSelf->__PVT__unnamedblk1__DOT__bn 
                        = ((0x10U & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                     >> 4U)) | (0xeU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U)));
                    vlSelf->__PVT__unnamedblk1__DOT__bm 
                        = ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)) 
                           | (0xeU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                      >> 4U)));
                    vlSelf->__PVT__s[4U] = (0xa0000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[0U] = (0x800000U 
                                            | vlSelf->__PVT__s[0U]);
                    if ((8U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            vlSelf->__PVT__s[0U] = 
                                (0x220000U | (0xffc1ffffU 
                                              & vlSelf->__PVT__s[0U]));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffe0fffU & vlSelf->__PVT__s[0U]) 
                                 | (0xfffff000U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                    << 0xcU) 
                                                   | (0x1000U 
                                                      & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                         << 0xcU)))));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (0xffffff80U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                    << 7U) 
                                                   | (0x80U 
                                                      & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                         << 7U)))));
                        } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if (vlSymsp->TOP.big_endian) {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bm;
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                            } else {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bm;
                            }
                            if (((7U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                 & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                vlSelf->__PVT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[4U] 
                                    = (0x20000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x80U | vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (1U | (0xffffffc0U 
                                             & vlSelf->__PVT__s[3U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                             >> 1U)));
                                vlSelf->__PVT__s[3U] 
                                    = (0x800000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x81ffffffU 
                                       & vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x108000U | 
                                       (0xffc07fffU 
                                        & vlSelf->__PVT__s[3U]));
                            } else {
                                vlSelf->__PVT__s[0U] 
                                    = (2U | vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[0U] 
                                    = (0x320000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->__PVT__s[0U]));
                                vlSelf->__PVT__s[1U] 
                                    = (0x6000000U | 
                                       (0xf8ffffffU 
                                        & vlSelf->__PVT__s[1U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                             >> 1U)));
                                if ((0xbU == (0xfU 
                                              & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = (0x200000U 
                                           | (0xff8fffffU 
                                              & vlSelf->__PVT__s[1U]));
                                    vlSelf->__PVT__s[3U] 
                                        = ((0xffc07fffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__43) 
                                              << 0xfU));
                                } else if ((0xaU == 
                                            (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                } else {
                                    vlSelf->__PVT__s[3U] 
                                        = (0x7fffffffU 
                                           & vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[4U] 
                                        = (8U | (0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]));
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                }
                            }
                        } else {
                            if (vlSymsp->TOP.big_endian) {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bn;
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                            } else {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bn;
                            }
                            if (((9U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                 & (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                vlSelf->__PVT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[4U] 
                                    = (0x20000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x80U | vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (1U | (0xffffffc0U 
                                             & vlSelf->__PVT__s[3U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                             >> 1U)));
                                vlSelf->__PVT__s[1U] 
                                    = (0x80000000U 
                                       | (0x7fffffffU 
                                          & vlSelf->__PVT__s[1U]));
                                vlSelf->__PVT__s[2U] = 8U;
                                vlSelf->__PVT__s[3U] 
                                    = ((0xffc07fffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__4) 
                                          << 0xfU));
                            } else if (((6U == (0xfU 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                        & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                vlSelf->__PVT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[4U] 
                                    = (0x20000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x80U | vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (1U | (0xffffffc0U 
                                             & vlSelf->__PVT__s[3U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                             >> 1U)));
                                vlSelf->__PVT__s[3U] 
                                    = (0x800000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x81ffffffU 
                                       & vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x108000U | 
                                       (0xffc07fffU 
                                        & vlSelf->__PVT__s[3U]));
                            } else {
                                vlSelf->__PVT__s[0U] 
                                    = (4U | vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[0U] 
                                    = (0x300000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->__PVT__s[0U]));
                                vlSelf->__PVT__s[1U] 
                                    = (0x8000000U | 
                                       vlSelf->__PVT__s[1U]);
                                vlSelf->__PVT__s[1U] 
                                    = (0x2000000U | 
                                       (0xfcffffffU 
                                        & vlSelf->__PVT__s[1U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                             >> 1U)));
                                if ((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                    vlSelf->__PVT__s[3U] 
                                        = (0x7fffffffU 
                                           & vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[4U] 
                                        = (8U | (0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]));
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                } else {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                }
                            }
                        }
                    } else if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                if (vlSymsp->TOP.big_endian) {
                                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                        = vlSelf->__PVT__unnamedblk1__DOT__bm;
                                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                                } else {
                                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                        = vlSelf->__PVT__unnamedblk1__DOT__bm;
                                }
                                if (((7U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                     & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = (0xff7fffffU 
                                           & vlSelf->__PVT__s[0U]);
                                    vlSelf->__PVT__s[4U] 
                                        = (0x20000U 
                                           | (0xf1ffffU 
                                              & vlSelf->__PVT__s[4U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x80U | 
                                           vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = (1U | (0xffffffc0U 
                                                 & vlSelf->__PVT__s[3U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x1000000U 
                                           | vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = ((0x7fffffffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                              << 0x1fU));
                                    vlSelf->__PVT__s[4U] 
                                        = ((0xffffe0U 
                                            & vlSelf->__PVT__s[4U]) 
                                           | (0xffffffU 
                                              & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                                 >> 1U)));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x800000U 
                                           | vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = (0x108000U 
                                           | (0xffc07fffU 
                                              & vlSelf->__PVT__s[3U]));
                                } else {
                                    vlSelf->__PVT__s[0U] 
                                        = (2U | vlSelf->__PVT__s[0U]);
                                    vlSelf->__PVT__s[0U] 
                                        = (0x320000U 
                                           | (0xffc1ffffU 
                                              & vlSelf->__PVT__s[0U]));
                                    vlSelf->__PVT__s[1U] 
                                        = (0x6000000U 
                                           | (0xf8ffffffU 
                                              & vlSelf->__PVT__s[1U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x1000000U 
                                           | vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = ((0x7fffffffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                              << 0x1fU));
                                    vlSelf->__PVT__s[4U] 
                                        = ((0xffffe0U 
                                            & vlSelf->__PVT__s[4U]) 
                                           | (0xffffffU 
                                              & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                                 >> 1U)));
                                    if ((0xbU == (0xfU 
                                                  & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffff07fU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((0U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)) 
                                                  << 7U));
                                        vlSelf->__PVT__s[1U] 
                                            = (0x200000U 
                                               | (0xff8fffffU 
                                                  & vlSelf->__PVT__s[1U]));
                                        vlSelf->__PVT__s[3U] 
                                            = ((0xffc07fffU 
                                                & vlSelf->__PVT__s[3U]) 
                                               | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__43) 
                                                  << 0xfU));
                                    } else if ((0xaU 
                                                == 
                                                (0xfU 
                                                 & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffff07fU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((0U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 7U));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((0U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? 0U
                                                    : 3U) 
                                                  << 0x14U));
                                        vlSelf->__PVT__s[2U] = 4U;
                                    } else {
                                        vlSelf->__PVT__s[3U] 
                                            = (0x7fffffffU 
                                               & vlSelf->__PVT__s[3U]);
                                        vlSelf->__PVT__s[4U] 
                                            = (8U | 
                                               (0xffffe0U 
                                                & vlSelf->__PVT__s[4U]));
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffff07fU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((1U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 7U));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((1U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? 0U
                                                    : 3U) 
                                                  << 0x14U));
                                        vlSelf->__PVT__s[2U] = 4U;
                                    }
                                }
                            } else {
                                if (vlSymsp->TOP.big_endian) {
                                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                        = vlSelf->__PVT__unnamedblk1__DOT__bn;
                                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                                } else {
                                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                        = vlSelf->__PVT__unnamedblk1__DOT__bn;
                                }
                                if (((9U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                     & (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = (0xff7fffffU 
                                           & vlSelf->__PVT__s[0U]);
                                    vlSelf->__PVT__s[4U] 
                                        = (0x20000U 
                                           | (0xf1ffffU 
                                              & vlSelf->__PVT__s[4U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x80U | 
                                           vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = (1U | (0xffffffc0U 
                                                 & vlSelf->__PVT__s[3U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x1000000U 
                                           | vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = ((0x7fffffffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                              << 0x1fU));
                                    vlSelf->__PVT__s[4U] 
                                        = ((0xffffe0U 
                                            & vlSelf->__PVT__s[4U]) 
                                           | (0xffffffU 
                                              & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                                 >> 1U)));
                                    vlSelf->__PVT__s[1U] 
                                        = (0x80000000U 
                                           | (0x7fffffffU 
                                              & vlSelf->__PVT__s[1U]));
                                    vlSelf->__PVT__s[2U] = 8U;
                                    vlSelf->__PVT__s[3U] 
                                        = ((0xffc07fffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__4) 
                                              << 0xfU));
                                } else if (((6U == 
                                             (0xfU 
                                              & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                            & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = (0xff7fffffU 
                                           & vlSelf->__PVT__s[0U]);
                                    vlSelf->__PVT__s[4U] 
                                        = (0x20000U 
                                           | (0xf1ffffU 
                                              & vlSelf->__PVT__s[4U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x80U | 
                                           vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = (1U | (0xffffffc0U 
                                                 & vlSelf->__PVT__s[3U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x1000000U 
                                           | vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = ((0x7fffffffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                              << 0x1fU));
                                    vlSelf->__PVT__s[4U] 
                                        = ((0xffffe0U 
                                            & vlSelf->__PVT__s[4U]) 
                                           | (0xffffffU 
                                              & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                                 >> 1U)));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x800000U 
                                           | vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = (0x108000U 
                                           | (0xffc07fffU 
                                              & vlSelf->__PVT__s[3U]));
                                } else {
                                    vlSelf->__PVT__s[0U] 
                                        = (4U | vlSelf->__PVT__s[0U]);
                                    vlSelf->__PVT__s[0U] 
                                        = (0x300000U 
                                           | (0xffc1ffffU 
                                              & vlSelf->__PVT__s[0U]));
                                    vlSelf->__PVT__s[1U] 
                                        = (0x8000000U 
                                           | vlSelf->__PVT__s[1U]);
                                    vlSelf->__PVT__s[1U] 
                                        = (0x2000000U 
                                           | (0xfcffffffU 
                                              & vlSelf->__PVT__s[1U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x1000000U 
                                           | vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = ((0x7fffffffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                              << 0x1fU));
                                    vlSelf->__PVT__s[4U] 
                                        = ((0xffffe0U 
                                            & vlSelf->__PVT__s[4U]) 
                                           | (0xffffffU 
                                              & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                                 >> 1U)));
                                    if ((6U == (0xfU 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                        vlSelf->__PVT__s[3U] 
                                            = (0x7fffffffU 
                                               & vlSelf->__PVT__s[3U]);
                                        vlSelf->__PVT__s[4U] 
                                            = (8U | 
                                               (0xffffe0U 
                                                & vlSelf->__PVT__s[4U]));
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffe0fffU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((1U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 0xcU));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((1U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? 0U
                                                    : 3U) 
                                                  << 0x14U));
                                        vlSelf->__PVT__s[2U] = 4U;
                                    } else {
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffe0fffU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((0U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 0xcU));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((0U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? 0U
                                                    : 3U) 
                                                  << 0x14U));
                                        vlSelf->__PVT__s[2U] = 4U;
                                    }
                                }
                            }
                        } else {
                            vlSelf->__PVT__s[0U] = 
                                (0x220000U | (0xffc1ffffU 
                                              & vlSelf->__PVT__s[0U]));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffe0fffU & vlSelf->__PVT__s[0U]) 
                                 | (0xfffff000U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                    << 0xcU) 
                                                   | (0x1000U 
                                                      & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                         << 0xcU)))));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (0xffffff80U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                    << 7U) 
                                                   | (0x80U 
                                                      & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                         << 7U)))));
                        }
                    } else {
                        vlSelf->__PVT__s[0U] = (0x220000U 
                                                | (0xffc1ffffU 
                                                   & vlSelf->__PVT__s[0U]));
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xfffff000U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                       << 0xcU) 
                                                      | (0x1000U 
                                                         & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                            << 0xcU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                            << 7U)))));
                    }
                }
            } else if ((1U & vlSelf->__PVT__d[0U])) {
                vlSelf->__PVT__unnamedblk1__DOT__bn 
                    = ((0x10U & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U)) | (0xeU & 
                                            ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                             >> 8U)));
                vlSelf->__PVT__unnamedblk1__DOT__bm 
                    = ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)) 
                       | (0xeU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                  >> 4U)));
                vlSelf->__PVT__s[4U] = (0xa0000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[0U] = (0x800000U | 
                                        vlSelf->__PVT__s[0U]);
                if ((8U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__s[0U] = (0x220000U 
                                                | (0xffc1ffffU 
                                                   & vlSelf->__PVT__s[0U]));
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xfffff000U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                       << 0xcU) 
                                                      | (0x1000U 
                                                         & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                            << 0xcU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                            << 7U)))));
                    } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if (vlSymsp->TOP.big_endian) {
                            vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                = vlSelf->__PVT__unnamedblk1__DOT__bm;
                            vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                        } else {
                            vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                            vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                = vlSelf->__PVT__unnamedblk1__DOT__bm;
                        }
                        if (((7U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                             & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                            vlSelf->__PVT__s[0U] = 
                                (0xff7fffffU & vlSelf->__PVT__s[0U]);
                            vlSelf->__PVT__s[4U] = 
                                (0x20000U | (0xf1ffffU 
                                             & vlSelf->__PVT__s[4U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x80U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                (1U | (0xffffffc0U 
                                       & vlSelf->__PVT__s[3U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x1000000U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                ((0x7fffffffU & vlSelf->__PVT__s[3U]) 
                                 | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                    << 0x1fU));
                            vlSelf->__PVT__s[4U] = 
                                ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                 | (0xffffffU & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                                 >> 1U)));
                            vlSelf->__PVT__s[3U] = 
                                (0x800000U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                (0x81ffffffU & vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                (0x108000U | (0xffc07fffU 
                                              & vlSelf->__PVT__s[3U]));
                        } else {
                            vlSelf->__PVT__s[0U] = 
                                (2U | vlSelf->__PVT__s[0U]);
                            vlSelf->__PVT__s[0U] = 
                                (0x320000U | (0xffc1ffffU 
                                              & vlSelf->__PVT__s[0U]));
                            vlSelf->__PVT__s[1U] = 
                                (0x6000000U | (0xf8ffffffU 
                                               & vlSelf->__PVT__s[1U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x1000000U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                ((0x7fffffffU & vlSelf->__PVT__s[3U]) 
                                 | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                    << 0x1fU));
                            vlSelf->__PVT__s[4U] = 
                                ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                 | (0xffffffU & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                                 >> 1U)));
                            if ((0xbU == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffff07fU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)) 
                                          << 7U));
                                vlSelf->__PVT__s[1U] 
                                    = (0x200000U | 
                                       (0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]));
                                vlSelf->__PVT__s[3U] 
                                    = ((0xffc07fffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__43) 
                                          << 0xfU));
                            } else if ((0xaU == (0xfU 
                                                 & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffff07fU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 7U));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? 0U : 3U) 
                                          << 0x14U));
                                vlSelf->__PVT__s[2U] = 4U;
                            } else {
                                vlSelf->__PVT__s[3U] 
                                    = (0x7fffffffU 
                                       & vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[4U] 
                                    = (8U | (0xffffe0U 
                                             & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffff07fU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 7U));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? 0U : 3U) 
                                          << 0x14U));
                                vlSelf->__PVT__s[2U] = 4U;
                            }
                        }
                    } else {
                        if (vlSymsp->TOP.big_endian) {
                            vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                = vlSelf->__PVT__unnamedblk1__DOT__bn;
                            vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                        } else {
                            vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                            vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                = vlSelf->__PVT__unnamedblk1__DOT__bn;
                        }
                        if (((9U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                             & (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                            vlSelf->__PVT__s[0U] = 
                                (0xff7fffffU & vlSelf->__PVT__s[0U]);
                            vlSelf->__PVT__s[4U] = 
                                (0x20000U | (0xf1ffffU 
                                             & vlSelf->__PVT__s[4U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x80U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                (1U | (0xffffffc0U 
                                       & vlSelf->__PVT__s[3U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x1000000U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                ((0x7fffffffU & vlSelf->__PVT__s[3U]) 
                                 | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                    << 0x1fU));
                            vlSelf->__PVT__s[4U] = 
                                ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                 | (0xffffffU & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                                 >> 1U)));
                            vlSelf->__PVT__s[1U] = 
                                (0x80000000U | (0x7fffffffU 
                                                & vlSelf->__PVT__s[1U]));
                            vlSelf->__PVT__s[2U] = 8U;
                            vlSelf->__PVT__s[3U] = 
                                ((0xffc07fffU & vlSelf->__PVT__s[3U]) 
                                 | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__4) 
                                    << 0xfU));
                        } else if (((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                    & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                            vlSelf->__PVT__s[0U] = 
                                (0xff7fffffU & vlSelf->__PVT__s[0U]);
                            vlSelf->__PVT__s[4U] = 
                                (0x20000U | (0xf1ffffU 
                                             & vlSelf->__PVT__s[4U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x80U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                (1U | (0xffffffc0U 
                                       & vlSelf->__PVT__s[3U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x1000000U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                ((0x7fffffffU & vlSelf->__PVT__s[3U]) 
                                 | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                    << 0x1fU));
                            vlSelf->__PVT__s[4U] = 
                                ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                 | (0xffffffU & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                                 >> 1U)));
                            vlSelf->__PVT__s[3U] = 
                                (0x800000U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                (0x81ffffffU & vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                (0x108000U | (0xffc07fffU 
                                              & vlSelf->__PVT__s[3U]));
                        } else {
                            vlSelf->__PVT__s[0U] = 
                                (4U | vlSelf->__PVT__s[0U]);
                            vlSelf->__PVT__s[0U] = 
                                (0x300000U | (0xffc1ffffU 
                                              & vlSelf->__PVT__s[0U]));
                            vlSelf->__PVT__s[1U] = 
                                (0x8000000U | vlSelf->__PVT__s[1U]);
                            vlSelf->__PVT__s[1U] = 
                                (0x2000000U | (0xfcffffffU 
                                               & vlSelf->__PVT__s[1U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x1000000U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                ((0x7fffffffU & vlSelf->__PVT__s[3U]) 
                                 | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                    << 0x1fU));
                            vlSelf->__PVT__s[4U] = 
                                ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                 | (0xffffffU & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                                 >> 1U)));
                            if ((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                vlSelf->__PVT__s[3U] 
                                    = (0x7fffffffU 
                                       & vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[4U] 
                                    = (8U | (0xffffe0U 
                                             & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffe0fffU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 0xcU));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? 0U : 3U) 
                                          << 0x14U));
                                vlSelf->__PVT__s[2U] = 4U;
                            } else {
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffe0fffU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 0xcU));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? 0U : 3U) 
                                          << 0x14U));
                                vlSelf->__PVT__s[2U] = 4U;
                            }
                        }
                    }
                } else if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if (vlSymsp->TOP.big_endian) {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bm;
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                            } else {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bm;
                            }
                            if (((7U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                 & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                vlSelf->__PVT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[4U] 
                                    = (0x20000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x80U | vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (1U | (0xffffffc0U 
                                             & vlSelf->__PVT__s[3U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                             >> 1U)));
                                vlSelf->__PVT__s[3U] 
                                    = (0x800000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x81ffffffU 
                                       & vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x108000U | 
                                       (0xffc07fffU 
                                        & vlSelf->__PVT__s[3U]));
                            } else {
                                vlSelf->__PVT__s[0U] 
                                    = (2U | vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[0U] 
                                    = (0x320000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->__PVT__s[0U]));
                                vlSelf->__PVT__s[1U] 
                                    = (0x6000000U | 
                                       (0xf8ffffffU 
                                        & vlSelf->__PVT__s[1U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                             >> 1U)));
                                if ((0xbU == (0xfU 
                                              & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = (0x200000U 
                                           | (0xff8fffffU 
                                              & vlSelf->__PVT__s[1U]));
                                    vlSelf->__PVT__s[3U] 
                                        = ((0xffc07fffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__43) 
                                              << 0xfU));
                                } else if ((0xaU == 
                                            (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                } else {
                                    vlSelf->__PVT__s[3U] 
                                        = (0x7fffffffU 
                                           & vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[4U] 
                                        = (8U | (0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]));
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                }
                            }
                        } else {
                            if (vlSymsp->TOP.big_endian) {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bn;
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                            } else {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bn;
                            }
                            if (((9U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                 & (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                vlSelf->__PVT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[4U] 
                                    = (0x20000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x80U | vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (1U | (0xffffffc0U 
                                             & vlSelf->__PVT__s[3U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                             >> 1U)));
                                vlSelf->__PVT__s[1U] 
                                    = (0x80000000U 
                                       | (0x7fffffffU 
                                          & vlSelf->__PVT__s[1U]));
                                vlSelf->__PVT__s[2U] = 8U;
                                vlSelf->__PVT__s[3U] 
                                    = ((0xffc07fffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__4) 
                                          << 0xfU));
                            } else if (((6U == (0xfU 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                        & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                vlSelf->__PVT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[4U] 
                                    = (0x20000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x80U | vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (1U | (0xffffffc0U 
                                             & vlSelf->__PVT__s[3U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                             >> 1U)));
                                vlSelf->__PVT__s[3U] 
                                    = (0x800000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x81ffffffU 
                                       & vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x108000U | 
                                       (0xffc07fffU 
                                        & vlSelf->__PVT__s[3U]));
                            } else {
                                vlSelf->__PVT__s[0U] 
                                    = (4U | vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[0U] 
                                    = (0x300000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->__PVT__s[0U]));
                                vlSelf->__PVT__s[1U] 
                                    = (0x8000000U | 
                                       vlSelf->__PVT__s[1U]);
                                vlSelf->__PVT__s[1U] 
                                    = (0x2000000U | 
                                       (0xfcffffffU 
                                        & vlSelf->__PVT__s[1U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                             >> 1U)));
                                if ((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                    vlSelf->__PVT__s[3U] 
                                        = (0x7fffffffU 
                                           & vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[4U] 
                                        = (8U | (0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]));
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                } else {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                }
                            }
                        }
                    } else {
                        vlSelf->__PVT__s[0U] = (0x220000U 
                                                | (0xffc1ffffU 
                                                   & vlSelf->__PVT__s[0U]));
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xfffff000U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                       << 0xcU) 
                                                      | (0x1000U 
                                                         & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                            << 0xcU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                            << 7U)))));
                    }
                } else {
                    vlSelf->__PVT__s[0U] = (0x220000U 
                                            | (0xffc1ffffU 
                                               & vlSelf->__PVT__s[0U]));
                    vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                             & vlSelf->__PVT__s[0U]) 
                                            | (0xfffff000U 
                                               & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                   << 0xcU) 
                                                  | (0x1000U 
                                                     & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                        << 0xcU)))));
                    vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                             & vlSelf->__PVT__s[0U]) 
                                            | (0xffffff80U 
                                               & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                   << 7U) 
                                                  | (0x80U 
                                                     & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                        << 7U)))));
                }
            }
        } else if ((0x2000U & vlSelf->__PVT__d[4U])) {
            if ((0x1000U & vlSelf->__PVT__d[4U])) {
                if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                    vlSelf->__PVT__s[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[3U] = (0x80U | 
                                            vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0xdU | 
                                            (0xffffffc0U 
                                             & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[3U] = (0x800000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__Vfunc_RB__28__x = (7U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 4U));
                    vlSelf->__Vfunc_RB__28__Vfuncout 
                        = (0x20U | (IData)(vlSelf->__Vfunc_RB__28__x));
                    vlSelf->__PVT__s[3U] = ((0x81ffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__Vfunc_RB__28__Vfuncout) 
                                               << 0x19U));
                    vlSelf->__PVT__s[3U] = (0x108000U 
                                            | (0xffc07fffU 
                                               & vlSelf->__PVT__s[3U]));
                } else {
                    vlSelf->__PVT__s[1U] = (0x6000000U 
                                            | (0xf8ffffffU 
                                               & vlSelf->__PVT__s[1U]));
                    vlSelf->__PVT__s[1U] = (0x200000U 
                                            | (0xff8fffffU 
                                               & vlSelf->__PVT__s[1U]));
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__43) 
                                               << 0x1fU));
                    vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__s[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__43) 
                                                  >> 1U)));
                    vlSelf->__PVT__s[3U] = (0x800000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0x20000000U 
                                            | (0x81ffffffU 
                                               & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__42) 
                                               << 0xfU));
                }
            } else if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[1U] = (0x2000000U 
                                        | (0xfcffffffU 
                                           & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[1U] = (0x100000U | 
                                        (0xff8fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__42) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__42) 
                                              >> 1U)));
                vlSelf->__PVT__s[3U] = ((0xffc000ffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | (0xffffff00U 
                                           & (0x2100U 
                                              | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__41) 
                                                 << 0xfU))));
            } else {
                vlSelf->__PVT__s[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[3U] = (0x80U | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0xdU | (0xffffffc0U 
                                                & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[3U] = (0x800000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x20000000U 
                                        | (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[3U] = (0x8000U | vlSelf->__PVT__s[3U]);
                vlSelf->__Vfunc_RB__29__x = (7U & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 4U));
                vlSelf->__Vfunc_RB__29__Vfuncout = 
                    (0x20U | (IData)(vlSelf->__Vfunc_RB__29__x));
                vlSelf->__PVT__s[3U] = ((0xffc0ffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__Vfunc_RB__29__Vfuncout) 
                                           << 0x10U));
            }
        } else if ((0x1000U & vlSelf->__PVT__d[4U])) {
            if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[1U] = (0x400U | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[1U] = ((0xffff0fffU 
                                         & vlSelf->__PVT__s[1U]) 
                                        | (0xf000U 
                                           & vlSelf->__PVT__d[1U]));
                vlSelf->__PVT__s[3U] = (0x108000U | 
                                        (0xffc07fffU 
                                         & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[1U] = ((0xffffffdfU 
                                         & vlSelf->__PVT__s[1U]) 
                                        | (0x20U & 
                                           vlSelf->__PVT__d[1U]));
            } else {
                vlSelf->__PVT__s[1U] = (0x6000000U 
                                        | (0xf8ffffffU 
                                           & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[1U] = (0x200000U | 
                                        (0xff8fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__41) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__41) 
                                              >> 1U)));
                vlSelf->__PVT__s[3U] = (0x800000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x20000000U 
                                        | (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__40) 
                                           << 0xfU));
            }
        } else if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
            vlSelf->__PVT__s[1U] = (0x8000000U | vlSelf->__PVT__s[1U]);
            vlSelf->__PVT__s[1U] = (0x2000000U | (0xfcffffffU 
                                                  & vlSelf->__PVT__s[1U]));
            vlSelf->__PVT__s[1U] = (0x100000U | (0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]));
            vlSelf->__PVT__s[3U] = (0x1000000U | vlSelf->__PVT__s[3U]);
            vlSelf->__PVT__s[3U] = ((0x7fffffffU & 
                                     vlSelf->__PVT__s[3U]) 
                                    | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__40) 
                                       << 0x1fU));
            vlSelf->__PVT__s[4U] = ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                    | (0xffffffU & 
                                       ((IData)(vlSelf->__VdfgExtracted_hf058a02d__40) 
                                        >> 1U)));
            vlSelf->__PVT__s[3U] = ((0xffc000ffU & 
                                     vlSelf->__PVT__s[3U]) 
                                    | (0xffffff00U 
                                       & (0x2100U | 
                                          ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__39) 
                                           << 0xfU))));
        } else {
            vlSelf->__PVT__s[1U] = ((0xffff07ffU & 
                                     vlSelf->__PVT__s[1U]) 
                                    | (0xfffff800U 
                                       & (0x800U | 
                                          (0xf000U 
                                           & vlSelf->__PVT__d[1U]))));
            vlSelf->__PVT__s[3U] = (0x1000000U | vlSelf->__PVT__s[3U]);
            vlSelf->__PVT__s[3U] = (0x7fffffffU & vlSelf->__PVT__s[3U]);
            vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                          & vlSelf->__PVT__s[4U]));
            vlSelf->__PVT__s[1U] = ((0xffffffdfU & 
                                     vlSelf->__PVT__s[1U]) 
                                    | (0x20U & vlSelf->__PVT__d[1U]));
        }
    } else if ((0x4000U & vlSelf->__PVT__d[4U])) {
        if ((0x2000U & vlSelf->__PVT__d[4U])) {
            if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[1U] = (0xe00000U | 
                                        (0xfc0fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0x400000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                                   & vlSelf->__PVT__s[3U]));
            } else if ((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[3U] = (0x80U | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0xffffffc0U 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((5U == (0xfU 
                                                   & (vlSelf->__PVT__d[4U] 
                                                      >> 0xcU)))
                                            ? 9U : 
                                           ((6U == 
                                             (0xfU 
                                              & (vlSelf->__PVT__d[4U] 
                                                 >> 0xcU)))
                                             ? 0xaU
                                             : 0xbU)));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                              & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[1U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[1U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_h926d5c33__5) 
                                           << 0x1fU));
                vlSelf->__PVT__s[2U] = (((IData)(vlSelf->__VdfgExtracted_h926d5c33__5) 
                                         >> 1U) | ((IData)(
                                                           (vlSelf->__VdfgExtracted_h926d5c33__5 
                                                            >> 0x20U)) 
                                                   << 0x1fU));
                vlSelf->__PVT__s[3U] = (0x108000U | 
                                        (0xffc07fffU 
                                         & vlSelf->__PVT__s[3U]));
            } else {
                vlSelf->__PVT__s[1U] = (0x4000000U 
                                        | (0xf8ffffffU 
                                           & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[1U] = (0x600000U | 
                                        (0xff8fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0xc00000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x20000000U 
                                        | (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]));
            }
        } else if ((0x1000U & vlSelf->__PVT__d[4U])) {
            if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[1U] = (0xe00000U | 
                                        (0xfc0fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0x400000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                                   & vlSelf->__PVT__s[3U]));
            } else if ((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[3U] = (0x80U | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0xffffffc0U 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((5U == (0xfU 
                                                   & (vlSelf->__PVT__d[4U] 
                                                      >> 0xcU)))
                                            ? 9U : 
                                           ((6U == 
                                             (0xfU 
                                              & (vlSelf->__PVT__d[4U] 
                                                 >> 0xcU)))
                                             ? 0xaU
                                             : 0xbU)));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                              & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[1U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[1U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_h926d5c33__5) 
                                           << 0x1fU));
                vlSelf->__PVT__s[2U] = (((IData)(vlSelf->__VdfgExtracted_h926d5c33__5) 
                                         >> 1U) | ((IData)(
                                                           (vlSelf->__VdfgExtracted_h926d5c33__5 
                                                            >> 0x20U)) 
                                                   << 0x1fU));
                vlSelf->__PVT__s[3U] = (0x108000U | 
                                        (0xffc07fffU 
                                         & vlSelf->__PVT__s[3U]));
            } else {
                vlSelf->__PVT__s[1U] = (0x4000000U 
                                        | (0xf8ffffffU 
                                           & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[1U] = (0x600000U | 
                                        (0xff8fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0xc00000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x20000000U 
                                        | (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]));
            }
        } else if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
            vlSelf->__PVT__s[1U] = (0x8000000U | vlSelf->__PVT__s[1U]);
            vlSelf->__PVT__s[1U] = (0xe00000U | (0xfc0fffffU 
                                                 & vlSelf->__PVT__s[1U]));
            vlSelf->__PVT__s[3U] = (0x400000U | vlSelf->__PVT__s[3U]);
            vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                               & vlSelf->__PVT__s[3U]));
        } else {
            vlSelf->__PVT__s[4U] = (0xf1ffffU & vlSelf->__PVT__s[4U]);
            vlSelf->__PVT__s[3U] = (0x4aU | (0xffffff80U 
                                             & vlSelf->__PVT__s[3U]));
            vlSelf->__PVT__s[3U] = (0x1000000U | vlSelf->__PVT__s[3U]);
            vlSelf->__PVT__s[3U] = (0x7fffffffU & vlSelf->__PVT__s[3U]);
            vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                          & vlSelf->__PVT__s[4U]));
            vlSelf->__PVT__s[1U] = ((0x7fffffffU & 
                                     vlSelf->__PVT__s[1U]) 
                                    | ((IData)(vlSelf->__VdfgExtracted_h926d5c33__4) 
                                       << 0x1fU));
            vlSelf->__PVT__s[2U] = (((IData)(vlSelf->__VdfgExtracted_h926d5c33__4) 
                                     >> 1U) | ((IData)(
                                                       (vlSelf->__VdfgExtracted_h926d5c33__4 
                                                        >> 0x20U)) 
                                               << 0x1fU));
            vlSelf->__PVT__s[1U] = (0x20000000U | vlSelf->__PVT__s[1U]);
        }
    } else if ((0x2000U & vlSelf->__PVT__d[4U])) {
        if ((0x1000U & vlSelf->__PVT__d[4U])) {
            if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[1U] = (0x800000U | 
                                        (0xfc0fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__38) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__38) 
                                              >> 1U)));
                vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                                   & vlSelf->__PVT__s[3U]));
            } else if ((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[4U] = (0xf1ffffU & 
                                        vlSelf->__PVT__s[4U]);
                vlSelf->__PVT__s[3U] = (0x4aU | (0xffffff80U 
                                                 & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                              & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[3U] = (0x800000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x20000000U 
                                        | (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[1U] = (0x20000000U 
                                        | vlSelf->__PVT__s[1U]);
            } else if ((2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[3U] = (0x80U | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0xaU | (0xffffffc0U 
                                                & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                              & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[1U] = (0x80000000U 
                                        | (0x7fffffffU 
                                           & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[2U] = 0x80U;
                vlSelf->__PVT__s[3U] = (0x108000U | 
                                        (0xffc07fffU 
                                         & vlSelf->__PVT__s[3U]));
            } else {
                vlSelf->__PVT__s[1U] = (0x4000000U 
                                        | (0xf8ffffffU 
                                           & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[1U] = (0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__39) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__39) 
                                              >> 1U)));
                vlSelf->__PVT__s[3U] = (0x800000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x20000000U 
                                        | (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]));
            }
        } else {
            vlSelf->__PVT__s[1U] = ((0xfcffffffU & 
                                     vlSelf->__PVT__s[1U]) 
                                    | (((1U == (0xfU 
                                                & (vlSelf->__PVT__d[4U] 
                                                   >> 0xcU)))
                                         ? 1U : 2U) 
                                       << 0x18U));
            vlSelf->__PVT__s[1U] = (0x800000U | (0xff0fffffU 
                                                 & vlSelf->__PVT__s[1U]));
            if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[3U] = (0x80U | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (1U | (0xffffffc0U 
                                              & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__35) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__35) 
                                              >> 1U)));
                vlSelf->__PVT__s[1U] = (0x80000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[2U] = ((1U == (0xfU 
                                                & (vlSelf->__PVT__d[4U] 
                                                   >> 0xcU)))
                                         ? 2U : 4U);
                vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__2) 
                                           << 0xfU));
            } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                    vlSelf->__PVT__s[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[3U] = (0x80U | 
                                            vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (1U | (0xffffffc0U 
                                                  & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__35) 
                                               << 0x1fU));
                    vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__s[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__35) 
                                                  >> 1U)));
                    vlSelf->__PVT__s[1U] = (0x80000000U 
                                            | vlSelf->__PVT__s[1U]);
                    vlSelf->__PVT__s[2U] = ((1U == 
                                             (0xfU 
                                              & (vlSelf->__PVT__d[4U] 
                                                 >> 0xcU)))
                                             ? 2U : 4U);
                    vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__38) 
                                               << 0xfU));
                } else {
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                            & vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                                  & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[3U] = (0x800000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0x22000000U 
                                            | (0x81ffffffU 
                                               & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[1U] = ((0xfffffc3fU 
                                             & vlSelf->__PVT__s[1U]) 
                                            | (((1U 
                                                 == 
                                                 (0xfU 
                                                  & (vlSelf->__PVT__d[4U] 
                                                     >> 0xcU)))
                                                 ? 6U
                                                 : 7U) 
                                               << 6U));
                    vlSelf->__PVT__s[1U] = (0x20U | 
                                            vlSelf->__PVT__s[1U]);
                }
            } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__34) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__34) 
                                              >> 1U)));
                vlSelf->__PVT__s[3U] = (0x2300U | (0xffff80ffU 
                                                   & vlSelf->__PVT__s[3U]));
                if (vlSelf->__VdfgExtracted_h53a1fd62__0) {
                    vlSelf->__PVT__s[1U] = (0x300000U 
                                            | (0xff8fffffU 
                                               & vlSelf->__PVT__s[1U]));
                    vlSelf->__PVT__s[2U] = ((1U == 
                                             (0xfU 
                                              & (vlSelf->__PVT__d[4U] 
                                                 >> 0xcU)))
                                             ? 2U : 4U);
                }
            } else {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__34) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__34) 
                                              >> 1U)));
                vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                                   & vlSelf->__PVT__s[3U]));
            }
        }
    } else if ((0x1000U & vlSelf->__PVT__d[4U])) {
        vlSelf->__PVT__s[1U] = ((0xfcffffffU & vlSelf->__PVT__s[1U]) 
                                | (((1U == (0xfU & 
                                            (vlSelf->__PVT__d[4U] 
                                             >> 0xcU)))
                                     ? 1U : 2U) << 0x18U));
        vlSelf->__PVT__s[1U] = (0x800000U | (0xff0fffffU 
                                             & vlSelf->__PVT__s[1U]));
        if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
            vlSelf->__PVT__s[4U] = (0x20000U | (0xf1ffffU 
                                                & vlSelf->__PVT__s[4U]));
            vlSelf->__PVT__s[3U] = (0x80U | vlSelf->__PVT__s[3U]);
            vlSelf->__PVT__s[3U] = (1U | (0xffffffc0U 
                                          & vlSelf->__PVT__s[3U]));
            vlSelf->__PVT__s[3U] = (0x1000000U | vlSelf->__PVT__s[3U]);
            vlSelf->__PVT__s[3U] = ((0x7fffffffU & 
                                     vlSelf->__PVT__s[3U]) 
                                    | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__35) 
                                       << 0x1fU));
            vlSelf->__PVT__s[4U] = ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                    | (0xffffffU & 
                                       ((IData)(vlSelf->__VdfgExtracted_h69b8961f__35) 
                                        >> 1U)));
            vlSelf->__PVT__s[1U] = (0x80000000U | vlSelf->__PVT__s[1U]);
            vlSelf->__PVT__s[2U] = ((1U == (0xfU & 
                                            (vlSelf->__PVT__d[4U] 
                                             >> 0xcU)))
                                     ? 2U : 4U);
            vlSelf->__PVT__s[3U] = ((0xffc07fffU & 
                                     vlSelf->__PVT__s[3U]) 
                                    | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__2) 
                                       << 0xfU));
        } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
            if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[3U] = (0x80U | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (1U | (0xffffffc0U 
                                              & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__35) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__35) 
                                              >> 1U)));
                vlSelf->__PVT__s[1U] = (0x80000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[2U] = ((1U == (0xfU 
                                                & (vlSelf->__PVT__d[4U] 
                                                   >> 0xcU)))
                                         ? 2U : 4U);
                vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__38) 
                                           << 0xfU));
            } else {
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                              & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[3U] = (0x800000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x22000000U 
                                        | (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[1U] = ((0xfffffc3fU 
                                         & vlSelf->__PVT__s[1U]) 
                                        | (((1U == 
                                             (0xfU 
                                              & (vlSelf->__PVT__d[4U] 
                                                 >> 0xcU)))
                                             ? 6U : 7U) 
                                           << 6U));
                vlSelf->__PVT__s[1U] = (0x20U | vlSelf->__PVT__s[1U]);
            }
        } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
            vlSelf->__PVT__s[1U] = (0x8000000U | vlSelf->__PVT__s[1U]);
            vlSelf->__PVT__s[3U] = (0x1000000U | vlSelf->__PVT__s[3U]);
            vlSelf->__PVT__s[3U] = ((0x7fffffffU & 
                                     vlSelf->__PVT__s[3U]) 
                                    | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__34) 
                                       << 0x1fU));
            vlSelf->__PVT__s[4U] = ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                    | (0xffffffU & 
                                       ((IData)(vlSelf->__VdfgExtracted_h69b8961f__34) 
                                        >> 1U)));
            vlSelf->__PVT__s[3U] = (0x2300U | (0xffff80ffU 
                                               & vlSelf->__PVT__s[3U]));
            if (vlSelf->__VdfgExtracted_h53a1fd62__0) {
                vlSelf->__PVT__s[1U] = (0x300000U | 
                                        (0xff8fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[2U] = ((1U == (0xfU 
                                                & (vlSelf->__PVT__d[4U] 
                                                   >> 0xcU)))
                                         ? 2U : 4U);
            }
        } else {
            vlSelf->__PVT__s[1U] = (0x8000000U | vlSelf->__PVT__s[1U]);
            vlSelf->__PVT__s[3U] = (0x1000000U | vlSelf->__PVT__s[3U]);
            vlSelf->__PVT__s[3U] = ((0x7fffffffU & 
                                     vlSelf->__PVT__s[3U]) 
                                    | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__34) 
                                       << 0x1fU));
            vlSelf->__PVT__s[4U] = ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                    | (0xffffffU & 
                                       ((IData)(vlSelf->__VdfgExtracted_hf058a02d__34) 
                                        >> 1U)));
            vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                               & vlSelf->__PVT__s[3U]));
        }
    } else if ((1U & vlSelf->__PVT__d[0U])) {
        vlSelf->__PVT__unnamedblk1__DOT__bn = ((0x10U 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 4U)) 
                                               | (0xeU 
                                                  & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                     >> 8U)));
        vlSelf->__PVT__unnamedblk1__DOT__bm = ((0x10U 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)) 
                                               | (0xeU 
                                                  & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                     >> 4U)));
        vlSelf->__PVT__s[4U] = (0xa0000U | (0xf1ffffU 
                                            & vlSelf->__PVT__s[4U]));
        vlSelf->__PVT__s[0U] = (0x800000U | vlSelf->__PVT__s[0U]);
        if ((8U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                vlSelf->__PVT__s[0U] = (0x220000U | 
                                        (0xffc1ffffU 
                                         & vlSelf->__PVT__s[0U]));
                vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xfffff000U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                               << 0xcU) 
                                              | (0x1000U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                    << 0xcU)))));
                vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xffffff80U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                               << 7U) 
                                              | (0x80U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                    << 7U)))));
            } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if (vlSymsp->TOP.big_endian) {
                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                        = vlSelf->__PVT__unnamedblk1__DOT__bm;
                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                } else {
                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                        = vlSelf->__PVT__unnamedblk1__DOT__bm;
                }
                if (((7U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                     & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                    vlSelf->__PVT__s[0U] = (0xff7fffffU 
                                            & vlSelf->__PVT__s[0U]);
                    vlSelf->__PVT__s[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[3U] = (0x80U | 
                                            vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (1U | (0xffffffc0U 
                                                  & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                               << 0x1fU));
                    vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__s[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                                  >> 1U)));
                    vlSelf->__PVT__s[3U] = (0x800000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0x81ffffffU 
                                            & vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0x108000U 
                                            | (0xffc07fffU 
                                               & vlSelf->__PVT__s[3U]));
                } else {
                    vlSelf->__PVT__s[0U] = (2U | vlSelf->__PVT__s[0U]);
                    vlSelf->__PVT__s[0U] = (0x320000U 
                                            | (0xffc1ffffU 
                                               & vlSelf->__PVT__s[0U]));
                    vlSelf->__PVT__s[1U] = (0x6000000U 
                                            | (0xf8ffffffU 
                                               & vlSelf->__PVT__s[1U]));
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                               << 0x1fU));
                    vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__s[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                                  >> 1U)));
                    if ((0xbU == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((0U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)) 
                                                   << 7U));
                        vlSelf->__PVT__s[1U] = (0x200000U 
                                                | (0xff8fffffU 
                                                   & vlSelf->__PVT__s[1U]));
                        vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__43) 
                                                   << 0xfU));
                    } else if ((0xaU == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((0U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 7U));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((0U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? 0U
                                                     : 3U) 
                                                   << 0x14U));
                        vlSelf->__PVT__s[2U] = 4U;
                    } else {
                        vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                                & vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[4U] = (8U 
                                                | (0xffffe0U 
                                                   & vlSelf->__PVT__s[4U]));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((1U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 7U));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((1U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? 0U
                                                     : 3U) 
                                                   << 0x14U));
                        vlSelf->__PVT__s[2U] = 4U;
                    }
                }
            } else {
                if (vlSymsp->TOP.big_endian) {
                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                        = vlSelf->__PVT__unnamedblk1__DOT__bn;
                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                } else {
                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                        = vlSelf->__PVT__unnamedblk1__DOT__bn;
                }
                if (((9U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                     & (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                    vlSelf->__PVT__s[0U] = (0xff7fffffU 
                                            & vlSelf->__PVT__s[0U]);
                    vlSelf->__PVT__s[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[3U] = (0x80U | 
                                            vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (1U | (0xffffffc0U 
                                                  & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                               << 0x1fU));
                    vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__s[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                                  >> 1U)));
                    vlSelf->__PVT__s[1U] = (0x80000000U 
                                            | (0x7fffffffU 
                                               & vlSelf->__PVT__s[1U]));
                    vlSelf->__PVT__s[2U] = 8U;
                    vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__4) 
                                               << 0xfU));
                } else if (((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                            & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                    vlSelf->__PVT__s[0U] = (0xff7fffffU 
                                            & vlSelf->__PVT__s[0U]);
                    vlSelf->__PVT__s[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[3U] = (0x80U | 
                                            vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (1U | (0xffffffc0U 
                                                  & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                               << 0x1fU));
                    vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__s[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                                  >> 1U)));
                    vlSelf->__PVT__s[3U] = (0x800000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0x81ffffffU 
                                            & vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0x108000U 
                                            | (0xffc07fffU 
                                               & vlSelf->__PVT__s[3U]));
                } else {
                    vlSelf->__PVT__s[0U] = (4U | vlSelf->__PVT__s[0U]);
                    vlSelf->__PVT__s[0U] = (0x300000U 
                                            | (0xffc1ffffU 
                                               & vlSelf->__PVT__s[0U]));
                    vlSelf->__PVT__s[1U] = (0x8000000U 
                                            | vlSelf->__PVT__s[1U]);
                    vlSelf->__PVT__s[1U] = (0x2000000U 
                                            | (0xfcffffffU 
                                               & vlSelf->__PVT__s[1U]));
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                               << 0x1fU));
                    vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__s[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                                  >> 1U)));
                    if ((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                        vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                                & vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[4U] = (8U 
                                                | (0xffffe0U 
                                                   & vlSelf->__PVT__s[4U]));
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((1U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 0xcU));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((1U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? 0U
                                                     : 3U) 
                                                   << 0x14U));
                        vlSelf->__PVT__s[2U] = 4U;
                    } else {
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((0U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 0xcU));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((0U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? 0U
                                                     : 3U) 
                                                   << 0x14U));
                        vlSelf->__PVT__s[2U] = 4U;
                    }
                }
            }
        } else if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if (vlSymsp->TOP.big_endian) {
                        vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                            = vlSelf->__PVT__unnamedblk1__DOT__bm;
                        vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                            = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                    } else {
                        vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                            = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                        vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                            = vlSelf->__PVT__unnamedblk1__DOT__bm;
                    }
                    if (((7U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                         & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                        vlSelf->__PVT__s[0U] = (0xff7fffffU 
                                                & vlSelf->__PVT__s[0U]);
                        vlSelf->__PVT__s[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                        vlSelf->__PVT__s[3U] = (0x80U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = (1U 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__s[3U]));
                        vlSelf->__PVT__s[3U] = (0x1000000U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                                   << 0x1fU));
                        vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                                      >> 1U)));
                        vlSelf->__PVT__s[3U] = (0x800000U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = (0x81ffffffU 
                                                & vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = (0x108000U 
                                                | (0xffc07fffU 
                                                   & vlSelf->__PVT__s[3U]));
                    } else {
                        vlSelf->__PVT__s[0U] = (2U 
                                                | vlSelf->__PVT__s[0U]);
                        vlSelf->__PVT__s[0U] = (0x320000U 
                                                | (0xffc1ffffU 
                                                   & vlSelf->__PVT__s[0U]));
                        vlSelf->__PVT__s[1U] = (0x6000000U 
                                                | (0xf8ffffffU 
                                                   & vlSelf->__PVT__s[1U]));
                        vlSelf->__PVT__s[3U] = (0x1000000U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                                   << 0x1fU));
                        vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                                      >> 1U)));
                        if ((0xbU == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)) 
                                    << 7U));
                            vlSelf->__PVT__s[1U] = 
                                (0x200000U | (0xff8fffffU 
                                              & vlSelf->__PVT__s[1U]));
                            vlSelf->__PVT__s[3U] = 
                                ((0xffc07fffU & vlSelf->__PVT__s[3U]) 
                                 | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__43) 
                                    << 0xfU));
                        } else if ((0xaU == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 7U));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? 0U : 3U) << 0x14U));
                            vlSelf->__PVT__s[2U] = 4U;
                        } else {
                            vlSelf->__PVT__s[3U] = 
                                (0x7fffffffU & vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[4U] = 
                                (8U | (0xffffe0U & 
                                       vlSelf->__PVT__s[4U]));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 7U));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? 0U : 3U) << 0x14U));
                            vlSelf->__PVT__s[2U] = 4U;
                        }
                    }
                } else {
                    if (vlSymsp->TOP.big_endian) {
                        vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                            = vlSelf->__PVT__unnamedblk1__DOT__bn;
                        vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                            = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                    } else {
                        vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                            = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                        vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                            = vlSelf->__PVT__unnamedblk1__DOT__bn;
                    }
                    if (((9U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                         & (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                        vlSelf->__PVT__s[0U] = (0xff7fffffU 
                                                & vlSelf->__PVT__s[0U]);
                        vlSelf->__PVT__s[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                        vlSelf->__PVT__s[3U] = (0x80U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = (1U 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__s[3U]));
                        vlSelf->__PVT__s[3U] = (0x1000000U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                                   << 0x1fU));
                        vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                                      >> 1U)));
                        vlSelf->__PVT__s[1U] = (0x80000000U 
                                                | (0x7fffffffU 
                                                   & vlSelf->__PVT__s[1U]));
                        vlSelf->__PVT__s[2U] = 8U;
                        vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__4) 
                                                   << 0xfU));
                    } else if (((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                        vlSelf->__PVT__s[0U] = (0xff7fffffU 
                                                & vlSelf->__PVT__s[0U]);
                        vlSelf->__PVT__s[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                        vlSelf->__PVT__s[3U] = (0x80U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = (1U 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__s[3U]));
                        vlSelf->__PVT__s[3U] = (0x1000000U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                                   << 0x1fU));
                        vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                                      >> 1U)));
                        vlSelf->__PVT__s[3U] = (0x800000U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = (0x81ffffffU 
                                                & vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = (0x108000U 
                                                | (0xffc07fffU 
                                                   & vlSelf->__PVT__s[3U]));
                    } else {
                        vlSelf->__PVT__s[0U] = (4U 
                                                | vlSelf->__PVT__s[0U]);
                        vlSelf->__PVT__s[0U] = (0x300000U 
                                                | (0xffc1ffffU 
                                                   & vlSelf->__PVT__s[0U]));
                        vlSelf->__PVT__s[1U] = (0x8000000U 
                                                | vlSelf->__PVT__s[1U]);
                        vlSelf->__PVT__s[1U] = (0x2000000U 
                                                | (0xfcffffffU 
                                                   & vlSelf->__PVT__s[1U]));
                        vlSelf->__PVT__s[3U] = (0x1000000U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                                   << 0x1fU));
                        vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                                      >> 1U)));
                        if ((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                            vlSelf->__PVT__s[3U] = 
                                (0x7fffffffU & vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[4U] = 
                                (8U | (0xffffe0U & 
                                       vlSelf->__PVT__s[4U]));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffe0fffU & vlSelf->__PVT__s[0U]) 
                                 | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 0xcU));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? 0U : 3U) << 0x14U));
                            vlSelf->__PVT__s[2U] = 4U;
                        } else {
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffe0fffU & vlSelf->__PVT__s[0U]) 
                                 | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 0xcU));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? 0U : 3U) << 0x14U));
                            vlSelf->__PVT__s[2U] = 4U;
                        }
                    }
                }
            } else {
                vlSelf->__PVT__s[0U] = (0x220000U | 
                                        (0xffc1ffffU 
                                         & vlSelf->__PVT__s[0U]));
                vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xfffff000U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                               << 0xcU) 
                                              | (0x1000U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                    << 0xcU)))));
                vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xffffff80U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                               << 7U) 
                                              | (0x80U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                    << 7U)))));
            }
        } else {
            vlSelf->__PVT__s[0U] = (0x220000U | (0xffc1ffffU 
                                                 & vlSelf->__PVT__s[0U]));
            vlSelf->__PVT__s[0U] = ((0xfffe0fffU & 
                                     vlSelf->__PVT__s[0U]) 
                                    | (0xfffff000U 
                                       & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                           << 0xcU) 
                                          | (0x1000U 
                                             & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                << 0xcU)))));
            vlSelf->__PVT__s[0U] = ((0xfffff07fU & 
                                     vlSelf->__PVT__s[0U]) 
                                    | (0xffffff80U 
                                       & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                           << 7U) | 
                                          (0x80U & 
                                           ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                            << 7U)))));
        }
    }
}

VL_INLINE_OPT void Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__dec__0(Vsh4_top_sh4_decode* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+          Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__dec__0\n"); );
    // Init
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__0;
    __VdfgExtracted_hab4f17e2__0 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__0;
    __VdfgExtracted_hf058a02d__0 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__1;
    __VdfgExtracted_hf058a02d__1 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__2;
    __VdfgExtracted_hf058a02d__2 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__3;
    __VdfgExtracted_hf058a02d__3 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__4;
    __VdfgExtracted_hf058a02d__4 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__5;
    __VdfgExtracted_hf058a02d__5 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__6;
    __VdfgExtracted_hf058a02d__6 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__7;
    __VdfgExtracted_hf058a02d__7 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__0;
    __VdfgExtracted_h69b8961f__0 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__8;
    __VdfgExtracted_hf058a02d__8 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__1;
    __VdfgExtracted_h69b8961f__1 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__1;
    __VdfgExtracted_hab4f17e2__1 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__2;
    __VdfgExtracted_hab4f17e2__2 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__2;
    __VdfgExtracted_h69b8961f__2 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__3;
    __VdfgExtracted_hab4f17e2__3 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__9;
    __VdfgExtracted_hf058a02d__9 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__3;
    __VdfgExtracted_h69b8961f__3 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__10;
    __VdfgExtracted_hf058a02d__10 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__4;
    __VdfgExtracted_h69b8961f__4 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__11;
    __VdfgExtracted_hf058a02d__11 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__5;
    __VdfgExtracted_h69b8961f__5 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__4;
    __VdfgExtracted_hab4f17e2__4 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__12;
    __VdfgExtracted_hf058a02d__12 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__6;
    __VdfgExtracted_h69b8961f__6 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__13;
    __VdfgExtracted_hf058a02d__13 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__7;
    __VdfgExtracted_h69b8961f__7 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__14;
    __VdfgExtracted_hf058a02d__14 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__8;
    __VdfgExtracted_h69b8961f__8 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__5;
    __VdfgExtracted_hab4f17e2__5 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__15;
    __VdfgExtracted_hf058a02d__15 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__9;
    __VdfgExtracted_h69b8961f__9 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__6;
    __VdfgExtracted_hab4f17e2__6 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__16;
    __VdfgExtracted_hf058a02d__16 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__10;
    __VdfgExtracted_h69b8961f__10 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__7;
    __VdfgExtracted_hab4f17e2__7 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__17;
    __VdfgExtracted_hf058a02d__17 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__11;
    __VdfgExtracted_h69b8961f__11 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__18;
    __VdfgExtracted_hf058a02d__18 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__12;
    __VdfgExtracted_h69b8961f__12 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__8;
    __VdfgExtracted_hab4f17e2__8 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__19;
    __VdfgExtracted_hf058a02d__19 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__13;
    __VdfgExtracted_h69b8961f__13 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__20;
    __VdfgExtracted_hf058a02d__20 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__14;
    __VdfgExtracted_h69b8961f__14 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__21;
    __VdfgExtracted_hf058a02d__21 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__15;
    __VdfgExtracted_h69b8961f__15 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__9;
    __VdfgExtracted_hab4f17e2__9 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__10;
    __VdfgExtracted_hab4f17e2__10 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__11;
    __VdfgExtracted_hab4f17e2__11 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__12;
    __VdfgExtracted_hab4f17e2__12 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__13;
    __VdfgExtracted_hab4f17e2__13 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__14;
    __VdfgExtracted_hab4f17e2__14 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__15;
    __VdfgExtracted_hab4f17e2__15 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__22;
    __VdfgExtracted_hf058a02d__22 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__16;
    __VdfgExtracted_hab4f17e2__16 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__23;
    __VdfgExtracted_hf058a02d__23 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__17;
    __VdfgExtracted_hab4f17e2__17 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__24;
    __VdfgExtracted_hf058a02d__24 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__18;
    __VdfgExtracted_hab4f17e2__18 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__25;
    __VdfgExtracted_hf058a02d__25 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__19;
    __VdfgExtracted_hab4f17e2__19 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__26;
    __VdfgExtracted_hf058a02d__26 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__27;
    __VdfgExtracted_hf058a02d__27 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__28;
    __VdfgExtracted_hf058a02d__28 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__29;
    __VdfgExtracted_hf058a02d__29 = 0;
    CData/*7:0*/ __VdfgExtracted_hab530a83__0;
    __VdfgExtracted_hab530a83__0 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__16;
    __VdfgExtracted_h69b8961f__16 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__20;
    __VdfgExtracted_hab4f17e2__20 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__17;
    __VdfgExtracted_h69b8961f__17 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__21;
    __VdfgExtracted_hab4f17e2__21 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__18;
    __VdfgExtracted_h69b8961f__18 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__22;
    __VdfgExtracted_hab4f17e2__22 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__19;
    __VdfgExtracted_h69b8961f__19 = 0;
    CData/*6:0*/ __VdfgExtracted_h5e5593d8__0;
    __VdfgExtracted_h5e5593d8__0 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__23;
    __VdfgExtracted_hab4f17e2__23 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__20;
    __VdfgExtracted_h69b8961f__20 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__24;
    __VdfgExtracted_hab4f17e2__24 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__21;
    __VdfgExtracted_h69b8961f__21 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__25;
    __VdfgExtracted_hab4f17e2__25 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__22;
    __VdfgExtracted_h69b8961f__22 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__26;
    __VdfgExtracted_hab4f17e2__26 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__23;
    __VdfgExtracted_h69b8961f__23 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__27;
    __VdfgExtracted_hab4f17e2__27 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__24;
    __VdfgExtracted_h69b8961f__24 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__28;
    __VdfgExtracted_hab4f17e2__28 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__25;
    __VdfgExtracted_h69b8961f__25 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__29;
    __VdfgExtracted_hab4f17e2__29 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__26;
    __VdfgExtracted_h69b8961f__26 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__30;
    __VdfgExtracted_hab4f17e2__30 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__27;
    __VdfgExtracted_h69b8961f__27 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__31;
    __VdfgExtracted_hab4f17e2__31 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__28;
    __VdfgExtracted_h69b8961f__28 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__32;
    __VdfgExtracted_hab4f17e2__32 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__30;
    __VdfgExtracted_hf058a02d__30 = 0;
    QData/*32:0*/ __VdfgExtracted_hf1510147__0;
    __VdfgExtracted_hf1510147__0 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__33;
    __VdfgExtracted_hab4f17e2__33 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__29;
    __VdfgExtracted_h69b8961f__29 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__30;
    __VdfgExtracted_h69b8961f__30 = 0;
    QData/*32:0*/ __VdfgExtracted_hf1510147__1;
    __VdfgExtracted_hf1510147__1 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__34;
    __VdfgExtracted_hab4f17e2__34 = 0;
    QData/*32:0*/ __VdfgExtracted_h926d5c33__0;
    __VdfgExtracted_h926d5c33__0 = 0;
    QData/*32:0*/ __VdfgExtracted_h926d5c33__1;
    __VdfgExtracted_h926d5c33__1 = 0;
    QData/*32:0*/ __VdfgExtracted_h926d5c33__2;
    __VdfgExtracted_h926d5c33__2 = 0;
    QData/*32:0*/ __VdfgExtracted_h926d5c33__3;
    __VdfgExtracted_h926d5c33__3 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__35;
    __VdfgExtracted_hab4f17e2__35 = 0;
    QData/*32:0*/ __VdfgExtracted_hf1510147__2;
    __VdfgExtracted_hf1510147__2 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__36;
    __VdfgExtracted_hab4f17e2__36 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__31;
    __VdfgExtracted_h69b8961f__31 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__31;
    __VdfgExtracted_hf058a02d__31 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__32;
    __VdfgExtracted_h69b8961f__32 = 0;
    CData/*5:0*/ __VdfgExtracted_h69b8961f__33;
    __VdfgExtracted_h69b8961f__33 = 0;
    CData/*6:0*/ __VdfgExtracted_h5e5593d8__1;
    __VdfgExtracted_h5e5593d8__1 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__32;
    __VdfgExtracted_hf058a02d__32 = 0;
    CData/*5:0*/ __VdfgExtracted_hf058a02d__33;
    __VdfgExtracted_hf058a02d__33 = 0;
    CData/*6:0*/ __VdfgExtracted_hab4f17e2__37;
    __VdfgExtracted_hab4f17e2__37 = 0;
    CData/*5:0*/ __Vfunc_R__35__Vfuncout;
    __Vfunc_R__35__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__35__x;
    __Vfunc_R__35__x = 0;
    CData/*5:0*/ __Vfunc_R__36__Vfuncout;
    __Vfunc_R__36__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__36__x;
    __Vfunc_R__36__x = 0;
    CData/*5:0*/ __Vfunc_R__37__Vfuncout;
    __Vfunc_R__37__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__37__x;
    __Vfunc_R__37__x = 0;
    CData/*5:0*/ __Vfunc_R__38__Vfuncout;
    __Vfunc_R__38__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__38__x;
    __Vfunc_R__38__x = 0;
    CData/*5:0*/ __Vfunc_R__39__Vfuncout;
    __Vfunc_R__39__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__39__x;
    __Vfunc_R__39__x = 0;
    CData/*5:0*/ __Vfunc_R__40__Vfuncout;
    __Vfunc_R__40__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__40__x;
    __Vfunc_R__40__x = 0;
    CData/*5:0*/ __Vfunc_R__41__Vfuncout;
    __Vfunc_R__41__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__41__x;
    __Vfunc_R__41__x = 0;
    CData/*5:0*/ __Vfunc_R__42__Vfuncout;
    __Vfunc_R__42__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__42__x;
    __Vfunc_R__42__x = 0;
    CData/*5:0*/ __Vfunc_R__43__Vfuncout;
    __Vfunc_R__43__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__43__x;
    __Vfunc_R__43__x = 0;
    CData/*5:0*/ __Vfunc_R__44__Vfuncout;
    __Vfunc_R__44__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__44__x;
    __Vfunc_R__44__x = 0;
    CData/*5:0*/ __Vfunc_R__45__Vfuncout;
    __Vfunc_R__45__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__45__x;
    __Vfunc_R__45__x = 0;
    CData/*5:0*/ __Vfunc_R__48__Vfuncout;
    __Vfunc_R__48__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__48__x;
    __Vfunc_R__48__x = 0;
    CData/*5:0*/ __Vfunc_R__50__Vfuncout;
    __Vfunc_R__50__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__50__x;
    __Vfunc_R__50__x = 0;
    CData/*5:0*/ __Vfunc_R__51__Vfuncout;
    __Vfunc_R__51__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__51__x;
    __Vfunc_R__51__x = 0;
    CData/*5:0*/ __Vfunc_R__52__Vfuncout;
    __Vfunc_R__52__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__52__x;
    __Vfunc_R__52__x = 0;
    CData/*5:0*/ __Vfunc_R__53__Vfuncout;
    __Vfunc_R__53__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__53__x;
    __Vfunc_R__53__x = 0;
    CData/*5:0*/ __Vfunc_R__54__Vfuncout;
    __Vfunc_R__54__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__54__x;
    __Vfunc_R__54__x = 0;
    CData/*5:0*/ __Vfunc_R__55__Vfuncout;
    __Vfunc_R__55__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__55__x;
    __Vfunc_R__55__x = 0;
    CData/*5:0*/ __Vfunc_R__57__Vfuncout;
    __Vfunc_R__57__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__57__x;
    __Vfunc_R__57__x = 0;
    CData/*5:0*/ __Vfunc_R__58__Vfuncout;
    __Vfunc_R__58__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__58__x;
    __Vfunc_R__58__x = 0;
    CData/*5:0*/ __Vfunc_R__59__Vfuncout;
    __Vfunc_R__59__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__59__x;
    __Vfunc_R__59__x = 0;
    CData/*5:0*/ __Vfunc_R__60__Vfuncout;
    __Vfunc_R__60__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__60__x;
    __Vfunc_R__60__x = 0;
    CData/*5:0*/ __Vfunc_R__61__Vfuncout;
    __Vfunc_R__61__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__61__x;
    __Vfunc_R__61__x = 0;
    CData/*5:0*/ __Vfunc_R__62__Vfuncout;
    __Vfunc_R__62__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__62__x;
    __Vfunc_R__62__x = 0;
    CData/*5:0*/ __Vfunc_R__64__Vfuncout;
    __Vfunc_R__64__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__64__x;
    __Vfunc_R__64__x = 0;
    CData/*5:0*/ __Vfunc_R__65__Vfuncout;
    __Vfunc_R__65__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__65__x;
    __Vfunc_R__65__x = 0;
    CData/*5:0*/ __Vfunc_R__67__Vfuncout;
    __Vfunc_R__67__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__67__x;
    __Vfunc_R__67__x = 0;
    CData/*5:0*/ __Vfunc_R__68__Vfuncout;
    __Vfunc_R__68__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__68__x;
    __Vfunc_R__68__x = 0;
    CData/*5:0*/ __Vfunc_R__70__Vfuncout;
    __Vfunc_R__70__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__70__x;
    __Vfunc_R__70__x = 0;
    CData/*5:0*/ __Vfunc_R__71__Vfuncout;
    __Vfunc_R__71__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__71__x;
    __Vfunc_R__71__x = 0;
    CData/*5:0*/ __Vfunc_R__72__Vfuncout;
    __Vfunc_R__72__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__72__x;
    __Vfunc_R__72__x = 0;
    CData/*5:0*/ __Vfunc_R__73__Vfuncout;
    __Vfunc_R__73__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__73__x;
    __Vfunc_R__73__x = 0;
    CData/*5:0*/ __Vfunc_R__75__Vfuncout;
    __Vfunc_R__75__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__75__x;
    __Vfunc_R__75__x = 0;
    CData/*5:0*/ __Vfunc_R__76__Vfuncout;
    __Vfunc_R__76__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__76__x;
    __Vfunc_R__76__x = 0;
    CData/*5:0*/ __Vfunc_R__77__Vfuncout;
    __Vfunc_R__77__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__77__x;
    __Vfunc_R__77__x = 0;
    CData/*5:0*/ __Vfunc_R__78__Vfuncout;
    __Vfunc_R__78__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__78__x;
    __Vfunc_R__78__x = 0;
    CData/*5:0*/ __Vfunc_R__79__Vfuncout;
    __Vfunc_R__79__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__79__x;
    __Vfunc_R__79__x = 0;
    CData/*5:0*/ __Vfunc_R__80__Vfuncout;
    __Vfunc_R__80__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__80__x;
    __Vfunc_R__80__x = 0;
    CData/*5:0*/ __Vfunc_R__88__Vfuncout;
    __Vfunc_R__88__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__88__x;
    __Vfunc_R__88__x = 0;
    CData/*5:0*/ __Vfunc_R__90__Vfuncout;
    __Vfunc_R__90__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__90__x;
    __Vfunc_R__90__x = 0;
    CData/*5:0*/ __Vfunc_R__92__Vfuncout;
    __Vfunc_R__92__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__92__x;
    __Vfunc_R__92__x = 0;
    CData/*5:0*/ __Vfunc_R__94__Vfuncout;
    __Vfunc_R__94__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__94__x;
    __Vfunc_R__94__x = 0;
    CData/*5:0*/ __Vfunc_R__96__Vfuncout;
    __Vfunc_R__96__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__96__x;
    __Vfunc_R__96__x = 0;
    CData/*5:0*/ __Vfunc_R__97__Vfuncout;
    __Vfunc_R__97__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__97__x;
    __Vfunc_R__97__x = 0;
    CData/*5:0*/ __Vfunc_R__98__Vfuncout;
    __Vfunc_R__98__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__98__x;
    __Vfunc_R__98__x = 0;
    CData/*5:0*/ __Vfunc_R__99__Vfuncout;
    __Vfunc_R__99__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__99__x;
    __Vfunc_R__99__x = 0;
    CData/*5:0*/ __Vfunc_R__101__Vfuncout;
    __Vfunc_R__101__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__101__x;
    __Vfunc_R__101__x = 0;
    CData/*5:0*/ __Vfunc_R__103__Vfuncout;
    __Vfunc_R__103__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__103__x;
    __Vfunc_R__103__x = 0;
    CData/*5:0*/ __Vfunc_R__105__Vfuncout;
    __Vfunc_R__105__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__105__x;
    __Vfunc_R__105__x = 0;
    CData/*5:0*/ __Vfunc_R__107__Vfuncout;
    __Vfunc_R__107__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__107__x;
    __Vfunc_R__107__x = 0;
    CData/*5:0*/ __Vfunc_R__110__Vfuncout;
    __Vfunc_R__110__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__110__x;
    __Vfunc_R__110__x = 0;
    CData/*5:0*/ __Vfunc_R__112__Vfuncout;
    __Vfunc_R__112__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__112__x;
    __Vfunc_R__112__x = 0;
    CData/*5:0*/ __Vfunc_R__114__Vfuncout;
    __Vfunc_R__114__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__114__x;
    __Vfunc_R__114__x = 0;
    CData/*5:0*/ __Vfunc_R__116__Vfuncout;
    __Vfunc_R__116__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__116__x;
    __Vfunc_R__116__x = 0;
    CData/*5:0*/ __Vfunc_R__118__Vfuncout;
    __Vfunc_R__118__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__118__x;
    __Vfunc_R__118__x = 0;
    CData/*5:0*/ __Vfunc_R__120__Vfuncout;
    __Vfunc_R__120__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__120__x;
    __Vfunc_R__120__x = 0;
    CData/*5:0*/ __Vfunc_R__122__Vfuncout;
    __Vfunc_R__122__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__122__x;
    __Vfunc_R__122__x = 0;
    CData/*5:0*/ __Vfunc_R__124__Vfuncout;
    __Vfunc_R__124__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__124__x;
    __Vfunc_R__124__x = 0;
    CData/*5:0*/ __Vfunc_R__126__Vfuncout;
    __Vfunc_R__126__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__126__x;
    __Vfunc_R__126__x = 0;
    CData/*5:0*/ __Vfunc_R__128__Vfuncout;
    __Vfunc_R__128__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__128__x;
    __Vfunc_R__128__x = 0;
    CData/*5:0*/ __Vfunc_R__131__Vfuncout;
    __Vfunc_R__131__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__131__x;
    __Vfunc_R__131__x = 0;
    CData/*5:0*/ __Vfunc_R__132__Vfuncout;
    __Vfunc_R__132__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__132__x;
    __Vfunc_R__132__x = 0;
    CData/*5:0*/ __Vfunc_R__142__Vfuncout;
    __Vfunc_R__142__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__142__x;
    __Vfunc_R__142__x = 0;
    CData/*5:0*/ __Vfunc_R__143__Vfuncout;
    __Vfunc_R__143__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__143__x;
    __Vfunc_R__143__x = 0;
    CData/*5:0*/ __Vfunc_R__144__Vfuncout;
    __Vfunc_R__144__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__144__x;
    __Vfunc_R__144__x = 0;
    CData/*5:0*/ __Vfunc_R__145__Vfuncout;
    __Vfunc_R__145__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__145__x;
    __Vfunc_R__145__x = 0;
    CData/*5:0*/ __Vfunc_R__147__Vfuncout;
    __Vfunc_R__147__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__147__x;
    __Vfunc_R__147__x = 0;
    CData/*5:0*/ __Vfunc_R__148__Vfuncout;
    __Vfunc_R__148__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__148__x;
    __Vfunc_R__148__x = 0;
    CData/*5:0*/ __Vfunc_R__150__Vfuncout;
    __Vfunc_R__150__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__150__x;
    __Vfunc_R__150__x = 0;
    CData/*5:0*/ __Vfunc_R__151__Vfuncout;
    __Vfunc_R__151__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__151__x;
    __Vfunc_R__151__x = 0;
    CData/*5:0*/ __Vfunc_R__152__Vfuncout;
    __Vfunc_R__152__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__152__x;
    __Vfunc_R__152__x = 0;
    CData/*5:0*/ __Vfunc_R__154__Vfuncout;
    __Vfunc_R__154__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__154__x;
    __Vfunc_R__154__x = 0;
    CData/*5:0*/ __Vfunc_R__157__Vfuncout;
    __Vfunc_R__157__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__157__x;
    __Vfunc_R__157__x = 0;
    CData/*5:0*/ __Vfunc_R__158__Vfuncout;
    __Vfunc_R__158__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__158__x;
    __Vfunc_R__158__x = 0;
    CData/*5:0*/ __Vfunc_R__159__Vfuncout;
    __Vfunc_R__159__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__159__x;
    __Vfunc_R__159__x = 0;
    CData/*5:0*/ __Vfunc_R__160__Vfuncout;
    __Vfunc_R__160__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__160__x;
    __Vfunc_R__160__x = 0;
    CData/*5:0*/ __Vfunc_R__163__Vfuncout;
    __Vfunc_R__163__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__163__x;
    __Vfunc_R__163__x = 0;
    CData/*5:0*/ __Vfunc_R__165__Vfuncout;
    __Vfunc_R__165__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__165__x;
    __Vfunc_R__165__x = 0;
    CData/*5:0*/ __Vfunc_R__167__Vfuncout;
    __Vfunc_R__167__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__167__x;
    __Vfunc_R__167__x = 0;
    CData/*5:0*/ __Vfunc_R__169__Vfuncout;
    __Vfunc_R__169__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__169__x;
    __Vfunc_R__169__x = 0;
    CData/*5:0*/ __Vfunc_R__171__Vfuncout;
    __Vfunc_R__171__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__171__x;
    __Vfunc_R__171__x = 0;
    CData/*5:0*/ __Vfunc_R__173__Vfuncout;
    __Vfunc_R__173__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__173__x;
    __Vfunc_R__173__x = 0;
    CData/*5:0*/ __Vfunc_R__174__Vfuncout;
    __Vfunc_R__174__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__174__x;
    __Vfunc_R__174__x = 0;
    CData/*5:0*/ __Vfunc_R__175__Vfuncout;
    __Vfunc_R__175__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__175__x;
    __Vfunc_R__175__x = 0;
    CData/*5:0*/ __Vfunc_R__176__Vfuncout;
    __Vfunc_R__176__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__176__x;
    __Vfunc_R__176__x = 0;
    // Body
    vlSelf->__VdfgExtracted_h53a1fd62__0 = ((0xfU & 
                                             ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                              >> 4U)) 
                                            == (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U)));
    __Vfunc_R__150__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__150__Vfuncout = __Vfunc_R__150__x;
    vlSelf->__VdfgExtracted_hf058a02d__34 = __Vfunc_R__150__Vfuncout;
    __Vfunc_R__151__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__151__Vfuncout = __Vfunc_R__151__x;
    vlSelf->__VdfgExtracted_h69b8961f__34 = __Vfunc_R__151__Vfuncout;
    __Vfunc_R__152__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__152__Vfuncout = __Vfunc_R__152__x;
    vlSelf->__VdfgExtracted_hf058a02d__35 = __Vfunc_R__152__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__38 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__153__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__153__Vfuncout 
                        = vlSelf->__Vfunc_R__153__x;
                }(), (IData)(vlSelf->__Vfunc_R__153__Vfuncout)) 
                                                   << 1U));
    __Vfunc_R__154__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__154__Vfuncout = __Vfunc_R__154__x;
    vlSelf->__VdfgExtracted_h69b8961f__35 = __Vfunc_R__154__Vfuncout;
    vlSelf->__VdfgExtracted_h5e5593d8__2 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__155__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 4U));
                    vlSelf->__Vfunc_R__155__Vfuncout 
                        = vlSelf->__Vfunc_R__155__x;
                }(), (IData)(vlSelf->__Vfunc_R__155__Vfuncout)) 
                                                  << 1U));
    vlSelf->__VdfgExtracted_h5e5593d8__3 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__156__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 4U));
                    vlSelf->__Vfunc_R__156__Vfuncout 
                        = vlSelf->__Vfunc_R__156__x;
                }(), (IData)(vlSelf->__Vfunc_R__156__Vfuncout)) 
                                                  << 1U));
    __Vfunc_R__157__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__157__Vfuncout = __Vfunc_R__157__x;
    vlSelf->__VdfgExtracted_hf058a02d__36 = __Vfunc_R__157__Vfuncout;
    __Vfunc_R__158__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__158__Vfuncout = __Vfunc_R__158__x;
    vlSelf->__VdfgExtracted_hf058a02d__37 = __Vfunc_R__158__Vfuncout;
    __Vfunc_R__159__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__159__Vfuncout = __Vfunc_R__159__x;
    vlSelf->__VdfgExtracted_hf058a02d__38 = __Vfunc_R__159__Vfuncout;
    __Vfunc_R__160__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__160__Vfuncout = __Vfunc_R__160__x;
    vlSelf->__VdfgExtracted_hf058a02d__39 = __Vfunc_R__160__Vfuncout;
    vlSelf->__VdfgExtracted_h926d5c33__4 = (1ULL | 
                                            ((QData)((IData)(
                                                             ([&]() {
                            vlSelf->__Vfunc_zx8__161__x 
                                = (0xffU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir));
                            vlSelf->__Vfunc_zx8__161__Vfuncout 
                                = vlSelf->__Vfunc_zx8__161__x;
                        }(), vlSelf->__Vfunc_zx8__161__Vfuncout))) 
                                             << 1U));
    vlSelf->__VdfgExtracted_h926d5c33__5 = (1ULL | 
                                            ((QData)((IData)(
                                                             ([&]() {
                            vlSelf->__Vfunc_zx8__162__x 
                                = (0xffU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir));
                            vlSelf->__Vfunc_zx8__162__Vfuncout 
                                = vlSelf->__Vfunc_zx8__162__x;
                        }(), vlSelf->__Vfunc_zx8__162__Vfuncout))) 
                                             << 1U));
    __Vfunc_R__163__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__163__Vfuncout = __Vfunc_R__163__x;
    vlSelf->__VdfgExtracted_hf058a02d__40 = __Vfunc_R__163__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__39 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__164__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__164__Vfuncout 
                        = vlSelf->__Vfunc_R__164__x;
                }(), (IData)(vlSelf->__Vfunc_R__164__Vfuncout)) 
                                                   << 1U));
    __Vfunc_R__165__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__165__Vfuncout = __Vfunc_R__165__x;
    vlSelf->__VdfgExtracted_hf058a02d__41 = __Vfunc_R__165__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__40 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__166__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__166__Vfuncout 
                        = vlSelf->__Vfunc_R__166__x;
                }(), (IData)(vlSelf->__Vfunc_R__166__Vfuncout)) 
                                                   << 1U));
    __Vfunc_R__167__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__167__Vfuncout = __Vfunc_R__167__x;
    vlSelf->__VdfgExtracted_hf058a02d__42 = __Vfunc_R__167__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__41 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__168__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__168__Vfuncout 
                        = vlSelf->__Vfunc_R__168__x;
                }(), (IData)(vlSelf->__Vfunc_R__168__Vfuncout)) 
                                                   << 1U));
    __Vfunc_R__169__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__169__Vfuncout = __Vfunc_R__169__x;
    vlSelf->__VdfgExtracted_hf058a02d__43 = __Vfunc_R__169__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__42 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__170__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__170__Vfuncout 
                        = vlSelf->__Vfunc_R__170__x;
                }(), (IData)(vlSelf->__Vfunc_R__170__Vfuncout)) 
                                                   << 1U));
    __Vfunc_R__171__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__171__Vfuncout = __Vfunc_R__171__x;
    vlSelf->__VdfgExtracted_h69b8961f__36 = __Vfunc_R__171__Vfuncout;
    vlSelf->__VdfgExtracted_h5e5593d8__4 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__172__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 4U));
                    vlSelf->__Vfunc_R__172__Vfuncout 
                        = vlSelf->__Vfunc_R__172__x;
                }(), (IData)(vlSelf->__Vfunc_R__172__Vfuncout)) 
                                                  << 1U));
    __Vfunc_R__173__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__173__Vfuncout = __Vfunc_R__173__x;
    vlSelf->__VdfgExtracted_h69b8961f__37 = __Vfunc_R__173__Vfuncout;
    __Vfunc_R__174__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__174__Vfuncout = __Vfunc_R__174__x;
    vlSelf->__VdfgExtracted_h69b8961f__38 = __Vfunc_R__174__Vfuncout;
    __Vfunc_R__175__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__175__Vfuncout = __Vfunc_R__175__x;
    vlSelf->__VdfgExtracted_hf058a02d__44 = __Vfunc_R__175__Vfuncout;
    __Vfunc_R__176__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__176__Vfuncout = __Vfunc_R__176__x;
    vlSelf->__VdfgExtracted_hf058a02d__45 = __Vfunc_R__176__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__43 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__177__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__177__Vfuncout 
                        = vlSelf->__Vfunc_R__177__x;
                }(), (IData)(vlSelf->__Vfunc_R__177__Vfuncout)) 
                                                   << 1U));
    __VdfgExtracted_hab4f17e2__0 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__34__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__34__Vfuncout 
                        = vlSelf->__Vfunc_R__34__x;
                }(), (IData)(vlSelf->__Vfunc_R__34__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__35__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__35__Vfuncout = __Vfunc_R__35__x;
    __VdfgExtracted_hf058a02d__0 = __Vfunc_R__35__Vfuncout;
    __Vfunc_R__36__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__36__Vfuncout = __Vfunc_R__36__x;
    __VdfgExtracted_hf058a02d__1 = __Vfunc_R__36__Vfuncout;
    __Vfunc_R__37__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__37__Vfuncout = __Vfunc_R__37__x;
    __VdfgExtracted_hf058a02d__2 = __Vfunc_R__37__Vfuncout;
    __Vfunc_R__38__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__38__Vfuncout = __Vfunc_R__38__x;
    __VdfgExtracted_hf058a02d__3 = __Vfunc_R__38__Vfuncout;
    __Vfunc_R__39__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__39__Vfuncout = __Vfunc_R__39__x;
    __VdfgExtracted_hf058a02d__4 = __Vfunc_R__39__Vfuncout;
    __Vfunc_R__40__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__40__Vfuncout = __Vfunc_R__40__x;
    __VdfgExtracted_hf058a02d__5 = __Vfunc_R__40__Vfuncout;
    __Vfunc_R__41__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__41__Vfuncout = __Vfunc_R__41__x;
    __VdfgExtracted_hf058a02d__6 = __Vfunc_R__41__Vfuncout;
    __Vfunc_R__42__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__42__Vfuncout = __Vfunc_R__42__x;
    __VdfgExtracted_hf058a02d__7 = __Vfunc_R__42__Vfuncout;
    __Vfunc_R__43__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__43__Vfuncout = __Vfunc_R__43__x;
    __VdfgExtracted_h69b8961f__0 = __Vfunc_R__43__Vfuncout;
    __Vfunc_R__44__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__44__Vfuncout = __Vfunc_R__44__x;
    __VdfgExtracted_hf058a02d__8 = __Vfunc_R__44__Vfuncout;
    __Vfunc_R__45__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__45__Vfuncout = __Vfunc_R__45__x;
    __VdfgExtracted_h69b8961f__1 = __Vfunc_R__45__Vfuncout;
    __VdfgExtracted_hab4f17e2__1 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__46__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__46__Vfuncout 
                        = vlSelf->__Vfunc_R__46__x;
                }(), (IData)(vlSelf->__Vfunc_R__46__Vfuncout)) 
                                          << 1U));
    __VdfgExtracted_hab4f17e2__2 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__47__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__47__Vfuncout 
                        = vlSelf->__Vfunc_R__47__x;
                }(), (IData)(vlSelf->__Vfunc_R__47__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__48__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__48__Vfuncout = __Vfunc_R__48__x;
    __VdfgExtracted_h69b8961f__2 = __Vfunc_R__48__Vfuncout;
    __VdfgExtracted_hab4f17e2__3 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__49__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__49__Vfuncout 
                        = vlSelf->__Vfunc_R__49__x;
                }(), (IData)(vlSelf->__Vfunc_R__49__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__50__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__50__Vfuncout = __Vfunc_R__50__x;
    __VdfgExtracted_hf058a02d__9 = __Vfunc_R__50__Vfuncout;
    __Vfunc_R__51__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__51__Vfuncout = __Vfunc_R__51__x;
    __VdfgExtracted_h69b8961f__3 = __Vfunc_R__51__Vfuncout;
    __Vfunc_R__52__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__52__Vfuncout = __Vfunc_R__52__x;
    __VdfgExtracted_hf058a02d__10 = __Vfunc_R__52__Vfuncout;
    __Vfunc_R__53__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__53__Vfuncout = __Vfunc_R__53__x;
    __VdfgExtracted_h69b8961f__4 = __Vfunc_R__53__Vfuncout;
    __Vfunc_R__54__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__54__Vfuncout = __Vfunc_R__54__x;
    __VdfgExtracted_hf058a02d__11 = __Vfunc_R__54__Vfuncout;
    __Vfunc_R__55__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__55__Vfuncout = __Vfunc_R__55__x;
    __VdfgExtracted_h69b8961f__5 = __Vfunc_R__55__Vfuncout;
    __VdfgExtracted_hab4f17e2__4 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__56__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__56__Vfuncout 
                        = vlSelf->__Vfunc_R__56__x;
                }(), (IData)(vlSelf->__Vfunc_R__56__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__57__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__57__Vfuncout = __Vfunc_R__57__x;
    __VdfgExtracted_hf058a02d__12 = __Vfunc_R__57__Vfuncout;
    __Vfunc_R__58__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__58__Vfuncout = __Vfunc_R__58__x;
    __VdfgExtracted_h69b8961f__6 = __Vfunc_R__58__Vfuncout;
    __Vfunc_R__59__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__59__Vfuncout = __Vfunc_R__59__x;
    __VdfgExtracted_hf058a02d__13 = __Vfunc_R__59__Vfuncout;
    __Vfunc_R__60__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__60__Vfuncout = __Vfunc_R__60__x;
    __VdfgExtracted_h69b8961f__7 = __Vfunc_R__60__Vfuncout;
    __Vfunc_R__61__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__61__Vfuncout = __Vfunc_R__61__x;
    __VdfgExtracted_hf058a02d__14 = __Vfunc_R__61__Vfuncout;
    __Vfunc_R__62__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__62__Vfuncout = __Vfunc_R__62__x;
    __VdfgExtracted_h69b8961f__8 = __Vfunc_R__62__Vfuncout;
    __VdfgExtracted_hab4f17e2__5 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__63__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__63__Vfuncout 
                        = vlSelf->__Vfunc_R__63__x;
                }(), (IData)(vlSelf->__Vfunc_R__63__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__64__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__64__Vfuncout = __Vfunc_R__64__x;
    __VdfgExtracted_hf058a02d__15 = __Vfunc_R__64__Vfuncout;
    __Vfunc_R__65__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__65__Vfuncout = __Vfunc_R__65__x;
    __VdfgExtracted_h69b8961f__9 = __Vfunc_R__65__Vfuncout;
    __VdfgExtracted_hab4f17e2__6 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__66__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__66__Vfuncout 
                        = vlSelf->__Vfunc_R__66__x;
                }(), (IData)(vlSelf->__Vfunc_R__66__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__67__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__67__Vfuncout = __Vfunc_R__67__x;
    __VdfgExtracted_hf058a02d__16 = __Vfunc_R__67__Vfuncout;
    __Vfunc_R__68__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__68__Vfuncout = __Vfunc_R__68__x;
    __VdfgExtracted_h69b8961f__10 = __Vfunc_R__68__Vfuncout;
    __VdfgExtracted_hab4f17e2__7 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__69__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__69__Vfuncout 
                        = vlSelf->__Vfunc_R__69__x;
                }(), (IData)(vlSelf->__Vfunc_R__69__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__70__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__70__Vfuncout = __Vfunc_R__70__x;
    __VdfgExtracted_hf058a02d__17 = __Vfunc_R__70__Vfuncout;
    __Vfunc_R__71__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__71__Vfuncout = __Vfunc_R__71__x;
    __VdfgExtracted_h69b8961f__11 = __Vfunc_R__71__Vfuncout;
    __Vfunc_R__72__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__72__Vfuncout = __Vfunc_R__72__x;
    __VdfgExtracted_hf058a02d__18 = __Vfunc_R__72__Vfuncout;
    __Vfunc_R__73__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__73__Vfuncout = __Vfunc_R__73__x;
    __VdfgExtracted_h69b8961f__12 = __Vfunc_R__73__Vfuncout;
    __VdfgExtracted_hab4f17e2__8 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__74__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__74__Vfuncout 
                        = vlSelf->__Vfunc_R__74__x;
                }(), (IData)(vlSelf->__Vfunc_R__74__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__75__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__75__Vfuncout = __Vfunc_R__75__x;
    __VdfgExtracted_hf058a02d__19 = __Vfunc_R__75__Vfuncout;
    __Vfunc_R__76__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__76__Vfuncout = __Vfunc_R__76__x;
    __VdfgExtracted_h69b8961f__13 = __Vfunc_R__76__Vfuncout;
    __Vfunc_R__77__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__77__Vfuncout = __Vfunc_R__77__x;
    __VdfgExtracted_hf058a02d__20 = __Vfunc_R__77__Vfuncout;
    __Vfunc_R__78__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__78__Vfuncout = __Vfunc_R__78__x;
    __VdfgExtracted_h69b8961f__14 = __Vfunc_R__78__Vfuncout;
    __Vfunc_R__79__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__79__Vfuncout = __Vfunc_R__79__x;
    __VdfgExtracted_hf058a02d__21 = __Vfunc_R__79__Vfuncout;
    __Vfunc_R__80__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U));
    __Vfunc_R__80__Vfuncout = __Vfunc_R__80__x;
    __VdfgExtracted_h69b8961f__15 = __Vfunc_R__80__Vfuncout;
    __VdfgExtracted_hab4f17e2__9 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__81__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__81__Vfuncout 
                        = vlSelf->__Vfunc_R__81__x;
                }(), (IData)(vlSelf->__Vfunc_R__81__Vfuncout)) 
                                          << 1U));
    __VdfgExtracted_hab4f17e2__10 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__82__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__82__Vfuncout 
                        = vlSelf->__Vfunc_R__82__x;
                }(), (IData)(vlSelf->__Vfunc_R__82__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hab4f17e2__11 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__83__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__83__Vfuncout 
                        = vlSelf->__Vfunc_R__83__x;
                }(), (IData)(vlSelf->__Vfunc_R__83__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hab4f17e2__12 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__84__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__84__Vfuncout 
                        = vlSelf->__Vfunc_R__84__x;
                }(), (IData)(vlSelf->__Vfunc_R__84__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hab4f17e2__13 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__85__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__85__Vfuncout 
                        = vlSelf->__Vfunc_R__85__x;
                }(), (IData)(vlSelf->__Vfunc_R__85__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hab4f17e2__14 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__86__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__86__Vfuncout 
                        = vlSelf->__Vfunc_R__86__x;
                }(), (IData)(vlSelf->__Vfunc_R__86__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hab4f17e2__15 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__87__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__87__Vfuncout 
                        = vlSelf->__Vfunc_R__87__x;
                }(), (IData)(vlSelf->__Vfunc_R__87__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__88__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__88__Vfuncout = __Vfunc_R__88__x;
    __VdfgExtracted_hf058a02d__22 = __Vfunc_R__88__Vfuncout;
    __VdfgExtracted_hab4f17e2__16 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__89__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__89__Vfuncout 
                        = vlSelf->__Vfunc_R__89__x;
                }(), (IData)(vlSelf->__Vfunc_R__89__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__90__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__90__Vfuncout = __Vfunc_R__90__x;
    __VdfgExtracted_hf058a02d__23 = __Vfunc_R__90__Vfuncout;
    __VdfgExtracted_hab4f17e2__17 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__91__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__91__Vfuncout 
                        = vlSelf->__Vfunc_R__91__x;
                }(), (IData)(vlSelf->__Vfunc_R__91__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__92__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__92__Vfuncout = __Vfunc_R__92__x;
    __VdfgExtracted_hf058a02d__24 = __Vfunc_R__92__Vfuncout;
    __VdfgExtracted_hab4f17e2__18 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__93__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__93__Vfuncout 
                        = vlSelf->__Vfunc_R__93__x;
                }(), (IData)(vlSelf->__Vfunc_R__93__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__94__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__94__Vfuncout = __Vfunc_R__94__x;
    __VdfgExtracted_hf058a02d__25 = __Vfunc_R__94__Vfuncout;
    __VdfgExtracted_hab4f17e2__19 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__95__x = (0xfU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U));
                    vlSelf->__Vfunc_R__95__Vfuncout 
                        = vlSelf->__Vfunc_R__95__x;
                }(), (IData)(vlSelf->__Vfunc_R__95__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__96__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__96__Vfuncout = __Vfunc_R__96__x;
    __VdfgExtracted_hf058a02d__26 = __Vfunc_R__96__Vfuncout;
    __Vfunc_R__97__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__97__Vfuncout = __Vfunc_R__97__x;
    __VdfgExtracted_hf058a02d__27 = __Vfunc_R__97__Vfuncout;
    __Vfunc_R__98__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__98__Vfuncout = __Vfunc_R__98__x;
    __VdfgExtracted_hf058a02d__28 = __Vfunc_R__98__Vfuncout;
    __Vfunc_R__99__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 8U));
    __Vfunc_R__99__Vfuncout = __Vfunc_R__99__x;
    __VdfgExtracted_hf058a02d__29 = __Vfunc_R__99__Vfuncout;
    __VdfgExtracted_hab530a83__0 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__100__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__100__Vfuncout 
                        = vlSelf->__Vfunc_R__100__x;
                }(), (IData)(vlSelf->__Vfunc_R__100__Vfuncout)) 
                                          << 2U));
    __Vfunc_R__101__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__101__Vfuncout = __Vfunc_R__101__x;
    __VdfgExtracted_h69b8961f__16 = __Vfunc_R__101__Vfuncout;
    __VdfgExtracted_hab4f17e2__20 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__102__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__102__Vfuncout 
                        = vlSelf->__Vfunc_R__102__x;
                }(), (IData)(vlSelf->__Vfunc_R__102__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__103__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__103__Vfuncout = __Vfunc_R__103__x;
    __VdfgExtracted_h69b8961f__17 = __Vfunc_R__103__Vfuncout;
    __VdfgExtracted_hab4f17e2__21 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__104__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__104__Vfuncout 
                        = vlSelf->__Vfunc_R__104__x;
                }(), (IData)(vlSelf->__Vfunc_R__104__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__105__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__105__Vfuncout = __Vfunc_R__105__x;
    __VdfgExtracted_h69b8961f__18 = __Vfunc_R__105__Vfuncout;
    __VdfgExtracted_hab4f17e2__22 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__106__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__106__Vfuncout 
                        = vlSelf->__Vfunc_R__106__x;
                }(), (IData)(vlSelf->__Vfunc_R__106__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__107__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__107__Vfuncout = __Vfunc_R__107__x;
    __VdfgExtracted_h69b8961f__19 = __Vfunc_R__107__Vfuncout;
    __VdfgExtracted_h5e5593d8__0 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__108__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 4U));
                    vlSelf->__Vfunc_R__108__Vfuncout 
                        = vlSelf->__Vfunc_R__108__x;
                }(), (IData)(vlSelf->__Vfunc_R__108__Vfuncout)) 
                                          << 1U));
    __VdfgExtracted_hab4f17e2__23 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__109__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__109__Vfuncout 
                        = vlSelf->__Vfunc_R__109__x;
                }(), (IData)(vlSelf->__Vfunc_R__109__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__110__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__110__Vfuncout = __Vfunc_R__110__x;
    __VdfgExtracted_h69b8961f__20 = __Vfunc_R__110__Vfuncout;
    __VdfgExtracted_hab4f17e2__24 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__111__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__111__Vfuncout 
                        = vlSelf->__Vfunc_R__111__x;
                }(), (IData)(vlSelf->__Vfunc_R__111__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__112__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__112__Vfuncout = __Vfunc_R__112__x;
    __VdfgExtracted_h69b8961f__21 = __Vfunc_R__112__Vfuncout;
    __VdfgExtracted_hab4f17e2__25 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__113__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__113__Vfuncout 
                        = vlSelf->__Vfunc_R__113__x;
                }(), (IData)(vlSelf->__Vfunc_R__113__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__114__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__114__Vfuncout = __Vfunc_R__114__x;
    __VdfgExtracted_h69b8961f__22 = __Vfunc_R__114__Vfuncout;
    __VdfgExtracted_hab4f17e2__26 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__115__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__115__Vfuncout 
                        = vlSelf->__Vfunc_R__115__x;
                }(), (IData)(vlSelf->__Vfunc_R__115__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__116__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__116__Vfuncout = __Vfunc_R__116__x;
    __VdfgExtracted_h69b8961f__23 = __Vfunc_R__116__Vfuncout;
    __VdfgExtracted_hab4f17e2__27 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__117__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__117__Vfuncout 
                        = vlSelf->__Vfunc_R__117__x;
                }(), (IData)(vlSelf->__Vfunc_R__117__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__118__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__118__Vfuncout = __Vfunc_R__118__x;
    __VdfgExtracted_h69b8961f__24 = __Vfunc_R__118__Vfuncout;
    __VdfgExtracted_hab4f17e2__28 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__119__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__119__Vfuncout 
                        = vlSelf->__Vfunc_R__119__x;
                }(), (IData)(vlSelf->__Vfunc_R__119__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__120__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__120__Vfuncout = __Vfunc_R__120__x;
    __VdfgExtracted_h69b8961f__25 = __Vfunc_R__120__Vfuncout;
    __VdfgExtracted_hab4f17e2__29 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__121__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__121__Vfuncout 
                        = vlSelf->__Vfunc_R__121__x;
                }(), (IData)(vlSelf->__Vfunc_R__121__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__122__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__122__Vfuncout = __Vfunc_R__122__x;
    __VdfgExtracted_h69b8961f__26 = __Vfunc_R__122__Vfuncout;
    __VdfgExtracted_hab4f17e2__30 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__123__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__123__Vfuncout 
                        = vlSelf->__Vfunc_R__123__x;
                }(), (IData)(vlSelf->__Vfunc_R__123__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__124__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__124__Vfuncout = __Vfunc_R__124__x;
    __VdfgExtracted_h69b8961f__27 = __Vfunc_R__124__Vfuncout;
    __VdfgExtracted_hab4f17e2__31 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__125__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__125__Vfuncout 
                        = vlSelf->__Vfunc_R__125__x;
                }(), (IData)(vlSelf->__Vfunc_R__125__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__126__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__126__Vfuncout = __Vfunc_R__126__x;
    __VdfgExtracted_h69b8961f__28 = __Vfunc_R__126__Vfuncout;
    __VdfgExtracted_hab4f17e2__32 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__127__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__127__Vfuncout 
                        = vlSelf->__Vfunc_R__127__x;
                }(), (IData)(vlSelf->__Vfunc_R__127__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__128__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__128__Vfuncout = __Vfunc_R__128__x;
    __VdfgExtracted_hf058a02d__30 = __Vfunc_R__128__Vfuncout;
    __VdfgExtracted_hf1510147__0 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_sx8__129__x 
                                = (0xffU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir));
                            vlSelf->__Vfunc_sx8__129__Vfuncout 
                                = (((- (IData)((1U 
                                                & ((IData)(vlSelf->__Vfunc_sx8__129__x) 
                                                   >> 7U)))) 
                                    << 8U) | (IData)(vlSelf->__Vfunc_sx8__129__x));
                        }(), vlSelf->__Vfunc_sx8__129__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_hab4f17e2__33 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__130__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__130__Vfuncout 
                        = vlSelf->__Vfunc_R__130__x;
                }(), (IData)(vlSelf->__Vfunc_R__130__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__131__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__131__Vfuncout = __Vfunc_R__131__x;
    __VdfgExtracted_h69b8961f__29 = __Vfunc_R__131__Vfuncout;
    __Vfunc_R__132__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__132__Vfuncout = __Vfunc_R__132__x;
    __VdfgExtracted_h69b8961f__30 = __Vfunc_R__132__Vfuncout;
    __VdfgExtracted_hf1510147__1 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_sx8__133__x 
                                = (0xffU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir));
                            vlSelf->__Vfunc_sx8__133__Vfuncout 
                                = (((- (IData)((1U 
                                                & ((IData)(vlSelf->__Vfunc_sx8__133__x) 
                                                   >> 7U)))) 
                                    << 8U) | (IData)(vlSelf->__Vfunc_sx8__133__x));
                        }(), vlSelf->__Vfunc_sx8__133__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_hab4f17e2__34 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__134__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__134__Vfuncout 
                        = vlSelf->__Vfunc_R__134__x;
                }(), (IData)(vlSelf->__Vfunc_R__134__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_h926d5c33__0 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_zx8__135__x 
                                = (0xffU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir));
                            vlSelf->__Vfunc_zx8__135__Vfuncout 
                                = vlSelf->__Vfunc_zx8__135__x;
                        }(), vlSelf->__Vfunc_zx8__135__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_h926d5c33__1 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_zx8__136__x 
                                = (0xffU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir));
                            vlSelf->__Vfunc_zx8__136__Vfuncout 
                                = vlSelf->__Vfunc_zx8__136__x;
                        }(), vlSelf->__Vfunc_zx8__136__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_h926d5c33__2 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_zx8__137__x 
                                = (0xffU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir));
                            vlSelf->__Vfunc_zx8__137__Vfuncout 
                                = vlSelf->__Vfunc_zx8__137__x;
                        }(), vlSelf->__Vfunc_zx8__137__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_h926d5c33__3 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_zx8__138__x 
                                = (0xffU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir));
                            vlSelf->__Vfunc_zx8__138__Vfuncout 
                                = vlSelf->__Vfunc_zx8__138__x;
                        }(), vlSelf->__Vfunc_zx8__138__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_hab4f17e2__35 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__139__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__139__Vfuncout 
                        = vlSelf->__Vfunc_R__139__x;
                }(), (IData)(vlSelf->__Vfunc_R__139__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hf1510147__2 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_sx8__140__x 
                                = (0xffU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir));
                            vlSelf->__Vfunc_sx8__140__Vfuncout 
                                = (((- (IData)((1U 
                                                & ((IData)(vlSelf->__Vfunc_sx8__140__x) 
                                                   >> 7U)))) 
                                    << 8U) | (IData)(vlSelf->__Vfunc_sx8__140__x));
                        }(), vlSelf->__Vfunc_sx8__140__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_hab4f17e2__36 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__141__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__141__Vfuncout 
                        = vlSelf->__Vfunc_R__141__x;
                }(), (IData)(vlSelf->__Vfunc_R__141__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__142__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__142__Vfuncout = __Vfunc_R__142__x;
    __VdfgExtracted_h69b8961f__31 = __Vfunc_R__142__Vfuncout;
    __Vfunc_R__143__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__143__Vfuncout = __Vfunc_R__143__x;
    __VdfgExtracted_hf058a02d__31 = __Vfunc_R__143__Vfuncout;
    __Vfunc_R__144__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__144__Vfuncout = __Vfunc_R__144__x;
    __VdfgExtracted_h69b8961f__32 = __Vfunc_R__144__Vfuncout;
    __Vfunc_R__145__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U));
    __Vfunc_R__145__Vfuncout = __Vfunc_R__145__x;
    __VdfgExtracted_h69b8961f__33 = __Vfunc_R__145__Vfuncout;
    __VdfgExtracted_h5e5593d8__1 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__146__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 4U));
                    vlSelf->__Vfunc_R__146__Vfuncout 
                        = vlSelf->__Vfunc_R__146__x;
                }(), (IData)(vlSelf->__Vfunc_R__146__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__147__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__147__Vfuncout = __Vfunc_R__147__x;
    __VdfgExtracted_hf058a02d__32 = __Vfunc_R__147__Vfuncout;
    __Vfunc_R__148__x = (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 8U));
    __Vfunc_R__148__Vfuncout = __Vfunc_R__148__x;
    __VdfgExtracted_hf058a02d__33 = __Vfunc_R__148__Vfuncout;
    __VdfgExtracted_hab4f17e2__37 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__149__x = (0xfU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 8U));
                    vlSelf->__Vfunc_R__149__Vfuncout 
                        = vlSelf->__Vfunc_R__149__x;
                }(), (IData)(vlSelf->__Vfunc_R__149__Vfuncout)) 
                                           << 1U));
    vlSelf->__PVT__d[0U] = 0U;
    vlSelf->__PVT__d[1U] = 0U;
    vlSelf->__PVT__d[2U] = 0U;
    vlSelf->__PVT__d[3U] = 0U;
    vlSelf->__PVT__d[4U] = 0U;
    vlSelf->__PVT__d[4U] = (0x800000U | vlSelf->__PVT__d[4U]);
    vlSelf->__PVT__d[4U] = (0xa0000U | (0xf1ffffU & 
                                        vlSelf->__PVT__d[4U]));
    if ((0x8000U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
        if ((0x4000U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((0x2000U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((0x1000U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x200000U 
                                            | vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[0U] = (0x800000U 
                                            | vlSelf->__PVT__d[0U]);
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x80000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[0U] = ((0xfffe007fU 
                                             & vlSelf->__PVT__d[0U]) 
                                            | (0xffffff80U 
                                               & ((0xf000U 
                                                   & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                      << 4U)) 
                                                  | (0x780U 
                                                     & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                        << 3U)))));
                    if ((8U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                    vlSelf->__PVT__d[4U] 
                                        = (0x800000U 
                                           | vlSelf->__PVT__d[4U]);
                                } else {
                                    vlSelf->__PVT__d[0U] 
                                        = (0x540000U 
                                           | (0xff81ffffU 
                                              & vlSelf->__PVT__d[0U]));
                                }
                            } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                if ((0x80U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                    if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                        if ((0x20U 
                                             & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                            if ((0x10U 
                                                 & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                                if (
                                                    (3U 
                                                     == 
                                                     (0xfU 
                                                      & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                         >> 8U)))) {
                                                    vlSelf->__PVT__d[0U] 
                                                        = 
                                                        (0x2e0000U 
                                                         | (0xffc1ffffU 
                                                            & vlSelf->__PVT__d[0U]));
                                                } else if (
                                                           (0xbU 
                                                            == 
                                                            (0xfU 
                                                             & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                                >> 8U)))) {
                                                    vlSelf->__PVT__d[0U] 
                                                        = 
                                                        (0x2c0000U 
                                                         | (0xffc1ffffU 
                                                            & vlSelf->__PVT__d[0U]));
                                                } else if (
                                                           (1U 
                                                            == 
                                                            (3U 
                                                             & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                                >> 8U)))) {
                                                    vlSelf->__PVT__d[0U] 
                                                        = 
                                                        (0x580000U 
                                                         | (0xff81ffffU 
                                                            & vlSelf->__PVT__d[0U]));
                                                    vlSelf->__PVT__d[0U] 
                                                        = 
                                                        ((0xffffff9fU 
                                                          & vlSelf->__PVT__d[0U]) 
                                                         | (0x60U 
                                                            & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                               >> 5U)));
                                                } else {
                                                    vlSelf->__PVT__d[4U] 
                                                        = 
                                                        (0x800000U 
                                                         | vlSelf->__PVT__d[4U]);
                                                }
                                            } else {
                                                vlSelf->__PVT__d[0U] 
                                                    = 
                                                    (0x560000U 
                                                     | (0xff81ffffU 
                                                        & vlSelf->__PVT__d[0U]));
                                                vlSelf->__PVT__d[0U] 
                                                    = 
                                                    ((0xffffff87U 
                                                      & vlSelf->__PVT__d[0U]) 
                                                     | (0x78U 
                                                        & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                           >> 5U)));
                                            }
                                        } else {
                                            vlSelf->__PVT__d[4U] 
                                                = (0x800000U 
                                                   | vlSelf->__PVT__d[4U]);
                                        }
                                    } else if ((0x20U 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                        if ((0x10U 
                                             & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                            if ((0x100U 
                                                 & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                                vlSelf->__PVT__d[4U] 
                                                    = 
                                                    (0x800000U 
                                                     | vlSelf->__PVT__d[4U]);
                                            }
                                            vlSelf->__PVT__d[0U] 
                                                = (0x6a0000U 
                                                   | (0xff81ffffU 
                                                      & vlSelf->__PVT__d[0U]));
                                            vlSelf->__PVT__d[0U] 
                                                = (
                                                   (0xfffff07fU 
                                                    & vlSelf->__PVT__d[0U]) 
                                                   | (0x780U 
                                                      & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                         >> 1U)));
                                        } else {
                                            if ((0x100U 
                                                 & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                                vlSelf->__PVT__d[4U] 
                                                    = 
                                                    (0x800000U 
                                                     | vlSelf->__PVT__d[4U]);
                                            }
                                            vlSelf->__PVT__d[0U] 
                                                = (0x680000U 
                                                   | (0xff81ffffU 
                                                      & vlSelf->__PVT__d[0U]));
                                        }
                                    } else if ((0x10U 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                        vlSelf->__PVT__d[4U] 
                                            = (0x60000U 
                                               | (0xf1ffffU 
                                                  & vlSelf->__PVT__d[4U]));
                                        vlSelf->__PVT__d[0U] 
                                            = (0x200000U 
                                               | (0xffc1ffffU 
                                                  & vlSelf->__PVT__d[0U]));
                                    } else {
                                        vlSelf->__PVT__d[4U] 
                                            = (0x60000U 
                                               | (0xf1ffffU 
                                                  & vlSelf->__PVT__d[4U]));
                                        vlSelf->__PVT__d[0U] 
                                            = (0x1e0000U 
                                               | (0xffc1ffffU 
                                                  & vlSelf->__PVT__d[0U]));
                                    }
                                } else if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                    if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                        if ((0x10U 
                                             & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                            vlSelf->__PVT__d[4U] 
                                                = (0x800000U 
                                                   | vlSelf->__PVT__d[4U]);
                                        } else {
                                            vlSelf->__PVT__d[0U] 
                                                = (0x520000U 
                                                   | (0xff81ffffU 
                                                      & vlSelf->__PVT__d[0U]));
                                        }
                                    } else if ((0x10U 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                        vlSelf->__PVT__d[4U] 
                                            = (0x60000U 
                                               | (0xf1ffffU 
                                                  & vlSelf->__PVT__d[4U]));
                                        vlSelf->__PVT__d[0U] 
                                            = (0x1c0000U 
                                               | (0xffc1ffffU 
                                                  & vlSelf->__PVT__d[0U]));
                                    } else {
                                        vlSelf->__PVT__d[4U] 
                                            = (0x60000U 
                                               | (0xf1ffffU 
                                                  & vlSelf->__PVT__d[4U]));
                                        vlSelf->__PVT__d[0U] 
                                            = (0x1a0000U 
                                               | (0xffc1ffffU 
                                                  & vlSelf->__PVT__d[0U]));
                                    }
                                } else if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                    if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                        vlSelf->__PVT__d[0U] 
                                            = (0x500000U 
                                               | (0xff81ffffU 
                                                  & vlSelf->__PVT__d[0U]));
                                        vlSelf->__PVT__d[0U] 
                                            = ((0xfffff07fU 
                                                & vlSelf->__PVT__d[0U]) 
                                               | (0x780U 
                                                  & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                     >> 1U)));
                                    } else {
                                        vlSelf->__PVT__d[0U] 
                                            = (0x4e0000U 
                                               | (0xff81ffffU 
                                                  & vlSelf->__PVT__d[0U]));
                                    }
                                } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                    vlSelf->__PVT__d[4U] 
                                        = (0x60000U 
                                           | (0xf1ffffU 
                                              & vlSelf->__PVT__d[4U]));
                                    vlSelf->__PVT__d[0U] 
                                        = (0x240000U 
                                           | (0xffc1ffffU 
                                              & vlSelf->__PVT__d[0U]));
                                    vlSelf->__PVT__d[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__d[0U]) 
                                           | (0x780U 
                                              & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                 >> 1U)));
                                } else {
                                    vlSelf->__PVT__d[4U] 
                                        = (0x60000U 
                                           | (0xf1ffffU 
                                              & vlSelf->__PVT__d[4U]));
                                    vlSelf->__PVT__d[0U] 
                                        = (0x260000U 
                                           | (0xffc1ffffU 
                                              & vlSelf->__PVT__d[0U]));
                                }
                            } else {
                                vlSelf->__PVT__d[4U] 
                                    = (0x60000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                                vlSelf->__PVT__d[0U] 
                                    = (0x220000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->__PVT__d[0U]));
                                vlSelf->__PVT__d[0U] 
                                    = (1U | vlSelf->__PVT__d[0U]);
                            }
                        } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                vlSelf->__PVT__d[4U] 
                                    = (0x60000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                                vlSelf->__PVT__d[0U] 
                                    = (2U | vlSelf->__PVT__d[0U]);
                                vlSelf->__PVT__d[0U] 
                                    = (0x320000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->__PVT__d[0U]));
                                vlSelf->__PVT__d[1U] 
                                    = (0x6000000U | 
                                       (0xf8ffffffU 
                                        & vlSelf->__PVT__d[1U]));
                                vlSelf->__PVT__d[1U] 
                                    = (0x200000U | 
                                       (0xff8fffffU 
                                        & vlSelf->__PVT__d[1U]));
                                vlSelf->__PVT__d[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__d[3U]);
                                vlSelf->__PVT__d[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__d[3U]) 
                                       | ((IData)(__VdfgExtracted_hf058a02d__33) 
                                          << 0x1fU));
                                vlSelf->__PVT__d[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__d[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(__VdfgExtracted_hf058a02d__33) 
                                             >> 1U)));
                                vlSelf->__PVT__d[3U] 
                                    = ((0xffc07fffU 
                                        & vlSelf->__PVT__d[3U]) 
                                       | ((IData)(__VdfgExtracted_hab4f17e2__37) 
                                          << 0xfU));
                                vlSelf->__PVT__d[0U] 
                                    = (1U | vlSelf->__PVT__d[0U]);
                            } else {
                                vlSelf->__PVT__d[4U] 
                                    = (0x60000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                                vlSelf->__PVT__d[0U] 
                                    = (2U | vlSelf->__PVT__d[0U]);
                                vlSelf->__PVT__d[0U] 
                                    = (0x320000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->__PVT__d[0U]));
                                vlSelf->__PVT__d[1U] 
                                    = (0x6000000U | 
                                       (0xf8ffffffU 
                                        & vlSelf->__PVT__d[1U]));
                                vlSelf->__PVT__d[1U] 
                                    = (0xff8fffffU 
                                       & vlSelf->__PVT__d[1U]);
                                vlSelf->__PVT__d[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__d[3U]);
                                vlSelf->__PVT__d[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__d[3U]) 
                                       | ((IData)(__VdfgExtracted_hf058a02d__32) 
                                          << 0x1fU));
                                vlSelf->__PVT__d[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__d[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(__VdfgExtracted_hf058a02d__32) 
                                             >> 1U)));
                                vlSelf->__PVT__d[0U] 
                                    = (1U | vlSelf->__PVT__d[0U]);
                            }
                        } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x60000U | (0xf1ffffU 
                                             & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[0U] = 
                                (4U | vlSelf->__PVT__d[0U]);
                            vlSelf->__PVT__d[0U] = 
                                (0x300000U | (0xffc1ffffU 
                                              & vlSelf->__PVT__d[0U]));
                            vlSelf->__PVT__d[1U] = 
                                (0x8000000U | vlSelf->__PVT__d[1U]);
                            vlSelf->__PVT__d[1U] = 
                                (0x2000000U | (0xfcffffffU 
                                               & vlSelf->__PVT__d[1U]));
                            vlSelf->__PVT__d[1U] = 
                                (0x100000U | (0xff8fffffU 
                                              & vlSelf->__PVT__d[1U]));
                            vlSelf->__PVT__d[3U] = 
                                (0x1000000U | vlSelf->__PVT__d[3U]);
                            vlSelf->__PVT__d[3U] = 
                                ((0x7fffffffU & vlSelf->__PVT__d[3U]) 
                                 | ((IData)(__VdfgExtracted_h69b8961f__33) 
                                    << 0x1fU));
                            vlSelf->__PVT__d[4U] = 
                                ((0xffffe0U & vlSelf->__PVT__d[4U]) 
                                 | (0xffffffU & ((IData)(__VdfgExtracted_h69b8961f__33) 
                                                 >> 1U)));
                            vlSelf->__PVT__d[3U] = 
                                ((0xffc07fffU & vlSelf->__PVT__d[3U]) 
                                 | ((IData)(__VdfgExtracted_h5e5593d8__1) 
                                    << 0xfU));
                            vlSelf->__PVT__d[0U] = 
                                (1U | vlSelf->__PVT__d[0U]);
                        } else {
                            vlSelf->__PVT__d[4U] = 
                                (0x60000U | (0xf1ffffU 
                                             & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[0U] = 
                                (4U | vlSelf->__PVT__d[0U]);
                            vlSelf->__PVT__d[0U] = 
                                (0x300000U | (0xffc1ffffU 
                                              & vlSelf->__PVT__d[0U]));
                            vlSelf->__PVT__d[1U] = 
                                (0x8000000U | vlSelf->__PVT__d[1U]);
                            vlSelf->__PVT__d[1U] = 
                                (0x2000000U | (0xfcffffffU 
                                               & vlSelf->__PVT__d[1U]));
                            vlSelf->__PVT__d[1U] = 
                                (0xff8fffffU & vlSelf->__PVT__d[1U]);
                            vlSelf->__PVT__d[3U] = 
                                (0x1000000U | vlSelf->__PVT__d[3U]);
                            vlSelf->__PVT__d[3U] = 
                                ((0x7fffffffU & vlSelf->__PVT__d[3U]) 
                                 | ((IData)(__VdfgExtracted_h69b8961f__32) 
                                    << 0x1fU));
                            vlSelf->__PVT__d[4U] = 
                                ((0xffffe0U & vlSelf->__PVT__d[4U]) 
                                 | (0xffffffU & ((IData)(__VdfgExtracted_h69b8961f__32) 
                                                 >> 1U)));
                            vlSelf->__PVT__d[0U] = 
                                (1U | vlSelf->__PVT__d[0U]);
                        }
                    } else if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                vlSelf->__PVT__d[4U] 
                                    = (0x60000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                                vlSelf->__PVT__d[0U] 
                                    = (2U | vlSelf->__PVT__d[0U]);
                                vlSelf->__PVT__d[0U] 
                                    = (0x320000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->__PVT__d[0U]));
                                vlSelf->__PVT__d[1U] 
                                    = (0x6000000U | 
                                       (0xf8ffffffU 
                                        & vlSelf->__PVT__d[1U]));
                                vlSelf->__PVT__d[1U] 
                                    = (0x400000U | 
                                       (0xff8fffffU 
                                        & vlSelf->__PVT__d[1U]));
                                vlSelf->__PVT__d[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__d[3U]);
                                vlSelf->__PVT__d[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__d[3U]) 
                                       | ((IData)(__VdfgExtracted_hf058a02d__31) 
                                          << 0x1fU));
                                vlSelf->__PVT__d[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__d[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(__VdfgExtracted_hf058a02d__31) 
                                             >> 1U)));
                                vlSelf->__PVT__d[3U] 
                                    = (0x400000U | 
                                       vlSelf->__PVT__d[3U]);
                                vlSelf->__PVT__d[0U] 
                                    = (1U | vlSelf->__PVT__d[0U]);
                            } else {
                                vlSelf->__PVT__d[4U] 
                                    = (0x60000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                                vlSelf->__PVT__d[0U] 
                                    = (4U | vlSelf->__PVT__d[0U]);
                                vlSelf->__PVT__d[0U] 
                                    = (0x300000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->__PVT__d[0U]));
                                vlSelf->__PVT__d[1U] 
                                    = (0x8000000U | 
                                       vlSelf->__PVT__d[1U]);
                                vlSelf->__PVT__d[1U] 
                                    = (0x2000000U | 
                                       (0xfcffffffU 
                                        & vlSelf->__PVT__d[1U]));
                                vlSelf->__PVT__d[1U] 
                                    = (0x400000U | 
                                       (0xff8fffffU 
                                        & vlSelf->__PVT__d[1U]));
                                vlSelf->__PVT__d[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__d[3U]);
                                vlSelf->__PVT__d[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__d[3U]) 
                                       | ((IData)(__VdfgExtracted_h69b8961f__31) 
                                          << 0x1fU));
                                vlSelf->__PVT__d[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__d[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(__VdfgExtracted_h69b8961f__31) 
                                             >> 1U)));
                                vlSelf->__PVT__d[3U] 
                                    = (0x400000U | 
                                       vlSelf->__PVT__d[3U]);
                                vlSelf->__PVT__d[0U] 
                                    = (1U | vlSelf->__PVT__d[0U]);
                            }
                        } else {
                            vlSelf->__PVT__d[0U] = 
                                ((0xff81ffffU & vlSelf->__PVT__d[0U]) 
                                 | (((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                      ? 0x26U : 0x25U) 
                                    << 0x11U));
                        }
                    } else {
                        vlSelf->__PVT__d[0U] = ((0xff81ffffU 
                                                 & vlSelf->__PVT__d[0U]) 
                                                | (((2U 
                                                     & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                                      ? 0x24U
                                                      : 0x23U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                                      ? 0x22U
                                                      : 0x21U)) 
                                                   << 0x11U));
                    }
                    if ((0x800000U & vlSelf->__PVT__d[4U])) {
                        vlSelf->__PVT__d[0U] = (0xff3fffffU 
                                                & vlSelf->__PVT__d[0U]);
                        vlSelf->__PVT__d[4U] = (0xdfffffU 
                                                & vlSelf->__PVT__d[4U]);
                    }
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[3U] = (0x80U | 
                                            vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[1U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[1U]) 
                                            | ((IData)(
                                                       (0x1a00000000ULL 
                                                        | __VdfgExtracted_hf1510147__2)) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[2U] = (((IData)(
                                                     (0x1a00000000ULL 
                                                      | __VdfgExtracted_hf1510147__2)) 
                                             >> 1U) 
                                            | ((IData)(
                                                       ((0x1a00000000ULL 
                                                         | __VdfgExtracted_hf1510147__2) 
                                                        >> 0x20U)) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[3U] = ((0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(
                                                       ((0x1a00000000ULL 
                                                         | __VdfgExtracted_hf1510147__2) 
                                                        >> 0x20U)) 
                                               >> 1U));
                    vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hab4f17e2__36) 
                                               << 0xfU));
                }
            } else if ((0x1000U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x60000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[1U] = (0x8000000U 
                                        | vlSelf->__PVT__d[1U]);
                vlSelf->__PVT__d[1U] = (0x2000000U 
                                        | (0xfcffffffU 
                                           & vlSelf->__PVT__d[1U]));
                vlSelf->__PVT__d[1U] = (0x700000U | 
                                        vlSelf->__PVT__d[1U]);
                vlSelf->__PVT__d[4U] = (0x100000U | 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[2U] = ((IData)(4U) 
                                        + ((0xfffffffcU 
                                            & vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_pc) 
                                           + (0x3fcU 
                                              & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                 << 2U))));
                vlSelf->__PVT__d[3U] = ((0xffff80ffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hab4f17e2__35) 
                                           << 8U));
            } else if ((0x800U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((0x400U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((0x200U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((0x100U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0xb6000U | (0xf00fffU 
                                             & vlSelf->__PVT__d[4U]));
                        } else {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0xb7000U | (0xf00fffU 
                                             & vlSelf->__PVT__d[4U]));
                        }
                    } else if ((0x100U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xb5000U 
                                                | (0xf00fffU 
                                                   & vlSelf->__PVT__d[4U]));
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xb4000U 
                                                | (0xf00fffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x20000000U 
                                                | vlSelf->__PVT__d[1U]);
                    }
                } else if ((0x200U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((0x100U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[3U] = (0x80U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = (0xaU 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[3U] = (0x1000000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = (0x7fffffffU 
                                                & vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[4U] = (0xffffe0U 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__d[1U]) 
                                                | ((IData)(__VdfgExtracted_h926d5c33__3) 
                                                   << 0x1fU));
                        vlSelf->__PVT__d[2U] = (((IData)(__VdfgExtracted_h926d5c33__3) 
                                                 >> 1U) 
                                                | ((IData)(
                                                           (__VdfgExtracted_h926d5c33__3 
                                                            >> 0x20U)) 
                                                   << 0x1fU));
                        vlSelf->__PVT__d[3U] = (0x8000U 
                                                | (0xffc07fffU 
                                                   & vlSelf->__PVT__d[3U]));
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[3U] = (0x80U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = (0xbU 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[3U] = (0x1000000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = (0x7fffffffU 
                                                & vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[4U] = (0xffffe0U 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__d[1U]) 
                                                | ((IData)(__VdfgExtracted_h926d5c33__2) 
                                                   << 0x1fU));
                        vlSelf->__PVT__d[2U] = (((IData)(__VdfgExtracted_h926d5c33__2) 
                                                 >> 1U) 
                                                | ((IData)(
                                                           (__VdfgExtracted_h926d5c33__2 
                                                            >> 0x20U)) 
                                                   << 0x1fU));
                        vlSelf->__PVT__d[3U] = (0x8000U 
                                                | (0xffc07fffU 
                                                   & vlSelf->__PVT__d[3U]));
                    }
                } else if ((0x100U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[3U] = (0x80U | 
                                            vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = (9U | (0xffffffc0U 
                                                  & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[3U] = (0x1000000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = (0x7fffffffU 
                                            & vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[4U] = (0xffffe0U 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[1U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[1U]) 
                                            | ((IData)(__VdfgExtracted_h926d5c33__1) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[2U] = (((IData)(__VdfgExtracted_h926d5c33__1) 
                                             >> 1U) 
                                            | ((IData)(
                                                       (__VdfgExtracted_h926d5c33__1 
                                                        >> 0x20U)) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[3U] = (0x8000U 
                                            | (0xffc07fffU 
                                               & vlSelf->__PVT__d[3U]));
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0xf1ffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = (0x4aU | 
                                            (0xffffff80U 
                                             & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[3U] = (0x1000000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = (0x7fffffffU 
                                            & vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[4U] = (0xffffe0U 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[1U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[1U]) 
                                            | ((IData)(__VdfgExtracted_h926d5c33__0) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[2U] = (((IData)(__VdfgExtracted_h926d5c33__0) 
                                             >> 1U) 
                                            | ((IData)(
                                                       (__VdfgExtracted_h926d5c33__0 
                                                        >> 0x20U)) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[1U] = (0x20000000U 
                                            | vlSelf->__PVT__d[1U]);
                }
            } else if ((0x400U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((0x200U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((0x100U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[3U] = (0x80U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = (0xdU 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[1U] = (0x80000000U 
                                                | vlSelf->__PVT__d[1U]);
                        vlSelf->__PVT__d[2U] = ((IData)(4U) 
                                                + (
                                                   (0xfffffffcU 
                                                    & vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_pc) 
                                                   + 
                                                   (0x3fcU 
                                                    & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                       << 2U))));
                        vlSelf->__PVT__d[3U] = (0x8000U 
                                                | (0xffc07fffU 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[4U] = (0x100000U 
                                                | vlSelf->__PVT__d[4U]);
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x60000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x8000000U 
                                                | vlSelf->__PVT__d[1U]);
                        vlSelf->__PVT__d[1U] = ((0xfc0fffffU 
                                                 & vlSelf->__PVT__d[1U]) 
                                                | (0xfff00000U 
                                                   & (0xd00000U 
                                                      | (0x3000000U 
                                                         & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                            << 0x10U)))));
                        vlSelf->__PVT__d[3U] = (0x100U 
                                                | (0xffff80ffU 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[2U] = ((0U 
                                                 == 
                                                 (3U 
                                                  & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                     >> 8U)))
                                                 ? 
                                                (0xffU 
                                                 & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                                 : 
                                                ((1U 
                                                  == 
                                                  (3U 
                                                   & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                      >> 8U)))
                                                  ? 
                                                 (0x1feU 
                                                  & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                     << 1U))
                                                  : 
                                                 (0x3fcU 
                                                  & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                     << 2U))));
                    }
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x60000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[1U] = (0x8000000U 
                                            | vlSelf->__PVT__d[1U]);
                    vlSelf->__PVT__d[1U] = ((0xfc0fffffU 
                                             & vlSelf->__PVT__d[1U]) 
                                            | (0xfff00000U 
                                               & (0xd00000U 
                                                  | (0x3000000U 
                                                     & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                        << 0x10U)))));
                    vlSelf->__PVT__d[3U] = (0x100U 
                                            | (0xffff80ffU 
                                               & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[2U] = ((0U == 
                                             (3U & 
                                              ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                               >> 8U)))
                                             ? (0xffU 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                             : ((1U 
                                                 == 
                                                 (3U 
                                                  & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                     >> 8U)))
                                                 ? 
                                                (0x1feU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    << 1U))
                                                 : 
                                                (0x3fcU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    << 2U))));
                }
            } else if ((0x200U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((0x100U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0xa0000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[4U] = (0x800U 
                                            | vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x2c0U 
                                            | (0xfffc3fU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[0U] = ((0xffffffU 
                                             & vlSelf->__PVT__d[0U]) 
                                            | ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                               << 0x18U));
                    vlSelf->__PVT__d[1U] = (1U | (0xfffffffeU 
                                                  & vlSelf->__PVT__d[1U]));
                    vlSelf->__PVT__d[4U] = (0x100000U 
                                            | vlSelf->__PVT__d[4U]);
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x60000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[1U] = ((0xf8ffffffU 
                                             & vlSelf->__PVT__d[1U]) 
                                            | (0xff000000U 
                                               & (0x4000000U 
                                                  | (0x3000000U 
                                                     & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                        << 0x10U)))));
                    vlSelf->__PVT__d[1U] = (0x500000U 
                                            | (0xff8fffffU 
                                               & vlSelf->__PVT__d[1U]));
                    vlSelf->__PVT__d[3U] = (0x400000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[1U] = (0x10000U 
                                            | vlSelf->__PVT__d[1U]);
                    vlSelf->__PVT__d[2U] = ((0U == 
                                             (3U & 
                                              ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                               >> 8U)))
                                             ? (0xffU 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                             : ((1U 
                                                 == 
                                                 (3U 
                                                  & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                     >> 8U)))
                                                 ? 
                                                (0x1feU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    << 1U))
                                                 : 
                                                (0x3fcU 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    << 2U))));
                }
            } else {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x60000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[1U] = ((0xf8ffffffU 
                                         & vlSelf->__PVT__d[1U]) 
                                        | (0xff000000U 
                                           & (0x4000000U 
                                              | (0x3000000U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    << 0x10U)))));
                vlSelf->__PVT__d[1U] = (0x500000U | 
                                        (0xff8fffffU 
                                         & vlSelf->__PVT__d[1U]));
                vlSelf->__PVT__d[3U] = (0x400000U | 
                                        vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[1U] = (0x10000U | 
                                        vlSelf->__PVT__d[1U]);
                vlSelf->__PVT__d[2U] = ((0U == (3U 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U)))
                                         ? (0xffU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                         : ((1U == 
                                             (3U & 
                                              ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                               >> 8U)))
                                             ? (0x1feU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   << 1U))
                                             : (0x3fcU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   << 2U))));
            }
        } else if ((0x2000U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((0x1000U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x40000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[4U] = (0xc80U | (0xfff03fU 
                                                  & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[4U] = (0x100000U | 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x20U | vlSelf->__PVT__d[4U]);
                VL_ASSIGNSEL_WI(152,32,0x40U, vlSelf->__PVT__d, 
                                ((IData)(4U) + (vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_pc 
                                                + VL_SHIFTL_III(32,32,32, 
                                                                ([&]() {
                                        vlSelf->__Vfunc_sx12__10__x 
                                            = (0xfffU 
                                               & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir));
                                        vlSelf->__Vfunc_sx12__10__Vfuncout 
                                            = (((- (IData)(
                                                           (1U 
                                                            & ((IData)(vlSelf->__Vfunc_sx12__10__x) 
                                                               >> 0xbU)))) 
                                                << 0xcU) 
                                               | (IData)(vlSelf->__Vfunc_sx12__10__x));
                                    }(), vlSelf->__Vfunc_sx12__10__Vfuncout), 1U))));
            } else {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x40000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[4U] = (0xc40U | (0xfff03fU 
                                                  & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[4U] = (0x100000U | 
                                        vlSelf->__PVT__d[4U]);
                VL_ASSIGNSEL_WI(152,32,0x40U, vlSelf->__PVT__d, 
                                ((IData)(4U) + (vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_pc 
                                                + VL_SHIFTL_III(32,32,32, 
                                                                ([&]() {
                                        vlSelf->__Vfunc_sx12__11__x 
                                            = (0xfffU 
                                               & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir));
                                        vlSelf->__Vfunc_sx12__11__Vfuncout 
                                            = (((- (IData)(
                                                           (1U 
                                                            & ((IData)(vlSelf->__Vfunc_sx12__11__x) 
                                                               >> 0xbU)))) 
                                                << 0xcU) 
                                               | (IData)(vlSelf->__Vfunc_sx12__11__x));
                                    }(), vlSelf->__Vfunc_sx12__11__Vfuncout), 1U))));
            }
        } else if ((0x1000U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            vlSelf->__PVT__d[4U] = (0x7fffffU & vlSelf->__PVT__d[4U]);
            vlSelf->__PVT__d[4U] = (0x60000U | (0xf1ffffU 
                                                & vlSelf->__PVT__d[4U]));
            vlSelf->__PVT__d[1U] = (0x8000000U | vlSelf->__PVT__d[1U]);
            vlSelf->__PVT__d[1U] = (0x1f00000U | (0xfc0fffffU 
                                                  & vlSelf->__PVT__d[1U]));
            vlSelf->__PVT__d[4U] = (0x100000U | vlSelf->__PVT__d[4U]);
            vlSelf->__PVT__d[2U] = ((IData)(4U) + (vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_pc 
                                                   + 
                                                   (0x1feU 
                                                    & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                       << 1U))));
            vlSelf->__PVT__d[3U] = ((0xffff80ffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_hab4f17e2__34) 
                                       << 8U));
        } else if ((0x800U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((0x400U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((0x200U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((0x100U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x40000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[4U] = (0xd00U 
                                                | (0xfff03fU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x40000000U 
                                                | vlSelf->__PVT__d[1U]);
                        vlSelf->__PVT__d[4U] = (0x100000U 
                                                | vlSelf->__PVT__d[4U]);
                        VL_ASSIGNSEL_WI(152,32,0x40U, vlSelf->__PVT__d, 
                                        ((IData)(4U) 
                                         + (vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_pc 
                                            + VL_SHIFTL_III(32,32,32, 
                                                            ([&]() {
                                                vlSelf->__Vfunc_sx8__12__x 
                                                    = 
                                                    (0xffU 
                                                     & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir));
                                                vlSelf->__Vfunc_sx8__12__Vfuncout 
                                                    = 
                                                    (((- (IData)(
                                                                 (1U 
                                                                  & ((IData)(vlSelf->__Vfunc_sx8__12__x) 
                                                                     >> 7U)))) 
                                                      << 8U) 
                                                     | (IData)(vlSelf->__Vfunc_sx8__12__x));
                                            }(), vlSelf->__Vfunc_sx8__12__Vfuncout), 1U))));
                    }
                } else if ((0x100U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x40000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[4U] = (0xcc0U 
                                            | (0xfff03fU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[1U] = (0x40000000U 
                                            | vlSelf->__PVT__d[1U]);
                    vlSelf->__PVT__d[4U] = (0x100000U 
                                            | vlSelf->__PVT__d[4U]);
                    VL_ASSIGNSEL_WI(152,32,0x40U, vlSelf->__PVT__d, 
                                    ((IData)(4U) + 
                                     (vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_pc 
                                      + VL_SHIFTL_III(32,32,32, 
                                                      ([&]() {
                                            vlSelf->__Vfunc_sx8__13__x 
                                                = (0xffU 
                                                   & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir));
                                            vlSelf->__Vfunc_sx8__13__Vfuncout 
                                                = (
                                                   ((- (IData)(
                                                               (1U 
                                                                & ((IData)(vlSelf->__Vfunc_sx8__13__x) 
                                                                   >> 7U)))) 
                                                    << 8U) 
                                                   | (IData)(vlSelf->__Vfunc_sx8__13__x));
                                        }(), vlSelf->__Vfunc_sx8__13__Vfuncout), 1U))));
                }
            } else if ((0x200U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((0x100U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x40000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[4U] = (0x800U 
                                            | vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x100U 
                                            | (0xfffc3fU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[1U] = (0x40000000U 
                                            | vlSelf->__PVT__d[1U]);
                    vlSelf->__PVT__d[4U] = (0x100000U 
                                            | vlSelf->__PVT__d[4U]);
                    VL_ASSIGNSEL_WI(152,32,0x40U, vlSelf->__PVT__d, 
                                    ((IData)(4U) + 
                                     (vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_pc 
                                      + VL_SHIFTL_III(32,32,32, 
                                                      ([&]() {
                                            vlSelf->__Vfunc_sx8__14__x 
                                                = (0xffU 
                                                   & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir));
                                            vlSelf->__Vfunc_sx8__14__Vfuncout 
                                                = (
                                                   ((- (IData)(
                                                               (1U 
                                                                & ((IData)(vlSelf->__Vfunc_sx8__14__x) 
                                                                   >> 7U)))) 
                                                    << 8U) 
                                                   | (IData)(vlSelf->__Vfunc_sx8__14__x));
                                        }(), vlSelf->__Vfunc_sx8__14__Vfuncout), 1U))));
                }
            } else if ((0x100U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x40000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[4U] = (0x800U | vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0xc0U | (0xfffc3fU 
                                                 & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[1U] = (0x40000000U 
                                        | vlSelf->__PVT__d[1U]);
                vlSelf->__PVT__d[4U] = (0x100000U | 
                                        vlSelf->__PVT__d[4U]);
                VL_ASSIGNSEL_WI(152,32,0x40U, vlSelf->__PVT__d, 
                                ((IData)(4U) + (vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_pc 
                                                + VL_SHIFTL_III(32,32,32, 
                                                                ([&]() {
                                        vlSelf->__Vfunc_sx8__15__x 
                                            = (0xffU 
                                               & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir));
                                        vlSelf->__Vfunc_sx8__15__Vfuncout 
                                            = (((- (IData)(
                                                           (1U 
                                                            & ((IData)(vlSelf->__Vfunc_sx8__15__x) 
                                                               >> 7U)))) 
                                                << 8U) 
                                               | (IData)(vlSelf->__Vfunc_sx8__15__x));
                                    }(), vlSelf->__Vfunc_sx8__15__Vfuncout), 1U))));
            } else {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0xf1ffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x42U | (0xffffff80U 
                                                 & vlSelf->__PVT__d[3U]));
                vlSelf->__PVT__d[3U] = (0x1000000U 
                                        | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = (0x7fffffffU 
                                        & vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[4U] = (0xffffe0U & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[1U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__d[1U]) 
                                        | ((IData)(__VdfgExtracted_hf1510147__1) 
                                           << 0x1fU));
                vlSelf->__PVT__d[2U] = (((IData)(__VdfgExtracted_hf1510147__1) 
                                         >> 1U) | ((IData)(
                                                           (__VdfgExtracted_hf1510147__1 
                                                            >> 0x20U)) 
                                                   << 0x1fU));
                vlSelf->__PVT__d[1U] = (0x20000000U 
                                        | vlSelf->__PVT__d[1U]);
            }
        } else if ((0x400U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                          >> 9U)))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x60000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[1U] = (0x8000000U 
                                        | vlSelf->__PVT__d[1U]);
                vlSelf->__PVT__d[1U] = ((0xfc7fffffU 
                                         & vlSelf->__PVT__d[1U]) 
                                        | (0xff800000U 
                                           & (0x800000U 
                                              | (((0x100U 
                                                   & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                                   ? 1U
                                                   : 0U) 
                                                 << 0x18U))));
                vlSelf->__PVT__d[1U] = (0x300000U | 
                                        (0xff8fffffU 
                                         & vlSelf->__PVT__d[1U]));
                vlSelf->__PVT__d[3U] = (0x1000000U 
                                        | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_h69b8961f__30) 
                                           << 0x1fU));
                vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__d[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(__VdfgExtracted_h69b8961f__30) 
                                              >> 1U)));
                vlSelf->__PVT__d[2U] = ((0x100U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                         ? (0x1eU & 
                                            ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                             << 1U))
                                         : (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)));
                vlSelf->__PVT__d[3U] = (0x100U | (0xffff80ffU 
                                                  & vlSelf->__PVT__d[3U]));
            }
        } else if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                             >> 9U)))) {
            vlSelf->__PVT__d[4U] = (0x7fffffU & vlSelf->__PVT__d[4U]);
            vlSelf->__PVT__d[4U] = (0x60000U | (0xf1ffffU 
                                                & vlSelf->__PVT__d[4U]));
            vlSelf->__PVT__d[1U] = ((0xf8ffffffU & 
                                     vlSelf->__PVT__d[1U]) 
                                    | (0xff000000U 
                                       & (0x4000000U 
                                          | (((0x100U 
                                               & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                               ? 1U
                                               : 0U) 
                                             << 0x18U))));
            vlSelf->__PVT__d[1U] = (0x300000U | (0xff8fffffU 
                                                 & vlSelf->__PVT__d[1U]));
            vlSelf->__PVT__d[3U] = (0x1000000U | vlSelf->__PVT__d[3U]);
            vlSelf->__PVT__d[3U] = ((0x7fffffffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_h69b8961f__29) 
                                       << 0x1fU));
            vlSelf->__PVT__d[4U] = ((0xffffe0U & vlSelf->__PVT__d[4U]) 
                                    | (0xffffffU & 
                                       ((IData)(__VdfgExtracted_h69b8961f__29) 
                                        >> 1U)));
            vlSelf->__PVT__d[3U] = (0x400000U | vlSelf->__PVT__d[3U]);
            vlSelf->__PVT__d[1U] = (0x10000U | vlSelf->__PVT__d[1U]);
            vlSelf->__PVT__d[2U] = ((0x100U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                     ? (0x1eU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                 << 1U))
                                     : (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)));
        }
    } else if ((0x4000U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
        if ((0x2000U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((0x1000U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[3U] = (0x80U | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = (1U | (0xffffffc0U 
                                              & vlSelf->__PVT__d[3U]));
                vlSelf->__PVT__d[3U] = (0x1000000U 
                                        | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hf058a02d__30) 
                                           << 0x1fU));
                vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__d[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(__VdfgExtracted_hf058a02d__30) 
                                              >> 1U)));
                vlSelf->__PVT__d[1U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__d[1U]) 
                                        | ((IData)(__VdfgExtracted_hf1510147__0) 
                                           << 0x1fU));
                vlSelf->__PVT__d[2U] = (((IData)(__VdfgExtracted_hf1510147__0) 
                                         >> 1U) | ((IData)(
                                                           (__VdfgExtracted_hf1510147__0 
                                                            >> 0x20U)) 
                                                   << 0x1fU));
                vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hab4f17e2__33) 
                                           << 0xfU));
            } else if ((8U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0x20000U | (0xf1ffffU 
                                             & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[3U] = 
                                (0x80U | vlSelf->__PVT__d[3U]);
                            vlSelf->__PVT__d[3U] = 
                                (0xfU | (0xffffffc0U 
                                         & vlSelf->__PVT__d[3U]));
                            vlSelf->__PVT__d[3U] = 
                                (0x800000U | vlSelf->__PVT__d[3U]);
                            vlSelf->__PVT__d[3U] = 
                                ((0x81ffffffU & vlSelf->__PVT__d[3U]) 
                                 | ((IData)(__VdfgExtracted_h69b8961f__28) 
                                    << 0x19U));
                            vlSelf->__PVT__d[3U] = 
                                ((0xffc07fffU & vlSelf->__PVT__d[3U]) 
                                 | ((IData)(__VdfgExtracted_hab4f17e2__32) 
                                    << 0xfU));
                        } else {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0x20000U | (0xf1ffffU 
                                             & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[3U] = 
                                (0x80U | vlSelf->__PVT__d[3U]);
                            vlSelf->__PVT__d[3U] = 
                                (0xeU | (0xffffffc0U 
                                         & vlSelf->__PVT__d[3U]));
                            vlSelf->__PVT__d[3U] = 
                                (0x800000U | vlSelf->__PVT__d[3U]);
                            vlSelf->__PVT__d[3U] = 
                                ((0x81ffffffU & vlSelf->__PVT__d[3U]) 
                                 | ((IData)(__VdfgExtracted_h69b8961f__27) 
                                    << 0x19U));
                            vlSelf->__PVT__d[3U] = 
                                ((0xffc07fffU & vlSelf->__PVT__d[3U]) 
                                 | ((IData)(__VdfgExtracted_hab4f17e2__31) 
                                    << 0xfU));
                        }
                    } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[3U] = (0x80U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = (0x11U 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[3U] = (0x800000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_h69b8961f__26) 
                                                   << 0x19U));
                        vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hab4f17e2__30) 
                                                   << 0xfU));
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[3U] = (0x80U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = (0x10U 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[3U] = (0x800000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_h69b8961f__25) 
                                                   << 0x19U));
                        vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hab4f17e2__29) 
                                                   << 0xfU));
                    }
                } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[3U] = (0x80U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = (7U 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[3U] = (0x800000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_h69b8961f__24) 
                                                   << 0x19U));
                        vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hab4f17e2__28) 
                                                   << 0xfU));
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[3U] = (0x80U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = (8U 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[3U] = (0x800000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_h69b8961f__23) 
                                                   << 0x19U));
                        vlSelf->__PVT__d[1U] = (0x60000000U 
                                                | vlSelf->__PVT__d[1U]);
                        vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hab4f17e2__27) 
                                                   << 0xfU));
                    }
                } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[3U] = (0x80U | 
                                            vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = (0x13U | 
                                            (0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[3U] = (0x800000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_h69b8961f__22) 
                                               << 0x19U));
                    vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hab4f17e2__26) 
                                               << 0xfU));
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[3U] = (0x80U | 
                                            vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = (0x12U | 
                                            (0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[3U] = (0x800000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_h69b8961f__21) 
                                               << 0x19U));
                    vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hab4f17e2__25) 
                                               << 0xfU));
                }
            } else if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[3U] = (0x80U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = (0xcU 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[3U] = (0x800000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_h69b8961f__20) 
                                                   << 0x19U));
                        vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hab4f17e2__24) 
                                                   << 0xfU));
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x60000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x8000000U 
                                                | vlSelf->__PVT__d[1U]);
                        vlSelf->__PVT__d[1U] = ((0xfc0fffffU 
                                                 & vlSelf->__PVT__d[1U]) 
                                                | (0xfff00000U 
                                                   & (0x900000U 
                                                      | (0x3000000U 
                                                         & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                            << 0x18U)))));
                        vlSelf->__PVT__d[3U] = (0x1000000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_h69b8961f__19) 
                                                   << 0x1fU));
                        vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__d[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(__VdfgExtracted_h69b8961f__19) 
                                                      >> 1U)));
                        vlSelf->__PVT__d[3U] = ((0xffc000ffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | (0xffffff00U 
                                                   & (((IData)(__VdfgExtracted_h5e5593d8__0) 
                                                       << 0xfU) 
                                                      | ((IData)(__VdfgExtracted_hab4f17e2__23) 
                                                         << 8U))));
                    }
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x60000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[1U] = (0x8000000U 
                                            | vlSelf->__PVT__d[1U]);
                    vlSelf->__PVT__d[1U] = ((0xfc0fffffU 
                                             & vlSelf->__PVT__d[1U]) 
                                            | (0xfff00000U 
                                               & (0x900000U 
                                                  | (0x3000000U 
                                                     & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                        << 0x18U)))));
                    vlSelf->__PVT__d[3U] = (0x1000000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_h69b8961f__19) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__d[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(__VdfgExtracted_h69b8961f__19) 
                                                  >> 1U)));
                    vlSelf->__PVT__d[3U] = ((0xffc000ffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | (0xffffff00U 
                                               & (((IData)(__VdfgExtracted_h5e5593d8__0) 
                                                   << 0xfU) 
                                                  | ((IData)(__VdfgExtracted_hab4f17e2__23) 
                                                     << 8U))));
                }
            } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0xf1ffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = (0x41U | 
                                            (0xffffff80U 
                                             & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[3U] = (0x800000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_h69b8961f__18) 
                                               << 0x19U));
                    vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hab4f17e2__22) 
                                               << 0xfU));
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x60000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[1U] = (0x8000000U 
                                            | vlSelf->__PVT__d[1U]);
                    vlSelf->__PVT__d[1U] = ((0xfc0fffffU 
                                             & vlSelf->__PVT__d[1U]) 
                                            | (0xfff00000U 
                                               & (0x800000U 
                                                  | (0x3000000U 
                                                     & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                        << 0x18U)))));
                    vlSelf->__PVT__d[3U] = (0x1000000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_h69b8961f__17) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__d[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(__VdfgExtracted_h69b8961f__17) 
                                                  >> 1U)));
                    vlSelf->__PVT__d[3U] = ((0xffff80ffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hab4f17e2__21) 
                                               << 8U));
                }
            } else {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x60000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[1U] = (0x8000000U 
                                        | vlSelf->__PVT__d[1U]);
                vlSelf->__PVT__d[1U] = ((0xfc0fffffU 
                                         & vlSelf->__PVT__d[1U]) 
                                        | (0xfff00000U 
                                           & (0x800000U 
                                              | (0x3000000U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    << 0x18U)))));
                vlSelf->__PVT__d[3U] = (0x1000000U 
                                        | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_h69b8961f__17) 
                                           << 0x1fU));
                vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__d[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(__VdfgExtracted_h69b8961f__17) 
                                              >> 1U)));
                vlSelf->__PVT__d[3U] = ((0xffff80ffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hab4f17e2__21) 
                                           << 8U));
            }
        } else if ((0x1000U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            vlSelf->__PVT__d[4U] = (0x7fffffU & vlSelf->__PVT__d[4U]);
            vlSelf->__PVT__d[4U] = (0x60000U | (0xf1ffffU 
                                                & vlSelf->__PVT__d[4U]));
            vlSelf->__PVT__d[1U] = (0x8000000U | vlSelf->__PVT__d[1U]);
            vlSelf->__PVT__d[1U] = (0x2000000U | (0xfcffffffU 
                                                  & vlSelf->__PVT__d[1U]));
            vlSelf->__PVT__d[1U] = (0x300000U | (0xff8fffffU 
                                                 & vlSelf->__PVT__d[1U]));
            vlSelf->__PVT__d[3U] = (0x1000000U | vlSelf->__PVT__d[3U]);
            vlSelf->__PVT__d[3U] = ((0x7fffffffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_h69b8961f__16) 
                                       << 0x1fU));
            vlSelf->__PVT__d[4U] = ((0xffffe0U & vlSelf->__PVT__d[4U]) 
                                    | (0xffffffU & 
                                       ((IData)(__VdfgExtracted_h69b8961f__16) 
                                        >> 1U)));
            vlSelf->__PVT__d[2U] = (0x3cU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                             << 2U));
            vlSelf->__PVT__d[3U] = ((0xffff80ffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_hab4f17e2__20) 
                                       << 8U));
        } else if ((8U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xb1000U 
                                                | (0xf00fffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x20U 
                                                | vlSelf->__PVT__d[1U]);
                    } else {
                        vlSelf->__PVT__d[4U] = (0xa0000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[4U] = (0x400000U 
                                                | vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = (0x800U 
                                                | vlSelf->__PVT__d[1U]);
                        vlSelf->__PVT__d[3U] = (0x1000000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hf058a02d__29) 
                                                   << 0x1fU));
                        vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__d[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(__VdfgExtracted_hf058a02d__29) 
                                                      >> 1U)));
                        if ((0x80U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[1U] = 
                                (0xf000U | (0xffff07ffU 
                                            & vlSelf->__PVT__d[1U]));
                            vlSelf->__PVT__d[3U] = 
                                (0x80U | vlSelf->__PVT__d[3U]);
                            vlSelf->__PVT__d[3U] = 
                                (0xdU | (0xffffffc0U 
                                         & vlSelf->__PVT__d[3U]));
                            vlSelf->__PVT__d[3U] = 
                                ((0x807fffffU & vlSelf->__PVT__d[3U]) 
                                 | ((IData)(__VdfgExtracted_hab530a83__0) 
                                    << 0x17U));
                            vlSelf->__PVT__d[3U] = 
                                (0x8000U | vlSelf->__PVT__d[3U]);
                            vlSelf->__Vfunc_RB__18__x 
                                = (7U & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                         >> 4U));
                            vlSelf->__Vfunc_RB__18__Vfuncout 
                                = (0x20U | (IData)(vlSelf->__Vfunc_RB__18__x));
                            vlSelf->__PVT__d[3U] = 
                                ((0xffc0ffffU & vlSelf->__PVT__d[3U]) 
                                 | ((IData)(vlSelf->__Vfunc_RB__18__Vfuncout) 
                                    << 0x10U));
                        } else if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                             >> 7U)))) {
                            if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                              >> 5U)))) {
                                    if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                  >> 4U)))) {
                                        vlSelf->__PVT__d[4U] 
                                            = (0x7fffffU 
                                               & vlSelf->__PVT__d[4U]);
                                        vlSelf->__PVT__d[1U] 
                                            = (0x4000U 
                                               | (0xffff0fffU 
                                                  & vlSelf->__PVT__d[1U]));
                                    }
                                }
                            } else if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                    vlSelf->__PVT__d[4U] 
                                        = (0x7fffffU 
                                           & vlSelf->__PVT__d[4U]);
                                    vlSelf->__PVT__d[1U] 
                                        = (0x3000U 
                                           | (0xffff0fffU 
                                              & vlSelf->__PVT__d[1U]));
                                } else {
                                    vlSelf->__PVT__d[4U] 
                                        = (0x7fffffU 
                                           & vlSelf->__PVT__d[4U]);
                                    vlSelf->__PVT__d[1U] 
                                        = (0x2000U 
                                           | (0xffff0fffU 
                                              & vlSelf->__PVT__d[1U]));
                                }
                            } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                vlSelf->__PVT__d[4U] 
                                    = (0x7fffffU & 
                                       vlSelf->__PVT__d[4U]);
                                vlSelf->__PVT__d[1U] 
                                    = (0x1000U | (0xffff0fffU 
                                                  & vlSelf->__PVT__d[1U]));
                                vlSelf->__PVT__d[4U] 
                                    = (0xbfffffU & 
                                       vlSelf->__PVT__d[4U]);
                            } else {
                                vlSelf->__PVT__d[4U] 
                                    = (0x7fffffU & 
                                       vlSelf->__PVT__d[4U]);
                                vlSelf->__PVT__d[1U] 
                                    = (0xffff0fffU 
                                       & vlSelf->__PVT__d[1U]);
                                vlSelf->__PVT__d[4U] 
                                    = (0x100000U | 
                                       vlSelf->__PVT__d[4U]);
                            }
                        }
                    }
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0xbf000U 
                                            | (0xf00fffU 
                                               & vlSelf->__PVT__d[4U]));
                }
            } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((0U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                        >> 4U)))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xa0000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[4U] = (0xda0U 
                                                | (0xfff01fU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[3U] = (0x1000000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hf058a02d__27) 
                                                   << 0x1fU));
                        vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__d[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(__VdfgExtracted_hf058a02d__27) 
                                                      >> 1U)));
                        vlSelf->__PVT__d[4U] = (0x100000U 
                                                | vlSelf->__PVT__d[4U]);
                    } else if ((1U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                               >> 4U)))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xb3000U 
                                                | (0xf00fffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x20000000U 
                                                | vlSelf->__PVT__d[1U]);
                    } else if ((2U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                               >> 4U)))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xa0000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[4U] = (0xd40U 
                                                | (0xfff03fU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[3U] = (0x1000000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hf058a02d__28) 
                                                   << 0x1fU));
                        vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__d[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(__VdfgExtracted_hf058a02d__28) 
                                                      >> 1U)));
                        vlSelf->__PVT__d[4U] = (0x100000U 
                                                | vlSelf->__PVT__d[4U]);
                    }
                } else {
                    vlSelf->__PVT__d[4U] = (0xa0000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[1U] = (0x800U 
                                            | vlSelf->__PVT__d[1U]);
                    vlSelf->__PVT__d[3U] = (0x1000000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hf058a02d__26) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__d[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(__VdfgExtracted_hf058a02d__26) 
                                                  >> 1U)));
                    if ((0x80U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                    vlSelf->__PVT__d[4U] 
                                        = (0x7fffffU 
                                           & vlSelf->__PVT__d[4U]);
                                    vlSelf->__PVT__d[1U] 
                                        = (0x6000U 
                                           | (0xffff0fffU 
                                              & vlSelf->__PVT__d[1U]));
                                    vlSelf->__PVT__d[4U] 
                                        = (0x400000U 
                                           | vlSelf->__PVT__d[4U]);
                                }
                            }
                        }
                    } else if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                          >> 4U)))) {
                                vlSelf->__PVT__d[4U] 
                                    = (0x7fffffU & 
                                       vlSelf->__PVT__d[4U]);
                                vlSelf->__PVT__d[1U] 
                                    = (0xb000U | (0xffff0fffU 
                                                  & vlSelf->__PVT__d[1U]));
                                vlSelf->__PVT__d[4U] 
                                    = (0x200000U | 
                                       vlSelf->__PVT__d[4U]);
                                vlSelf->__PVT__d[0U] 
                                    = (0x800000U | 
                                       vlSelf->__PVT__d[0U]);
                            }
                        } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[1U] = 
                                (0xa000U | (0xffff0fffU 
                                            & vlSelf->__PVT__d[1U]));
                            vlSelf->__PVT__d[4U] = 
                                (0x60000U | (0xf1ffffU 
                                             & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[4U] = 
                                (0x200000U | vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[0U] = 
                                (0x800000U | vlSelf->__PVT__d[0U]);
                        }
                    } else if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                      >> 4U)))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[1U] = 
                                (0x9000U | (0xffff0fffU 
                                            & vlSelf->__PVT__d[1U]));
                        }
                    } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = (0x8000U 
                                                | (0xffff0fffU 
                                                   & vlSelf->__PVT__d[1U]));
                        vlSelf->__PVT__d[1U] = (0x20U 
                                                | vlSelf->__PVT__d[1U]);
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = (0x7000U 
                                                | (0xffff0fffU 
                                                   & vlSelf->__PVT__d[1U]));
                        vlSelf->__PVT__d[1U] = (0x20U 
                                                | vlSelf->__PVT__d[1U]);
                    }
                }
            } else {
                vlSelf->__PVT__d[3U] = (0x1000000U 
                                        | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hf058a02d__25) 
                                           << 0x1fU));
                vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__d[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(__VdfgExtracted_hf058a02d__25) 
                                              >> 1U)));
                vlSelf->__PVT__d[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[3U] = (0x80U | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hab4f17e2__19) 
                                           << 0xfU));
                if ((0U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                    >> 4U)))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = ((0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((1U 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                                ? 0x22U
                                                : 0x21U));
                } else if ((1U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                           >> 4U)))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = ((0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((1U 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                                ? 0x24U
                                                : 0x23U));
                } else if ((2U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                           >> 4U)))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = ((0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((1U 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                                ? 0x26U
                                                : 0x25U));
                }
            }
        } else if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0xb0000U 
                                            | (0xf0ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[4U] = (0x400000U 
                                            | vlSelf->__PVT__d[4U]);
                    if ((0x80U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xa000U 
                                                | (0xff0fffU 
                                                   & vlSelf->__PVT__d[4U]));
                    } else if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                         >> 7U)))) {
                        if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                          >> 5U)))) {
                                if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                              >> 4U)))) {
                                    vlSelf->__PVT__d[4U] 
                                        = (0x7fffffU 
                                           & vlSelf->__PVT__d[4U]);
                                    vlSelf->__PVT__d[4U] 
                                        = (0x8000U 
                                           | (0xff0fffU 
                                              & vlSelf->__PVT__d[4U]));
                                    vlSelf->__PVT__d[1U] 
                                        = (0x4000U 
                                           | (0xffff0fffU 
                                              & vlSelf->__PVT__d[1U]));
                                }
                            }
                        } else if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                vlSelf->__PVT__d[4U] 
                                    = (0x7fffffU & 
                                       vlSelf->__PVT__d[4U]);
                                vlSelf->__PVT__d[4U] 
                                    = (0x8000U | (0xff0fffU 
                                                  & vlSelf->__PVT__d[4U]));
                                vlSelf->__PVT__d[1U] 
                                    = (0x3000U | (0xffff0fffU 
                                                  & vlSelf->__PVT__d[1U]));
                            } else {
                                vlSelf->__PVT__d[4U] 
                                    = (0x7fffffU & 
                                       vlSelf->__PVT__d[4U]);
                                vlSelf->__PVT__d[4U] 
                                    = (0x8000U | (0xff0fffU 
                                                  & vlSelf->__PVT__d[4U]));
                                vlSelf->__PVT__d[1U] 
                                    = (0x2000U | (0xffff0fffU 
                                                  & vlSelf->__PVT__d[1U]));
                            }
                        } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0x8000U | (0xff0fffU 
                                            & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[1U] = 
                                (0x1000U | (0xffff0fffU 
                                            & vlSelf->__PVT__d[1U]));
                            vlSelf->__PVT__d[4U] = 
                                (0xbfffffU & vlSelf->__PVT__d[4U]);
                        } else {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0x8000U | (0xff0fffU 
                                            & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[1U] = 
                                (0xffff0fffU & vlSelf->__PVT__d[1U]);
                            vlSelf->__PVT__d[4U] = 
                                (0x100000U | vlSelf->__PVT__d[4U]);
                        }
                    }
                } else {
                    vlSelf->__PVT__d[4U] = (0xb0000U 
                                            | (0xf0ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    if ((0x80U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                    vlSelf->__PVT__d[4U] 
                                        = (0x7fffffU 
                                           & vlSelf->__PVT__d[4U]);
                                    vlSelf->__PVT__d[4U] 
                                        = (0x8000U 
                                           | (0xff0fffU 
                                              & vlSelf->__PVT__d[4U]));
                                    vlSelf->__PVT__d[1U] 
                                        = (0x6000U 
                                           | (0xffff0fffU 
                                              & vlSelf->__PVT__d[1U]));
                                    vlSelf->__PVT__d[4U] 
                                        = (0x400000U 
                                           | vlSelf->__PVT__d[4U]);
                                }
                            }
                        }
                    } else if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                          >> 4U)))) {
                                vlSelf->__PVT__d[4U] 
                                    = (0x7fffffU & 
                                       vlSelf->__PVT__d[4U]);
                                vlSelf->__PVT__d[4U] 
                                    = (0x8000U | (0xff0fffU 
                                                  & vlSelf->__PVT__d[4U]));
                                vlSelf->__PVT__d[1U] 
                                    = (0xb000U | (0xffff0fffU 
                                                  & vlSelf->__PVT__d[1U]));
                                vlSelf->__PVT__d[4U] 
                                    = (0x200000U | 
                                       vlSelf->__PVT__d[4U]);
                                vlSelf->__PVT__d[0U] 
                                    = (0x800000U | 
                                       vlSelf->__PVT__d[0U]);
                            }
                        } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0x8000U | (0xff0fffU 
                                            & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[1U] = 
                                (0xa000U | (0xffff0fffU 
                                            & vlSelf->__PVT__d[1U]));
                            vlSelf->__PVT__d[4U] = 
                                (0x200000U | vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[0U] = 
                                (0x800000U | vlSelf->__PVT__d[0U]);
                        }
                    } else if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                      >> 4U)))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0x8000U | (0xff0fffU 
                                            & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[1U] = 
                                (0x9000U | (0xffff0fffU 
                                            & vlSelf->__PVT__d[1U]));
                        }
                    } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x8000U 
                                                | (0xff0fffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x8000U 
                                                | (0xffff0fffU 
                                                   & vlSelf->__PVT__d[1U]));
                        vlSelf->__PVT__d[1U] = (0x20U 
                                                | vlSelf->__PVT__d[1U]);
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x8000U 
                                                | (0xff0fffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x7000U 
                                                | (0xffff0fffU 
                                                   & vlSelf->__PVT__d[1U]));
                        vlSelf->__PVT__d[1U] = (0x20U 
                                                | vlSelf->__PVT__d[1U]);
                    }
                }
            } else {
                vlSelf->__PVT__d[3U] = (0x1000000U 
                                        | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hf058a02d__24) 
                                           << 0x1fU));
                vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__d[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(__VdfgExtracted_hf058a02d__24) 
                                              >> 1U)));
                vlSelf->__PVT__d[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[3U] = (0x80U | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hab4f17e2__18) 
                                           << 0xfU));
                vlSelf->__PVT__d[1U] = (0x20000000U 
                                        | vlSelf->__PVT__d[1U]);
                if ((0U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                    >> 4U)))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = ((0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((1U 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                                ? 0x1eU
                                                : 0x1dU));
                } else if ((2U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                           >> 4U)))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = ((0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((1U 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                                ? 0x20U
                                                : 0x1fU));
                    vlSelf->__PVT__d[1U] = (0x40000000U 
                                            | vlSelf->__PVT__d[1U]);
                } else if ((1U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                           >> 4U)))) {
                    if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xf1ffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[3U] = (0x48U 
                                                | (0xffffff00U 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[3U] = (0xffff7fffU 
                                                & vlSelf->__PVT__d[3U]);
                    }
                }
            }
        } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                vlSelf->__PVT__d[4U] = (0xb0000U | 
                                        (0xf0ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[4U] = (0x400000U | 
                                        vlSelf->__PVT__d[4U]);
                if ((0x80U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0xb000U 
                                            | (0xff0fffU 
                                               & vlSelf->__PVT__d[4U]));
                } else if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                     >> 7U)))) {
                    if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                      >> 5U)))) {
                            if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                          >> 4U)))) {
                                vlSelf->__PVT__d[4U] 
                                    = (0x7fffffU & 
                                       vlSelf->__PVT__d[4U]);
                                vlSelf->__PVT__d[4U] 
                                    = (0x9000U | (0xff0fffU 
                                                  & vlSelf->__PVT__d[4U]));
                                vlSelf->__PVT__d[1U] 
                                    = (0x4000U | (0xffff0fffU 
                                                  & vlSelf->__PVT__d[1U]));
                            }
                        }
                    } else if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0x9000U | (0xff0fffU 
                                            & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[1U] = 
                                (0x3000U | (0xffff0fffU 
                                            & vlSelf->__PVT__d[1U]));
                        } else {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0x9000U | (0xff0fffU 
                                            & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[1U] = 
                                (0x2000U | (0xffff0fffU 
                                            & vlSelf->__PVT__d[1U]));
                        }
                    } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x9000U 
                                                | (0xff0fffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x1000U 
                                                | (0xffff0fffU 
                                                   & vlSelf->__PVT__d[1U]));
                        vlSelf->__PVT__d[4U] = (0xbfffffU 
                                                & vlSelf->__PVT__d[4U]);
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x9000U 
                                                | (0xff0fffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0xffff0fffU 
                                                & vlSelf->__PVT__d[1U]);
                    }
                }
            } else {
                vlSelf->__PVT__d[4U] = (0xb0000U | 
                                        (0xf0ffffU 
                                         & vlSelf->__PVT__d[4U]));
                if ((0x80U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                vlSelf->__PVT__d[4U] 
                                    = (0x7fffffU & 
                                       vlSelf->__PVT__d[4U]);
                                vlSelf->__PVT__d[4U] 
                                    = (0x9000U | (0xff0fffU 
                                                  & vlSelf->__PVT__d[4U]));
                                vlSelf->__PVT__d[1U] 
                                    = (0x6000U | (0xffff0fffU 
                                                  & vlSelf->__PVT__d[1U]));
                                vlSelf->__PVT__d[4U] 
                                    = (0x400000U | 
                                       vlSelf->__PVT__d[4U]);
                            }
                        }
                    }
                } else if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                      >> 4U)))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0x9000U | (0xff0fffU 
                                            & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[1U] = 
                                (0xb000U | (0xffff0fffU 
                                            & vlSelf->__PVT__d[1U]));
                            vlSelf->__PVT__d[4U] = 
                                (0x200000U | vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[0U] = 
                                (0x800000U | vlSelf->__PVT__d[0U]);
                        }
                    } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x9000U 
                                                | (0xff0fffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0xa000U 
                                                | (0xffff0fffU 
                                                   & vlSelf->__PVT__d[1U]));
                        vlSelf->__PVT__d[4U] = (0x200000U 
                                                | vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[0U] = (0x800000U 
                                                | vlSelf->__PVT__d[0U]);
                    }
                } else if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x9000U 
                                                | (0xff0fffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x5000U 
                                                | (0xffff0fffU 
                                                   & vlSelf->__PVT__d[1U]));
                        vlSelf->__PVT__d[4U] = (0x400000U 
                                                | vlSelf->__PVT__d[4U]);
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x9000U 
                                                | (0xff0fffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x9000U 
                                                | (0xffff0fffU 
                                                   & vlSelf->__PVT__d[1U]));
                    }
                } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x9000U 
                                            | (0xff0fffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[1U] = (0x8000U 
                                            | (0xffff0fffU 
                                               & vlSelf->__PVT__d[1U]));
                    vlSelf->__PVT__d[1U] = (0x20U | 
                                            vlSelf->__PVT__d[1U]);
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x9000U 
                                            | (0xff0fffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[1U] = (0x7000U 
                                            | (0xffff0fffU 
                                               & vlSelf->__PVT__d[1U]));
                    vlSelf->__PVT__d[1U] = (0x20U | 
                                            vlSelf->__PVT__d[1U]);
                }
            }
        } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            vlSelf->__PVT__d[3U] = (0x1000000U | vlSelf->__PVT__d[3U]);
            vlSelf->__PVT__d[3U] = ((0x7fffffffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_hf058a02d__23) 
                                       << 0x1fU));
            vlSelf->__PVT__d[4U] = ((0xffffe0U & vlSelf->__PVT__d[4U]) 
                                    | (0xffffffU & 
                                       ((IData)(__VdfgExtracted_hf058a02d__23) 
                                        >> 1U)));
            vlSelf->__PVT__d[4U] = (0x20000U | (0xf1ffffU 
                                                & vlSelf->__PVT__d[4U]));
            vlSelf->__PVT__d[3U] = (0x80U | vlSelf->__PVT__d[3U]);
            vlSelf->__PVT__d[3U] = ((0xffc07fffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_hab4f17e2__17) 
                                       << 0xfU));
            vlSelf->__PVT__d[1U] = (0x20000000U | vlSelf->__PVT__d[1U]);
            if ((0U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U)))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x1bU | (0xffffffc0U 
                                                 & vlSelf->__PVT__d[3U]));
            } else if ((1U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                       >> 4U)))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0xf1ffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x47U | (0xffffff00U 
                                                 & vlSelf->__PVT__d[3U]));
                vlSelf->__PVT__d[3U] = (0xffff7fffU 
                                        & vlSelf->__PVT__d[3U]);
            } else if ((2U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                       >> 4U)))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x1cU | (0xffffffc0U 
                                                 & vlSelf->__PVT__d[3U]));
            }
        } else {
            vlSelf->__PVT__d[3U] = (0x1000000U | vlSelf->__PVT__d[3U]);
            vlSelf->__PVT__d[3U] = ((0x7fffffffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_hf058a02d__22) 
                                       << 0x1fU));
            vlSelf->__PVT__d[4U] = ((0xffffe0U & vlSelf->__PVT__d[4U]) 
                                    | (0xffffffU & 
                                       ((IData)(__VdfgExtracted_hf058a02d__22) 
                                        >> 1U)));
            vlSelf->__PVT__d[4U] = (0x20000U | (0xf1ffffU 
                                                & vlSelf->__PVT__d[4U]));
            vlSelf->__PVT__d[3U] = (0x80U | vlSelf->__PVT__d[3U]);
            vlSelf->__PVT__d[3U] = ((0xffc07fffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_hab4f17e2__16) 
                                       << 0xfU));
            vlSelf->__PVT__d[1U] = (0x20000000U | vlSelf->__PVT__d[1U]);
            if ((0U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                >> 4U)))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x1aU | (0xffffffc0U 
                                                 & vlSelf->__PVT__d[3U]));
            } else if ((1U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                       >> 4U)))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x18U | (0xffffffc0U 
                                                 & vlSelf->__PVT__d[3U]));
            } else if ((2U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                       >> 4U)))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x1aU | (0xffffffc0U 
                                                 & vlSelf->__PVT__d[3U]));
            }
        }
    } else if ((0x2000U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
        if ((0x1000U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            vlSelf->__PVT__d[3U] = (0x1000000U | vlSelf->__PVT__d[3U]);
            vlSelf->__PVT__d[3U] = ((0x7fffffffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_hf058a02d__21) 
                                       << 0x1fU));
            vlSelf->__PVT__d[4U] = ((0xffffe0U & vlSelf->__PVT__d[4U]) 
                                    | (0xffffffU & 
                                       ((IData)(__VdfgExtracted_hf058a02d__21) 
                                        >> 1U)));
            vlSelf->__PVT__d[3U] = (0x800000U | vlSelf->__PVT__d[3U]);
            vlSelf->__PVT__d[3U] = ((0x81ffffffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_h69b8961f__15) 
                                       << 0x19U));
            if ((8U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0x20000U | (0xf1ffffU 
                                             & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[3U] = 
                                (0x80U | vlSelf->__PVT__d[3U]);
                            vlSelf->__PVT__d[3U] = 
                                (3U | (0xffffffc0U 
                                       & vlSelf->__PVT__d[3U]));
                            vlSelf->__PVT__d[1U] = 
                                (0x20000000U | vlSelf->__PVT__d[1U]);
                            vlSelf->__PVT__d[3U] = 
                                ((0xffc07fffU & vlSelf->__PVT__d[3U]) 
                                 | ((IData)(__VdfgExtracted_hab4f17e2__15) 
                                    << 0xfU));
                        } else {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0x20000U | (0xf1ffffU 
                                             & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[3U] = 
                                (0x80U | vlSelf->__PVT__d[3U]);
                            vlSelf->__PVT__d[3U] = 
                                (2U | (0xffffffc0U 
                                       & vlSelf->__PVT__d[3U]));
                            vlSelf->__PVT__d[1U] = 
                                (0x60000000U | vlSelf->__PVT__d[1U]);
                            vlSelf->__PVT__d[3U] = 
                                ((0xffc07fffU & vlSelf->__PVT__d[3U]) 
                                 | ((IData)(__VdfgExtracted_hab4f17e2__14) 
                                    << 0xfU));
                        }
                    } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xa0000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x100U 
                                                | (0xfffffc3fU 
                                                   & vlSelf->__PVT__d[1U]));
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[3U] = (0x80U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = (1U 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hab4f17e2__13) 
                                                   << 0xfU));
                    }
                } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[3U] = (0x80U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = (6U 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[1U] = (0x20000000U 
                                                | vlSelf->__PVT__d[1U]);
                        vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hab4f17e2__12) 
                                                   << 0xfU));
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[3U] = (0x80U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = (5U 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[1U] = (0x60000000U 
                                                | vlSelf->__PVT__d[1U]);
                        vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hab4f17e2__11) 
                                                   << 0xfU));
                    }
                } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[3U] = (0xfe7fffffU 
                                            & vlSelf->__PVT__d[3U]);
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[3U] = (0x80U | 
                                            vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = (4U | (0xffffffc0U 
                                                  & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hab4f17e2__10) 
                                               << 0xfU));
                }
            } else if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xf1ffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[3U] = (0x46U 
                                                | (0xffffff80U 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[1U] = (0x20000000U 
                                                | vlSelf->__PVT__d[1U]);
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xf1ffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[3U] = (0x45U 
                                                | (0xffffff80U 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[1U] = (0x20000000U 
                                                | vlSelf->__PVT__d[1U]);
                    }
                } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0xa0000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[1U] = (0x140U 
                                            | (0xfffffc3fU 
                                               & vlSelf->__PVT__d[1U]));
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[3U] = (0x80U | 
                                            vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = (0x17U | 
                                            (0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[1U] = (0x70000000U 
                                            | vlSelf->__PVT__d[1U]);
                    vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hab4f17e2__9) 
                                               << 0xfU));
                }
            } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0xf1ffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = (0x44U | 
                                            (0xffffff80U 
                                             & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[1U] = (0x20000000U 
                                            | vlSelf->__PVT__d[1U]);
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0xf1ffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = (0x43U | 
                                            (0xffffff80U 
                                             & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[1U] = (0x20000000U 
                                            | vlSelf->__PVT__d[1U]);
                }
            } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                vlSelf->__PVT__d[3U] = (0xfe7fffffU 
                                        & vlSelf->__PVT__d[3U]);
            } else {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0xf1ffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x42U | (0xffffff80U 
                                                 & vlSelf->__PVT__d[3U]));
                vlSelf->__PVT__d[1U] = (0x20000000U 
                                        | vlSelf->__PVT__d[1U]);
            }
        } else if ((8U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xa0000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x80U 
                                                | (0xfffffc3fU 
                                                   & vlSelf->__PVT__d[1U]));
                        vlSelf->__PVT__d[3U] = (0x1000000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hf058a02d__20) 
                                                   << 0x1fU));
                        vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__d[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(__VdfgExtracted_hf058a02d__20) 
                                                      >> 1U)));
                        vlSelf->__PVT__d[3U] = (0x800000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_h69b8961f__14) 
                                                   << 0x19U));
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xa0000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0xc0U 
                                                | (0xfffffc3fU 
                                                   & vlSelf->__PVT__d[1U]));
                        vlSelf->__PVT__d[3U] = (0x1000000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hf058a02d__19) 
                                                   << 0x1fU));
                        vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__d[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(__VdfgExtracted_hf058a02d__19) 
                                                      >> 1U)));
                        vlSelf->__PVT__d[3U] = (0x800000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_h69b8961f__13) 
                                                   << 0x19U));
                    }
                } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[3U] = (0x80U | 
                                            vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = (0x14U | 
                                            (0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[3U] = (0x1000000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hf058a02d__18) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__d[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(__VdfgExtracted_hf058a02d__18) 
                                                  >> 1U)));
                    vlSelf->__PVT__d[3U] = (0x800000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_h69b8961f__12) 
                                               << 0x19U));
                    vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hab4f17e2__8) 
                                               << 0xfU));
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0xf1ffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = (0x49U | 
                                            (0xffffff80U 
                                             & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[3U] = (0x1000000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hf058a02d__17) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__d[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(__VdfgExtracted_hf058a02d__17) 
                                                  >> 1U)));
                    vlSelf->__PVT__d[3U] = (0x800000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_h69b8961f__11) 
                                               << 0x19U));
                    vlSelf->__PVT__d[1U] = (0x20000000U 
                                            | vlSelf->__PVT__d[1U]);
                }
            } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[3U] = (0x80U | 
                                            vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = (0xaU | 
                                            (0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[3U] = (0x1000000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hf058a02d__16) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__d[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(__VdfgExtracted_hf058a02d__16) 
                                                  >> 1U)));
                    vlSelf->__PVT__d[3U] = (0x800000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_h69b8961f__10) 
                                               << 0x19U));
                    vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hab4f17e2__7) 
                                               << 0xfU));
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[3U] = (0x80U | 
                                            vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = (0xbU | 
                                            (0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[3U] = (0x1000000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hf058a02d__15) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__d[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(__VdfgExtracted_hf058a02d__15) 
                                                  >> 1U)));
                    vlSelf->__PVT__d[3U] = (0x800000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_h69b8961f__9) 
                                               << 0x19U));
                    vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hab4f17e2__6) 
                                               << 0xfU));
                }
            } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[3U] = (0x80U | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = (9U | (0xffffffc0U 
                                              & vlSelf->__PVT__d[3U]));
                vlSelf->__PVT__d[3U] = (0x1000000U 
                                        | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hf058a02d__14) 
                                           << 0x1fU));
                vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__d[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(__VdfgExtracted_hf058a02d__14) 
                                              >> 1U)));
                vlSelf->__PVT__d[3U] = (0x800000U | 
                                        vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_h69b8961f__8) 
                                           << 0x19U));
                vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hab4f17e2__5) 
                                           << 0xfU));
            } else {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0xf1ffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x4aU | (0xffffff80U 
                                                 & vlSelf->__PVT__d[3U]));
                vlSelf->__PVT__d[3U] = (0x1000000U 
                                        | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hf058a02d__13) 
                                           << 0x1fU));
                vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__d[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(__VdfgExtracted_hf058a02d__13) 
                                              >> 1U)));
                vlSelf->__PVT__d[3U] = (0x800000U | 
                                        vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_h69b8961f__7) 
                                           << 0x19U));
                vlSelf->__PVT__d[1U] = (0x20000000U 
                                        | vlSelf->__PVT__d[1U]);
            }
        } else if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[3U] = (0x80U | 
                                            vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = (0x15U | 
                                            (0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[3U] = (0x1000000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hf058a02d__12) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__d[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(__VdfgExtracted_hf058a02d__12) 
                                                  >> 1U)));
                    vlSelf->__PVT__d[3U] = (0x800000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_h69b8961f__6) 
                                               << 0x19U));
                    vlSelf->__PVT__d[1U] = (0x30000000U 
                                            | vlSelf->__PVT__d[1U]);
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x60000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[1U] = ((0xf8ffffffU 
                                             & vlSelf->__PVT__d[1U]) 
                                            | (0xff000000U 
                                               & (0x4000000U 
                                                  | (0x3000000U 
                                                     & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                        << 0x18U)))));
                    vlSelf->__PVT__d[1U] = (0x200000U 
                                            | (0xff8fffffU 
                                               & vlSelf->__PVT__d[1U]));
                    vlSelf->__PVT__d[3U] = (0x1000000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hf058a02d__11) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__d[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(__VdfgExtracted_hf058a02d__11) 
                                                  >> 1U)));
                    vlSelf->__PVT__d[3U] = (0x800000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_h69b8961f__5) 
                                               << 0x19U));
                    vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hab4f17e2__4) 
                                               << 0xfU));
                }
            } else {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x60000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[1U] = ((0xf8ffffffU 
                                         & vlSelf->__PVT__d[1U]) 
                                        | (0xff000000U 
                                           & (0x4000000U 
                                              | (0x3000000U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    << 0x18U)))));
                vlSelf->__PVT__d[1U] = (0x200000U | 
                                        (0xff8fffffU 
                                         & vlSelf->__PVT__d[1U]));
                vlSelf->__PVT__d[3U] = (0x1000000U 
                                        | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hf058a02d__11) 
                                           << 0x1fU));
                vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__d[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(__VdfgExtracted_hf058a02d__11) 
                                              >> 1U)));
                vlSelf->__PVT__d[3U] = (0x800000U | 
                                        vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_h69b8961f__5) 
                                           << 0x19U));
                vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hab4f17e2__4) 
                                           << 0xfU));
            }
        } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((1U & (~ (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x60000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[1U] = ((0xf8ffffffU 
                                         & vlSelf->__PVT__d[1U]) 
                                        | (0xff000000U 
                                           & (0x4000000U 
                                              | (0x3000000U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    << 0x18U)))));
                vlSelf->__PVT__d[1U] = (0xff8fffffU 
                                        & vlSelf->__PVT__d[1U]);
                vlSelf->__PVT__d[3U] = (0x1000000U 
                                        | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hf058a02d__10) 
                                           << 0x1fU));
                vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__d[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(__VdfgExtracted_hf058a02d__10) 
                                              >> 1U)));
                vlSelf->__PVT__d[3U] = (0x800000U | 
                                        vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_h69b8961f__4) 
                                           << 0x19U));
            }
        } else {
            vlSelf->__PVT__d[4U] = (0x7fffffU & vlSelf->__PVT__d[4U]);
            vlSelf->__PVT__d[4U] = (0x60000U | (0xf1ffffU 
                                                & vlSelf->__PVT__d[4U]));
            vlSelf->__PVT__d[1U] = ((0xf8ffffffU & 
                                     vlSelf->__PVT__d[1U]) 
                                    | (0xff000000U 
                                       & (0x4000000U 
                                          | (0x3000000U 
                                             & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                << 0x18U)))));
            vlSelf->__PVT__d[1U] = (0xff8fffffU & vlSelf->__PVT__d[1U]);
            vlSelf->__PVT__d[3U] = (0x1000000U | vlSelf->__PVT__d[3U]);
            vlSelf->__PVT__d[3U] = ((0x7fffffffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_hf058a02d__10) 
                                       << 0x1fU));
            vlSelf->__PVT__d[4U] = ((0xffffe0U & vlSelf->__PVT__d[4U]) 
                                    | (0xffffffU & 
                                       ((IData)(__VdfgExtracted_hf058a02d__10) 
                                        >> 1U)));
            vlSelf->__PVT__d[3U] = (0x800000U | vlSelf->__PVT__d[3U]);
            vlSelf->__PVT__d[3U] = ((0x81ffffffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_h69b8961f__4) 
                                       << 0x19U));
        }
    } else if ((0x1000U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
        vlSelf->__PVT__d[4U] = (0x7fffffU & vlSelf->__PVT__d[4U]);
        vlSelf->__PVT__d[4U] = (0x60000U | (0xf1ffffU 
                                            & vlSelf->__PVT__d[4U]));
        vlSelf->__PVT__d[1U] = (0x6000000U | (0xf8ffffffU 
                                              & vlSelf->__PVT__d[1U]));
        vlSelf->__PVT__d[1U] = (0x300000U | (0xff8fffffU 
                                             & vlSelf->__PVT__d[1U]));
        vlSelf->__PVT__d[3U] = (0x1000000U | vlSelf->__PVT__d[3U]);
        vlSelf->__PVT__d[3U] = ((0x7fffffffU & vlSelf->__PVT__d[3U]) 
                                | ((IData)(__VdfgExtracted_hf058a02d__9) 
                                   << 0x1fU));
        vlSelf->__PVT__d[4U] = ((0xffffe0U & vlSelf->__PVT__d[4U]) 
                                | (0xffffffU & ((IData)(__VdfgExtracted_hf058a02d__9) 
                                                >> 1U)));
        vlSelf->__PVT__d[3U] = (0x800000U | vlSelf->__PVT__d[3U]);
        vlSelf->__PVT__d[3U] = ((0x81ffffffU & vlSelf->__PVT__d[3U]) 
                                | ((IData)(__VdfgExtracted_h69b8961f__3) 
                                   << 0x19U));
        vlSelf->__PVT__d[2U] = (0x3cU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                         << 2U));
    } else if ((8U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
        if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0xb2000U 
                                            | (0xf00fffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[1U] = (0x20U | 
                                            vlSelf->__PVT__d[1U]);
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x60000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[1U] = (0x8000000U 
                                            | vlSelf->__PVT__d[1U]);
                    vlSelf->__PVT__d[1U] = ((0xfc0fffffU 
                                             & vlSelf->__PVT__d[1U]) 
                                            | (0xfff00000U 
                                               & (0xc00000U 
                                                  | (0x3000000U 
                                                     & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                        << 0x18U)))));
                    vlSelf->__PVT__d[3U] = (0x1000000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_h69b8961f__2) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__d[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(__VdfgExtracted_h69b8961f__2) 
                                                  >> 1U)));
                    vlSelf->__PVT__d[3U] = (0x400000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0xffff80ffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hab4f17e2__3) 
                                               << 8U));
                }
            } else {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x60000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[1U] = (0x8000000U 
                                        | vlSelf->__PVT__d[1U]);
                vlSelf->__PVT__d[1U] = ((0xfc0fffffU 
                                         & vlSelf->__PVT__d[1U]) 
                                        | (0xfff00000U 
                                           & (0xc00000U 
                                              | (0x3000000U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    << 0x18U)))));
                vlSelf->__PVT__d[3U] = (0x1000000U 
                                        | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_h69b8961f__2) 
                                           << 0x1fU));
                vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__d[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(__VdfgExtracted_h69b8961f__2) 
                                              >> 1U)));
                vlSelf->__PVT__d[3U] = (0x400000U | 
                                        vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0xffff80ffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hab4f17e2__3) 
                                           << 8U));
            }
        } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((0U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                    >> 8U)))) {
                    if ((0U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                        >> 4U)))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xa0000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[4U] = (0xdc0U 
                                                | (0xfff03fU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[4U] = (0x100000U 
                                                | vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = (0x400U 
                                                | vlSelf->__PVT__d[1U]);
                        vlSelf->__PVT__d[1U] = (0x9000U 
                                                | (0xffff0fffU 
                                                   & vlSelf->__PVT__d[1U]));
                    } else if ((1U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                               >> 4U)))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xa0000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[4U] = (0x400000U 
                                                | vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = (0x10U 
                                                | vlSelf->__PVT__d[1U]);
                    } else if ((2U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                               >> 4U)))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xa0000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[4U] = (0x400000U 
                                                | vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xe80U 
                                                | (0xfff03fU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[4U] = (0x100000U 
                                                | vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = (0x400U 
                                                | vlSelf->__PVT__d[1U]);
                        vlSelf->__PVT__d[1U] = (0x4000U 
                                                | (0xffff0fffU 
                                                   & vlSelf->__PVT__d[1U]));
                    }
                }
            } else {
                vlSelf->__PVT__d[4U] = (0xa0000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hab4f17e2__2) 
                                           << 0xfU));
                vlSelf->__PVT__d[1U] = (0x400U | vlSelf->__PVT__d[1U]);
                if ((0x80U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                vlSelf->__PVT__d[4U] 
                                    = (0x7fffffU & 
                                       vlSelf->__PVT__d[4U]);
                                vlSelf->__PVT__d[1U] 
                                    = (0x6000U | (0xffff0fffU 
                                                  & vlSelf->__PVT__d[1U]));
                                vlSelf->__PVT__d[4U] 
                                    = (0x400000U | 
                                       vlSelf->__PVT__d[4U]);
                            }
                        }
                    }
                } else if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                      >> 4U)))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[1U] = 
                                (0xb000U | (0xffff0fffU 
                                            & vlSelf->__PVT__d[1U]));
                            vlSelf->__PVT__d[4U] = 
                                (0x200000U | vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[0U] = 
                                (0x800000U | vlSelf->__PVT__d[0U]);
                        }
                    } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = (0xa000U 
                                                | (0xffff0fffU 
                                                   & vlSelf->__PVT__d[1U]));
                        vlSelf->__PVT__d[4U] = (0x60000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[4U] = (0x200000U 
                                                | vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[0U] = (0x800000U 
                                                | vlSelf->__PVT__d[0U]);
                    }
                } else if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = (0x5000U 
                                                | (0xffff0fffU 
                                                   & vlSelf->__PVT__d[1U]));
                        vlSelf->__PVT__d[4U] = (0x400000U 
                                                | vlSelf->__PVT__d[4U]);
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = (0x9000U 
                                                | (0xffff0fffU 
                                                   & vlSelf->__PVT__d[1U]));
                    }
                } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[1U] = (0x8000U 
                                            | (0xffff0fffU 
                                               & vlSelf->__PVT__d[1U]));
                    vlSelf->__PVT__d[1U] = (0x20U | 
                                            vlSelf->__PVT__d[1U]);
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[1U] = (0x7000U 
                                            | (0xffff0fffU 
                                               & vlSelf->__PVT__d[1U]));
                    vlSelf->__PVT__d[1U] = (0x20U | 
                                            vlSelf->__PVT__d[1U]);
                }
            }
        } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((IData)((0U == (0xff0U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0xf1ffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x40U | (0xffffff80U 
                                                 & vlSelf->__PVT__d[3U]));
            } else if ((IData)((0x10U == (0xff0U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[3U] = (0x80U | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = (0x16U | (0xffffffc0U 
                                                 & vlSelf->__PVT__d[3U]));
                vlSelf->__PVT__d[1U] = (0x30000000U 
                                        | vlSelf->__PVT__d[1U]);
            } else if ((2U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                       >> 4U)))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[3U] = (0x80U | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = (0x19U | (0xffffffc0U 
                                                 & vlSelf->__PVT__d[3U]));
                vlSelf->__PVT__d[1U] = (0x40000000U 
                                        | vlSelf->__PVT__d[1U]);
                vlSelf->__PVT__d[3U] = ((0xffc07fffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hab4f17e2__1) 
                                           << 0xfU));
            }
        } else if ((0U == (0xfU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                   >> 8U)))) {
            if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                          >> 7U)))) {
                if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                  >> 5U)))) {
                        if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0xa0000U | (0xf1ffffU 
                                             & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[1U] = 
                                (2U | vlSelf->__PVT__d[1U]);
                        } else {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0xa0000U | (0xf1ffffU 
                                             & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[1U] = 
                                (4U | vlSelf->__PVT__d[1U]);
                        }
                    }
                } else if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xa0000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[4U] = (0x400000U 
                                                | vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = (8U 
                                                | vlSelf->__PVT__d[1U]);
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xa0000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x220U 
                                                | (0xfffffc1fU 
                                                   & vlSelf->__PVT__d[1U]));
                    }
                } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0xf1ffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = (0x4bU | 
                                            (0xffffff80U 
                                             & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[1U] = (0x20000000U 
                                            | vlSelf->__PVT__d[1U]);
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0xf1ffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = (0x4cU | 
                                            (0xffffff80U 
                                             & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[1U] = (0x20000000U 
                                            | vlSelf->__PVT__d[1U]);
                }
            }
        }
    } else if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
        if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0xa0000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[1U] = (0x40U | (0xfffffc3fU 
                                                 & vlSelf->__PVT__d[1U]));
                vlSelf->__PVT__d[3U] = (0x1000000U 
                                        | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hf058a02d__8) 
                                           << 0x1fU));
                vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__d[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(__VdfgExtracted_hf058a02d__8) 
                                              >> 1U)));
                vlSelf->__PVT__d[3U] = (0x800000U | 
                                        vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_h69b8961f__1) 
                                           << 0x19U));
            } else {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0x60000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[1U] = ((0xf8ffffffU 
                                         & vlSelf->__PVT__d[1U]) 
                                        | (0xff000000U 
                                           & (0x4000000U 
                                              | (0x3000000U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    << 0x18U)))));
                vlSelf->__PVT__d[1U] = (0x400000U | 
                                        (0xff8fffffU 
                                         & vlSelf->__PVT__d[1U]));
                vlSelf->__PVT__d[3U] = (0x1000000U 
                                        | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hf058a02d__7) 
                                           << 0x1fU));
                vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__d[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(__VdfgExtracted_hf058a02d__7) 
                                              >> 1U)));
                vlSelf->__PVT__d[3U] = (0x800000U | 
                                        vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_h69b8961f__0) 
                                           << 0x19U));
                vlSelf->__PVT__d[3U] = (0x400000U | 
                                        vlSelf->__PVT__d[3U]);
            }
        } else {
            vlSelf->__PVT__d[4U] = (0x7fffffU & vlSelf->__PVT__d[4U]);
            vlSelf->__PVT__d[4U] = (0x60000U | (0xf1ffffU 
                                                & vlSelf->__PVT__d[4U]));
            vlSelf->__PVT__d[1U] = ((0xf8ffffffU & 
                                     vlSelf->__PVT__d[1U]) 
                                    | (0xff000000U 
                                       & (0x4000000U 
                                          | (0x3000000U 
                                             & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                << 0x18U)))));
            vlSelf->__PVT__d[1U] = (0x400000U | (0xff8fffffU 
                                                 & vlSelf->__PVT__d[1U]));
            vlSelf->__PVT__d[3U] = (0x1000000U | vlSelf->__PVT__d[3U]);
            vlSelf->__PVT__d[3U] = ((0x7fffffffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_hf058a02d__7) 
                                       << 0x1fU));
            vlSelf->__PVT__d[4U] = ((0xffffe0U & vlSelf->__PVT__d[4U]) 
                                    | (0xffffffU & 
                                       ((IData)(__VdfgExtracted_hf058a02d__7) 
                                        >> 1U)));
            vlSelf->__PVT__d[3U] = (0x800000U | vlSelf->__PVT__d[3U]);
            vlSelf->__PVT__d[3U] = ((0x81ffffffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_h69b8961f__0) 
                                       << 0x19U));
            vlSelf->__PVT__d[3U] = (0x400000U | vlSelf->__PVT__d[3U]);
        }
    } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
        if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((0x80U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                  >> 5U)))) {
                        if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                      >> 4U)))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0x60000U | (0xf1ffffU 
                                             & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[1U] = 
                                (0xa0000U | (0xfff1ffffU 
                                             & vlSelf->__PVT__d[1U]));
                            vlSelf->__PVT__d[1U] = 
                                (0x6000000U | (0xf8ffffffU 
                                               & vlSelf->__PVT__d[1U]));
                            vlSelf->__PVT__d[3U] = 
                                (0x1000000U | vlSelf->__PVT__d[3U]);
                            vlSelf->__PVT__d[3U] = 
                                ((0x7fffffffU & vlSelf->__PVT__d[3U]) 
                                 | ((IData)(__VdfgExtracted_hf058a02d__6) 
                                    << 0x1fU));
                            vlSelf->__PVT__d[4U] = 
                                ((0xffffe0U & vlSelf->__PVT__d[4U]) 
                                 | (0xffffffU & ((IData)(__VdfgExtracted_hf058a02d__6) 
                                                 >> 1U)));
                            vlSelf->__PVT__d[1U] = 
                                (0xff8fffffU & vlSelf->__PVT__d[1U]);
                            vlSelf->__PVT__d[3U] = 
                                (0x400000U | vlSelf->__PVT__d[3U]);
                            vlSelf->__PVT__d[1U] = 
                                (0x10000U | vlSelf->__PVT__d[1U]);
                        }
                    }
                } else if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x60000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x80000U 
                                                | (0xfff1ffffU 
                                                   & vlSelf->__PVT__d[1U]));
                        vlSelf->__PVT__d[3U] = (0x1000000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hf058a02d__5) 
                                                   << 0x1fU));
                        vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__d[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(__VdfgExtracted_hf058a02d__5) 
                                                      >> 1U)));
                        vlSelf->__PVT__d[1U] = (0xff8fffffU 
                                                & vlSelf->__PVT__d[1U]);
                    } else {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0x60000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x60000U 
                                                | (0xfff1ffffU 
                                                   & vlSelf->__PVT__d[1U]));
                        vlSelf->__PVT__d[3U] = (0x1000000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hf058a02d__4) 
                                                   << 0x1fU));
                        vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__d[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(__VdfgExtracted_hf058a02d__4) 
                                                      >> 1U)));
                        vlSelf->__PVT__d[1U] = (0xff8fffffU 
                                                & vlSelf->__PVT__d[1U]);
                    }
                } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x60000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[1U] = (0x20000U 
                                            | (0xfff1ffffU 
                                               & vlSelf->__PVT__d[1U]));
                    vlSelf->__PVT__d[3U] = (0x1000000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hf058a02d__3) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__d[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(__VdfgExtracted_hf058a02d__3) 
                                                  >> 1U)));
                    vlSelf->__PVT__d[1U] = (0xff8fffffU 
                                            & vlSelf->__PVT__d[1U]);
                } else {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0x60000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[1U] = (0x40000U 
                                            | (0xfff1ffffU 
                                               & vlSelf->__PVT__d[1U]));
                    vlSelf->__PVT__d[3U] = (0x1000000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hf058a02d__2) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__d[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(__VdfgExtracted_hf058a02d__2) 
                                                  >> 1U)));
                    vlSelf->__PVT__d[1U] = (0xff8fffffU 
                                            & vlSelf->__PVT__d[1U]);
                }
            } else if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 6U)))) {
                if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                  >> 4U)))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xa0000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[4U] = (0xe00U 
                                                | (0xfff03fU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[3U] = (0x1000000U 
                                                | vlSelf->__PVT__d[3U]);
                        vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__d[3U]) 
                                                | ((IData)(__VdfgExtracted_hf058a02d__1) 
                                                   << 0x1fU));
                        vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__d[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(__VdfgExtracted_hf058a02d__1) 
                                                      >> 1U)));
                        vlSelf->__PVT__d[4U] = (0x100000U 
                                                | vlSelf->__PVT__d[4U]);
                    }
                } else if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                     >> 4U)))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0xa0000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[4U] = (0xe60U 
                                            | (0xfff01fU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[3U] = (0x1000000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((IData)(__VdfgExtracted_hf058a02d__0) 
                                               << 0x1fU));
                    vlSelf->__PVT__d[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__d[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(__VdfgExtracted_hf058a02d__0) 
                                                  >> 1U)));
                    vlSelf->__PVT__d[4U] = (0x100000U 
                                            | vlSelf->__PVT__d[4U]);
                }
            }
        } else {
            vlSelf->__PVT__d[4U] = (0x400000U | (0x3fffffU 
                                                 & vlSelf->__PVT__d[4U]));
            vlSelf->__PVT__d[4U] = (0xa0000U | (0xf1ffffU 
                                                & vlSelf->__PVT__d[4U]));
            vlSelf->__PVT__d[3U] = ((0xffc07fffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_hab4f17e2__0) 
                                       << 0xfU));
            if ((0x80U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                vlSelf->__PVT__d[3U] = (0x80U | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = (0xdU | (0xffffffc0U 
                                                & vlSelf->__PVT__d[3U]));
                vlSelf->__PVT__d[3U] = (0x800000U | 
                                        vlSelf->__PVT__d[3U]);
                vlSelf->__Vfunc_RB__19__x = (7U & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 4U));
                vlSelf->__Vfunc_RB__19__Vfuncout = 
                    (0x20U | (IData)(vlSelf->__Vfunc_RB__19__x));
                vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(vlSelf->__Vfunc_RB__19__Vfuncout) 
                                           << 0x19U));
            } else {
                vlSelf->__PVT__d[1U] = (0x400U | vlSelf->__PVT__d[1U]);
                if ((0x40U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x800000U 
                                                | vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = (0xfffffbffU 
                                                & vlSelf->__PVT__d[1U]);
                        vlSelf->__PVT__d[3U] = (0xffff7fffU 
                                                & vlSelf->__PVT__d[3U]);
                    } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__d[4U] = (0x800000U 
                                                | vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = (0xfffffbffU 
                                                & vlSelf->__PVT__d[1U]);
                        vlSelf->__PVT__d[3U] = (0xffff7fffU 
                                                & vlSelf->__PVT__d[3U]);
                    } else {
                        vlSelf->__PVT__d[1U] = (0x4000U 
                                                | (0xffff0fffU 
                                                   & vlSelf->__PVT__d[1U]));
                    }
                } else if ((0x20U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[1U] = ((0xffff0fffU 
                                             & vlSelf->__PVT__d[1U]) 
                                            | (((0x10U 
                                                 & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                                 ? 3U
                                                 : 2U) 
                                               << 0xcU));
                } else if ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->__PVT__d[1U] = (0x1000U 
                                            | (0xffff0fffU 
                                               & vlSelf->__PVT__d[1U]));
                    vlSelf->__PVT__d[4U] = (0xbfffffU 
                                            & vlSelf->__PVT__d[4U]);
                } else {
                    vlSelf->__PVT__d[1U] = (0xffff0fffU 
                                            & vlSelf->__PVT__d[1U]);
                }
            }
        }
    }
    vlSelf->seq_last = 0U;
    vlSelf->__PVT__s[0U] = 0U;
    vlSelf->__PVT__s[1U] = 0U;
    vlSelf->__PVT__s[2U] = 0U;
    vlSelf->__PVT__s[3U] = 0U;
    vlSelf->__PVT__s[4U] = 0U;
    vlSelf->__PVT__s[4U] = (0xa0000U | (0xf1ffffU & 
                                        vlSelf->__PVT__s[4U]));
    if ((0x8000U & vlSelf->__PVT__d[4U])) {
        if ((0x4000U & vlSelf->__PVT__d[4U])) {
            if ((0x2000U & vlSelf->__PVT__d[4U])) {
                if ((0x1000U & vlSelf->__PVT__d[4U])) {
                    vlSelf->seq_last = (1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step));
                    vlSelf->__PVT__s[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[3U] = (0x80U | 
                                            vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x807fffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | (0xff800000U 
                                               & (0x800000U 
                                                  | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__3) 
                                                     << 0x18U))));
                    vlSelf->__PVT__s[3U] = (0x8000U 
                                            | vlSelf->__PVT__s[3U]);
                    if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                        vlSelf->__PVT__s[3U] = (0x29U 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__s[3U]));
                        vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__36) 
                                                   << 0x1fU));
                        vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__36) 
                                                      >> 1U)));
                        vlSelf->__PVT__s[3U] = (0x100000U 
                                                | (0xffc0ffffU 
                                                   & vlSelf->__PVT__s[3U]));
                    } else {
                        vlSelf->__PVT__s[3U] = ((0xffffffc0U 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((1U 
                                                    & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                                    ? 0x28U
                                                    : 0x27U));
                        vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                                & vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[4U] = (8U 
                                                | (0xffffe0U 
                                                   & vlSelf->__PVT__s[4U]));
                        vlSelf->__PVT__s[3U] = ((0xffc0ffffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__37) 
                                                   << 0x10U));
                    }
                } else if ((1U & vlSelf->__PVT__d[0U])) {
                    vlSelf->seq_last = (1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step));
                    vlSelf->__PVT__unnamedblk1__DOT__bn 
                        = ((0x10U & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                     >> 4U)) | (0xeU 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 8U)));
                    vlSelf->__PVT__unnamedblk1__DOT__bm 
                        = ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)) 
                           | (0xeU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                      >> 4U)));
                    vlSelf->__PVT__s[4U] = (0xa0000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[0U] = (0x800000U 
                                            | vlSelf->__PVT__s[0U]);
                    if ((8U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                      >> 2U)))) {
                            vlSelf->seq_last = ((2U 
                                                 & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                                 ? 
                                                ((7U 
                                                  == 
                                                  (0xfU 
                                                   & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))
                                                  ? 
                                                 (2U 
                                                  == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                  : 
                                                 (1U 
                                                  == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))
                                                 : 
                                                (((9U 
                                                   == 
                                                   (0xfU 
                                                    & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                                  | (6U 
                                                     == 
                                                     (0xfU 
                                                      & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))))
                                                  ? 
                                                 (2U 
                                                  == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                  : 
                                                 (1U 
                                                  == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))));
                        }
                        if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            vlSelf->__PVT__s[0U] = 
                                (0x220000U | (0xffc1ffffU 
                                              & vlSelf->__PVT__s[0U]));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffe0fffU & vlSelf->__PVT__s[0U]) 
                                 | (0xfffff000U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                    << 0xcU) 
                                                   | (0x1000U 
                                                      & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                         << 0xcU)))));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (0xffffff80U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                    << 7U) 
                                                   | (0x80U 
                                                      & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                         << 7U)))));
                        } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if (vlSymsp->TOP.big_endian) {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bm;
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                            } else {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bm;
                            }
                            if (((7U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                 & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                vlSelf->__PVT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[4U] 
                                    = (0x20000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x80U | vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (1U | (0xffffffc0U 
                                             & vlSelf->__PVT__s[3U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                             >> 1U)));
                                vlSelf->__PVT__s[3U] 
                                    = (0x800000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x81ffffffU 
                                       & vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x108000U | 
                                       (0xffc07fffU 
                                        & vlSelf->__PVT__s[3U]));
                            } else {
                                vlSelf->__PVT__s[0U] 
                                    = (2U | vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[0U] 
                                    = (0x320000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->__PVT__s[0U]));
                                vlSelf->__PVT__s[1U] 
                                    = (0x6000000U | 
                                       (0xf8ffffffU 
                                        & vlSelf->__PVT__s[1U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                             >> 1U)));
                                if ((0xbU == (0xfU 
                                              & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = (0x200000U 
                                           | (0xff8fffffU 
                                              & vlSelf->__PVT__s[1U]));
                                    vlSelf->__PVT__s[3U] 
                                        = ((0xffc07fffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__43) 
                                              << 0xfU));
                                } else if ((0xaU == 
                                            (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                } else {
                                    vlSelf->__PVT__s[3U] 
                                        = (0x7fffffffU 
                                           & vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[4U] 
                                        = (8U | (0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]));
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                }
                            }
                        } else {
                            if (vlSymsp->TOP.big_endian) {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bn;
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                            } else {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bn;
                            }
                            if (((9U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                 & (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                vlSelf->__PVT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[4U] 
                                    = (0x20000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x80U | vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (1U | (0xffffffc0U 
                                             & vlSelf->__PVT__s[3U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                             >> 1U)));
                                vlSelf->__PVT__s[1U] 
                                    = (0x80000000U 
                                       | (0x7fffffffU 
                                          & vlSelf->__PVT__s[1U]));
                                vlSelf->__PVT__s[2U] = 8U;
                                vlSelf->__PVT__s[3U] 
                                    = ((0xffc07fffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__4) 
                                          << 0xfU));
                            } else if (((6U == (0xfU 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                        & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                vlSelf->__PVT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[4U] 
                                    = (0x20000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x80U | vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (1U | (0xffffffc0U 
                                             & vlSelf->__PVT__s[3U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                             >> 1U)));
                                vlSelf->__PVT__s[3U] 
                                    = (0x800000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x81ffffffU 
                                       & vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x108000U | 
                                       (0xffc07fffU 
                                        & vlSelf->__PVT__s[3U]));
                            } else {
                                vlSelf->__PVT__s[0U] 
                                    = (4U | vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[0U] 
                                    = (0x300000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->__PVT__s[0U]));
                                vlSelf->__PVT__s[1U] 
                                    = (0x8000000U | 
                                       vlSelf->__PVT__s[1U]);
                                vlSelf->__PVT__s[1U] 
                                    = (0x2000000U | 
                                       (0xfcffffffU 
                                        & vlSelf->__PVT__s[1U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                             >> 1U)));
                                if ((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                    vlSelf->__PVT__s[3U] 
                                        = (0x7fffffffU 
                                           & vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[4U] 
                                        = (8U | (0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]));
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                } else {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                }
                            }
                        }
                    } else if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                                vlSelf->seq_last = 
                                    ((7U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))
                                      ? (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      : (1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)));
                                if (vlSymsp->TOP.big_endian) {
                                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                        = vlSelf->__PVT__unnamedblk1__DOT__bm;
                                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                                } else {
                                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                        = vlSelf->__PVT__unnamedblk1__DOT__bm;
                                }
                                if (((7U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                     & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = (0xff7fffffU 
                                           & vlSelf->__PVT__s[0U]);
                                    vlSelf->__PVT__s[4U] 
                                        = (0x20000U 
                                           | (0xf1ffffU 
                                              & vlSelf->__PVT__s[4U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x80U | 
                                           vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = (1U | (0xffffffc0U 
                                                 & vlSelf->__PVT__s[3U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x1000000U 
                                           | vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = ((0x7fffffffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                              << 0x1fU));
                                    vlSelf->__PVT__s[4U] 
                                        = ((0xffffe0U 
                                            & vlSelf->__PVT__s[4U]) 
                                           | (0xffffffU 
                                              & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                                 >> 1U)));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x800000U 
                                           | vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = (0x108000U 
                                           | (0xffc07fffU 
                                              & vlSelf->__PVT__s[3U]));
                                } else {
                                    vlSelf->__PVT__s[0U] 
                                        = (2U | vlSelf->__PVT__s[0U]);
                                    vlSelf->__PVT__s[0U] 
                                        = (0x320000U 
                                           | (0xffc1ffffU 
                                              & vlSelf->__PVT__s[0U]));
                                    vlSelf->__PVT__s[1U] 
                                        = (0x6000000U 
                                           | (0xf8ffffffU 
                                              & vlSelf->__PVT__s[1U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x1000000U 
                                           | vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = ((0x7fffffffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                              << 0x1fU));
                                    vlSelf->__PVT__s[4U] 
                                        = ((0xffffe0U 
                                            & vlSelf->__PVT__s[4U]) 
                                           | (0xffffffU 
                                              & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                                 >> 1U)));
                                    if ((0xbU == (0xfU 
                                                  & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffff07fU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((0U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)) 
                                                  << 7U));
                                        vlSelf->__PVT__s[1U] 
                                            = (0x200000U 
                                               | (0xff8fffffU 
                                                  & vlSelf->__PVT__s[1U]));
                                        vlSelf->__PVT__s[3U] 
                                            = ((0xffc07fffU 
                                                & vlSelf->__PVT__s[3U]) 
                                               | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__43) 
                                                  << 0xfU));
                                    } else if ((0xaU 
                                                == 
                                                (0xfU 
                                                 & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffff07fU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((0U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 7U));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((0U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? 0U
                                                    : 3U) 
                                                  << 0x14U));
                                        vlSelf->__PVT__s[2U] = 4U;
                                    } else {
                                        vlSelf->__PVT__s[3U] 
                                            = (0x7fffffffU 
                                               & vlSelf->__PVT__s[3U]);
                                        vlSelf->__PVT__s[4U] 
                                            = (8U | 
                                               (0xffffe0U 
                                                & vlSelf->__PVT__s[4U]));
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffff07fU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((1U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 7U));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((1U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? 0U
                                                    : 3U) 
                                                  << 0x14U));
                                        vlSelf->__PVT__s[2U] = 4U;
                                    }
                                }
                            } else {
                                vlSelf->seq_last = 
                                    (((9U == (0xfU 
                                              & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                      | (6U == (0xfU 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))))
                                      ? (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      : (1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)));
                                if (vlSymsp->TOP.big_endian) {
                                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                        = vlSelf->__PVT__unnamedblk1__DOT__bn;
                                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                                } else {
                                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                        = vlSelf->__PVT__unnamedblk1__DOT__bn;
                                }
                                if (((9U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                     & (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = (0xff7fffffU 
                                           & vlSelf->__PVT__s[0U]);
                                    vlSelf->__PVT__s[4U] 
                                        = (0x20000U 
                                           | (0xf1ffffU 
                                              & vlSelf->__PVT__s[4U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x80U | 
                                           vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = (1U | (0xffffffc0U 
                                                 & vlSelf->__PVT__s[3U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x1000000U 
                                           | vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = ((0x7fffffffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                              << 0x1fU));
                                    vlSelf->__PVT__s[4U] 
                                        = ((0xffffe0U 
                                            & vlSelf->__PVT__s[4U]) 
                                           | (0xffffffU 
                                              & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                                 >> 1U)));
                                    vlSelf->__PVT__s[1U] 
                                        = (0x80000000U 
                                           | (0x7fffffffU 
                                              & vlSelf->__PVT__s[1U]));
                                    vlSelf->__PVT__s[2U] = 8U;
                                    vlSelf->__PVT__s[3U] 
                                        = ((0xffc07fffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__4) 
                                              << 0xfU));
                                } else if (((6U == 
                                             (0xfU 
                                              & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                            & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = (0xff7fffffU 
                                           & vlSelf->__PVT__s[0U]);
                                    vlSelf->__PVT__s[4U] 
                                        = (0x20000U 
                                           | (0xf1ffffU 
                                              & vlSelf->__PVT__s[4U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x80U | 
                                           vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = (1U | (0xffffffc0U 
                                                 & vlSelf->__PVT__s[3U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x1000000U 
                                           | vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = ((0x7fffffffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                              << 0x1fU));
                                    vlSelf->__PVT__s[4U] 
                                        = ((0xffffe0U 
                                            & vlSelf->__PVT__s[4U]) 
                                           | (0xffffffU 
                                              & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                                 >> 1U)));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x800000U 
                                           | vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = (0x108000U 
                                           | (0xffc07fffU 
                                              & vlSelf->__PVT__s[3U]));
                                } else {
                                    vlSelf->__PVT__s[0U] 
                                        = (4U | vlSelf->__PVT__s[0U]);
                                    vlSelf->__PVT__s[0U] 
                                        = (0x300000U 
                                           | (0xffc1ffffU 
                                              & vlSelf->__PVT__s[0U]));
                                    vlSelf->__PVT__s[1U] 
                                        = (0x8000000U 
                                           | vlSelf->__PVT__s[1U]);
                                    vlSelf->__PVT__s[1U] 
                                        = (0x2000000U 
                                           | (0xfcffffffU 
                                              & vlSelf->__PVT__s[1U]));
                                    vlSelf->__PVT__s[3U] 
                                        = (0x1000000U 
                                           | vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[3U] 
                                        = ((0x7fffffffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                              << 0x1fU));
                                    vlSelf->__PVT__s[4U] 
                                        = ((0xffffe0U 
                                            & vlSelf->__PVT__s[4U]) 
                                           | (0xffffffU 
                                              & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                                 >> 1U)));
                                    if ((6U == (0xfU 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                        vlSelf->__PVT__s[3U] 
                                            = (0x7fffffffU 
                                               & vlSelf->__PVT__s[3U]);
                                        vlSelf->__PVT__s[4U] 
                                            = (8U | 
                                               (0xffffe0U 
                                                & vlSelf->__PVT__s[4U]));
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffe0fffU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((1U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 0xcU));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((1U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? 0U
                                                    : 3U) 
                                                  << 0x14U));
                                        vlSelf->__PVT__s[2U] = 4U;
                                    } else {
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffe0fffU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((0U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 0xcU));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((0U 
                                                    == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                    ? 0U
                                                    : 3U) 
                                                  << 0x14U));
                                        vlSelf->__PVT__s[2U] = 4U;
                                    }
                                }
                            }
                        } else {
                            vlSelf->__PVT__s[0U] = 
                                (0x220000U | (0xffc1ffffU 
                                              & vlSelf->__PVT__s[0U]));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffe0fffU & vlSelf->__PVT__s[0U]) 
                                 | (0xfffff000U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                    << 0xcU) 
                                                   | (0x1000U 
                                                      & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                         << 0xcU)))));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (0xffffff80U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                    << 7U) 
                                                   | (0x80U 
                                                      & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                         << 7U)))));
                        }
                    } else {
                        vlSelf->__PVT__s[0U] = (0x220000U 
                                                | (0xffc1ffffU 
                                                   & vlSelf->__PVT__s[0U]));
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xfffff000U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                       << 0xcU) 
                                                      | (0x1000U 
                                                         & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                            << 0xcU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                            << 7U)))));
                    }
                }
            } else if ((1U & vlSelf->__PVT__d[0U])) {
                vlSelf->seq_last = (1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step));
                vlSelf->__PVT__unnamedblk1__DOT__bn 
                    = ((0x10U & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                 >> 4U)) | (0xeU & 
                                            ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                             >> 8U)));
                vlSelf->__PVT__unnamedblk1__DOT__bm 
                    = ((0x10U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)) 
                       | (0xeU & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                  >> 4U)));
                vlSelf->__PVT__s[4U] = (0xa0000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[0U] = (0x800000U | 
                                        vlSelf->__PVT__s[0U]);
                if ((8U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                  >> 2U)))) {
                        vlSelf->seq_last = ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                             ? ((7U 
                                                 == 
                                                 (0xfU 
                                                  & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))
                                                 ? 
                                                (2U 
                                                 == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                 : 
                                                (1U 
                                                 == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))
                                             : (((9U 
                                                  == 
                                                  (0xfU 
                                                   & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                                 | (6U 
                                                    == 
                                                    (0xfU 
                                                     & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))))
                                                 ? 
                                                (2U 
                                                 == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                 : 
                                                (1U 
                                                 == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))));
                    }
                    if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        vlSelf->__PVT__s[0U] = (0x220000U 
                                                | (0xffc1ffffU 
                                                   & vlSelf->__PVT__s[0U]));
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xfffff000U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                       << 0xcU) 
                                                      | (0x1000U 
                                                         & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                            << 0xcU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                            << 7U)))));
                    } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if (vlSymsp->TOP.big_endian) {
                            vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                = vlSelf->__PVT__unnamedblk1__DOT__bm;
                            vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                        } else {
                            vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                            vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                = vlSelf->__PVT__unnamedblk1__DOT__bm;
                        }
                        if (((7U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                             & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                            vlSelf->__PVT__s[0U] = 
                                (0xff7fffffU & vlSelf->__PVT__s[0U]);
                            vlSelf->__PVT__s[4U] = 
                                (0x20000U | (0xf1ffffU 
                                             & vlSelf->__PVT__s[4U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x80U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                (1U | (0xffffffc0U 
                                       & vlSelf->__PVT__s[3U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x1000000U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                ((0x7fffffffU & vlSelf->__PVT__s[3U]) 
                                 | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                    << 0x1fU));
                            vlSelf->__PVT__s[4U] = 
                                ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                 | (0xffffffU & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                                 >> 1U)));
                            vlSelf->__PVT__s[3U] = 
                                (0x800000U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                (0x81ffffffU & vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                (0x108000U | (0xffc07fffU 
                                              & vlSelf->__PVT__s[3U]));
                        } else {
                            vlSelf->__PVT__s[0U] = 
                                (2U | vlSelf->__PVT__s[0U]);
                            vlSelf->__PVT__s[0U] = 
                                (0x320000U | (0xffc1ffffU 
                                              & vlSelf->__PVT__s[0U]));
                            vlSelf->__PVT__s[1U] = 
                                (0x6000000U | (0xf8ffffffU 
                                               & vlSelf->__PVT__s[1U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x1000000U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                ((0x7fffffffU & vlSelf->__PVT__s[3U]) 
                                 | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                    << 0x1fU));
                            vlSelf->__PVT__s[4U] = 
                                ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                 | (0xffffffU & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                                 >> 1U)));
                            if ((0xbU == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffff07fU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)) 
                                          << 7U));
                                vlSelf->__PVT__s[1U] 
                                    = (0x200000U | 
                                       (0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]));
                                vlSelf->__PVT__s[3U] 
                                    = ((0xffc07fffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__43) 
                                          << 0xfU));
                            } else if ((0xaU == (0xfU 
                                                 & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffff07fU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 7U));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? 0U : 3U) 
                                          << 0x14U));
                                vlSelf->__PVT__s[2U] = 4U;
                            } else {
                                vlSelf->__PVT__s[3U] 
                                    = (0x7fffffffU 
                                       & vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[4U] 
                                    = (8U | (0xffffe0U 
                                             & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffff07fU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 7U));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? 0U : 3U) 
                                          << 0x14U));
                                vlSelf->__PVT__s[2U] = 4U;
                            }
                        }
                    } else {
                        if (vlSymsp->TOP.big_endian) {
                            vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                = vlSelf->__PVT__unnamedblk1__DOT__bn;
                            vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                        } else {
                            vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                            vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                = vlSelf->__PVT__unnamedblk1__DOT__bn;
                        }
                        if (((9U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                             & (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                            vlSelf->__PVT__s[0U] = 
                                (0xff7fffffU & vlSelf->__PVT__s[0U]);
                            vlSelf->__PVT__s[4U] = 
                                (0x20000U | (0xf1ffffU 
                                             & vlSelf->__PVT__s[4U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x80U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                (1U | (0xffffffc0U 
                                       & vlSelf->__PVT__s[3U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x1000000U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                ((0x7fffffffU & vlSelf->__PVT__s[3U]) 
                                 | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                    << 0x1fU));
                            vlSelf->__PVT__s[4U] = 
                                ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                 | (0xffffffU & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                                 >> 1U)));
                            vlSelf->__PVT__s[1U] = 
                                (0x80000000U | (0x7fffffffU 
                                                & vlSelf->__PVT__s[1U]));
                            vlSelf->__PVT__s[2U] = 8U;
                            vlSelf->__PVT__s[3U] = 
                                ((0xffc07fffU & vlSelf->__PVT__s[3U]) 
                                 | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__4) 
                                    << 0xfU));
                        } else if (((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                    & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                            vlSelf->__PVT__s[0U] = 
                                (0xff7fffffU & vlSelf->__PVT__s[0U]);
                            vlSelf->__PVT__s[4U] = 
                                (0x20000U | (0xf1ffffU 
                                             & vlSelf->__PVT__s[4U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x80U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                (1U | (0xffffffc0U 
                                       & vlSelf->__PVT__s[3U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x1000000U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                ((0x7fffffffU & vlSelf->__PVT__s[3U]) 
                                 | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                    << 0x1fU));
                            vlSelf->__PVT__s[4U] = 
                                ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                 | (0xffffffU & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                                 >> 1U)));
                            vlSelf->__PVT__s[3U] = 
                                (0x800000U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                (0x81ffffffU & vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                (0x108000U | (0xffc07fffU 
                                              & vlSelf->__PVT__s[3U]));
                        } else {
                            vlSelf->__PVT__s[0U] = 
                                (4U | vlSelf->__PVT__s[0U]);
                            vlSelf->__PVT__s[0U] = 
                                (0x300000U | (0xffc1ffffU 
                                              & vlSelf->__PVT__s[0U]));
                            vlSelf->__PVT__s[1U] = 
                                (0x8000000U | vlSelf->__PVT__s[1U]);
                            vlSelf->__PVT__s[1U] = 
                                (0x2000000U | (0xfcffffffU 
                                               & vlSelf->__PVT__s[1U]));
                            vlSelf->__PVT__s[3U] = 
                                (0x1000000U | vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[3U] = 
                                ((0x7fffffffU & vlSelf->__PVT__s[3U]) 
                                 | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                    << 0x1fU));
                            vlSelf->__PVT__s[4U] = 
                                ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                 | (0xffffffU & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                                 >> 1U)));
                            if ((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                vlSelf->__PVT__s[3U] 
                                    = (0x7fffffffU 
                                       & vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[4U] 
                                    = (8U | (0xffffe0U 
                                             & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffe0fffU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 0xcU));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? 0U : 3U) 
                                          << 0x14U));
                                vlSelf->__PVT__s[2U] = 4U;
                            } else {
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffe0fffU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 0xcU));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                            ? 0U : 3U) 
                                          << 0x14U));
                                vlSelf->__PVT__s[2U] = 4U;
                            }
                        }
                    }
                } else if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                        if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                            vlSelf->seq_last = ((7U 
                                                 == 
                                                 (0xfU 
                                                  & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))
                                                 ? 
                                                (2U 
                                                 == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                 : 
                                                (1U 
                                                 == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)));
                            if (vlSymsp->TOP.big_endian) {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bm;
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                            } else {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bm;
                            }
                            if (((7U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                 & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                vlSelf->__PVT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[4U] 
                                    = (0x20000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x80U | vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (1U | (0xffffffc0U 
                                             & vlSelf->__PVT__s[3U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                             >> 1U)));
                                vlSelf->__PVT__s[3U] 
                                    = (0x800000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x81ffffffU 
                                       & vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x108000U | 
                                       (0xffc07fffU 
                                        & vlSelf->__PVT__s[3U]));
                            } else {
                                vlSelf->__PVT__s[0U] 
                                    = (2U | vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[0U] 
                                    = (0x320000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->__PVT__s[0U]));
                                vlSelf->__PVT__s[1U] 
                                    = (0x6000000U | 
                                       (0xf8ffffffU 
                                        & vlSelf->__PVT__s[1U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                             >> 1U)));
                                if ((0xbU == (0xfU 
                                              & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = (0x200000U 
                                           | (0xff8fffffU 
                                              & vlSelf->__PVT__s[1U]));
                                    vlSelf->__PVT__s[3U] 
                                        = ((0xffc07fffU 
                                            & vlSelf->__PVT__s[3U]) 
                                           | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__43) 
                                              << 0xfU));
                                } else if ((0xaU == 
                                            (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                } else {
                                    vlSelf->__PVT__s[3U] 
                                        = (0x7fffffffU 
                                           & vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[4U] 
                                        = (8U | (0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]));
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                }
                            }
                        } else {
                            vlSelf->seq_last = (((9U 
                                                  == 
                                                  (0xfU 
                                                   & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                                 | (6U 
                                                    == 
                                                    (0xfU 
                                                     & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))))
                                                 ? 
                                                (2U 
                                                 == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                 : 
                                                (1U 
                                                 == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)));
                            if (vlSymsp->TOP.big_endian) {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bn;
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                            } else {
                                vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                                    = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                                vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                                    = vlSelf->__PVT__unnamedblk1__DOT__bn;
                            }
                            if (((9U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                 & (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                vlSelf->__PVT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[4U] 
                                    = (0x20000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x80U | vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (1U | (0xffffffc0U 
                                             & vlSelf->__PVT__s[3U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                             >> 1U)));
                                vlSelf->__PVT__s[1U] 
                                    = (0x80000000U 
                                       | (0x7fffffffU 
                                          & vlSelf->__PVT__s[1U]));
                                vlSelf->__PVT__s[2U] = 8U;
                                vlSelf->__PVT__s[3U] 
                                    = ((0xffc07fffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__4) 
                                          << 0xfU));
                            } else if (((6U == (0xfU 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                        & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                                vlSelf->__PVT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[4U] 
                                    = (0x20000U | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x80U | vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (1U | (0xffffffc0U 
                                             & vlSelf->__PVT__s[3U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                             >> 1U)));
                                vlSelf->__PVT__s[3U] 
                                    = (0x800000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x81ffffffU 
                                       & vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = (0x108000U | 
                                       (0xffc07fffU 
                                        & vlSelf->__PVT__s[3U]));
                            } else {
                                vlSelf->__PVT__s[0U] 
                                    = (4U | vlSelf->__PVT__s[0U]);
                                vlSelf->__PVT__s[0U] 
                                    = (0x300000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->__PVT__s[0U]));
                                vlSelf->__PVT__s[1U] 
                                    = (0x8000000U | 
                                       vlSelf->__PVT__s[1U]);
                                vlSelf->__PVT__s[1U] 
                                    = (0x2000000U | 
                                       (0xfcffffffU 
                                        & vlSelf->__PVT__s[1U]));
                                vlSelf->__PVT__s[3U] 
                                    = (0x1000000U | 
                                       vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[3U] 
                                    = ((0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]) 
                                       | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                          << 0x1fU));
                                vlSelf->__PVT__s[4U] 
                                    = ((0xffffe0U & 
                                        vlSelf->__PVT__s[4U]) 
                                       | (0xffffffU 
                                          & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                             >> 1U)));
                                if ((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                                    vlSelf->__PVT__s[3U] 
                                        = (0x7fffffffU 
                                           & vlSelf->__PVT__s[3U]);
                                    vlSelf->__PVT__s[4U] 
                                        = (8U | (0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]));
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                } else {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                }
                            }
                        }
                    } else {
                        vlSelf->__PVT__s[0U] = (0x220000U 
                                                | (0xffc1ffffU 
                                                   & vlSelf->__PVT__s[0U]));
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xfffff000U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                       << 0xcU) 
                                                      | (0x1000U 
                                                         & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                            << 0xcU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                            << 7U)))));
                    }
                } else {
                    vlSelf->__PVT__s[0U] = (0x220000U 
                                            | (0xffc1ffffU 
                                               & vlSelf->__PVT__s[0U]));
                    vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                             & vlSelf->__PVT__s[0U]) 
                                            | (0xfffff000U 
                                               & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                   << 0xcU) 
                                                  | (0x1000U 
                                                     & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                        << 0xcU)))));
                    vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                             & vlSelf->__PVT__s[0U]) 
                                            | (0xffffff80U 
                                               & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                   << 7U) 
                                                  | (0x80U 
                                                     & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                        << 7U)))));
                }
            }
        } else if ((0x2000U & vlSelf->__PVT__d[4U])) {
            if ((0x1000U & vlSelf->__PVT__d[4U])) {
                vlSelf->seq_last = (1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step));
                if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                    vlSelf->__PVT__s[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[3U] = (0x80U | 
                                            vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0xdU | 
                                            (0xffffffc0U 
                                             & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[3U] = (0x800000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__Vfunc_RB__28__x = (7U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 4U));
                    vlSelf->__Vfunc_RB__28__Vfuncout 
                        = (0x20U | (IData)(vlSelf->__Vfunc_RB__28__x));
                    vlSelf->__PVT__s[3U] = ((0x81ffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__Vfunc_RB__28__Vfuncout) 
                                               << 0x19U));
                    vlSelf->__PVT__s[3U] = (0x108000U 
                                            | (0xffc07fffU 
                                               & vlSelf->__PVT__s[3U]));
                } else {
                    vlSelf->__PVT__s[1U] = (0x6000000U 
                                            | (0xf8ffffffU 
                                               & vlSelf->__PVT__s[1U]));
                    vlSelf->__PVT__s[1U] = (0x200000U 
                                            | (0xff8fffffU 
                                               & vlSelf->__PVT__s[1U]));
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__43) 
                                               << 0x1fU));
                    vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__s[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__43) 
                                                  >> 1U)));
                    vlSelf->__PVT__s[3U] = (0x800000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0x20000000U 
                                            | (0x81ffffffU 
                                               & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__42) 
                                               << 0xfU));
                }
            } else {
                vlSelf->seq_last = (1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step));
                if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                    vlSelf->__PVT__s[1U] = (0x8000000U 
                                            | vlSelf->__PVT__s[1U]);
                    vlSelf->__PVT__s[1U] = (0x2000000U 
                                            | (0xfcffffffU 
                                               & vlSelf->__PVT__s[1U]));
                    vlSelf->__PVT__s[1U] = (0x100000U 
                                            | (0xff8fffffU 
                                               & vlSelf->__PVT__s[1U]));
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__42) 
                                               << 0x1fU));
                    vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__s[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__42) 
                                                  >> 1U)));
                    vlSelf->__PVT__s[3U] = ((0xffc000ffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | (0xffffff00U 
                                               & (0x2100U 
                                                  | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__41) 
                                                     << 0xfU))));
                } else {
                    vlSelf->__PVT__s[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[3U] = (0x80U | 
                                            vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0xdU | 
                                            (0xffffffc0U 
                                             & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[3U] = (0x800000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0x20000000U 
                                            | (0x81ffffffU 
                                               & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[3U] = (0x8000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__Vfunc_RB__29__x = (7U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                    >> 4U));
                    vlSelf->__Vfunc_RB__29__Vfuncout 
                        = (0x20U | (IData)(vlSelf->__Vfunc_RB__29__x));
                    vlSelf->__PVT__s[3U] = ((0xffc0ffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__Vfunc_RB__29__Vfuncout) 
                                               << 0x10U));
                }
            }
        } else if ((0x1000U & vlSelf->__PVT__d[4U])) {
            vlSelf->seq_last = (1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step));
            if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[1U] = (0x400U | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[1U] = ((0xffff0fffU 
                                         & vlSelf->__PVT__s[1U]) 
                                        | (0xf000U 
                                           & vlSelf->__PVT__d[1U]));
                vlSelf->__PVT__s[3U] = (0x108000U | 
                                        (0xffc07fffU 
                                         & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[1U] = ((0xffffffdfU 
                                         & vlSelf->__PVT__s[1U]) 
                                        | (0x20U & 
                                           vlSelf->__PVT__d[1U]));
            } else {
                vlSelf->__PVT__s[1U] = (0x6000000U 
                                        | (0xf8ffffffU 
                                           & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[1U] = (0x200000U | 
                                        (0xff8fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__41) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__41) 
                                              >> 1U)));
                vlSelf->__PVT__s[3U] = (0x800000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x20000000U 
                                        | (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__40) 
                                           << 0xfU));
            }
        } else {
            vlSelf->seq_last = (1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step));
            if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[1U] = (0x2000000U 
                                        | (0xfcffffffU 
                                           & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[1U] = (0x100000U | 
                                        (0xff8fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__40) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__40) 
                                              >> 1U)));
                vlSelf->__PVT__s[3U] = ((0xffc000ffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | (0xffffff00U 
                                           & (0x2100U 
                                              | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__39) 
                                                 << 0xfU))));
            } else {
                vlSelf->__PVT__s[1U] = ((0xffff07ffU 
                                         & vlSelf->__PVT__s[1U]) 
                                        | (0xfffff800U 
                                           & (0x800U 
                                              | (0xf000U 
                                                 & vlSelf->__PVT__d[1U]))));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                              & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[1U] = ((0xffffffdfU 
                                         & vlSelf->__PVT__s[1U]) 
                                        | (0x20U & 
                                           vlSelf->__PVT__d[1U]));
            }
        }
    } else if ((0x4000U & vlSelf->__PVT__d[4U])) {
        if ((0x2000U & vlSelf->__PVT__d[4U])) {
            vlSelf->seq_last = (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step));
            if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[1U] = (0xe00000U | 
                                        (0xfc0fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0x400000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                                   & vlSelf->__PVT__s[3U]));
            } else if ((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[3U] = (0x80U | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0xffffffc0U 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((5U == (0xfU 
                                                   & (vlSelf->__PVT__d[4U] 
                                                      >> 0xcU)))
                                            ? 9U : 
                                           ((6U == 
                                             (0xfU 
                                              & (vlSelf->__PVT__d[4U] 
                                                 >> 0xcU)))
                                             ? 0xaU
                                             : 0xbU)));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                              & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[1U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[1U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_h926d5c33__5) 
                                           << 0x1fU));
                vlSelf->__PVT__s[2U] = (((IData)(vlSelf->__VdfgExtracted_h926d5c33__5) 
                                         >> 1U) | ((IData)(
                                                           (vlSelf->__VdfgExtracted_h926d5c33__5 
                                                            >> 0x20U)) 
                                                   << 0x1fU));
                vlSelf->__PVT__s[3U] = (0x108000U | 
                                        (0xffc07fffU 
                                         & vlSelf->__PVT__s[3U]));
            } else {
                vlSelf->__PVT__s[1U] = (0x4000000U 
                                        | (0xf8ffffffU 
                                           & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[1U] = (0x600000U | 
                                        (0xff8fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0xc00000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x20000000U 
                                        | (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]));
            }
        } else if ((0x1000U & vlSelf->__PVT__d[4U])) {
            vlSelf->seq_last = (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step));
            if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[1U] = (0xe00000U | 
                                        (0xfc0fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0x400000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                                   & vlSelf->__PVT__s[3U]));
            } else if ((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[3U] = (0x80U | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0xffffffc0U 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((5U == (0xfU 
                                                   & (vlSelf->__PVT__d[4U] 
                                                      >> 0xcU)))
                                            ? 9U : 
                                           ((6U == 
                                             (0xfU 
                                              & (vlSelf->__PVT__d[4U] 
                                                 >> 0xcU)))
                                             ? 0xaU
                                             : 0xbU)));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                              & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[1U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[1U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_h926d5c33__5) 
                                           << 0x1fU));
                vlSelf->__PVT__s[2U] = (((IData)(vlSelf->__VdfgExtracted_h926d5c33__5) 
                                         >> 1U) | ((IData)(
                                                           (vlSelf->__VdfgExtracted_h926d5c33__5 
                                                            >> 0x20U)) 
                                                   << 0x1fU));
                vlSelf->__PVT__s[3U] = (0x108000U | 
                                        (0xffc07fffU 
                                         & vlSelf->__PVT__s[3U]));
            } else {
                vlSelf->__PVT__s[1U] = (0x4000000U 
                                        | (0xf8ffffffU 
                                           & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[1U] = (0x600000U | 
                                        (0xff8fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0xc00000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x20000000U 
                                        | (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]));
            }
        } else {
            vlSelf->seq_last = (1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step));
            if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[1U] = (0xe00000U | 
                                        (0xfc0fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0x400000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                                   & vlSelf->__PVT__s[3U]));
            } else {
                vlSelf->__PVT__s[4U] = (0xf1ffffU & 
                                        vlSelf->__PVT__s[4U]);
                vlSelf->__PVT__s[3U] = (0x4aU | (0xffffff80U 
                                                 & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                              & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[1U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[1U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_h926d5c33__4) 
                                           << 0x1fU));
                vlSelf->__PVT__s[2U] = (((IData)(vlSelf->__VdfgExtracted_h926d5c33__4) 
                                         >> 1U) | ((IData)(
                                                           (vlSelf->__VdfgExtracted_h926d5c33__4 
                                                            >> 0x20U)) 
                                                   << 0x1fU));
                vlSelf->__PVT__s[1U] = (0x20000000U 
                                        | vlSelf->__PVT__s[1U]);
            }
        }
    } else if ((0x2000U & vlSelf->__PVT__d[4U])) {
        if ((0x1000U & vlSelf->__PVT__d[4U])) {
            vlSelf->seq_last = (3U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step));
            if ((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[1U] = (0x800000U | 
                                        (0xfc0fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__38) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__38) 
                                              >> 1U)));
                vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                                   & vlSelf->__PVT__s[3U]));
            } else if ((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[4U] = (0xf1ffffU & 
                                        vlSelf->__PVT__s[4U]);
                vlSelf->__PVT__s[3U] = (0x4aU | (0xffffff80U 
                                                 & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                              & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[3U] = (0x800000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x20000000U 
                                        | (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[1U] = (0x20000000U 
                                        | vlSelf->__PVT__s[1U]);
            } else if ((2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[3U] = (0x80U | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0xaU | (0xffffffc0U 
                                                & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                              & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[1U] = (0x80000000U 
                                        | (0x7fffffffU 
                                           & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[2U] = 0x80U;
                vlSelf->__PVT__s[3U] = (0x108000U | 
                                        (0xffc07fffU 
                                         & vlSelf->__PVT__s[3U]));
            } else {
                vlSelf->__PVT__s[1U] = (0x4000000U 
                                        | (0xf8ffffffU 
                                           & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[1U] = (0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__39) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__39) 
                                              >> 1U)));
                vlSelf->__PVT__s[3U] = (0x800000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x20000000U 
                                        | (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]));
            }
        } else {
            vlSelf->seq_last = (4U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step));
            vlSelf->__PVT__s[1U] = ((0xfcffffffU & 
                                     vlSelf->__PVT__s[1U]) 
                                    | (((1U == (0xfU 
                                                & (vlSelf->__PVT__d[4U] 
                                                   >> 0xcU)))
                                         ? 1U : 2U) 
                                       << 0x18U));
            vlSelf->__PVT__s[1U] = (0x800000U | (0xff0fffffU 
                                                 & vlSelf->__PVT__s[1U]));
            if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[3U] = (0x80U | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (1U | (0xffffffc0U 
                                              & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__35) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__35) 
                                              >> 1U)));
                vlSelf->__PVT__s[1U] = (0x80000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[2U] = ((1U == (0xfU 
                                                & (vlSelf->__PVT__d[4U] 
                                                   >> 0xcU)))
                                         ? 2U : 4U);
                vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__2) 
                                           << 0xfU));
            } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                    vlSelf->__PVT__s[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[3U] = (0x80U | 
                                            vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (1U | (0xffffffc0U 
                                                  & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__35) 
                                               << 0x1fU));
                    vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__s[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__35) 
                                                  >> 1U)));
                    vlSelf->__PVT__s[1U] = (0x80000000U 
                                            | vlSelf->__PVT__s[1U]);
                    vlSelf->__PVT__s[2U] = ((1U == 
                                             (0xfU 
                                              & (vlSelf->__PVT__d[4U] 
                                                 >> 0xcU)))
                                             ? 2U : 4U);
                    vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__38) 
                                               << 0xfU));
                } else {
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                            & vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                                  & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[3U] = (0x800000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0x22000000U 
                                            | (0x81ffffffU 
                                               & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[1U] = ((0xfffffc3fU 
                                             & vlSelf->__PVT__s[1U]) 
                                            | (((1U 
                                                 == 
                                                 (0xfU 
                                                  & (vlSelf->__PVT__d[4U] 
                                                     >> 0xcU)))
                                                 ? 6U
                                                 : 7U) 
                                               << 6U));
                    vlSelf->__PVT__s[1U] = (0x20U | 
                                            vlSelf->__PVT__s[1U]);
                }
            } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__34) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__34) 
                                              >> 1U)));
                vlSelf->__PVT__s[3U] = (0x2300U | (0xffff80ffU 
                                                   & vlSelf->__PVT__s[3U]));
                if (vlSelf->__VdfgExtracted_h53a1fd62__0) {
                    vlSelf->__PVT__s[1U] = (0x300000U 
                                            | (0xff8fffffU 
                                               & vlSelf->__PVT__s[1U]));
                    vlSelf->__PVT__s[2U] = ((1U == 
                                             (0xfU 
                                              & (vlSelf->__PVT__d[4U] 
                                                 >> 0xcU)))
                                             ? 2U : 4U);
                }
            } else {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__34) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__34) 
                                              >> 1U)));
                vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                                   & vlSelf->__PVT__s[3U]));
            }
        }
    } else if ((0x1000U & vlSelf->__PVT__d[4U])) {
        vlSelf->seq_last = (4U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step));
        vlSelf->__PVT__s[1U] = ((0xfcffffffU & vlSelf->__PVT__s[1U]) 
                                | (((1U == (0xfU & 
                                            (vlSelf->__PVT__d[4U] 
                                             >> 0xcU)))
                                     ? 1U : 2U) << 0x18U));
        vlSelf->__PVT__s[1U] = (0x800000U | (0xff0fffffU 
                                             & vlSelf->__PVT__s[1U]));
        if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
            vlSelf->__PVT__s[4U] = (0x20000U | (0xf1ffffU 
                                                & vlSelf->__PVT__s[4U]));
            vlSelf->__PVT__s[3U] = (0x80U | vlSelf->__PVT__s[3U]);
            vlSelf->__PVT__s[3U] = (1U | (0xffffffc0U 
                                          & vlSelf->__PVT__s[3U]));
            vlSelf->__PVT__s[3U] = (0x1000000U | vlSelf->__PVT__s[3U]);
            vlSelf->__PVT__s[3U] = ((0x7fffffffU & 
                                     vlSelf->__PVT__s[3U]) 
                                    | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__35) 
                                       << 0x1fU));
            vlSelf->__PVT__s[4U] = ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                    | (0xffffffU & 
                                       ((IData)(vlSelf->__VdfgExtracted_h69b8961f__35) 
                                        >> 1U)));
            vlSelf->__PVT__s[1U] = (0x80000000U | vlSelf->__PVT__s[1U]);
            vlSelf->__PVT__s[2U] = ((1U == (0xfU & 
                                            (vlSelf->__PVT__d[4U] 
                                             >> 0xcU)))
                                     ? 2U : 4U);
            vlSelf->__PVT__s[3U] = ((0xffc07fffU & 
                                     vlSelf->__PVT__s[3U]) 
                                    | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__2) 
                                       << 0xfU));
        } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
            if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
                vlSelf->__PVT__s[4U] = (0x20000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[3U] = (0x80U | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (1U | (0xffffffc0U 
                                              & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__35) 
                                           << 0x1fU));
                vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                         & vlSelf->__PVT__s[4U]) 
                                        | (0xffffffU 
                                           & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__35) 
                                              >> 1U)));
                vlSelf->__PVT__s[1U] = (0x80000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[2U] = ((1U == (0xfU 
                                                & (vlSelf->__PVT__d[4U] 
                                                   >> 0xcU)))
                                         ? 2U : 4U);
                vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__38) 
                                           << 0xfU));
            } else {
                vlSelf->__PVT__s[3U] = (0x1000000U 
                                        | vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                        & vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[4U] = (8U | (0xffffe0U 
                                              & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[3U] = (0x800000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x22000000U 
                                        | (0x81ffffffU 
                                           & vlSelf->__PVT__s[3U]));
                vlSelf->__PVT__s[1U] = ((0xfffffc3fU 
                                         & vlSelf->__PVT__s[1U]) 
                                        | (((1U == 
                                             (0xfU 
                                              & (vlSelf->__PVT__d[4U] 
                                                 >> 0xcU)))
                                             ? 6U : 7U) 
                                           << 6U));
                vlSelf->__PVT__s[1U] = (0x20U | vlSelf->__PVT__s[1U]);
            }
        } else if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))) {
            vlSelf->__PVT__s[1U] = (0x8000000U | vlSelf->__PVT__s[1U]);
            vlSelf->__PVT__s[3U] = (0x1000000U | vlSelf->__PVT__s[3U]);
            vlSelf->__PVT__s[3U] = ((0x7fffffffU & 
                                     vlSelf->__PVT__s[3U]) 
                                    | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__34) 
                                       << 0x1fU));
            vlSelf->__PVT__s[4U] = ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                    | (0xffffffU & 
                                       ((IData)(vlSelf->__VdfgExtracted_h69b8961f__34) 
                                        >> 1U)));
            vlSelf->__PVT__s[3U] = (0x2300U | (0xffff80ffU 
                                               & vlSelf->__PVT__s[3U]));
            if (vlSelf->__VdfgExtracted_h53a1fd62__0) {
                vlSelf->__PVT__s[1U] = (0x300000U | 
                                        (0xff8fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[2U] = ((1U == (0xfU 
                                                & (vlSelf->__PVT__d[4U] 
                                                   >> 0xcU)))
                                         ? 2U : 4U);
            }
        } else {
            vlSelf->__PVT__s[1U] = (0x8000000U | vlSelf->__PVT__s[1U]);
            vlSelf->__PVT__s[3U] = (0x1000000U | vlSelf->__PVT__s[3U]);
            vlSelf->__PVT__s[3U] = ((0x7fffffffU & 
                                     vlSelf->__PVT__s[3U]) 
                                    | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__34) 
                                       << 0x1fU));
            vlSelf->__PVT__s[4U] = ((0xffffe0U & vlSelf->__PVT__s[4U]) 
                                    | (0xffffffU & 
                                       ((IData)(vlSelf->__VdfgExtracted_hf058a02d__34) 
                                        >> 1U)));
            vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                               & vlSelf->__PVT__s[3U]));
        }
    } else if ((1U & vlSelf->__PVT__d[0U])) {
        vlSelf->seq_last = (1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step));
        vlSelf->__PVT__unnamedblk1__DOT__bn = ((0x10U 
                                                & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                   >> 4U)) 
                                               | (0xeU 
                                                  & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                     >> 8U)));
        vlSelf->__PVT__unnamedblk1__DOT__bm = ((0x10U 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)) 
                                               | (0xeU 
                                                  & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                                                     >> 4U)));
        vlSelf->__PVT__s[4U] = (0xa0000U | (0xf1ffffU 
                                            & vlSelf->__PVT__s[4U]));
        vlSelf->__PVT__s[0U] = (0x800000U | vlSelf->__PVT__s[0U]);
        if ((8U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((1U & (~ ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir) 
                          >> 2U)))) {
                vlSelf->seq_last = ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))
                                     ? ((7U == (0xfU 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))
                                         ? (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                         : (1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))
                                     : (((9U == (0xfU 
                                                 & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                         | (6U == (0xfU 
                                                   & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))))
                                         ? (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                         : (1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))));
            }
            if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                vlSelf->__PVT__s[0U] = (0x220000U | 
                                        (0xffc1ffffU 
                                         & vlSelf->__PVT__s[0U]));
                vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xfffff000U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                               << 0xcU) 
                                              | (0x1000U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                    << 0xcU)))));
                vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xffffff80U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                               << 7U) 
                                              | (0x80U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                    << 7U)))));
            } else if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if (vlSymsp->TOP.big_endian) {
                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                        = vlSelf->__PVT__unnamedblk1__DOT__bm;
                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                } else {
                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                        = vlSelf->__PVT__unnamedblk1__DOT__bm;
                }
                if (((7U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                     & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                    vlSelf->__PVT__s[0U] = (0xff7fffffU 
                                            & vlSelf->__PVT__s[0U]);
                    vlSelf->__PVT__s[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[3U] = (0x80U | 
                                            vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (1U | (0xffffffc0U 
                                                  & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                               << 0x1fU));
                    vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__s[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                                  >> 1U)));
                    vlSelf->__PVT__s[3U] = (0x800000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0x81ffffffU 
                                            & vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0x108000U 
                                            | (0xffc07fffU 
                                               & vlSelf->__PVT__s[3U]));
                } else {
                    vlSelf->__PVT__s[0U] = (2U | vlSelf->__PVT__s[0U]);
                    vlSelf->__PVT__s[0U] = (0x320000U 
                                            | (0xffc1ffffU 
                                               & vlSelf->__PVT__s[0U]));
                    vlSelf->__PVT__s[1U] = (0x6000000U 
                                            | (0xf8ffffffU 
                                               & vlSelf->__PVT__s[1U]));
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                               << 0x1fU));
                    vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__s[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                                  >> 1U)));
                    if ((0xbU == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((0U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)) 
                                                   << 7U));
                        vlSelf->__PVT__s[1U] = (0x200000U 
                                                | (0xff8fffffU 
                                                   & vlSelf->__PVT__s[1U]));
                        vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__43) 
                                                   << 0xfU));
                    } else if ((0xaU == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((0U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 7U));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((0U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? 0U
                                                     : 3U) 
                                                   << 0x14U));
                        vlSelf->__PVT__s[2U] = 4U;
                    } else {
                        vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                                & vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[4U] = (8U 
                                                | (0xffffe0U 
                                                   & vlSelf->__PVT__s[4U]));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((1U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 7U));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((1U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? 0U
                                                     : 3U) 
                                                   << 0x14U));
                        vlSelf->__PVT__s[2U] = 4U;
                    }
                }
            } else {
                if (vlSymsp->TOP.big_endian) {
                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                        = vlSelf->__PVT__unnamedblk1__DOT__bn;
                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                } else {
                    vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                        = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                    vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                        = vlSelf->__PVT__unnamedblk1__DOT__bn;
                }
                if (((9U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                     & (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                    vlSelf->__PVT__s[0U] = (0xff7fffffU 
                                            & vlSelf->__PVT__s[0U]);
                    vlSelf->__PVT__s[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[3U] = (0x80U | 
                                            vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (1U | (0xffffffc0U 
                                                  & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                               << 0x1fU));
                    vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__s[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                                  >> 1U)));
                    vlSelf->__PVT__s[1U] = (0x80000000U 
                                            | (0x7fffffffU 
                                               & vlSelf->__PVT__s[1U]));
                    vlSelf->__PVT__s[2U] = 8U;
                    vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__4) 
                                               << 0xfU));
                } else if (((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                            & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                    vlSelf->__PVT__s[0U] = (0xff7fffffU 
                                            & vlSelf->__PVT__s[0U]);
                    vlSelf->__PVT__s[4U] = (0x20000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[3U] = (0x80U | 
                                            vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (1U | (0xffffffc0U 
                                                  & vlSelf->__PVT__s[3U]));
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                               << 0x1fU));
                    vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__s[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                                  >> 1U)));
                    vlSelf->__PVT__s[3U] = (0x800000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0x81ffffffU 
                                            & vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = (0x108000U 
                                            | (0xffc07fffU 
                                               & vlSelf->__PVT__s[3U]));
                } else {
                    vlSelf->__PVT__s[0U] = (4U | vlSelf->__PVT__s[0U]);
                    vlSelf->__PVT__s[0U] = (0x300000U 
                                            | (0xffc1ffffU 
                                               & vlSelf->__PVT__s[0U]));
                    vlSelf->__PVT__s[1U] = (0x8000000U 
                                            | vlSelf->__PVT__s[1U]);
                    vlSelf->__PVT__s[1U] = (0x2000000U 
                                            | (0xfcffffffU 
                                               & vlSelf->__PVT__s[1U]));
                    vlSelf->__PVT__s[3U] = (0x1000000U 
                                            | vlSelf->__PVT__s[3U]);
                    vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                               << 0x1fU));
                    vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                             & vlSelf->__PVT__s[4U]) 
                                            | (0xffffffU 
                                               & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                                  >> 1U)));
                    if ((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                        vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                                & vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[4U] = (8U 
                                                | (0xffffe0U 
                                                   & vlSelf->__PVT__s[4U]));
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((1U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 0xcU));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((1U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? 0U
                                                     : 3U) 
                                                   << 0x14U));
                        vlSelf->__PVT__s[2U] = 4U;
                    } else {
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((0U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 0xcU));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((0U 
                                                     == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                                     ? 0U
                                                     : 3U) 
                                                   << 0x14U));
                        vlSelf->__PVT__s[2U] = 4U;
                    }
                }
            }
        } else if ((4U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
            if ((2U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                if ((1U & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) {
                    vlSelf->seq_last = ((7U == (0xfU 
                                                & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))
                                         ? (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                         : (1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)));
                    if (vlSymsp->TOP.big_endian) {
                        vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                            = vlSelf->__PVT__unnamedblk1__DOT__bm;
                        vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                            = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                    } else {
                        vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                            = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bm));
                        vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                            = vlSelf->__PVT__unnamedblk1__DOT__bm;
                    }
                    if (((7U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                         & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                        vlSelf->__PVT__s[0U] = (0xff7fffffU 
                                                & vlSelf->__PVT__s[0U]);
                        vlSelf->__PVT__s[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                        vlSelf->__PVT__s[3U] = (0x80U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = (1U 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__s[3U]));
                        vlSelf->__PVT__s[3U] = (0x1000000U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                                   << 0x1fU));
                        vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__44) 
                                                      >> 1U)));
                        vlSelf->__PVT__s[3U] = (0x800000U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = (0x81ffffffU 
                                                & vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = (0x108000U 
                                                | (0xffc07fffU 
                                                   & vlSelf->__PVT__s[3U]));
                    } else {
                        vlSelf->__PVT__s[0U] = (2U 
                                                | vlSelf->__PVT__s[0U]);
                        vlSelf->__PVT__s[0U] = (0x320000U 
                                                | (0xffc1ffffU 
                                                   & vlSelf->__PVT__s[0U]));
                        vlSelf->__PVT__s[1U] = (0x6000000U 
                                                | (0xf8ffffffU 
                                                   & vlSelf->__PVT__s[1U]));
                        vlSelf->__PVT__s[3U] = (0x1000000U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                                   << 0x1fU));
                        vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(vlSelf->__VdfgExtracted_hf058a02d__45) 
                                                      >> 1U)));
                        if ((0xbU == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)) 
                                    << 7U));
                            vlSelf->__PVT__s[1U] = 
                                (0x200000U | (0xff8fffffU 
                                              & vlSelf->__PVT__s[1U]));
                            vlSelf->__PVT__s[3U] = 
                                ((0xffc07fffU & vlSelf->__PVT__s[3U]) 
                                 | ((IData)(vlSelf->__VdfgExtracted_hab4f17e2__43) 
                                    << 0xfU));
                        } else if ((0xaU == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 7U));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? 0U : 3U) << 0x14U));
                            vlSelf->__PVT__s[2U] = 4U;
                        } else {
                            vlSelf->__PVT__s[3U] = 
                                (0x7fffffffU & vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[4U] = 
                                (8U | (0xffffe0U & 
                                       vlSelf->__PVT__s[4U]));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 7U));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? 0U : 3U) << 0x14U));
                            vlSelf->__PVT__s[2U] = 4U;
                        }
                    }
                } else {
                    vlSelf->seq_last = (((9U == (0xfU 
                                                 & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                         | (6U == (0xfU 
                                                   & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))))
                                         ? (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                         : (1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)));
                    if (vlSymsp->TOP.big_endian) {
                        vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                            = vlSelf->__PVT__unnamedblk1__DOT__bn;
                        vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                            = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                    } else {
                        vlSelf->__PVT__unnamedblk1__DOT__w_lo 
                            = (1U | (IData)(vlSelf->__PVT__unnamedblk1__DOT__bn));
                        vlSelf->__PVT__unnamedblk1__DOT__w_hi 
                            = vlSelf->__PVT__unnamedblk1__DOT__bn;
                    }
                    if (((9U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                         & (2U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                        vlSelf->__PVT__s[0U] = (0xff7fffffU 
                                                & vlSelf->__PVT__s[0U]);
                        vlSelf->__PVT__s[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                        vlSelf->__PVT__s[3U] = (0x80U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = (1U 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__s[3U]));
                        vlSelf->__PVT__s[3U] = (0x1000000U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                                   << 0x1fU));
                        vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__36) 
                                                      >> 1U)));
                        vlSelf->__PVT__s[1U] = (0x80000000U 
                                                | (0x7fffffffU 
                                                   & vlSelf->__PVT__s[1U]));
                        vlSelf->__PVT__s[2U] = 8U;
                        vlSelf->__PVT__s[3U] = ((0xffc07fffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_h5e5593d8__4) 
                                                   << 0xfU));
                    } else if (((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir))) 
                                & (0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step)))) {
                        vlSelf->__PVT__s[0U] = (0xff7fffffU 
                                                & vlSelf->__PVT__s[0U]);
                        vlSelf->__PVT__s[4U] = (0x20000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__s[4U]));
                        vlSelf->__PVT__s[3U] = (0x80U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = (1U 
                                                | (0xffffffc0U 
                                                   & vlSelf->__PVT__s[3U]));
                        vlSelf->__PVT__s[3U] = (0x1000000U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                                   << 0x1fU));
                        vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__37) 
                                                      >> 1U)));
                        vlSelf->__PVT__s[3U] = (0x800000U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = (0x81ffffffU 
                                                & vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = (0x108000U 
                                                | (0xffc07fffU 
                                                   & vlSelf->__PVT__s[3U]));
                    } else {
                        vlSelf->__PVT__s[0U] = (4U 
                                                | vlSelf->__PVT__s[0U]);
                        vlSelf->__PVT__s[0U] = (0x300000U 
                                                | (0xffc1ffffU 
                                                   & vlSelf->__PVT__s[0U]));
                        vlSelf->__PVT__s[1U] = (0x8000000U 
                                                | vlSelf->__PVT__s[1U]);
                        vlSelf->__PVT__s[1U] = (0x2000000U 
                                                | (0xfcffffffU 
                                                   & vlSelf->__PVT__s[1U]));
                        vlSelf->__PVT__s[3U] = (0x1000000U 
                                                | vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[3U] = ((0x7fffffffU 
                                                 & vlSelf->__PVT__s[3U]) 
                                                | ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                                   << 0x1fU));
                        vlSelf->__PVT__s[4U] = ((0xffffe0U 
                                                 & vlSelf->__PVT__s[4U]) 
                                                | (0xffffffU 
                                                   & ((IData)(vlSelf->__VdfgExtracted_h69b8961f__38) 
                                                      >> 1U)));
                        if ((6U == (0xfU & (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dq_ir)))) {
                            vlSelf->__PVT__s[3U] = 
                                (0x7fffffffU & vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[4U] = 
                                (8U | (0xffffe0U & 
                                       vlSelf->__PVT__s[4U]));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffe0fffU & vlSelf->__PVT__s[0U]) 
                                 | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 0xcU));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((1U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? 0U : 3U) << 0x14U));
                            vlSelf->__PVT__s[2U] = 4U;
                        } else {
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffe0fffU & vlSelf->__PVT__s[0U]) 
                                 | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 0xcU));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((0U == (IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step))
                                      ? 0U : 3U) << 0x14U));
                            vlSelf->__PVT__s[2U] = 4U;
                        }
                    }
                }
            } else {
                vlSelf->__PVT__s[0U] = (0x220000U | 
                                        (0xffc1ffffU 
                                         & vlSelf->__PVT__s[0U]));
                vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xfffff000U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                               << 0xcU) 
                                              | (0x1000U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                    << 0xcU)))));
                vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xffffff80U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                               << 7U) 
                                              | (0x80U 
                                                 & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                    << 7U)))));
            }
        } else {
            vlSelf->__PVT__s[0U] = (0x220000U | (0xffc1ffffU 
                                                 & vlSelf->__PVT__s[0U]));
            vlSelf->__PVT__s[0U] = ((0xfffe0fffU & 
                                     vlSelf->__PVT__s[0U]) 
                                    | (0xfffff000U 
                                       & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                           << 0xcU) 
                                          | (0x1000U 
                                             & ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                                << 0xcU)))));
            vlSelf->__PVT__s[0U] = ((0xfffff07fU & 
                                     vlSelf->__PVT__s[0U]) 
                                    | (0xffffff80U 
                                       & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                           << 7U) | 
                                          (0x80U & 
                                           ((IData)(vlSymsp->TOP.sh4_top__DOT__core__DOT__dec_step) 
                                            << 7U)))));
        }
    }
}
