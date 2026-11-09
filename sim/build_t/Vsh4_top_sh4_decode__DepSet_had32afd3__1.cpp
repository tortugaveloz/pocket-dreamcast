// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_top.h for the primary calling header

#include "Vsh4_top__pch.h"
#include "Vsh4_top__Syms.h"
#include "Vsh4_top_sh4_decode.h"

VL_INLINE_OPT void Vsh4_top_sh4_decode___ico_sequent__TOP__sh4_top__DOT__core__DOT__decs__0(Vsh4_top_sh4_decode* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+          Vsh4_top_sh4_decode___ico_sequent__TOP__sh4_top__DOT__core__DOT__decs__0\n"); );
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
                    if ((0U == (7U & ((IData)(1U) + 
                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                        << 0x1fU) | 
                                       (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                        >> 1U)))))) {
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
                                                | ((0x20000U 
                                                    & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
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
                        = ((0x10U & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                     >> 0x15U)) | (0xeU 
                                                   & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                      >> 0x19U)));
                    vlSelf->__PVT__unnamedblk1__DOT__bm 
                        = ((0x10U & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                     >> 0x11U)) | (0xeU 
                                                   & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                      >> 0x15U)));
                    vlSelf->__PVT__s[4U] = (0xa0000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[0U] = (0x800000U 
                                            | vlSelf->__PVT__s[0U]);
                    if ((0x100000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            vlSelf->__PVT__s[0U] = 
                                (0x220000U | (0xffc1ffffU 
                                              & vlSelf->__PVT__s[0U]));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffe0fffU & vlSelf->__PVT__s[0U]) 
                                 | (0xfffff000U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                    << 0xcU) 
                                                   | (0x1000U 
                                                      & (((IData)(1U) 
                                                          + 
                                                          (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           >> 1U)) 
                                                         << 0xcU)))));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (0xffffff80U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                    << 7U) 
                                                   | (0x80U 
                                                      & (((IData)(1U) 
                                                          + 
                                                          (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           >> 1U)) 
                                                         << 7U)))));
                        } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                            if ((IData)(((0xe0000U 
                                          == (0x1e0000U 
                                              & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                         & (0U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))))) {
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
                                              & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                 >> 0x11U)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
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
                                            (0xfU & 
                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                              >> 0x11U)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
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
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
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
                            if ((IData)(((0x120000U 
                                          == (0x1e0000U 
                                              & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                         & (2U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))))) {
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
                            } else if ((IData)(((0xc0000U 
                                                 == 
                                                 (0x1e0000U 
                                                  & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                                & (0U 
                                                   == 
                                                   (7U 
                                                    & ((IData)(1U) 
                                                       + 
                                                       ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         << 0x1fU) 
                                                        | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           >> 1U)))))))) {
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
                                if ((6U == (0xfU & 
                                            (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                             >> 0x11U)))) {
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
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                } else {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                }
                            }
                        }
                    } else if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                if ((IData)(((0xe0000U 
                                              == (0x1e0000U 
                                                  & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                             & (0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))))) {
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
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x11U)))) {
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffff07fU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((0U 
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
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
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x11U)))) {
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffff07fU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((0U 
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 7U));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((0U 
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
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
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 7U));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((1U 
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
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
                                if ((IData)(((0x120000U 
                                              == (0x1e0000U 
                                                  & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                             & (2U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))))) {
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
                                } else if ((IData)(
                                                   ((0xc0000U 
                                                     == 
                                                     (0x1e0000U 
                                                      & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                                    & (0U 
                                                       == 
                                                       (7U 
                                                        & ((IData)(1U) 
                                                           + 
                                                           ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             << 0x1fU) 
                                                            | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                               >> 1U)))))))) {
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
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0x11U)))) {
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
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 0xcU));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((1U 
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
                                                    ? 0U
                                                    : 3U) 
                                                  << 0x14U));
                                        vlSelf->__PVT__s[2U] = 4U;
                                    } else {
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffe0fffU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((0U 
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 0xcU));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((0U 
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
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
                                                      & (((IData)(1U) 
                                                          + 
                                                          (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           >> 1U)) 
                                                         << 0xcU)))));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (0xffffff80U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                    << 7U) 
                                                   | (0x80U 
                                                      & (((IData)(1U) 
                                                          + 
                                                          (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           >> 1U)) 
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
                                                         & (((IData)(1U) 
                                                             + 
                                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                              >> 1U)) 
                                                            << 0xcU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & (((IData)(1U) 
                                                             + 
                                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                              >> 1U)) 
                                                            << 7U)))));
                    }
                }
            } else if ((1U & vlSelf->__PVT__d[0U])) {
                vlSelf->__PVT__unnamedblk1__DOT__bn 
                    = ((0x10U & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U)) | (0xeU 
                                               & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                  >> 0x19U)));
                vlSelf->__PVT__unnamedblk1__DOT__bm 
                    = ((0x10U & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x11U)) | (0xeU 
                                               & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                  >> 0x15U)));
                vlSelf->__PVT__s[4U] = (0xa0000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[0U] = (0x800000U | 
                                        vlSelf->__PVT__s[0U]);
                if ((0x100000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        vlSelf->__PVT__s[0U] = (0x220000U 
                                                | (0xffc1ffffU 
                                                   & vlSelf->__PVT__s[0U]));
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xfffff000U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                       << 0xcU) 
                                                      | (0x1000U 
                                                         & (((IData)(1U) 
                                                             + 
                                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                              >> 1U)) 
                                                            << 0xcU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & (((IData)(1U) 
                                                             + 
                                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                              >> 1U)) 
                                                            << 7U)))));
                    } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                        if ((IData)(((0xe0000U == (0x1e0000U 
                                                   & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                     & (0U == (7U & 
                                               ((IData)(1U) 
                                                + (
                                                   (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    << 0x1fU) 
                                                   | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      >> 1U)))))))) {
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
                            if ((0xbU == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                  >> 0x11U)))) {
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffff07fU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((0U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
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
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x11U)))) {
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffff07fU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((0U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 7U));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((0U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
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
                                       | (((1U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 7U));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((1U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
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
                        if ((IData)(((0x120000U == 
                                      (0x1e0000U & 
                                       vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                     & (2U == (7U & 
                                               ((IData)(1U) 
                                                + (
                                                   (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    << 0x1fU) 
                                                   | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      >> 1U)))))))) {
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
                        } else if ((IData)(((0xc0000U 
                                             == (0x1e0000U 
                                                 & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                            & (0U == 
                                               (7U 
                                                & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))))) {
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
                            if ((6U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                >> 0x11U)))) {
                                vlSelf->__PVT__s[3U] 
                                    = (0x7fffffffU 
                                       & vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[4U] 
                                    = (8U | (0xffffe0U 
                                             & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffe0fffU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((1U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 0xcU));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((1U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                            ? 0U : 3U) 
                                          << 0x14U));
                                vlSelf->__PVT__s[2U] = 4U;
                            } else {
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffe0fffU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((0U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 0xcU));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((0U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                            ? 0U : 3U) 
                                          << 0x14U));
                                vlSelf->__PVT__s[2U] = 4U;
                            }
                        }
                    }
                } else if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                            if ((IData)(((0xe0000U 
                                          == (0x1e0000U 
                                              & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                         & (0U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))))) {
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
                                              & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                 >> 0x11U)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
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
                                            (0xfU & 
                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                              >> 0x11U)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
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
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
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
                            if ((IData)(((0x120000U 
                                          == (0x1e0000U 
                                              & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                         & (2U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))))) {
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
                            } else if ((IData)(((0xc0000U 
                                                 == 
                                                 (0x1e0000U 
                                                  & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                                & (0U 
                                                   == 
                                                   (7U 
                                                    & ((IData)(1U) 
                                                       + 
                                                       ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         << 0x1fU) 
                                                        | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           >> 1U)))))))) {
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
                                if ((6U == (0xfU & 
                                            (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                             >> 0x11U)))) {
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
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                } else {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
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
                                                         & (((IData)(1U) 
                                                             + 
                                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                              >> 1U)) 
                                                            << 0xcU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & (((IData)(1U) 
                                                             + 
                                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                              >> 1U)) 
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
                                                     & (((IData)(1U) 
                                                         + 
                                                         (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)) 
                                                        << 0xcU)))));
                    vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                             & vlSelf->__PVT__s[0U]) 
                                            | (0xffffff80U 
                                               & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                   << 7U) 
                                                  | (0x80U 
                                                     & (((IData)(1U) 
                                                         + 
                                                         (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)) 
                                                        << 7U)))));
                }
            }
        } else if ((0x2000U & vlSelf->__PVT__d[4U])) {
            if ((0x1000U & vlSelf->__PVT__d[4U])) {
                if ((0U == (7U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                  << 0x1fU) 
                                                 | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    >> 1U)))))) {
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
                    vlSelf->__Vfunc_RB__206__x = (7U 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x15U));
                    vlSelf->__Vfunc_RB__206__Vfuncout 
                        = (0x20U | (IData)(vlSelf->__Vfunc_RB__206__x));
                    vlSelf->__PVT__s[3U] = ((0x81ffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__Vfunc_RB__206__Vfuncout) 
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
            } else if ((0U == (7U & ((IData)(1U) + 
                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       << 0x1fU) | 
                                      (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       >> 1U)))))) {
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
                vlSelf->__Vfunc_RB__207__x = (7U & 
                                              (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                               >> 0x15U));
                vlSelf->__Vfunc_RB__207__Vfuncout = 
                    (0x20U | (IData)(vlSelf->__Vfunc_RB__207__x));
                vlSelf->__PVT__s[3U] = ((0xffc0ffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__Vfunc_RB__207__Vfuncout) 
                                           << 0x10U));
            }
        } else if ((0x1000U & vlSelf->__PVT__d[4U])) {
            if ((0U == (7U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                              << 0x1fU) 
                                             | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U)))))) {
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
        } else if ((0U == (7U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))))) {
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
            if ((0U == (7U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                              << 0x1fU) 
                                             | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U)))))) {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[1U] = (0xe00000U | 
                                        (0xfc0fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0x400000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                                   & vlSelf->__PVT__s[3U]));
            } else if ((1U == (7U & ((IData)(1U) + 
                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       << 0x1fU) | 
                                      (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       >> 1U)))))) {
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
            if ((0U == (7U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                              << 0x1fU) 
                                             | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U)))))) {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[1U] = (0xe00000U | 
                                        (0xfc0fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0x400000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                                   & vlSelf->__PVT__s[3U]));
            } else if ((1U == (7U & ((IData)(1U) + 
                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       << 0x1fU) | 
                                      (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       >> 1U)))))) {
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
        } else if ((0U == (7U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))))) {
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
            if ((0U == (7U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                              << 0x1fU) 
                                             | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U)))))) {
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
            } else if ((1U == (7U & ((IData)(1U) + 
                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       << 0x1fU) | 
                                      (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       >> 1U)))))) {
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
            } else if ((2U == (7U & ((IData)(1U) + 
                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       << 0x1fU) | 
                                      (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       >> 1U)))))) {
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
            if ((4U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       << 0x1fU) | 
                                      (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       >> 1U))))) {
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
            } else if ((2U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                              << 0x1fU) 
                                             | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U))))) {
                if ((1U & ((IData)(1U) + (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                          >> 1U)))) {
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
            } else if ((1U & ((IData)(1U) + (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                             >> 1U)))) {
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
        if ((4U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                   << 0x1fU) | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U))))) {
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
        } else if ((2U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                          << 0x1fU) 
                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                            >> 1U))))) {
            if ((1U & ((IData)(1U) + (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                      >> 1U)))) {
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
        } else if ((1U & ((IData)(1U) + (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                         >> 1U)))) {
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
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0x15U)) 
                                               | (0xeU 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x19U)));
        vlSelf->__PVT__unnamedblk1__DOT__bm = ((0x10U 
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0x11U)) 
                                               | (0xeU 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x15U)));
        vlSelf->__PVT__s[4U] = (0xa0000U | (0xf1ffffU 
                                            & vlSelf->__PVT__s[4U]));
        vlSelf->__PVT__s[0U] = (0x800000U | vlSelf->__PVT__s[0U]);
        if ((0x100000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                vlSelf->__PVT__s[0U] = (0x220000U | 
                                        (0xffc1ffffU 
                                         & vlSelf->__PVT__s[0U]));
                vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xfffff000U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                               << 0xcU) 
                                              | (0x1000U 
                                                 & (((IData)(1U) 
                                                     + 
                                                     (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      >> 1U)) 
                                                    << 0xcU)))));
                vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xffffff80U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                               << 7U) 
                                              | (0x80U 
                                                 & (((IData)(1U) 
                                                     + 
                                                     (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      >> 1U)) 
                                                    << 7U)))));
            } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                if ((IData)(((0xe0000U == (0x1e0000U 
                                           & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                             & (0U == (7U & ((IData)(1U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))))))) {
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
                    if ((0xbU == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                          >> 0x11U)))) {
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((0U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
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
                    } else if ((0xaU == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                 >> 0x11U)))) {
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((0U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 7U));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((0U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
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
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 7U));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((1U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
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
                if ((IData)(((0x120000U == (0x1e0000U 
                                            & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                             & (2U == (7U & ((IData)(1U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))))))) {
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
                } else if ((IData)(((0xc0000U == (0x1e0000U 
                                                  & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                    & (0U == (7U & 
                                              ((IData)(1U) 
                                               + ((
                                                   vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   << 0x1fU) 
                                                  | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     >> 1U)))))))) {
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
                    if ((6U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                        >> 0x11U)))) {
                        vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                                & vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[4U] = (8U 
                                                | (0xffffe0U 
                                                   & vlSelf->__PVT__s[4U]));
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((1U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 0xcU));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((1U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
                                                     ? 0U
                                                     : 3U) 
                                                   << 0x14U));
                        vlSelf->__PVT__s[2U] = 4U;
                    } else {
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((0U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 0xcU));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((0U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
                                                     ? 0U
                                                     : 3U) 
                                                   << 0x14U));
                        vlSelf->__PVT__s[2U] = 4U;
                    }
                }
            }
        } else if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                    if ((IData)(((0xe0000U == (0x1e0000U 
                                               & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                 & (0U == (7U & ((IData)(1U) 
                                                 + 
                                                 ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   << 0x1fU) 
                                                  | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     >> 1U)))))))) {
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
                        if ((0xbU == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                              >> 0x11U)))) {
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (((0U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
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
                        } else if ((0xaU == (0xfU & 
                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                              >> 0x11U)))) {
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (((0U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 7U));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((0U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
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
                                 | (((1U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 7U));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((1U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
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
                    if ((IData)(((0x120000U == (0x1e0000U 
                                                & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                 & (2U == (7U & ((IData)(1U) 
                                                 + 
                                                 ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   << 0x1fU) 
                                                  | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     >> 1U)))))))) {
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
                    } else if ((IData)(((0xc0000U == 
                                         (0x1e0000U 
                                          & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                        & (0U == (7U 
                                                  & ((IData)(1U) 
                                                     + 
                                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       << 0x1fU) 
                                                      | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         >> 1U)))))))) {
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
                        if ((6U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U)))) {
                            vlSelf->__PVT__s[3U] = 
                                (0x7fffffffU & vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[4U] = 
                                (8U | (0xffffe0U & 
                                       vlSelf->__PVT__s[4U]));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffe0fffU & vlSelf->__PVT__s[0U]) 
                                 | (((1U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 0xcU));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((1U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
                                      ? 0U : 3U) << 0x14U));
                            vlSelf->__PVT__s[2U] = 4U;
                        } else {
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffe0fffU & vlSelf->__PVT__s[0U]) 
                                 | (((0U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 0xcU));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((0U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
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
                                                 & (((IData)(1U) 
                                                     + 
                                                     (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      >> 1U)) 
                                                    << 0xcU)))));
                vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xffffff80U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                               << 7U) 
                                              | (0x80U 
                                                 & (((IData)(1U) 
                                                     + 
                                                     (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      >> 1U)) 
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
                                             & (((IData)(1U) 
                                                 + 
                                                 (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                  >> 1U)) 
                                                << 0xcU)))));
            vlSelf->__PVT__s[0U] = ((0xfffff07fU & 
                                     vlSelf->__PVT__s[0U]) 
                                    | (0xffffff80U 
                                       & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                           << 7U) | 
                                          (0x80U & 
                                           (((IData)(1U) 
                                             + (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U)) 
                                            << 7U)))));
        }
    }
}

VL_INLINE_OPT void Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__decs__0(Vsh4_top_sh4_decode* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+          Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__decs__0\n"); );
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
    CData/*5:0*/ __Vfunc_R__213__Vfuncout;
    __Vfunc_R__213__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__213__x;
    __Vfunc_R__213__x = 0;
    CData/*5:0*/ __Vfunc_R__214__Vfuncout;
    __Vfunc_R__214__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__214__x;
    __Vfunc_R__214__x = 0;
    CData/*5:0*/ __Vfunc_R__215__Vfuncout;
    __Vfunc_R__215__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__215__x;
    __Vfunc_R__215__x = 0;
    CData/*5:0*/ __Vfunc_R__216__Vfuncout;
    __Vfunc_R__216__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__216__x;
    __Vfunc_R__216__x = 0;
    CData/*5:0*/ __Vfunc_R__217__Vfuncout;
    __Vfunc_R__217__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__217__x;
    __Vfunc_R__217__x = 0;
    CData/*5:0*/ __Vfunc_R__218__Vfuncout;
    __Vfunc_R__218__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__218__x;
    __Vfunc_R__218__x = 0;
    CData/*5:0*/ __Vfunc_R__219__Vfuncout;
    __Vfunc_R__219__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__219__x;
    __Vfunc_R__219__x = 0;
    CData/*5:0*/ __Vfunc_R__220__Vfuncout;
    __Vfunc_R__220__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__220__x;
    __Vfunc_R__220__x = 0;
    CData/*5:0*/ __Vfunc_R__221__Vfuncout;
    __Vfunc_R__221__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__221__x;
    __Vfunc_R__221__x = 0;
    CData/*5:0*/ __Vfunc_R__222__Vfuncout;
    __Vfunc_R__222__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__222__x;
    __Vfunc_R__222__x = 0;
    CData/*5:0*/ __Vfunc_R__223__Vfuncout;
    __Vfunc_R__223__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__223__x;
    __Vfunc_R__223__x = 0;
    CData/*5:0*/ __Vfunc_R__226__Vfuncout;
    __Vfunc_R__226__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__226__x;
    __Vfunc_R__226__x = 0;
    CData/*5:0*/ __Vfunc_R__228__Vfuncout;
    __Vfunc_R__228__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__228__x;
    __Vfunc_R__228__x = 0;
    CData/*5:0*/ __Vfunc_R__229__Vfuncout;
    __Vfunc_R__229__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__229__x;
    __Vfunc_R__229__x = 0;
    CData/*5:0*/ __Vfunc_R__230__Vfuncout;
    __Vfunc_R__230__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__230__x;
    __Vfunc_R__230__x = 0;
    CData/*5:0*/ __Vfunc_R__231__Vfuncout;
    __Vfunc_R__231__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__231__x;
    __Vfunc_R__231__x = 0;
    CData/*5:0*/ __Vfunc_R__232__Vfuncout;
    __Vfunc_R__232__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__232__x;
    __Vfunc_R__232__x = 0;
    CData/*5:0*/ __Vfunc_R__233__Vfuncout;
    __Vfunc_R__233__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__233__x;
    __Vfunc_R__233__x = 0;
    CData/*5:0*/ __Vfunc_R__235__Vfuncout;
    __Vfunc_R__235__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__235__x;
    __Vfunc_R__235__x = 0;
    CData/*5:0*/ __Vfunc_R__236__Vfuncout;
    __Vfunc_R__236__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__236__x;
    __Vfunc_R__236__x = 0;
    CData/*5:0*/ __Vfunc_R__237__Vfuncout;
    __Vfunc_R__237__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__237__x;
    __Vfunc_R__237__x = 0;
    CData/*5:0*/ __Vfunc_R__238__Vfuncout;
    __Vfunc_R__238__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__238__x;
    __Vfunc_R__238__x = 0;
    CData/*5:0*/ __Vfunc_R__239__Vfuncout;
    __Vfunc_R__239__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__239__x;
    __Vfunc_R__239__x = 0;
    CData/*5:0*/ __Vfunc_R__240__Vfuncout;
    __Vfunc_R__240__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__240__x;
    __Vfunc_R__240__x = 0;
    CData/*5:0*/ __Vfunc_R__242__Vfuncout;
    __Vfunc_R__242__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__242__x;
    __Vfunc_R__242__x = 0;
    CData/*5:0*/ __Vfunc_R__243__Vfuncout;
    __Vfunc_R__243__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__243__x;
    __Vfunc_R__243__x = 0;
    CData/*5:0*/ __Vfunc_R__245__Vfuncout;
    __Vfunc_R__245__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__245__x;
    __Vfunc_R__245__x = 0;
    CData/*5:0*/ __Vfunc_R__246__Vfuncout;
    __Vfunc_R__246__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__246__x;
    __Vfunc_R__246__x = 0;
    CData/*5:0*/ __Vfunc_R__248__Vfuncout;
    __Vfunc_R__248__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__248__x;
    __Vfunc_R__248__x = 0;
    CData/*5:0*/ __Vfunc_R__249__Vfuncout;
    __Vfunc_R__249__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__249__x;
    __Vfunc_R__249__x = 0;
    CData/*5:0*/ __Vfunc_R__250__Vfuncout;
    __Vfunc_R__250__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__250__x;
    __Vfunc_R__250__x = 0;
    CData/*5:0*/ __Vfunc_R__251__Vfuncout;
    __Vfunc_R__251__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__251__x;
    __Vfunc_R__251__x = 0;
    CData/*5:0*/ __Vfunc_R__253__Vfuncout;
    __Vfunc_R__253__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__253__x;
    __Vfunc_R__253__x = 0;
    CData/*5:0*/ __Vfunc_R__254__Vfuncout;
    __Vfunc_R__254__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__254__x;
    __Vfunc_R__254__x = 0;
    CData/*5:0*/ __Vfunc_R__255__Vfuncout;
    __Vfunc_R__255__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__255__x;
    __Vfunc_R__255__x = 0;
    CData/*5:0*/ __Vfunc_R__256__Vfuncout;
    __Vfunc_R__256__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__256__x;
    __Vfunc_R__256__x = 0;
    CData/*5:0*/ __Vfunc_R__257__Vfuncout;
    __Vfunc_R__257__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__257__x;
    __Vfunc_R__257__x = 0;
    CData/*5:0*/ __Vfunc_R__258__Vfuncout;
    __Vfunc_R__258__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__258__x;
    __Vfunc_R__258__x = 0;
    CData/*5:0*/ __Vfunc_R__266__Vfuncout;
    __Vfunc_R__266__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__266__x;
    __Vfunc_R__266__x = 0;
    CData/*5:0*/ __Vfunc_R__268__Vfuncout;
    __Vfunc_R__268__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__268__x;
    __Vfunc_R__268__x = 0;
    CData/*5:0*/ __Vfunc_R__270__Vfuncout;
    __Vfunc_R__270__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__270__x;
    __Vfunc_R__270__x = 0;
    CData/*5:0*/ __Vfunc_R__272__Vfuncout;
    __Vfunc_R__272__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__272__x;
    __Vfunc_R__272__x = 0;
    CData/*5:0*/ __Vfunc_R__274__Vfuncout;
    __Vfunc_R__274__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__274__x;
    __Vfunc_R__274__x = 0;
    CData/*5:0*/ __Vfunc_R__275__Vfuncout;
    __Vfunc_R__275__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__275__x;
    __Vfunc_R__275__x = 0;
    CData/*5:0*/ __Vfunc_R__276__Vfuncout;
    __Vfunc_R__276__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__276__x;
    __Vfunc_R__276__x = 0;
    CData/*5:0*/ __Vfunc_R__277__Vfuncout;
    __Vfunc_R__277__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__277__x;
    __Vfunc_R__277__x = 0;
    CData/*5:0*/ __Vfunc_R__279__Vfuncout;
    __Vfunc_R__279__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__279__x;
    __Vfunc_R__279__x = 0;
    CData/*5:0*/ __Vfunc_R__281__Vfuncout;
    __Vfunc_R__281__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__281__x;
    __Vfunc_R__281__x = 0;
    CData/*5:0*/ __Vfunc_R__283__Vfuncout;
    __Vfunc_R__283__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__283__x;
    __Vfunc_R__283__x = 0;
    CData/*5:0*/ __Vfunc_R__285__Vfuncout;
    __Vfunc_R__285__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__285__x;
    __Vfunc_R__285__x = 0;
    CData/*5:0*/ __Vfunc_R__288__Vfuncout;
    __Vfunc_R__288__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__288__x;
    __Vfunc_R__288__x = 0;
    CData/*5:0*/ __Vfunc_R__290__Vfuncout;
    __Vfunc_R__290__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__290__x;
    __Vfunc_R__290__x = 0;
    CData/*5:0*/ __Vfunc_R__292__Vfuncout;
    __Vfunc_R__292__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__292__x;
    __Vfunc_R__292__x = 0;
    CData/*5:0*/ __Vfunc_R__294__Vfuncout;
    __Vfunc_R__294__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__294__x;
    __Vfunc_R__294__x = 0;
    CData/*5:0*/ __Vfunc_R__296__Vfuncout;
    __Vfunc_R__296__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__296__x;
    __Vfunc_R__296__x = 0;
    CData/*5:0*/ __Vfunc_R__298__Vfuncout;
    __Vfunc_R__298__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__298__x;
    __Vfunc_R__298__x = 0;
    CData/*5:0*/ __Vfunc_R__300__Vfuncout;
    __Vfunc_R__300__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__300__x;
    __Vfunc_R__300__x = 0;
    CData/*5:0*/ __Vfunc_R__302__Vfuncout;
    __Vfunc_R__302__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__302__x;
    __Vfunc_R__302__x = 0;
    CData/*5:0*/ __Vfunc_R__304__Vfuncout;
    __Vfunc_R__304__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__304__x;
    __Vfunc_R__304__x = 0;
    CData/*5:0*/ __Vfunc_R__306__Vfuncout;
    __Vfunc_R__306__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__306__x;
    __Vfunc_R__306__x = 0;
    CData/*5:0*/ __Vfunc_R__309__Vfuncout;
    __Vfunc_R__309__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__309__x;
    __Vfunc_R__309__x = 0;
    CData/*5:0*/ __Vfunc_R__310__Vfuncout;
    __Vfunc_R__310__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__310__x;
    __Vfunc_R__310__x = 0;
    CData/*5:0*/ __Vfunc_R__320__Vfuncout;
    __Vfunc_R__320__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__320__x;
    __Vfunc_R__320__x = 0;
    CData/*5:0*/ __Vfunc_R__321__Vfuncout;
    __Vfunc_R__321__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__321__x;
    __Vfunc_R__321__x = 0;
    CData/*5:0*/ __Vfunc_R__322__Vfuncout;
    __Vfunc_R__322__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__322__x;
    __Vfunc_R__322__x = 0;
    CData/*5:0*/ __Vfunc_R__323__Vfuncout;
    __Vfunc_R__323__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__323__x;
    __Vfunc_R__323__x = 0;
    CData/*5:0*/ __Vfunc_R__325__Vfuncout;
    __Vfunc_R__325__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__325__x;
    __Vfunc_R__325__x = 0;
    CData/*5:0*/ __Vfunc_R__326__Vfuncout;
    __Vfunc_R__326__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__326__x;
    __Vfunc_R__326__x = 0;
    CData/*5:0*/ __Vfunc_R__328__Vfuncout;
    __Vfunc_R__328__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__328__x;
    __Vfunc_R__328__x = 0;
    CData/*5:0*/ __Vfunc_R__329__Vfuncout;
    __Vfunc_R__329__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__329__x;
    __Vfunc_R__329__x = 0;
    CData/*5:0*/ __Vfunc_R__330__Vfuncout;
    __Vfunc_R__330__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__330__x;
    __Vfunc_R__330__x = 0;
    CData/*5:0*/ __Vfunc_R__332__Vfuncout;
    __Vfunc_R__332__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__332__x;
    __Vfunc_R__332__x = 0;
    CData/*5:0*/ __Vfunc_R__335__Vfuncout;
    __Vfunc_R__335__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__335__x;
    __Vfunc_R__335__x = 0;
    CData/*5:0*/ __Vfunc_R__336__Vfuncout;
    __Vfunc_R__336__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__336__x;
    __Vfunc_R__336__x = 0;
    CData/*5:0*/ __Vfunc_R__337__Vfuncout;
    __Vfunc_R__337__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__337__x;
    __Vfunc_R__337__x = 0;
    CData/*5:0*/ __Vfunc_R__338__Vfuncout;
    __Vfunc_R__338__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__338__x;
    __Vfunc_R__338__x = 0;
    CData/*5:0*/ __Vfunc_R__341__Vfuncout;
    __Vfunc_R__341__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__341__x;
    __Vfunc_R__341__x = 0;
    CData/*5:0*/ __Vfunc_R__343__Vfuncout;
    __Vfunc_R__343__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__343__x;
    __Vfunc_R__343__x = 0;
    CData/*5:0*/ __Vfunc_R__345__Vfuncout;
    __Vfunc_R__345__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__345__x;
    __Vfunc_R__345__x = 0;
    CData/*5:0*/ __Vfunc_R__347__Vfuncout;
    __Vfunc_R__347__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__347__x;
    __Vfunc_R__347__x = 0;
    CData/*5:0*/ __Vfunc_R__349__Vfuncout;
    __Vfunc_R__349__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__349__x;
    __Vfunc_R__349__x = 0;
    CData/*5:0*/ __Vfunc_R__351__Vfuncout;
    __Vfunc_R__351__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__351__x;
    __Vfunc_R__351__x = 0;
    CData/*5:0*/ __Vfunc_R__352__Vfuncout;
    __Vfunc_R__352__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__352__x;
    __Vfunc_R__352__x = 0;
    CData/*5:0*/ __Vfunc_R__353__Vfuncout;
    __Vfunc_R__353__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__353__x;
    __Vfunc_R__353__x = 0;
    CData/*5:0*/ __Vfunc_R__354__Vfuncout;
    __Vfunc_R__354__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__354__x;
    __Vfunc_R__354__x = 0;
    // Body
    vlSelf->__VdfgExtracted_h53a1fd62__0 = ((0xfU & 
                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                              >> 0x15U)) 
                                            == (0xfU 
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0x19U)));
    __Vfunc_R__328__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__328__Vfuncout = __Vfunc_R__328__x;
    vlSelf->__VdfgExtracted_hf058a02d__34 = __Vfunc_R__328__Vfuncout;
    __Vfunc_R__329__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__329__Vfuncout = __Vfunc_R__329__x;
    vlSelf->__VdfgExtracted_h69b8961f__34 = __Vfunc_R__329__Vfuncout;
    __Vfunc_R__330__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__330__Vfuncout = __Vfunc_R__330__x;
    vlSelf->__VdfgExtracted_hf058a02d__35 = __Vfunc_R__330__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__38 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__331__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__331__Vfuncout 
                        = vlSelf->__Vfunc_R__331__x;
                }(), (IData)(vlSelf->__Vfunc_R__331__Vfuncout)) 
                                                   << 1U));
    __Vfunc_R__332__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__332__Vfuncout = __Vfunc_R__332__x;
    vlSelf->__VdfgExtracted_h69b8961f__35 = __Vfunc_R__332__Vfuncout;
    vlSelf->__VdfgExtracted_h5e5593d8__2 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__333__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x15U));
                    vlSelf->__Vfunc_R__333__Vfuncout 
                        = vlSelf->__Vfunc_R__333__x;
                }(), (IData)(vlSelf->__Vfunc_R__333__Vfuncout)) 
                                                  << 1U));
    vlSelf->__VdfgExtracted_h5e5593d8__3 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__334__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x15U));
                    vlSelf->__Vfunc_R__334__Vfuncout 
                        = vlSelf->__Vfunc_R__334__x;
                }(), (IData)(vlSelf->__Vfunc_R__334__Vfuncout)) 
                                                  << 1U));
    __Vfunc_R__335__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__335__Vfuncout = __Vfunc_R__335__x;
    vlSelf->__VdfgExtracted_hf058a02d__36 = __Vfunc_R__335__Vfuncout;
    __Vfunc_R__336__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__336__Vfuncout = __Vfunc_R__336__x;
    vlSelf->__VdfgExtracted_hf058a02d__37 = __Vfunc_R__336__Vfuncout;
    __Vfunc_R__337__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__337__Vfuncout = __Vfunc_R__337__x;
    vlSelf->__VdfgExtracted_hf058a02d__38 = __Vfunc_R__337__Vfuncout;
    __Vfunc_R__338__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__338__Vfuncout = __Vfunc_R__338__x;
    vlSelf->__VdfgExtracted_hf058a02d__39 = __Vfunc_R__338__Vfuncout;
    vlSelf->__VdfgExtracted_h926d5c33__4 = (1ULL | 
                                            ((QData)((IData)(
                                                             ([&]() {
                            vlSelf->__Vfunc_zx8__339__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_zx8__339__Vfuncout 
                                = vlSelf->__Vfunc_zx8__339__x;
                        }(), vlSelf->__Vfunc_zx8__339__Vfuncout))) 
                                             << 1U));
    vlSelf->__VdfgExtracted_h926d5c33__5 = (1ULL | 
                                            ((QData)((IData)(
                                                             ([&]() {
                            vlSelf->__Vfunc_zx8__340__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_zx8__340__Vfuncout 
                                = vlSelf->__Vfunc_zx8__340__x;
                        }(), vlSelf->__Vfunc_zx8__340__Vfuncout))) 
                                             << 1U));
    __Vfunc_R__341__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__341__Vfuncout = __Vfunc_R__341__x;
    vlSelf->__VdfgExtracted_hf058a02d__40 = __Vfunc_R__341__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__39 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__342__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__342__Vfuncout 
                        = vlSelf->__Vfunc_R__342__x;
                }(), (IData)(vlSelf->__Vfunc_R__342__Vfuncout)) 
                                                   << 1U));
    __Vfunc_R__343__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__343__Vfuncout = __Vfunc_R__343__x;
    vlSelf->__VdfgExtracted_hf058a02d__41 = __Vfunc_R__343__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__40 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__344__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__344__Vfuncout 
                        = vlSelf->__Vfunc_R__344__x;
                }(), (IData)(vlSelf->__Vfunc_R__344__Vfuncout)) 
                                                   << 1U));
    __Vfunc_R__345__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__345__Vfuncout = __Vfunc_R__345__x;
    vlSelf->__VdfgExtracted_hf058a02d__42 = __Vfunc_R__345__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__41 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__346__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__346__Vfuncout 
                        = vlSelf->__Vfunc_R__346__x;
                }(), (IData)(vlSelf->__Vfunc_R__346__Vfuncout)) 
                                                   << 1U));
    __Vfunc_R__347__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__347__Vfuncout = __Vfunc_R__347__x;
    vlSelf->__VdfgExtracted_hf058a02d__43 = __Vfunc_R__347__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__42 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__348__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__348__Vfuncout 
                        = vlSelf->__Vfunc_R__348__x;
                }(), (IData)(vlSelf->__Vfunc_R__348__Vfuncout)) 
                                                   << 1U));
    __Vfunc_R__349__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__349__Vfuncout = __Vfunc_R__349__x;
    vlSelf->__VdfgExtracted_h69b8961f__36 = __Vfunc_R__349__Vfuncout;
    vlSelf->__VdfgExtracted_h5e5593d8__4 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__350__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x15U));
                    vlSelf->__Vfunc_R__350__Vfuncout 
                        = vlSelf->__Vfunc_R__350__x;
                }(), (IData)(vlSelf->__Vfunc_R__350__Vfuncout)) 
                                                  << 1U));
    __Vfunc_R__351__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__351__Vfuncout = __Vfunc_R__351__x;
    vlSelf->__VdfgExtracted_h69b8961f__37 = __Vfunc_R__351__Vfuncout;
    __Vfunc_R__352__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__352__Vfuncout = __Vfunc_R__352__x;
    vlSelf->__VdfgExtracted_h69b8961f__38 = __Vfunc_R__352__Vfuncout;
    __Vfunc_R__353__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__353__Vfuncout = __Vfunc_R__353__x;
    vlSelf->__VdfgExtracted_hf058a02d__44 = __Vfunc_R__353__Vfuncout;
    __Vfunc_R__354__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__354__Vfuncout = __Vfunc_R__354__x;
    vlSelf->__VdfgExtracted_hf058a02d__45 = __Vfunc_R__354__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__43 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__355__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__355__Vfuncout 
                        = vlSelf->__Vfunc_R__355__x;
                }(), (IData)(vlSelf->__Vfunc_R__355__Vfuncout)) 
                                                   << 1U));
    __VdfgExtracted_hab4f17e2__0 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__212__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__212__Vfuncout 
                        = vlSelf->__Vfunc_R__212__x;
                }(), (IData)(vlSelf->__Vfunc_R__212__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__213__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__213__Vfuncout = __Vfunc_R__213__x;
    __VdfgExtracted_hf058a02d__0 = __Vfunc_R__213__Vfuncout;
    __Vfunc_R__214__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__214__Vfuncout = __Vfunc_R__214__x;
    __VdfgExtracted_hf058a02d__1 = __Vfunc_R__214__Vfuncout;
    __Vfunc_R__215__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__215__Vfuncout = __Vfunc_R__215__x;
    __VdfgExtracted_hf058a02d__2 = __Vfunc_R__215__Vfuncout;
    __Vfunc_R__216__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__216__Vfuncout = __Vfunc_R__216__x;
    __VdfgExtracted_hf058a02d__3 = __Vfunc_R__216__Vfuncout;
    __Vfunc_R__217__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__217__Vfuncout = __Vfunc_R__217__x;
    __VdfgExtracted_hf058a02d__4 = __Vfunc_R__217__Vfuncout;
    __Vfunc_R__218__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__218__Vfuncout = __Vfunc_R__218__x;
    __VdfgExtracted_hf058a02d__5 = __Vfunc_R__218__Vfuncout;
    __Vfunc_R__219__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__219__Vfuncout = __Vfunc_R__219__x;
    __VdfgExtracted_hf058a02d__6 = __Vfunc_R__219__Vfuncout;
    __Vfunc_R__220__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__220__Vfuncout = __Vfunc_R__220__x;
    __VdfgExtracted_hf058a02d__7 = __Vfunc_R__220__Vfuncout;
    __Vfunc_R__221__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__221__Vfuncout = __Vfunc_R__221__x;
    __VdfgExtracted_h69b8961f__0 = __Vfunc_R__221__Vfuncout;
    __Vfunc_R__222__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__222__Vfuncout = __Vfunc_R__222__x;
    __VdfgExtracted_hf058a02d__8 = __Vfunc_R__222__Vfuncout;
    __Vfunc_R__223__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__223__Vfuncout = __Vfunc_R__223__x;
    __VdfgExtracted_h69b8961f__1 = __Vfunc_R__223__Vfuncout;
    __VdfgExtracted_hab4f17e2__1 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__224__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__224__Vfuncout 
                        = vlSelf->__Vfunc_R__224__x;
                }(), (IData)(vlSelf->__Vfunc_R__224__Vfuncout)) 
                                          << 1U));
    __VdfgExtracted_hab4f17e2__2 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__225__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__225__Vfuncout 
                        = vlSelf->__Vfunc_R__225__x;
                }(), (IData)(vlSelf->__Vfunc_R__225__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__226__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__226__Vfuncout = __Vfunc_R__226__x;
    __VdfgExtracted_h69b8961f__2 = __Vfunc_R__226__Vfuncout;
    __VdfgExtracted_hab4f17e2__3 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__227__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__227__Vfuncout 
                        = vlSelf->__Vfunc_R__227__x;
                }(), (IData)(vlSelf->__Vfunc_R__227__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__228__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__228__Vfuncout = __Vfunc_R__228__x;
    __VdfgExtracted_hf058a02d__9 = __Vfunc_R__228__Vfuncout;
    __Vfunc_R__229__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__229__Vfuncout = __Vfunc_R__229__x;
    __VdfgExtracted_h69b8961f__3 = __Vfunc_R__229__Vfuncout;
    __Vfunc_R__230__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__230__Vfuncout = __Vfunc_R__230__x;
    __VdfgExtracted_hf058a02d__10 = __Vfunc_R__230__Vfuncout;
    __Vfunc_R__231__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__231__Vfuncout = __Vfunc_R__231__x;
    __VdfgExtracted_h69b8961f__4 = __Vfunc_R__231__Vfuncout;
    __Vfunc_R__232__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__232__Vfuncout = __Vfunc_R__232__x;
    __VdfgExtracted_hf058a02d__11 = __Vfunc_R__232__Vfuncout;
    __Vfunc_R__233__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__233__Vfuncout = __Vfunc_R__233__x;
    __VdfgExtracted_h69b8961f__5 = __Vfunc_R__233__Vfuncout;
    __VdfgExtracted_hab4f17e2__4 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__234__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__234__Vfuncout 
                        = vlSelf->__Vfunc_R__234__x;
                }(), (IData)(vlSelf->__Vfunc_R__234__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__235__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__235__Vfuncout = __Vfunc_R__235__x;
    __VdfgExtracted_hf058a02d__12 = __Vfunc_R__235__Vfuncout;
    __Vfunc_R__236__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__236__Vfuncout = __Vfunc_R__236__x;
    __VdfgExtracted_h69b8961f__6 = __Vfunc_R__236__Vfuncout;
    __Vfunc_R__237__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__237__Vfuncout = __Vfunc_R__237__x;
    __VdfgExtracted_hf058a02d__13 = __Vfunc_R__237__Vfuncout;
    __Vfunc_R__238__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__238__Vfuncout = __Vfunc_R__238__x;
    __VdfgExtracted_h69b8961f__7 = __Vfunc_R__238__Vfuncout;
    __Vfunc_R__239__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__239__Vfuncout = __Vfunc_R__239__x;
    __VdfgExtracted_hf058a02d__14 = __Vfunc_R__239__Vfuncout;
    __Vfunc_R__240__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__240__Vfuncout = __Vfunc_R__240__x;
    __VdfgExtracted_h69b8961f__8 = __Vfunc_R__240__Vfuncout;
    __VdfgExtracted_hab4f17e2__5 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__241__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__241__Vfuncout 
                        = vlSelf->__Vfunc_R__241__x;
                }(), (IData)(vlSelf->__Vfunc_R__241__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__242__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__242__Vfuncout = __Vfunc_R__242__x;
    __VdfgExtracted_hf058a02d__15 = __Vfunc_R__242__Vfuncout;
    __Vfunc_R__243__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__243__Vfuncout = __Vfunc_R__243__x;
    __VdfgExtracted_h69b8961f__9 = __Vfunc_R__243__Vfuncout;
    __VdfgExtracted_hab4f17e2__6 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__244__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__244__Vfuncout 
                        = vlSelf->__Vfunc_R__244__x;
                }(), (IData)(vlSelf->__Vfunc_R__244__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__245__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__245__Vfuncout = __Vfunc_R__245__x;
    __VdfgExtracted_hf058a02d__16 = __Vfunc_R__245__Vfuncout;
    __Vfunc_R__246__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__246__Vfuncout = __Vfunc_R__246__x;
    __VdfgExtracted_h69b8961f__10 = __Vfunc_R__246__Vfuncout;
    __VdfgExtracted_hab4f17e2__7 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__247__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__247__Vfuncout 
                        = vlSelf->__Vfunc_R__247__x;
                }(), (IData)(vlSelf->__Vfunc_R__247__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__248__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__248__Vfuncout = __Vfunc_R__248__x;
    __VdfgExtracted_hf058a02d__17 = __Vfunc_R__248__Vfuncout;
    __Vfunc_R__249__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__249__Vfuncout = __Vfunc_R__249__x;
    __VdfgExtracted_h69b8961f__11 = __Vfunc_R__249__Vfuncout;
    __Vfunc_R__250__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__250__Vfuncout = __Vfunc_R__250__x;
    __VdfgExtracted_hf058a02d__18 = __Vfunc_R__250__Vfuncout;
    __Vfunc_R__251__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__251__Vfuncout = __Vfunc_R__251__x;
    __VdfgExtracted_h69b8961f__12 = __Vfunc_R__251__Vfuncout;
    __VdfgExtracted_hab4f17e2__8 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__252__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__252__Vfuncout 
                        = vlSelf->__Vfunc_R__252__x;
                }(), (IData)(vlSelf->__Vfunc_R__252__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__253__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__253__Vfuncout = __Vfunc_R__253__x;
    __VdfgExtracted_hf058a02d__19 = __Vfunc_R__253__Vfuncout;
    __Vfunc_R__254__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__254__Vfuncout = __Vfunc_R__254__x;
    __VdfgExtracted_h69b8961f__13 = __Vfunc_R__254__Vfuncout;
    __Vfunc_R__255__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__255__Vfuncout = __Vfunc_R__255__x;
    __VdfgExtracted_hf058a02d__20 = __Vfunc_R__255__Vfuncout;
    __Vfunc_R__256__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__256__Vfuncout = __Vfunc_R__256__x;
    __VdfgExtracted_h69b8961f__14 = __Vfunc_R__256__Vfuncout;
    __Vfunc_R__257__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__257__Vfuncout = __Vfunc_R__257__x;
    __VdfgExtracted_hf058a02d__21 = __Vfunc_R__257__Vfuncout;
    __Vfunc_R__258__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__258__Vfuncout = __Vfunc_R__258__x;
    __VdfgExtracted_h69b8961f__15 = __Vfunc_R__258__Vfuncout;
    __VdfgExtracted_hab4f17e2__9 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__259__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__259__Vfuncout 
                        = vlSelf->__Vfunc_R__259__x;
                }(), (IData)(vlSelf->__Vfunc_R__259__Vfuncout)) 
                                          << 1U));
    __VdfgExtracted_hab4f17e2__10 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__260__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__260__Vfuncout 
                        = vlSelf->__Vfunc_R__260__x;
                }(), (IData)(vlSelf->__Vfunc_R__260__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hab4f17e2__11 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__261__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__261__Vfuncout 
                        = vlSelf->__Vfunc_R__261__x;
                }(), (IData)(vlSelf->__Vfunc_R__261__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hab4f17e2__12 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__262__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__262__Vfuncout 
                        = vlSelf->__Vfunc_R__262__x;
                }(), (IData)(vlSelf->__Vfunc_R__262__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hab4f17e2__13 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__263__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__263__Vfuncout 
                        = vlSelf->__Vfunc_R__263__x;
                }(), (IData)(vlSelf->__Vfunc_R__263__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hab4f17e2__14 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__264__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__264__Vfuncout 
                        = vlSelf->__Vfunc_R__264__x;
                }(), (IData)(vlSelf->__Vfunc_R__264__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hab4f17e2__15 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__265__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__265__Vfuncout 
                        = vlSelf->__Vfunc_R__265__x;
                }(), (IData)(vlSelf->__Vfunc_R__265__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__266__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__266__Vfuncout = __Vfunc_R__266__x;
    __VdfgExtracted_hf058a02d__22 = __Vfunc_R__266__Vfuncout;
    __VdfgExtracted_hab4f17e2__16 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__267__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__267__Vfuncout 
                        = vlSelf->__Vfunc_R__267__x;
                }(), (IData)(vlSelf->__Vfunc_R__267__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__268__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__268__Vfuncout = __Vfunc_R__268__x;
    __VdfgExtracted_hf058a02d__23 = __Vfunc_R__268__Vfuncout;
    __VdfgExtracted_hab4f17e2__17 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__269__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__269__Vfuncout 
                        = vlSelf->__Vfunc_R__269__x;
                }(), (IData)(vlSelf->__Vfunc_R__269__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__270__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__270__Vfuncout = __Vfunc_R__270__x;
    __VdfgExtracted_hf058a02d__24 = __Vfunc_R__270__Vfuncout;
    __VdfgExtracted_hab4f17e2__18 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__271__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__271__Vfuncout 
                        = vlSelf->__Vfunc_R__271__x;
                }(), (IData)(vlSelf->__Vfunc_R__271__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__272__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__272__Vfuncout = __Vfunc_R__272__x;
    __VdfgExtracted_hf058a02d__25 = __Vfunc_R__272__Vfuncout;
    __VdfgExtracted_hab4f17e2__19 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__273__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__273__Vfuncout 
                        = vlSelf->__Vfunc_R__273__x;
                }(), (IData)(vlSelf->__Vfunc_R__273__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__274__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__274__Vfuncout = __Vfunc_R__274__x;
    __VdfgExtracted_hf058a02d__26 = __Vfunc_R__274__Vfuncout;
    __Vfunc_R__275__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__275__Vfuncout = __Vfunc_R__275__x;
    __VdfgExtracted_hf058a02d__27 = __Vfunc_R__275__Vfuncout;
    __Vfunc_R__276__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__276__Vfuncout = __Vfunc_R__276__x;
    __VdfgExtracted_hf058a02d__28 = __Vfunc_R__276__Vfuncout;
    __Vfunc_R__277__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__277__Vfuncout = __Vfunc_R__277__x;
    __VdfgExtracted_hf058a02d__29 = __Vfunc_R__277__Vfuncout;
    __VdfgExtracted_hab530a83__0 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__278__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__278__Vfuncout 
                        = vlSelf->__Vfunc_R__278__x;
                }(), (IData)(vlSelf->__Vfunc_R__278__Vfuncout)) 
                                          << 2U));
    __Vfunc_R__279__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__279__Vfuncout = __Vfunc_R__279__x;
    __VdfgExtracted_h69b8961f__16 = __Vfunc_R__279__Vfuncout;
    __VdfgExtracted_hab4f17e2__20 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__280__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__280__Vfuncout 
                        = vlSelf->__Vfunc_R__280__x;
                }(), (IData)(vlSelf->__Vfunc_R__280__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__281__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__281__Vfuncout = __Vfunc_R__281__x;
    __VdfgExtracted_h69b8961f__17 = __Vfunc_R__281__Vfuncout;
    __VdfgExtracted_hab4f17e2__21 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__282__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__282__Vfuncout 
                        = vlSelf->__Vfunc_R__282__x;
                }(), (IData)(vlSelf->__Vfunc_R__282__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__283__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__283__Vfuncout = __Vfunc_R__283__x;
    __VdfgExtracted_h69b8961f__18 = __Vfunc_R__283__Vfuncout;
    __VdfgExtracted_hab4f17e2__22 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__284__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__284__Vfuncout 
                        = vlSelf->__Vfunc_R__284__x;
                }(), (IData)(vlSelf->__Vfunc_R__284__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__285__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__285__Vfuncout = __Vfunc_R__285__x;
    __VdfgExtracted_h69b8961f__19 = __Vfunc_R__285__Vfuncout;
    __VdfgExtracted_h5e5593d8__0 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__286__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x15U));
                    vlSelf->__Vfunc_R__286__Vfuncout 
                        = vlSelf->__Vfunc_R__286__x;
                }(), (IData)(vlSelf->__Vfunc_R__286__Vfuncout)) 
                                          << 1U));
    __VdfgExtracted_hab4f17e2__23 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__287__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__287__Vfuncout 
                        = vlSelf->__Vfunc_R__287__x;
                }(), (IData)(vlSelf->__Vfunc_R__287__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__288__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__288__Vfuncout = __Vfunc_R__288__x;
    __VdfgExtracted_h69b8961f__20 = __Vfunc_R__288__Vfuncout;
    __VdfgExtracted_hab4f17e2__24 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__289__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__289__Vfuncout 
                        = vlSelf->__Vfunc_R__289__x;
                }(), (IData)(vlSelf->__Vfunc_R__289__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__290__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__290__Vfuncout = __Vfunc_R__290__x;
    __VdfgExtracted_h69b8961f__21 = __Vfunc_R__290__Vfuncout;
    __VdfgExtracted_hab4f17e2__25 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__291__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__291__Vfuncout 
                        = vlSelf->__Vfunc_R__291__x;
                }(), (IData)(vlSelf->__Vfunc_R__291__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__292__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__292__Vfuncout = __Vfunc_R__292__x;
    __VdfgExtracted_h69b8961f__22 = __Vfunc_R__292__Vfuncout;
    __VdfgExtracted_hab4f17e2__26 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__293__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__293__Vfuncout 
                        = vlSelf->__Vfunc_R__293__x;
                }(), (IData)(vlSelf->__Vfunc_R__293__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__294__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__294__Vfuncout = __Vfunc_R__294__x;
    __VdfgExtracted_h69b8961f__23 = __Vfunc_R__294__Vfuncout;
    __VdfgExtracted_hab4f17e2__27 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__295__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__295__Vfuncout 
                        = vlSelf->__Vfunc_R__295__x;
                }(), (IData)(vlSelf->__Vfunc_R__295__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__296__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__296__Vfuncout = __Vfunc_R__296__x;
    __VdfgExtracted_h69b8961f__24 = __Vfunc_R__296__Vfuncout;
    __VdfgExtracted_hab4f17e2__28 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__297__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__297__Vfuncout 
                        = vlSelf->__Vfunc_R__297__x;
                }(), (IData)(vlSelf->__Vfunc_R__297__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__298__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__298__Vfuncout = __Vfunc_R__298__x;
    __VdfgExtracted_h69b8961f__25 = __Vfunc_R__298__Vfuncout;
    __VdfgExtracted_hab4f17e2__29 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__299__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__299__Vfuncout 
                        = vlSelf->__Vfunc_R__299__x;
                }(), (IData)(vlSelf->__Vfunc_R__299__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__300__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__300__Vfuncout = __Vfunc_R__300__x;
    __VdfgExtracted_h69b8961f__26 = __Vfunc_R__300__Vfuncout;
    __VdfgExtracted_hab4f17e2__30 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__301__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__301__Vfuncout 
                        = vlSelf->__Vfunc_R__301__x;
                }(), (IData)(vlSelf->__Vfunc_R__301__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__302__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__302__Vfuncout = __Vfunc_R__302__x;
    __VdfgExtracted_h69b8961f__27 = __Vfunc_R__302__Vfuncout;
    __VdfgExtracted_hab4f17e2__31 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__303__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__303__Vfuncout 
                        = vlSelf->__Vfunc_R__303__x;
                }(), (IData)(vlSelf->__Vfunc_R__303__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__304__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__304__Vfuncout = __Vfunc_R__304__x;
    __VdfgExtracted_h69b8961f__28 = __Vfunc_R__304__Vfuncout;
    __VdfgExtracted_hab4f17e2__32 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__305__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__305__Vfuncout 
                        = vlSelf->__Vfunc_R__305__x;
                }(), (IData)(vlSelf->__Vfunc_R__305__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__306__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__306__Vfuncout = __Vfunc_R__306__x;
    __VdfgExtracted_hf058a02d__30 = __Vfunc_R__306__Vfuncout;
    __VdfgExtracted_hf1510147__0 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_sx8__307__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_sx8__307__Vfuncout 
                                = (((- (IData)((1U 
                                                & ((IData)(vlSelf->__Vfunc_sx8__307__x) 
                                                   >> 7U)))) 
                                    << 8U) | (IData)(vlSelf->__Vfunc_sx8__307__x));
                        }(), vlSelf->__Vfunc_sx8__307__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_hab4f17e2__33 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__308__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__308__Vfuncout 
                        = vlSelf->__Vfunc_R__308__x;
                }(), (IData)(vlSelf->__Vfunc_R__308__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__309__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__309__Vfuncout = __Vfunc_R__309__x;
    __VdfgExtracted_h69b8961f__29 = __Vfunc_R__309__Vfuncout;
    __Vfunc_R__310__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__310__Vfuncout = __Vfunc_R__310__x;
    __VdfgExtracted_h69b8961f__30 = __Vfunc_R__310__Vfuncout;
    __VdfgExtracted_hf1510147__1 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_sx8__311__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_sx8__311__Vfuncout 
                                = (((- (IData)((1U 
                                                & ((IData)(vlSelf->__Vfunc_sx8__311__x) 
                                                   >> 7U)))) 
                                    << 8U) | (IData)(vlSelf->__Vfunc_sx8__311__x));
                        }(), vlSelf->__Vfunc_sx8__311__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_hab4f17e2__34 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__312__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__312__Vfuncout 
                        = vlSelf->__Vfunc_R__312__x;
                }(), (IData)(vlSelf->__Vfunc_R__312__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_h926d5c33__0 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_zx8__313__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_zx8__313__Vfuncout 
                                = vlSelf->__Vfunc_zx8__313__x;
                        }(), vlSelf->__Vfunc_zx8__313__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_h926d5c33__1 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_zx8__314__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_zx8__314__Vfuncout 
                                = vlSelf->__Vfunc_zx8__314__x;
                        }(), vlSelf->__Vfunc_zx8__314__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_h926d5c33__2 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_zx8__315__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_zx8__315__Vfuncout 
                                = vlSelf->__Vfunc_zx8__315__x;
                        }(), vlSelf->__Vfunc_zx8__315__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_h926d5c33__3 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_zx8__316__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_zx8__316__Vfuncout 
                                = vlSelf->__Vfunc_zx8__316__x;
                        }(), vlSelf->__Vfunc_zx8__316__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_hab4f17e2__35 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__317__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__317__Vfuncout 
                        = vlSelf->__Vfunc_R__317__x;
                }(), (IData)(vlSelf->__Vfunc_R__317__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hf1510147__2 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_sx8__318__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_sx8__318__Vfuncout 
                                = (((- (IData)((1U 
                                                & ((IData)(vlSelf->__Vfunc_sx8__318__x) 
                                                   >> 7U)))) 
                                    << 8U) | (IData)(vlSelf->__Vfunc_sx8__318__x));
                        }(), vlSelf->__Vfunc_sx8__318__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_hab4f17e2__36 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__319__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__319__Vfuncout 
                        = vlSelf->__Vfunc_R__319__x;
                }(), (IData)(vlSelf->__Vfunc_R__319__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__320__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__320__Vfuncout = __Vfunc_R__320__x;
    __VdfgExtracted_h69b8961f__31 = __Vfunc_R__320__Vfuncout;
    __Vfunc_R__321__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__321__Vfuncout = __Vfunc_R__321__x;
    __VdfgExtracted_hf058a02d__31 = __Vfunc_R__321__Vfuncout;
    __Vfunc_R__322__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__322__Vfuncout = __Vfunc_R__322__x;
    __VdfgExtracted_h69b8961f__32 = __Vfunc_R__322__Vfuncout;
    __Vfunc_R__323__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__323__Vfuncout = __Vfunc_R__323__x;
    __VdfgExtracted_h69b8961f__33 = __Vfunc_R__323__Vfuncout;
    __VdfgExtracted_h5e5593d8__1 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__324__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x15U));
                    vlSelf->__Vfunc_R__324__Vfuncout 
                        = vlSelf->__Vfunc_R__324__x;
                }(), (IData)(vlSelf->__Vfunc_R__324__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__325__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__325__Vfuncout = __Vfunc_R__325__x;
    __VdfgExtracted_hf058a02d__32 = __Vfunc_R__325__Vfuncout;
    __Vfunc_R__326__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__326__Vfuncout = __Vfunc_R__326__x;
    __VdfgExtracted_hf058a02d__33 = __Vfunc_R__326__Vfuncout;
    __VdfgExtracted_hab4f17e2__37 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__327__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__327__Vfuncout 
                        = vlSelf->__Vfunc_R__327__x;
                }(), (IData)(vlSelf->__Vfunc_R__327__Vfuncout)) 
                                           << 1U));
    vlSelf->__PVT__d[0U] = 0U;
    vlSelf->__PVT__d[1U] = 0U;
    vlSelf->__PVT__d[2U] = 0U;
    vlSelf->__PVT__d[3U] = 0U;
    vlSelf->__PVT__d[4U] = 0U;
    vlSelf->__PVT__d[4U] = (0x800000U | vlSelf->__PVT__d[4U]);
    vlSelf->__PVT__d[4U] = (0xa0000U | (0xf1ffffU & 
                                        vlSelf->__PVT__d[4U]));
    if ((1U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[7U])) {
        if ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
             >> 0x1fU)) {
            if ((0x40000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x20000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                                   & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                      >> 0xdU)) 
                                                  | (0x780U 
                                                     & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                        >> 0xeU)))));
                    if ((0x100000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                    vlSelf->__PVT__d[4U] 
                                        = (0x800000U 
                                           | vlSelf->__PVT__d[4U]);
                                } else {
                                    vlSelf->__PVT__d[0U] 
                                        = (0x540000U 
                                           | (0xff81ffffU 
                                              & vlSelf->__PVT__d[0U]));
                                }
                            } else if ((0x20000U & 
                                        vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                if ((0x1000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                    if ((0x800000U 
                                         & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                        if ((0x400000U 
                                             & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                            if ((0x200000U 
                                                 & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                                if (
                                                    (3U 
                                                     == 
                                                     (0xfU 
                                                      & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                         >> 0x19U)))) {
                                                    vlSelf->__PVT__d[0U] 
                                                        = 
                                                        (0x2e0000U 
                                                         | (0xffc1ffffU 
                                                            & vlSelf->__PVT__d[0U]));
                                                } else if (
                                                           (0xbU 
                                                            == 
                                                            (0xfU 
                                                             & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                                >> 0x19U)))) {
                                                    vlSelf->__PVT__d[0U] 
                                                        = 
                                                        (0x2c0000U 
                                                         | (0xffc1ffffU 
                                                            & vlSelf->__PVT__d[0U]));
                                                } else if (
                                                           (1U 
                                                            == 
                                                            (3U 
                                                             & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                                >> 0x19U)))) {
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
                                                            & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                               >> 0x16U)));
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
                                                        & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                           >> 0x16U)));
                                            }
                                        } else {
                                            vlSelf->__PVT__d[4U] 
                                                = (0x800000U 
                                                   | vlSelf->__PVT__d[4U]);
                                        }
                                    } else if ((0x400000U 
                                                & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                        if ((0x200000U 
                                             & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                            if ((0x2000000U 
                                                 & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                                      & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                         >> 0x12U)));
                                        } else {
                                            if ((0x2000000U 
                                                 & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                    } else if ((0x200000U 
                                                & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                } else if ((0x800000U 
                                            & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                    if ((0x400000U 
                                         & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                        if ((0x200000U 
                                             & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                            vlSelf->__PVT__d[4U] 
                                                = (0x800000U 
                                                   | vlSelf->__PVT__d[4U]);
                                        } else {
                                            vlSelf->__PVT__d[0U] 
                                                = (0x520000U 
                                                   | (0xff81ffffU 
                                                      & vlSelf->__PVT__d[0U]));
                                        }
                                    } else if ((0x200000U 
                                                & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                } else if ((0x400000U 
                                            & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                    if ((0x200000U 
                                         & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                        vlSelf->__PVT__d[0U] 
                                            = (0x500000U 
                                               | (0xff81ffffU 
                                                  & vlSelf->__PVT__d[0U]));
                                        vlSelf->__PVT__d[0U] 
                                            = ((0xfffff07fU 
                                                & vlSelf->__PVT__d[0U]) 
                                               | (0x780U 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x12U)));
                                    } else {
                                        vlSelf->__PVT__d[0U] 
                                            = (0x4e0000U 
                                               | (0xff81ffffU 
                                                  & vlSelf->__PVT__d[0U]));
                                    }
                                } else if ((0x200000U 
                                            & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                              & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                 >> 0x12U)));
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
                        } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                        } else if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                    } else if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                 | (((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
                                      ? 0x26U : 0x25U) 
                                    << 0x11U));
                        }
                    } else {
                        vlSelf->__PVT__d[0U] = ((0xff81ffffU 
                                                 & vlSelf->__PVT__d[0U]) 
                                                | (((0x40000U 
                                                     & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
                                                     ? 
                                                    ((0x20000U 
                                                      & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
                                                      ? 0x24U
                                                      : 0x23U)
                                                     : 
                                                    ((0x20000U 
                                                      & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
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
            } else if ((0x20000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                            & ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[8U] 
                                                << 0x1fU) 
                                               | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[7U] 
                                                  >> 1U))) 
                                           + (0x3fcU 
                                              & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                 >> 0xfU))));
                vlSelf->__PVT__d[3U] = ((0xffff80ffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(__VdfgExtracted_hab4f17e2__35) 
                                           << 8U));
            } else if ((0x10000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x8000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x4000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x2000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                    } else if ((0x2000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x4000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x2000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x2000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
            } else if ((0x8000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x4000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x2000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                                    & ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[8U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[7U] 
                                                          >> 1U))) 
                                                   + 
                                                   (0x3fcU 
                                                    & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                       >> 0xfU))));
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
                                                         & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                            >> 1U)))));
                        vlSelf->__PVT__d[3U] = (0x100U 
                                                | (0xffff80ffU 
                                                   & vlSelf->__PVT__d[3U]));
                        vlSelf->__PVT__d[2U] = ((0U 
                                                 == 
                                                 (3U 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x19U)))
                                                 ? 
                                                (0xffU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x11U))
                                                 : 
                                                ((1U 
                                                  == 
                                                  (3U 
                                                   & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                      >> 0x19U)))
                                                  ? 
                                                 (0x1feU 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x10U))
                                                  : 
                                                 (0x3fcU 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0xfU))));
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
                                                     & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                        >> 1U)))));
                    vlSelf->__PVT__d[3U] = (0x100U 
                                            | (0xffff80ffU 
                                               & vlSelf->__PVT__d[3U]));
                    vlSelf->__PVT__d[2U] = ((0U == 
                                             (3U & 
                                              (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                               >> 0x19U)))
                                             ? (0xffU 
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0x11U))
                                             : ((1U 
                                                 == 
                                                 (3U 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x19U)))
                                                 ? 
                                                (0x1feU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x10U))
                                                 : 
                                                (0x3fcU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0xfU))));
                }
            } else if ((0x4000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x2000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                            | (0xff000000U 
                                               & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                  << 7U)));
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
                                                     & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                        >> 1U)))));
                    vlSelf->__PVT__d[1U] = (0x500000U 
                                            | (0xff8fffffU 
                                               & vlSelf->__PVT__d[1U]));
                    vlSelf->__PVT__d[3U] = (0x400000U 
                                            | vlSelf->__PVT__d[3U]);
                    vlSelf->__PVT__d[1U] = (0x10000U 
                                            | vlSelf->__PVT__d[1U]);
                    vlSelf->__PVT__d[2U] = ((0U == 
                                             (3U & 
                                              (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                               >> 0x19U)))
                                             ? (0xffU 
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0x11U))
                                             : ((1U 
                                                 == 
                                                 (3U 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x19U)))
                                                 ? 
                                                (0x1feU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x10U))
                                                 : 
                                                (0x3fcU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0xfU))));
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
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 1U)))));
                vlSelf->__PVT__d[1U] = (0x500000U | 
                                        (0xff8fffffU 
                                         & vlSelf->__PVT__d[1U]));
                vlSelf->__PVT__d[3U] = (0x400000U | 
                                        vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[1U] = (0x10000U | 
                                        vlSelf->__PVT__d[1U]);
                vlSelf->__PVT__d[2U] = ((0U == (3U 
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0x19U)))
                                         ? (0xffU & 
                                            (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                             >> 0x11U))
                                         : ((1U == 
                                             (3U & 
                                              (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                               >> 0x19U)))
                                             ? (0x1feU 
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0x10U))
                                             : (0x3fcU 
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0xfU))));
            }
        } else if ((0x40000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((0x20000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                ((IData)(4U) + (((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[8U] 
                                                  << 0x1fU) 
                                                 | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[7U] 
                                                    >> 1U)) 
                                                + VL_SHIFTL_III(32,32,32, 
                                                                ([&]() {
                                        vlSelf->__Vfunc_sx12__188__x 
                                            = (0xfffU 
                                               & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                  >> 0x11U));
                                        vlSelf->__Vfunc_sx12__188__Vfuncout 
                                            = (((- (IData)(
                                                           (1U 
                                                            & ((IData)(vlSelf->__Vfunc_sx12__188__x) 
                                                               >> 0xbU)))) 
                                                << 0xcU) 
                                               | (IData)(vlSelf->__Vfunc_sx12__188__x));
                                    }(), vlSelf->__Vfunc_sx12__188__Vfuncout), 1U))));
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
                                ((IData)(4U) + (((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[8U] 
                                                  << 0x1fU) 
                                                 | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[7U] 
                                                    >> 1U)) 
                                                + VL_SHIFTL_III(32,32,32, 
                                                                ([&]() {
                                        vlSelf->__Vfunc_sx12__189__x 
                                            = (0xfffU 
                                               & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                  >> 0x11U));
                                        vlSelf->__Vfunc_sx12__189__Vfuncout 
                                            = (((- (IData)(
                                                           (1U 
                                                            & ((IData)(vlSelf->__Vfunc_sx12__189__x) 
                                                               >> 0xbU)))) 
                                                << 0xcU) 
                                               | (IData)(vlSelf->__Vfunc_sx12__189__x));
                                    }(), vlSelf->__Vfunc_sx12__189__Vfuncout), 1U))));
            }
        } else if ((0x20000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            vlSelf->__PVT__d[4U] = (0x7fffffU & vlSelf->__PVT__d[4U]);
            vlSelf->__PVT__d[4U] = (0x60000U | (0xf1ffffU 
                                                & vlSelf->__PVT__d[4U]));
            vlSelf->__PVT__d[1U] = (0x8000000U | vlSelf->__PVT__d[1U]);
            vlSelf->__PVT__d[1U] = (0x1f00000U | (0xfc0fffffU 
                                                  & vlSelf->__PVT__d[1U]));
            vlSelf->__PVT__d[4U] = (0x100000U | vlSelf->__PVT__d[4U]);
            vlSelf->__PVT__d[2U] = ((IData)(4U) + (
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[8U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[7U] 
                                                       >> 1U)) 
                                                   + 
                                                   (0x1feU 
                                                    & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                       >> 0x10U))));
            vlSelf->__PVT__d[3U] = ((0xffff80ffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_hab4f17e2__34) 
                                       << 8U));
        } else if ((0x10000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((0x8000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x4000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x2000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                         + (((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[8U] 
                                              << 0x1fU) 
                                             | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[7U] 
                                                >> 1U)) 
                                            + VL_SHIFTL_III(32,32,32, 
                                                            ([&]() {
                                                vlSelf->__Vfunc_sx8__190__x 
                                                    = 
                                                    (0xffU 
                                                     & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                        >> 0x11U));
                                                vlSelf->__Vfunc_sx8__190__Vfuncout 
                                                    = 
                                                    (((- (IData)(
                                                                 (1U 
                                                                  & ((IData)(vlSelf->__Vfunc_sx8__190__x) 
                                                                     >> 7U)))) 
                                                      << 8U) 
                                                     | (IData)(vlSelf->__Vfunc_sx8__190__x));
                                            }(), vlSelf->__Vfunc_sx8__190__Vfuncout), 1U))));
                    }
                } else if ((0x2000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                     (((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[8U] 
                                        << 0x1fU) | 
                                       (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[7U] 
                                        >> 1U)) + VL_SHIFTL_III(32,32,32, 
                                                                ([&]() {
                                            vlSelf->__Vfunc_sx8__191__x 
                                                = (0xffU 
                                                   & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                      >> 0x11U));
                                            vlSelf->__Vfunc_sx8__191__Vfuncout 
                                                = (
                                                   ((- (IData)(
                                                               (1U 
                                                                & ((IData)(vlSelf->__Vfunc_sx8__191__x) 
                                                                   >> 7U)))) 
                                                    << 8U) 
                                                   | (IData)(vlSelf->__Vfunc_sx8__191__x));
                                        }(), vlSelf->__Vfunc_sx8__191__Vfuncout), 1U))));
                }
            } else if ((0x4000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x2000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                     (((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[8U] 
                                        << 0x1fU) | 
                                       (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[7U] 
                                        >> 1U)) + VL_SHIFTL_III(32,32,32, 
                                                                ([&]() {
                                            vlSelf->__Vfunc_sx8__192__x 
                                                = (0xffU 
                                                   & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                      >> 0x11U));
                                            vlSelf->__Vfunc_sx8__192__Vfuncout 
                                                = (
                                                   ((- (IData)(
                                                               (1U 
                                                                & ((IData)(vlSelf->__Vfunc_sx8__192__x) 
                                                                   >> 7U)))) 
                                                    << 8U) 
                                                   | (IData)(vlSelf->__Vfunc_sx8__192__x));
                                        }(), vlSelf->__Vfunc_sx8__192__Vfuncout), 1U))));
                }
            } else if ((0x2000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                ((IData)(4U) + (((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[8U] 
                                                  << 0x1fU) 
                                                 | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[7U] 
                                                    >> 1U)) 
                                                + VL_SHIFTL_III(32,32,32, 
                                                                ([&]() {
                                        vlSelf->__Vfunc_sx8__193__x 
                                            = (0xffU 
                                               & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                  >> 0x11U));
                                        vlSelf->__Vfunc_sx8__193__Vfuncout 
                                            = (((- (IData)(
                                                           (1U 
                                                            & ((IData)(vlSelf->__Vfunc_sx8__193__x) 
                                                               >> 7U)))) 
                                                << 8U) 
                                               | (IData)(vlSelf->__Vfunc_sx8__193__x));
                                    }(), vlSelf->__Vfunc_sx8__193__Vfuncout), 1U))));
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
        } else if ((0x8000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                          >> 0x1aU)))) {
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
                                              | (((0x2000000U 
                                                   & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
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
                vlSelf->__PVT__d[2U] = ((0x2000000U 
                                         & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
                                         ? (0x1eU & 
                                            (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                             >> 0x10U))
                                         : (0xfU & 
                                            (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                             >> 0x11U)));
                vlSelf->__PVT__d[3U] = (0x100U | (0xffff80ffU 
                                                  & vlSelf->__PVT__d[3U]));
            }
        } else if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                             >> 0x1aU)))) {
            vlSelf->__PVT__d[4U] = (0x7fffffU & vlSelf->__PVT__d[4U]);
            vlSelf->__PVT__d[4U] = (0x60000U | (0xf1ffffU 
                                                & vlSelf->__PVT__d[4U]));
            vlSelf->__PVT__d[1U] = ((0xf8ffffffU & 
                                     vlSelf->__PVT__d[1U]) 
                                    | (0xff000000U 
                                       & (0x4000000U 
                                          | (((0x2000000U 
                                               & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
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
            vlSelf->__PVT__d[2U] = ((0x2000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
                                     ? (0x1eU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                 >> 0x10U))
                                     : (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                >> 0x11U)));
        }
    } else if ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                >> 0x1fU)) {
        if ((0x40000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((0x20000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
            } else if ((0x100000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                    } else if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
            } else if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                                         & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                            << 7U)))));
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
                                                     & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                        << 7U)))));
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
            } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                                     & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                        << 7U)))));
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
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    << 7U)))));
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
        } else if ((0x20000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
            vlSelf->__PVT__d[2U] = (0x3cU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                             >> 0xfU));
            vlSelf->__PVT__d[3U] = ((0xffff80ffU & 
                                     vlSelf->__PVT__d[3U]) 
                                    | ((IData)(__VdfgExtracted_hab4f17e2__20) 
                                       << 8U));
        } else if ((0x100000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                        if ((0x1000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                            vlSelf->__Vfunc_RB__196__x 
                                = (7U & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                         >> 0x15U));
                            vlSelf->__Vfunc_RB__196__Vfuncout 
                                = (0x20U | (IData)(vlSelf->__Vfunc_RB__196__x));
                            vlSelf->__PVT__d[3U] = 
                                ((0xffc0ffffU & vlSelf->__PVT__d[3U]) 
                                 | ((IData)(vlSelf->__Vfunc_RB__196__Vfuncout) 
                                    << 0x10U));
                        } else if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                             >> 0x18U)))) {
                            if ((0x800000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                              >> 0x16U)))) {
                                    if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                  >> 0x15U)))) {
                                        vlSelf->__PVT__d[4U] 
                                            = (0x7fffffU 
                                               & vlSelf->__PVT__d[4U]);
                                        vlSelf->__PVT__d[1U] 
                                            = (0x4000U 
                                               | (0xffff0fffU 
                                                  & vlSelf->__PVT__d[1U]));
                                    }
                                }
                            } else if ((0x400000U & 
                                        vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                            } else if ((0x200000U & 
                                        vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
            } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                        >> 0x15U)))) {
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
                    } else if ((1U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                               >> 0x15U)))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xb3000U 
                                                | (0xf00fffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[1U] = (0x20000000U 
                                                | vlSelf->__PVT__d[1U]);
                    } else if ((2U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                               >> 0x15U)))) {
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
                    if ((0x1000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x800000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                    } else if ((0x800000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                          >> 0x15U)))) {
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
                        } else if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                    } else if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                      >> 0x15U)))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[1U] = 
                                (0x9000U | (0xffff0fffU 
                                            & vlSelf->__PVT__d[1U]));
                        }
                    } else if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                if ((0U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                    >> 0x15U)))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = ((0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((0x20000U 
                                                & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
                                                ? 0x22U
                                                : 0x21U));
                } else if ((1U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                           >> 0x15U)))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = ((0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((0x20000U 
                                                & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
                                                ? 0x24U
                                                : 0x23U));
                } else if ((2U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                           >> 0x15U)))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = ((0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((0x20000U 
                                                & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
                                                ? 0x26U
                                                : 0x25U));
                }
            }
        } else if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    vlSelf->__PVT__d[4U] = (0xb0000U 
                                            | (0xf0ffffU 
                                               & vlSelf->__PVT__d[4U]));
                    vlSelf->__PVT__d[4U] = (0x400000U 
                                            | vlSelf->__PVT__d[4U]);
                    if ((0x1000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xa000U 
                                                | (0xff0fffU 
                                                   & vlSelf->__PVT__d[4U]));
                    } else if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                         >> 0x18U)))) {
                        if ((0x800000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                          >> 0x16U)))) {
                                if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                              >> 0x15U)))) {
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
                        } else if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                        } else if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                    if ((0x1000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x800000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                    } else if ((0x800000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                          >> 0x15U)))) {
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
                        } else if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                    } else if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                      >> 0x15U)))) {
                            vlSelf->__PVT__d[4U] = 
                                (0x7fffffU & vlSelf->__PVT__d[4U]);
                            vlSelf->__PVT__d[4U] = 
                                (0x8000U | (0xff0fffU 
                                            & vlSelf->__PVT__d[4U]));
                            vlSelf->__PVT__d[1U] = 
                                (0x9000U | (0xffff0fffU 
                                            & vlSelf->__PVT__d[1U]));
                        }
                    } else if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                if ((0U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                    >> 0x15U)))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = ((0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((0x20000U 
                                                & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
                                                ? 0x1eU
                                                : 0x1dU));
                } else if ((2U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                           >> 0x15U)))) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[3U] = ((0xffffffc0U 
                                             & vlSelf->__PVT__d[3U]) 
                                            | ((0x20000U 
                                                & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
                                                ? 0x20U
                                                : 0x1fU));
                    vlSelf->__PVT__d[1U] = (0x40000000U 
                                            | vlSelf->__PVT__d[1U]);
                } else if ((1U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                           >> 0x15U)))) {
                    if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
        } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                vlSelf->__PVT__d[4U] = (0xb0000U | 
                                        (0xf0ffffU 
                                         & vlSelf->__PVT__d[4U]));
                vlSelf->__PVT__d[4U] = (0x400000U | 
                                        vlSelf->__PVT__d[4U]);
                if ((0x1000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    vlSelf->__PVT__d[4U] = (0x7fffffU 
                                            & vlSelf->__PVT__d[4U]);
                    vlSelf->__PVT__d[4U] = (0xb000U 
                                            | (0xff0fffU 
                                               & vlSelf->__PVT__d[4U]));
                } else if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                     >> 0x18U)))) {
                    if ((0x800000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                      >> 0x16U)))) {
                            if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                          >> 0x15U)))) {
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
                    } else if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                    } else if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                if ((0x1000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x800000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x800000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                      >> 0x15U)))) {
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
                    } else if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
        } else if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
            if ((0U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                >> 0x15U)))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x1bU | (0xffffffc0U 
                                                 & vlSelf->__PVT__d[3U]));
            } else if ((1U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                       >> 0x15U)))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0xf1ffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x47U | (0xffffff00U 
                                                 & vlSelf->__PVT__d[3U]));
                vlSelf->__PVT__d[3U] = (0xffff7fffU 
                                        & vlSelf->__PVT__d[3U]);
            } else if ((2U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                       >> 0x15U)))) {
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
            if ((0U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                >> 0x15U)))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x1aU | (0xffffffc0U 
                                                 & vlSelf->__PVT__d[3U]));
            } else if ((1U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                       >> 0x15U)))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x18U | (0xffffffc0U 
                                                 & vlSelf->__PVT__d[3U]));
            } else if ((2U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                       >> 0x15U)))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x1aU | (0xffffffc0U 
                                                 & vlSelf->__PVT__d[3U]));
            }
        }
    } else if ((0x40000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
        if ((0x20000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
            if ((0x100000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                    } else if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
            } else if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
            } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
            } else if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
        } else if ((0x100000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
            } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
            } else if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
        } else if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                                     & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                        << 7U)))));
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
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    << 7U)))));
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
        } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                          >> 0x11U)))) {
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
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    << 7U)))));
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
                                             & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                << 7U)))));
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
    } else if ((0x20000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
        vlSelf->__PVT__d[2U] = (0x3cU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                         >> 0xfU));
    } else if ((0x100000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
        if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                                     & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                        << 7U)))));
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
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    << 7U)))));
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
        } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                    >> 0x19U)))) {
                    if ((0U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                        >> 0x15U)))) {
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
                    } else if ((1U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                               >> 0x15U)))) {
                        vlSelf->__PVT__d[4U] = (0x7fffffU 
                                                & vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[4U] = (0xa0000U 
                                                | (0xf1ffffU 
                                                   & vlSelf->__PVT__d[4U]));
                        vlSelf->__PVT__d[4U] = (0x400000U 
                                                | vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = (0x10U 
                                                | vlSelf->__PVT__d[1U]);
                    } else if ((2U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                               >> 0x15U)))) {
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
                if ((0x1000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x800000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x800000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                      >> 0x15U)))) {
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
                    } else if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
        } else if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((IData)((0U == (0x1fe00000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])))) {
                vlSelf->__PVT__d[4U] = (0x7fffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[4U] = (0xf1ffffU & 
                                        vlSelf->__PVT__d[4U]);
                vlSelf->__PVT__d[3U] = (0x40U | (0xffffff80U 
                                                 & vlSelf->__PVT__d[3U]));
            } else if ((IData)((0x200000U == (0x1fe00000U 
                                              & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])))) {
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
            } else if ((2U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                       >> 0x15U)))) {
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
        } else if ((0U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                   >> 0x19U)))) {
            if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                          >> 0x18U)))) {
                if ((0x800000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                  >> 0x16U)))) {
                        if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
    } else if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
        if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    << 7U)))));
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
                                             & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                << 7U)))));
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
    } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
        if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((0x1000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x800000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                  >> 0x16U)))) {
                        if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                      >> 0x15U)))) {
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
                } else if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
            } else if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x17U)))) {
                if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                  >> 0x15U)))) {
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
                } else if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                     >> 0x15U)))) {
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
            if ((0x1000000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                vlSelf->__PVT__d[3U] = (0x80U | vlSelf->__PVT__d[3U]);
                vlSelf->__PVT__d[3U] = (0xdU | (0xffffffc0U 
                                                & vlSelf->__PVT__d[3U]));
                vlSelf->__PVT__d[3U] = (0x800000U | 
                                        vlSelf->__PVT__d[3U]);
                vlSelf->__Vfunc_RB__197__x = (7U & 
                                              (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                               >> 0x15U));
                vlSelf->__Vfunc_RB__197__Vfuncout = 
                    (0x20U | (IData)(vlSelf->__Vfunc_RB__197__x));
                vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(vlSelf->__Vfunc_RB__197__Vfuncout) 
                                           << 0x19U));
            } else {
                vlSelf->__PVT__d[1U] = (0x400U | vlSelf->__PVT__d[1U]);
                if ((0x800000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        vlSelf->__PVT__d[4U] = (0x800000U 
                                                | vlSelf->__PVT__d[4U]);
                        vlSelf->__PVT__d[1U] = (0xfffffbffU 
                                                & vlSelf->__PVT__d[1U]);
                        vlSelf->__PVT__d[3U] = (0xffff7fffU 
                                                & vlSelf->__PVT__d[3U]);
                    } else if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                } else if ((0x400000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    vlSelf->__PVT__d[1U] = ((0xffff0fffU 
                                             & vlSelf->__PVT__d[1U]) 
                                            | (((0x200000U 
                                                 & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
                                                 ? 3U
                                                 : 2U) 
                                               << 0xcU));
                } else if ((0x200000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                    vlSelf->seq_last = (1U == (7U & 
                                               ((IData)(1U) 
                                                + (
                                                   (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    << 0x1fU) 
                                                   | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      >> 1U)))));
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
                    if ((0U == (7U & ((IData)(1U) + 
                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                        << 0x1fU) | 
                                       (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                        >> 1U)))))) {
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
                                                | ((0x20000U 
                                                    & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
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
                    vlSelf->seq_last = (1U == (7U & 
                                               ((IData)(1U) 
                                                + (
                                                   (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    << 0x1fU) 
                                                   | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      >> 1U)))));
                    vlSelf->__PVT__unnamedblk1__DOT__bn 
                        = ((0x10U & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                     >> 0x15U)) | (0xeU 
                                                   & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                      >> 0x19U)));
                    vlSelf->__PVT__unnamedblk1__DOT__bm 
                        = ((0x10U & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                     >> 0x11U)) | (0xeU 
                                                   & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                      >> 0x15U)));
                    vlSelf->__PVT__s[4U] = (0xa0000U 
                                            | (0xf1ffffU 
                                               & vlSelf->__PVT__s[4U]));
                    vlSelf->__PVT__s[0U] = (0x800000U 
                                            | vlSelf->__PVT__s[0U]);
                    if ((0x100000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                      >> 0x13U)))) {
                            vlSelf->seq_last = ((0x40000U 
                                                 & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
                                                 ? 
                                                ((7U 
                                                  == 
                                                  (0xfU 
                                                   & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                      >> 0x11U)))
                                                  ? 
                                                 (2U 
                                                  == 
                                                  (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                                  : 
                                                 (1U 
                                                  == 
                                                  (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U))))))
                                                 : 
                                                (((9U 
                                                   == 
                                                   (0xfU 
                                                    & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                       >> 0x11U))) 
                                                  | (6U 
                                                     == 
                                                     (0xfU 
                                                      & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                         >> 0x11U))))
                                                  ? 
                                                 (2U 
                                                  == 
                                                  (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                                  : 
                                                 (1U 
                                                  == 
                                                  (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))));
                        }
                        if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            vlSelf->__PVT__s[0U] = 
                                (0x220000U | (0xffc1ffffU 
                                              & vlSelf->__PVT__s[0U]));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffe0fffU & vlSelf->__PVT__s[0U]) 
                                 | (0xfffff000U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                    << 0xcU) 
                                                   | (0x1000U 
                                                      & (((IData)(1U) 
                                                          + 
                                                          (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           >> 1U)) 
                                                         << 0xcU)))));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (0xffffff80U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                    << 7U) 
                                                   | (0x80U 
                                                      & (((IData)(1U) 
                                                          + 
                                                          (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           >> 1U)) 
                                                         << 7U)))));
                        } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                            if ((IData)(((0xe0000U 
                                          == (0x1e0000U 
                                              & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                         & (0U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))))) {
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
                                              & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                 >> 0x11U)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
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
                                            (0xfU & 
                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                              >> 0x11U)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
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
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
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
                            if ((IData)(((0x120000U 
                                          == (0x1e0000U 
                                              & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                         & (2U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))))) {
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
                            } else if ((IData)(((0xc0000U 
                                                 == 
                                                 (0x1e0000U 
                                                  & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                                & (0U 
                                                   == 
                                                   (7U 
                                                    & ((IData)(1U) 
                                                       + 
                                                       ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         << 0x1fU) 
                                                        | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           >> 1U)))))))) {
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
                                if ((6U == (0xfU & 
                                            (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                             >> 0x11U)))) {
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
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                } else {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                }
                            }
                        }
                    } else if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                                vlSelf->seq_last = 
                                    ((7U == (0xfU & 
                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                              >> 0x11U)))
                                      ? (2U == (7U 
                                                & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
                                      : (1U == (7U 
                                                & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U))))));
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
                                if ((IData)(((0xe0000U 
                                              == (0x1e0000U 
                                                  & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                             & (0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))))) {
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
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x11U)))) {
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffff07fU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((0U 
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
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
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x11U)))) {
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffff07fU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((0U 
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 7U));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((0U 
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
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
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 7U));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((1U 
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
                                                    ? 0U
                                                    : 3U) 
                                                  << 0x14U));
                                        vlSelf->__PVT__s[2U] = 4U;
                                    }
                                }
                            } else {
                                vlSelf->seq_last = 
                                    (((9U == (0xfU 
                                              & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                 >> 0x11U))) 
                                      | (6U == (0xfU 
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0x11U))))
                                      ? (2U == (7U 
                                                & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
                                      : (1U == (7U 
                                                & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U))))));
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
                                if ((IData)(((0x120000U 
                                              == (0x1e0000U 
                                                  & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                             & (2U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))))) {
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
                                } else if ((IData)(
                                                   ((0xc0000U 
                                                     == 
                                                     (0x1e0000U 
                                                      & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                                    & (0U 
                                                       == 
                                                       (7U 
                                                        & ((IData)(1U) 
                                                           + 
                                                           ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             << 0x1fU) 
                                                            | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                               >> 1U)))))))) {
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
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0x11U)))) {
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
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 0xcU));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((1U 
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
                                                    ? 0U
                                                    : 3U) 
                                                  << 0x14U));
                                        vlSelf->__PVT__s[2U] = 4U;
                                    } else {
                                        vlSelf->__PVT__s[0U] 
                                            = ((0xfffe0fffU 
                                                & vlSelf->__PVT__s[0U]) 
                                               | (((0U 
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
                                                    ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                  << 0xcU));
                                        vlSelf->__PVT__s[1U] 
                                            = ((0xff8fffffU 
                                                & vlSelf->__PVT__s[1U]) 
                                               | (((0U 
                                                    == 
                                                    (7U 
                                                     & ((IData)(1U) 
                                                        + 
                                                        ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          << 0x1fU) 
                                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            >> 1U)))))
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
                                                      & (((IData)(1U) 
                                                          + 
                                                          (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           >> 1U)) 
                                                         << 0xcU)))));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (0xffffff80U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                    << 7U) 
                                                   | (0x80U 
                                                      & (((IData)(1U) 
                                                          + 
                                                          (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           >> 1U)) 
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
                                                         & (((IData)(1U) 
                                                             + 
                                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                              >> 1U)) 
                                                            << 0xcU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & (((IData)(1U) 
                                                             + 
                                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                              >> 1U)) 
                                                            << 7U)))));
                    }
                }
            } else if ((1U & vlSelf->__PVT__d[0U])) {
                vlSelf->seq_last = (1U == (7U & ((IData)(1U) 
                                                 + 
                                                 ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   << 0x1fU) 
                                                  | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     >> 1U)))));
                vlSelf->__PVT__unnamedblk1__DOT__bn 
                    = ((0x10U & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U)) | (0xeU 
                                               & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                  >> 0x19U)));
                vlSelf->__PVT__unnamedblk1__DOT__bm 
                    = ((0x10U & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x11U)) | (0xeU 
                                               & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                  >> 0x15U)));
                vlSelf->__PVT__s[4U] = (0xa0000U | 
                                        (0xf1ffffU 
                                         & vlSelf->__PVT__s[4U]));
                vlSelf->__PVT__s[0U] = (0x800000U | 
                                        vlSelf->__PVT__s[0U]);
                if ((0x100000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                  >> 0x13U)))) {
                        vlSelf->seq_last = ((0x40000U 
                                             & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
                                             ? ((7U 
                                                 == 
                                                 (0xfU 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x11U)))
                                                 ? 
                                                (2U 
                                                 == 
                                                 (7U 
                                                  & ((IData)(1U) 
                                                     + 
                                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       << 0x1fU) 
                                                      | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         >> 1U)))))
                                                 : 
                                                (1U 
                                                 == 
                                                 (7U 
                                                  & ((IData)(1U) 
                                                     + 
                                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       << 0x1fU) 
                                                      | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         >> 1U))))))
                                             : (((9U 
                                                  == 
                                                  (0xfU 
                                                   & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                      >> 0x11U))) 
                                                 | (6U 
                                                    == 
                                                    (0xfU 
                                                     & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                        >> 0x11U))))
                                                 ? 
                                                (2U 
                                                 == 
                                                 (7U 
                                                  & ((IData)(1U) 
                                                     + 
                                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       << 0x1fU) 
                                                      | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         >> 1U)))))
                                                 : 
                                                (1U 
                                                 == 
                                                 (7U 
                                                  & ((IData)(1U) 
                                                     + 
                                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       << 0x1fU) 
                                                      | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         >> 1U)))))));
                    }
                    if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        vlSelf->__PVT__s[0U] = (0x220000U 
                                                | (0xffc1ffffU 
                                                   & vlSelf->__PVT__s[0U]));
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xfffff000U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                                       << 0xcU) 
                                                      | (0x1000U 
                                                         & (((IData)(1U) 
                                                             + 
                                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                              >> 1U)) 
                                                            << 0xcU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & (((IData)(1U) 
                                                             + 
                                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                              >> 1U)) 
                                                            << 7U)))));
                    } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                        if ((IData)(((0xe0000U == (0x1e0000U 
                                                   & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                     & (0U == (7U & 
                                               ((IData)(1U) 
                                                + (
                                                   (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    << 0x1fU) 
                                                   | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      >> 1U)))))))) {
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
                            if ((0xbU == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                  >> 0x11U)))) {
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffff07fU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((0U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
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
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x11U)))) {
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffff07fU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((0U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 7U));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((0U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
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
                                       | (((1U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 7U));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((1U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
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
                        if ((IData)(((0x120000U == 
                                      (0x1e0000U & 
                                       vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                     & (2U == (7U & 
                                               ((IData)(1U) 
                                                + (
                                                   (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    << 0x1fU) 
                                                   | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      >> 1U)))))))) {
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
                        } else if ((IData)(((0xc0000U 
                                             == (0x1e0000U 
                                                 & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                            & (0U == 
                                               (7U 
                                                & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))))) {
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
                            if ((6U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                >> 0x11U)))) {
                                vlSelf->__PVT__s[3U] 
                                    = (0x7fffffffU 
                                       & vlSelf->__PVT__s[3U]);
                                vlSelf->__PVT__s[4U] 
                                    = (8U | (0xffffe0U 
                                             & vlSelf->__PVT__s[4U]));
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffe0fffU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((1U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 0xcU));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((1U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                            ? 0U : 3U) 
                                          << 0x14U));
                                vlSelf->__PVT__s[2U] = 4U;
                            } else {
                                vlSelf->__PVT__s[0U] 
                                    = ((0xfffe0fffU 
                                        & vlSelf->__PVT__s[0U]) 
                                       | (((0U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                            ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                          << 0xcU));
                                vlSelf->__PVT__s[1U] 
                                    = ((0xff8fffffU 
                                        & vlSelf->__PVT__s[1U]) 
                                       | (((0U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                            ? 0U : 3U) 
                                          << 0x14U));
                                vlSelf->__PVT__s[2U] = 4U;
                            }
                        }
                    }
                } else if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                        if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                            vlSelf->seq_last = ((7U 
                                                 == 
                                                 (0xfU 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x11U)))
                                                 ? 
                                                (2U 
                                                 == 
                                                 (7U 
                                                  & ((IData)(1U) 
                                                     + 
                                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       << 0x1fU) 
                                                      | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         >> 1U)))))
                                                 : 
                                                (1U 
                                                 == 
                                                 (7U 
                                                  & ((IData)(1U) 
                                                     + 
                                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       << 0x1fU) 
                                                      | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         >> 1U))))));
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
                            if ((IData)(((0xe0000U 
                                          == (0x1e0000U 
                                              & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                         & (0U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))))) {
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
                                              & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                 >> 0x11U)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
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
                                            (0xfU & 
                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                              >> 0x11U)))) {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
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
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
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
                                                   & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                      >> 0x11U))) 
                                                 | (6U 
                                                    == 
                                                    (0xfU 
                                                     & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                        >> 0x11U))))
                                                 ? 
                                                (2U 
                                                 == 
                                                 (7U 
                                                  & ((IData)(1U) 
                                                     + 
                                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       << 0x1fU) 
                                                      | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         >> 1U)))))
                                                 : 
                                                (1U 
                                                 == 
                                                 (7U 
                                                  & ((IData)(1U) 
                                                     + 
                                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       << 0x1fU) 
                                                      | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         >> 1U))))));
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
                            if ((IData)(((0x120000U 
                                          == (0x1e0000U 
                                              & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                         & (2U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))))) {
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
                            } else if ((IData)(((0xc0000U 
                                                 == 
                                                 (0x1e0000U 
                                                  & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                                & (0U 
                                                   == 
                                                   (7U 
                                                    & ((IData)(1U) 
                                                       + 
                                                       ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         << 0x1fU) 
                                                        | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           >> 1U)))))))) {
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
                                if ((6U == (0xfU & 
                                            (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                             >> 0x11U)))) {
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
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((1U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? 0U
                                                : 3U) 
                                              << 0x14U));
                                    vlSelf->__PVT__s[2U] = 4U;
                                } else {
                                    vlSelf->__PVT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->__PVT__s[0U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
                                                ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->__PVT__s[1U] 
                                        = ((0xff8fffffU 
                                            & vlSelf->__PVT__s[1U]) 
                                           | (((0U 
                                                == 
                                                (7U 
                                                 & ((IData)(1U) 
                                                    + 
                                                    ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      << 0x1fU) 
                                                     | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 1U)))))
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
                                                         & (((IData)(1U) 
                                                             + 
                                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                              >> 1U)) 
                                                            << 0xcU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & (((IData)(1U) 
                                                             + 
                                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                              >> 1U)) 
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
                                                     & (((IData)(1U) 
                                                         + 
                                                         (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)) 
                                                        << 0xcU)))));
                    vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                             & vlSelf->__PVT__s[0U]) 
                                            | (0xffffff80U 
                                               & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                   << 7U) 
                                                  | (0x80U 
                                                     & (((IData)(1U) 
                                                         + 
                                                         (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)) 
                                                        << 7U)))));
                }
            }
        } else if ((0x2000U & vlSelf->__PVT__d[4U])) {
            if ((0x1000U & vlSelf->__PVT__d[4U])) {
                vlSelf->seq_last = (1U == (7U & ((IData)(1U) 
                                                 + 
                                                 ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   << 0x1fU) 
                                                  | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     >> 1U)))));
                if ((0U == (7U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                  << 0x1fU) 
                                                 | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    >> 1U)))))) {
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
                    vlSelf->__Vfunc_RB__206__x = (7U 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x15U));
                    vlSelf->__Vfunc_RB__206__Vfuncout 
                        = (0x20U | (IData)(vlSelf->__Vfunc_RB__206__x));
                    vlSelf->__PVT__s[3U] = ((0x81ffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__Vfunc_RB__206__Vfuncout) 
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
                vlSelf->seq_last = (1U == (7U & ((IData)(1U) 
                                                 + 
                                                 ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   << 0x1fU) 
                                                  | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     >> 1U)))));
                if ((0U == (7U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                  << 0x1fU) 
                                                 | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    >> 1U)))))) {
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
                    vlSelf->__Vfunc_RB__207__x = (7U 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x15U));
                    vlSelf->__Vfunc_RB__207__Vfuncout 
                        = (0x20U | (IData)(vlSelf->__Vfunc_RB__207__x));
                    vlSelf->__PVT__s[3U] = ((0xffc0ffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__Vfunc_RB__207__Vfuncout) 
                                               << 0x10U));
                }
            }
        } else if ((0x1000U & vlSelf->__PVT__d[4U])) {
            vlSelf->seq_last = (1U == (7U & ((IData)(1U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))));
            if ((0U == (7U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                              << 0x1fU) 
                                             | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U)))))) {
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
            vlSelf->seq_last = (1U == (7U & ((IData)(1U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))));
            if ((0U == (7U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                              << 0x1fU) 
                                             | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U)))))) {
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
            vlSelf->seq_last = (2U == (7U & ((IData)(1U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))));
            if ((0U == (7U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                              << 0x1fU) 
                                             | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U)))))) {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[1U] = (0xe00000U | 
                                        (0xfc0fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0x400000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                                   & vlSelf->__PVT__s[3U]));
            } else if ((1U == (7U & ((IData)(1U) + 
                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       << 0x1fU) | 
                                      (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       >> 1U)))))) {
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
            vlSelf->seq_last = (2U == (7U & ((IData)(1U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))));
            if ((0U == (7U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                              << 0x1fU) 
                                             | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U)))))) {
                vlSelf->__PVT__s[1U] = (0x8000000U 
                                        | vlSelf->__PVT__s[1U]);
                vlSelf->__PVT__s[1U] = (0xe00000U | 
                                        (0xfc0fffffU 
                                         & vlSelf->__PVT__s[1U]));
                vlSelf->__PVT__s[3U] = (0x400000U | 
                                        vlSelf->__PVT__s[3U]);
                vlSelf->__PVT__s[3U] = (0x2100U | (0xffff80ffU 
                                                   & vlSelf->__PVT__s[3U]));
            } else if ((1U == (7U & ((IData)(1U) + 
                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       << 0x1fU) | 
                                      (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       >> 1U)))))) {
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
            vlSelf->seq_last = (1U == (7U & ((IData)(1U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))));
            if ((0U == (7U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                              << 0x1fU) 
                                             | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U)))))) {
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
            vlSelf->seq_last = (3U == (7U & ((IData)(1U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))));
            if ((0U == (7U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                              << 0x1fU) 
                                             | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U)))))) {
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
            } else if ((1U == (7U & ((IData)(1U) + 
                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       << 0x1fU) | 
                                      (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       >> 1U)))))) {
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
            } else if ((2U == (7U & ((IData)(1U) + 
                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       << 0x1fU) | 
                                      (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       >> 1U)))))) {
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
            vlSelf->seq_last = (4U == (7U & ((IData)(1U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))));
            vlSelf->__PVT__s[1U] = ((0xfcffffffU & 
                                     vlSelf->__PVT__s[1U]) 
                                    | (((1U == (0xfU 
                                                & (vlSelf->__PVT__d[4U] 
                                                   >> 0xcU)))
                                         ? 1U : 2U) 
                                       << 0x18U));
            vlSelf->__PVT__s[1U] = (0x800000U | (0xff0fffffU 
                                                 & vlSelf->__PVT__s[1U]));
            if ((4U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       << 0x1fU) | 
                                      (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                       >> 1U))))) {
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
            } else if ((2U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                              << 0x1fU) 
                                             | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U))))) {
                if ((1U & ((IData)(1U) + (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                          >> 1U)))) {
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
            } else if ((1U & ((IData)(1U) + (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                             >> 1U)))) {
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
        vlSelf->seq_last = (4U == (7U & ((IData)(1U) 
                                         + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                             << 0x1fU) 
                                            | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                               >> 1U)))));
        vlSelf->__PVT__s[1U] = ((0xfcffffffU & vlSelf->__PVT__s[1U]) 
                                | (((1U == (0xfU & 
                                            (vlSelf->__PVT__d[4U] 
                                             >> 0xcU)))
                                     ? 1U : 2U) << 0x18U));
        vlSelf->__PVT__s[1U] = (0x800000U | (0xff0fffffU 
                                             & vlSelf->__PVT__s[1U]));
        if ((4U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                   << 0x1fU) | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U))))) {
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
        } else if ((2U & ((IData)(1U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                          << 0x1fU) 
                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                            >> 1U))))) {
            if ((1U & ((IData)(1U) + (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                      >> 1U)))) {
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
        } else if ((1U & ((IData)(1U) + (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                         >> 1U)))) {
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
        vlSelf->seq_last = (1U == (7U & ((IData)(1U) 
                                         + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                             << 0x1fU) 
                                            | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                               >> 1U)))));
        vlSelf->__PVT__unnamedblk1__DOT__bn = ((0x10U 
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0x15U)) 
                                               | (0xeU 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x19U)));
        vlSelf->__PVT__unnamedblk1__DOT__bm = ((0x10U 
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0x11U)) 
                                               | (0xeU 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x15U)));
        vlSelf->__PVT__s[4U] = (0xa0000U | (0xf1ffffU 
                                            & vlSelf->__PVT__s[4U]));
        vlSelf->__PVT__s[0U] = (0x800000U | vlSelf->__PVT__s[0U]);
        if ((0x100000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((1U & (~ (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                          >> 0x13U)))) {
                vlSelf->seq_last = ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])
                                     ? ((7U == (0xfU 
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0x11U)))
                                         ? (2U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                         : (1U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U))))))
                                     : (((9U == (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x11U))) 
                                         | (6U == (0xfU 
                                                   & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                      >> 0x11U))))
                                         ? (2U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                         : (1U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))));
            }
            if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                vlSelf->__PVT__s[0U] = (0x220000U | 
                                        (0xffc1ffffU 
                                         & vlSelf->__PVT__s[0U]));
                vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xfffff000U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bn) 
                                               << 0xcU) 
                                              | (0x1000U 
                                                 & (((IData)(1U) 
                                                     + 
                                                     (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      >> 1U)) 
                                                    << 0xcU)))));
                vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xffffff80U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                               << 7U) 
                                              | (0x80U 
                                                 & (((IData)(1U) 
                                                     + 
                                                     (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      >> 1U)) 
                                                    << 7U)))));
            } else if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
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
                if ((IData)(((0xe0000U == (0x1e0000U 
                                           & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                             & (0U == (7U & ((IData)(1U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))))))) {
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
                    if ((0xbU == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                          >> 0x11U)))) {
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((0U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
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
                    } else if ((0xaU == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                 >> 0x11U)))) {
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((0U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 7U));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((0U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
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
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 7U));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((1U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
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
                if ((IData)(((0x120000U == (0x1e0000U 
                                            & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                             & (2U == (7U & ((IData)(1U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))))))) {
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
                } else if ((IData)(((0xc0000U == (0x1e0000U 
                                                  & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                    & (0U == (7U & 
                                              ((IData)(1U) 
                                               + ((
                                                   vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   << 0x1fU) 
                                                  | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     >> 1U)))))))) {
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
                    if ((6U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                        >> 0x11U)))) {
                        vlSelf->__PVT__s[3U] = (0x7fffffffU 
                                                & vlSelf->__PVT__s[3U]);
                        vlSelf->__PVT__s[4U] = (8U 
                                                | (0xffffe0U 
                                                   & vlSelf->__PVT__s[4U]));
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((1U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 0xcU));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((1U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
                                                     ? 0U
                                                     : 3U) 
                                                   << 0x14U));
                        vlSelf->__PVT__s[2U] = 4U;
                    } else {
                        vlSelf->__PVT__s[0U] = ((0xfffe0fffU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (((0U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
                                                     ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                                     : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                                   << 0xcU));
                        vlSelf->__PVT__s[1U] = ((0xff8fffffU 
                                                 & vlSelf->__PVT__s[1U]) 
                                                | (((0U 
                                                     == 
                                                     (7U 
                                                      & ((IData)(1U) 
                                                         + 
                                                         ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                           << 0x1fU) 
                                                          | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                             >> 1U)))))
                                                     ? 0U
                                                     : 3U) 
                                                   << 0x14U));
                        vlSelf->__PVT__s[2U] = 4U;
                    }
                }
            }
        } else if ((0x80000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
            if ((0x40000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                if ((0x20000U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) {
                    vlSelf->seq_last = ((7U == (0xfU 
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0x11U)))
                                         ? (2U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                         : (1U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U))))));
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
                    if ((IData)(((0xe0000U == (0x1e0000U 
                                               & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                 & (0U == (7U & ((IData)(1U) 
                                                 + 
                                                 ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   << 0x1fU) 
                                                  | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     >> 1U)))))))) {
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
                        if ((0xbU == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                              >> 0x11U)))) {
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (((0U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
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
                        } else if ((0xaU == (0xfU & 
                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                              >> 0x11U)))) {
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (((0U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 7U));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((0U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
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
                                 | (((1U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 7U));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((1U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
                                      ? 0U : 3U) << 0x14U));
                            vlSelf->__PVT__s[2U] = 4U;
                        }
                    }
                } else {
                    vlSelf->seq_last = (((9U == (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x11U))) 
                                         | (6U == (0xfU 
                                                   & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                      >> 0x11U))))
                                         ? (2U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                         : (1U == (7U 
                                                   & ((IData)(1U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U))))));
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
                    if ((IData)(((0x120000U == (0x1e0000U 
                                                & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                 & (2U == (7U & ((IData)(1U) 
                                                 + 
                                                 ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   << 0x1fU) 
                                                  | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     >> 1U)))))))) {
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
                    } else if ((IData)(((0xc0000U == 
                                         (0x1e0000U 
                                          & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U])) 
                                        & (0U == (7U 
                                                  & ((IData)(1U) 
                                                     + 
                                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       << 0x1fU) 
                                                      | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         >> 1U)))))))) {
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
                        if ((6U == (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U)))) {
                            vlSelf->__PVT__s[3U] = 
                                (0x7fffffffU & vlSelf->__PVT__s[3U]);
                            vlSelf->__PVT__s[4U] = 
                                (8U | (0xffffe0U & 
                                       vlSelf->__PVT__s[4U]));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffe0fffU & vlSelf->__PVT__s[0U]) 
                                 | (((1U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 0xcU));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((1U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
                                      ? 0U : 3U) << 0x14U));
                            vlSelf->__PVT__s[2U] = 4U;
                        } else {
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffe0fffU & vlSelf->__PVT__s[0U]) 
                                 | (((0U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
                                      ? (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_lo)
                                      : (IData)(vlSelf->__PVT__unnamedblk1__DOT__w_hi)) 
                                    << 0xcU));
                            vlSelf->__PVT__s[1U] = 
                                ((0xff8fffffU & vlSelf->__PVT__s[1U]) 
                                 | (((0U == (7U & ((IData)(1U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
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
                                                 & (((IData)(1U) 
                                                     + 
                                                     (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      >> 1U)) 
                                                    << 0xcU)))));
                vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xffffff80U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                               << 7U) 
                                              | (0x80U 
                                                 & (((IData)(1U) 
                                                     + 
                                                     (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                      >> 1U)) 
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
                                             & (((IData)(1U) 
                                                 + 
                                                 (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                  >> 1U)) 
                                                << 0xcU)))));
            vlSelf->__PVT__s[0U] = ((0xfffff07fU & 
                                     vlSelf->__PVT__s[0U]) 
                                    | (0xffffff80U 
                                       & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                           << 7U) | 
                                          (0x80U & 
                                           (((IData)(1U) 
                                             + (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U)) 
                                            << 7U)))));
        }
    }
}
