// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_top.h for the primary calling header

#include "Vsh4_top__pch.h"
#include "Vsh4_top__Syms.h"
#include "Vsh4_top_sh4_decode.h"

VL_INLINE_OPT void Vsh4_top_sh4_decode___ico_sequent__TOP__sh4_top__DOT__core__DOT__decs2__0(Vsh4_top_sh4_decode* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+          Vsh4_top_sh4_decode___ico_sequent__TOP__sh4_top__DOT__core__DOT__decs2__0\n"); );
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
                    if ((0U == (7U & ((IData)(2U) + 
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
                                                      & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         << 0xbU)))));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (0xffffff80U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                    << 7U) 
                                                   | (0x80U 
                                                      & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         << 6U)))));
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
                                                   & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                    & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                        & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                      & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         << 0xbU)))));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (0xffffff80U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                    << 7U) 
                                                   | (0x80U 
                                                      & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         << 6U)))));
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
                                                         & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            << 0xbU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            << 6U)))));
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
                                                         & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            << 0xbU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            << 6U)))));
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
                                               ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                               ((IData)(2U) 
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
                                                & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                    & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                         & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            << 0xbU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            << 6U)))));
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
                                                     & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0xbU)))));
                    vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                             & vlSelf->__PVT__s[0U]) 
                                            | (0xffffff80U 
                                               & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                   << 7U) 
                                                  | (0x80U 
                                                     & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 6U)))));
                }
            }
        } else if ((0x2000U & vlSelf->__PVT__d[4U])) {
            if ((0x1000U & vlSelf->__PVT__d[4U])) {
                if ((0U == (7U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
                    vlSelf->__Vfunc_RB__384__x = (7U 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x15U));
                    vlSelf->__Vfunc_RB__384__Vfuncout 
                        = (0x20U | (IData)(vlSelf->__Vfunc_RB__384__x));
                    vlSelf->__PVT__s[3U] = ((0x81ffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__Vfunc_RB__384__Vfuncout) 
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
            } else if ((0U == (7U & ((IData)(2U) + 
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
                vlSelf->__Vfunc_RB__385__x = (7U & 
                                              (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                               >> 0x15U));
                vlSelf->__Vfunc_RB__385__Vfuncout = 
                    (0x20U | (IData)(vlSelf->__Vfunc_RB__385__x));
                vlSelf->__PVT__s[3U] = ((0xffc0ffffU 
                                         & vlSelf->__PVT__s[3U]) 
                                        | ((IData)(vlSelf->__Vfunc_RB__385__Vfuncout) 
                                           << 0x10U));
            }
        } else if ((0x1000U & vlSelf->__PVT__d[4U])) {
            if ((0U == (7U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
        } else if ((0U == (7U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
            if ((0U == (7U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
            } else if ((1U == (7U & ((IData)(2U) + 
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
            if ((0U == (7U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
            } else if ((1U == (7U & ((IData)(2U) + 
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
        } else if ((0U == (7U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
            if ((0U == (7U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
            } else if ((1U == (7U & ((IData)(2U) + 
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
            } else if ((2U == (7U & ((IData)(2U) + 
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
            if ((4U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
            } else if ((2U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                              << 0x1fU) 
                                             | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U))))) {
                if ((2U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U])) {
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
            } else if ((2U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U])) {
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
        if ((4U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
        } else if ((2U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                          << 0x1fU) 
                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                            >> 1U))))) {
            if ((2U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U])) {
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
        } else if ((2U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U])) {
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
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    << 0xbU)))));
                vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xffffff80U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                               << 7U) 
                                              | (0x80U 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    << 6U)))));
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
                             & (0U == (7U & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                             & (2U == (7U & ((IData)(2U) 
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
                                              ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                 & (0U == (7U & ((IData)(2U) 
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
                                 | (((0U == (7U & ((IData)(2U) 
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
                                 | (((0U == (7U & ((IData)(2U) 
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
                                 | (((0U == (7U & ((IData)(2U) 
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
                                 | (((1U == (7U & ((IData)(2U) 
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
                                 | (((1U == (7U & ((IData)(2U) 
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
                                 & (2U == (7U & ((IData)(2U) 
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
                                                  & ((IData)(2U) 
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
                                 | (((1U == (7U & ((IData)(2U) 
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
                                 | (((1U == (7U & ((IData)(2U) 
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
                                 | (((0U == (7U & ((IData)(2U) 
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
                                 | (((0U == (7U & ((IData)(2U) 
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
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    << 0xbU)))));
                vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xffffff80U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                               << 7U) 
                                              | (0x80U 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    << 6U)))));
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
                                             & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                << 0xbU)))));
            vlSelf->__PVT__s[0U] = ((0xfffff07fU & 
                                     vlSelf->__PVT__s[0U]) 
                                    | (0xffffff80U 
                                       & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                           << 7U) | 
                                          (0x80U & 
                                           (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                            << 6U)))));
        }
    }
}

VL_INLINE_OPT void Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__decs2__0(Vsh4_top_sh4_decode* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+          Vsh4_top_sh4_decode___nba_sequent__TOP__sh4_top__DOT__core__DOT__decs2__0\n"); );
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
    CData/*5:0*/ __Vfunc_R__391__Vfuncout;
    __Vfunc_R__391__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__391__x;
    __Vfunc_R__391__x = 0;
    CData/*5:0*/ __Vfunc_R__392__Vfuncout;
    __Vfunc_R__392__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__392__x;
    __Vfunc_R__392__x = 0;
    CData/*5:0*/ __Vfunc_R__393__Vfuncout;
    __Vfunc_R__393__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__393__x;
    __Vfunc_R__393__x = 0;
    CData/*5:0*/ __Vfunc_R__394__Vfuncout;
    __Vfunc_R__394__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__394__x;
    __Vfunc_R__394__x = 0;
    CData/*5:0*/ __Vfunc_R__395__Vfuncout;
    __Vfunc_R__395__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__395__x;
    __Vfunc_R__395__x = 0;
    CData/*5:0*/ __Vfunc_R__396__Vfuncout;
    __Vfunc_R__396__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__396__x;
    __Vfunc_R__396__x = 0;
    CData/*5:0*/ __Vfunc_R__397__Vfuncout;
    __Vfunc_R__397__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__397__x;
    __Vfunc_R__397__x = 0;
    CData/*5:0*/ __Vfunc_R__398__Vfuncout;
    __Vfunc_R__398__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__398__x;
    __Vfunc_R__398__x = 0;
    CData/*5:0*/ __Vfunc_R__399__Vfuncout;
    __Vfunc_R__399__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__399__x;
    __Vfunc_R__399__x = 0;
    CData/*5:0*/ __Vfunc_R__400__Vfuncout;
    __Vfunc_R__400__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__400__x;
    __Vfunc_R__400__x = 0;
    CData/*5:0*/ __Vfunc_R__401__Vfuncout;
    __Vfunc_R__401__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__401__x;
    __Vfunc_R__401__x = 0;
    CData/*5:0*/ __Vfunc_R__404__Vfuncout;
    __Vfunc_R__404__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__404__x;
    __Vfunc_R__404__x = 0;
    CData/*5:0*/ __Vfunc_R__406__Vfuncout;
    __Vfunc_R__406__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__406__x;
    __Vfunc_R__406__x = 0;
    CData/*5:0*/ __Vfunc_R__407__Vfuncout;
    __Vfunc_R__407__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__407__x;
    __Vfunc_R__407__x = 0;
    CData/*5:0*/ __Vfunc_R__408__Vfuncout;
    __Vfunc_R__408__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__408__x;
    __Vfunc_R__408__x = 0;
    CData/*5:0*/ __Vfunc_R__409__Vfuncout;
    __Vfunc_R__409__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__409__x;
    __Vfunc_R__409__x = 0;
    CData/*5:0*/ __Vfunc_R__410__Vfuncout;
    __Vfunc_R__410__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__410__x;
    __Vfunc_R__410__x = 0;
    CData/*5:0*/ __Vfunc_R__411__Vfuncout;
    __Vfunc_R__411__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__411__x;
    __Vfunc_R__411__x = 0;
    CData/*5:0*/ __Vfunc_R__413__Vfuncout;
    __Vfunc_R__413__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__413__x;
    __Vfunc_R__413__x = 0;
    CData/*5:0*/ __Vfunc_R__414__Vfuncout;
    __Vfunc_R__414__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__414__x;
    __Vfunc_R__414__x = 0;
    CData/*5:0*/ __Vfunc_R__415__Vfuncout;
    __Vfunc_R__415__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__415__x;
    __Vfunc_R__415__x = 0;
    CData/*5:0*/ __Vfunc_R__416__Vfuncout;
    __Vfunc_R__416__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__416__x;
    __Vfunc_R__416__x = 0;
    CData/*5:0*/ __Vfunc_R__417__Vfuncout;
    __Vfunc_R__417__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__417__x;
    __Vfunc_R__417__x = 0;
    CData/*5:0*/ __Vfunc_R__418__Vfuncout;
    __Vfunc_R__418__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__418__x;
    __Vfunc_R__418__x = 0;
    CData/*5:0*/ __Vfunc_R__420__Vfuncout;
    __Vfunc_R__420__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__420__x;
    __Vfunc_R__420__x = 0;
    CData/*5:0*/ __Vfunc_R__421__Vfuncout;
    __Vfunc_R__421__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__421__x;
    __Vfunc_R__421__x = 0;
    CData/*5:0*/ __Vfunc_R__423__Vfuncout;
    __Vfunc_R__423__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__423__x;
    __Vfunc_R__423__x = 0;
    CData/*5:0*/ __Vfunc_R__424__Vfuncout;
    __Vfunc_R__424__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__424__x;
    __Vfunc_R__424__x = 0;
    CData/*5:0*/ __Vfunc_R__426__Vfuncout;
    __Vfunc_R__426__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__426__x;
    __Vfunc_R__426__x = 0;
    CData/*5:0*/ __Vfunc_R__427__Vfuncout;
    __Vfunc_R__427__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__427__x;
    __Vfunc_R__427__x = 0;
    CData/*5:0*/ __Vfunc_R__428__Vfuncout;
    __Vfunc_R__428__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__428__x;
    __Vfunc_R__428__x = 0;
    CData/*5:0*/ __Vfunc_R__429__Vfuncout;
    __Vfunc_R__429__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__429__x;
    __Vfunc_R__429__x = 0;
    CData/*5:0*/ __Vfunc_R__431__Vfuncout;
    __Vfunc_R__431__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__431__x;
    __Vfunc_R__431__x = 0;
    CData/*5:0*/ __Vfunc_R__432__Vfuncout;
    __Vfunc_R__432__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__432__x;
    __Vfunc_R__432__x = 0;
    CData/*5:0*/ __Vfunc_R__433__Vfuncout;
    __Vfunc_R__433__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__433__x;
    __Vfunc_R__433__x = 0;
    CData/*5:0*/ __Vfunc_R__434__Vfuncout;
    __Vfunc_R__434__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__434__x;
    __Vfunc_R__434__x = 0;
    CData/*5:0*/ __Vfunc_R__435__Vfuncout;
    __Vfunc_R__435__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__435__x;
    __Vfunc_R__435__x = 0;
    CData/*5:0*/ __Vfunc_R__436__Vfuncout;
    __Vfunc_R__436__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__436__x;
    __Vfunc_R__436__x = 0;
    CData/*5:0*/ __Vfunc_R__444__Vfuncout;
    __Vfunc_R__444__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__444__x;
    __Vfunc_R__444__x = 0;
    CData/*5:0*/ __Vfunc_R__446__Vfuncout;
    __Vfunc_R__446__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__446__x;
    __Vfunc_R__446__x = 0;
    CData/*5:0*/ __Vfunc_R__448__Vfuncout;
    __Vfunc_R__448__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__448__x;
    __Vfunc_R__448__x = 0;
    CData/*5:0*/ __Vfunc_R__450__Vfuncout;
    __Vfunc_R__450__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__450__x;
    __Vfunc_R__450__x = 0;
    CData/*5:0*/ __Vfunc_R__452__Vfuncout;
    __Vfunc_R__452__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__452__x;
    __Vfunc_R__452__x = 0;
    CData/*5:0*/ __Vfunc_R__453__Vfuncout;
    __Vfunc_R__453__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__453__x;
    __Vfunc_R__453__x = 0;
    CData/*5:0*/ __Vfunc_R__454__Vfuncout;
    __Vfunc_R__454__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__454__x;
    __Vfunc_R__454__x = 0;
    CData/*5:0*/ __Vfunc_R__455__Vfuncout;
    __Vfunc_R__455__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__455__x;
    __Vfunc_R__455__x = 0;
    CData/*5:0*/ __Vfunc_R__457__Vfuncout;
    __Vfunc_R__457__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__457__x;
    __Vfunc_R__457__x = 0;
    CData/*5:0*/ __Vfunc_R__459__Vfuncout;
    __Vfunc_R__459__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__459__x;
    __Vfunc_R__459__x = 0;
    CData/*5:0*/ __Vfunc_R__461__Vfuncout;
    __Vfunc_R__461__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__461__x;
    __Vfunc_R__461__x = 0;
    CData/*5:0*/ __Vfunc_R__463__Vfuncout;
    __Vfunc_R__463__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__463__x;
    __Vfunc_R__463__x = 0;
    CData/*5:0*/ __Vfunc_R__466__Vfuncout;
    __Vfunc_R__466__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__466__x;
    __Vfunc_R__466__x = 0;
    CData/*5:0*/ __Vfunc_R__468__Vfuncout;
    __Vfunc_R__468__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__468__x;
    __Vfunc_R__468__x = 0;
    CData/*5:0*/ __Vfunc_R__470__Vfuncout;
    __Vfunc_R__470__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__470__x;
    __Vfunc_R__470__x = 0;
    CData/*5:0*/ __Vfunc_R__472__Vfuncout;
    __Vfunc_R__472__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__472__x;
    __Vfunc_R__472__x = 0;
    CData/*5:0*/ __Vfunc_R__474__Vfuncout;
    __Vfunc_R__474__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__474__x;
    __Vfunc_R__474__x = 0;
    CData/*5:0*/ __Vfunc_R__476__Vfuncout;
    __Vfunc_R__476__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__476__x;
    __Vfunc_R__476__x = 0;
    CData/*5:0*/ __Vfunc_R__478__Vfuncout;
    __Vfunc_R__478__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__478__x;
    __Vfunc_R__478__x = 0;
    CData/*5:0*/ __Vfunc_R__480__Vfuncout;
    __Vfunc_R__480__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__480__x;
    __Vfunc_R__480__x = 0;
    CData/*5:0*/ __Vfunc_R__482__Vfuncout;
    __Vfunc_R__482__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__482__x;
    __Vfunc_R__482__x = 0;
    CData/*5:0*/ __Vfunc_R__484__Vfuncout;
    __Vfunc_R__484__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__484__x;
    __Vfunc_R__484__x = 0;
    CData/*5:0*/ __Vfunc_R__487__Vfuncout;
    __Vfunc_R__487__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__487__x;
    __Vfunc_R__487__x = 0;
    CData/*5:0*/ __Vfunc_R__488__Vfuncout;
    __Vfunc_R__488__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__488__x;
    __Vfunc_R__488__x = 0;
    CData/*5:0*/ __Vfunc_R__498__Vfuncout;
    __Vfunc_R__498__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__498__x;
    __Vfunc_R__498__x = 0;
    CData/*5:0*/ __Vfunc_R__499__Vfuncout;
    __Vfunc_R__499__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__499__x;
    __Vfunc_R__499__x = 0;
    CData/*5:0*/ __Vfunc_R__500__Vfuncout;
    __Vfunc_R__500__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__500__x;
    __Vfunc_R__500__x = 0;
    CData/*5:0*/ __Vfunc_R__501__Vfuncout;
    __Vfunc_R__501__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__501__x;
    __Vfunc_R__501__x = 0;
    CData/*5:0*/ __Vfunc_R__503__Vfuncout;
    __Vfunc_R__503__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__503__x;
    __Vfunc_R__503__x = 0;
    CData/*5:0*/ __Vfunc_R__504__Vfuncout;
    __Vfunc_R__504__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__504__x;
    __Vfunc_R__504__x = 0;
    CData/*5:0*/ __Vfunc_R__506__Vfuncout;
    __Vfunc_R__506__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__506__x;
    __Vfunc_R__506__x = 0;
    CData/*5:0*/ __Vfunc_R__507__Vfuncout;
    __Vfunc_R__507__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__507__x;
    __Vfunc_R__507__x = 0;
    CData/*5:0*/ __Vfunc_R__508__Vfuncout;
    __Vfunc_R__508__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__508__x;
    __Vfunc_R__508__x = 0;
    CData/*5:0*/ __Vfunc_R__510__Vfuncout;
    __Vfunc_R__510__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__510__x;
    __Vfunc_R__510__x = 0;
    CData/*5:0*/ __Vfunc_R__513__Vfuncout;
    __Vfunc_R__513__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__513__x;
    __Vfunc_R__513__x = 0;
    CData/*5:0*/ __Vfunc_R__514__Vfuncout;
    __Vfunc_R__514__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__514__x;
    __Vfunc_R__514__x = 0;
    CData/*5:0*/ __Vfunc_R__515__Vfuncout;
    __Vfunc_R__515__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__515__x;
    __Vfunc_R__515__x = 0;
    CData/*5:0*/ __Vfunc_R__516__Vfuncout;
    __Vfunc_R__516__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__516__x;
    __Vfunc_R__516__x = 0;
    CData/*5:0*/ __Vfunc_R__519__Vfuncout;
    __Vfunc_R__519__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__519__x;
    __Vfunc_R__519__x = 0;
    CData/*5:0*/ __Vfunc_R__521__Vfuncout;
    __Vfunc_R__521__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__521__x;
    __Vfunc_R__521__x = 0;
    CData/*5:0*/ __Vfunc_R__523__Vfuncout;
    __Vfunc_R__523__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__523__x;
    __Vfunc_R__523__x = 0;
    CData/*5:0*/ __Vfunc_R__525__Vfuncout;
    __Vfunc_R__525__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__525__x;
    __Vfunc_R__525__x = 0;
    CData/*5:0*/ __Vfunc_R__527__Vfuncout;
    __Vfunc_R__527__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__527__x;
    __Vfunc_R__527__x = 0;
    CData/*5:0*/ __Vfunc_R__529__Vfuncout;
    __Vfunc_R__529__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__529__x;
    __Vfunc_R__529__x = 0;
    CData/*5:0*/ __Vfunc_R__530__Vfuncout;
    __Vfunc_R__530__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__530__x;
    __Vfunc_R__530__x = 0;
    CData/*5:0*/ __Vfunc_R__531__Vfuncout;
    __Vfunc_R__531__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__531__x;
    __Vfunc_R__531__x = 0;
    CData/*5:0*/ __Vfunc_R__532__Vfuncout;
    __Vfunc_R__532__Vfuncout = 0;
    CData/*3:0*/ __Vfunc_R__532__x;
    __Vfunc_R__532__x = 0;
    // Body
    vlSelf->__VdfgExtracted_h53a1fd62__0 = ((0xfU & 
                                             (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                              >> 0x15U)) 
                                            == (0xfU 
                                                & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                   >> 0x19U)));
    __Vfunc_R__506__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__506__Vfuncout = __Vfunc_R__506__x;
    vlSelf->__VdfgExtracted_hf058a02d__34 = __Vfunc_R__506__Vfuncout;
    __Vfunc_R__507__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__507__Vfuncout = __Vfunc_R__507__x;
    vlSelf->__VdfgExtracted_h69b8961f__34 = __Vfunc_R__507__Vfuncout;
    __Vfunc_R__508__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__508__Vfuncout = __Vfunc_R__508__x;
    vlSelf->__VdfgExtracted_hf058a02d__35 = __Vfunc_R__508__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__38 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__509__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__509__Vfuncout 
                        = vlSelf->__Vfunc_R__509__x;
                }(), (IData)(vlSelf->__Vfunc_R__509__Vfuncout)) 
                                                   << 1U));
    __Vfunc_R__510__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__510__Vfuncout = __Vfunc_R__510__x;
    vlSelf->__VdfgExtracted_h69b8961f__35 = __Vfunc_R__510__Vfuncout;
    vlSelf->__VdfgExtracted_h5e5593d8__2 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__511__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x15U));
                    vlSelf->__Vfunc_R__511__Vfuncout 
                        = vlSelf->__Vfunc_R__511__x;
                }(), (IData)(vlSelf->__Vfunc_R__511__Vfuncout)) 
                                                  << 1U));
    vlSelf->__VdfgExtracted_h5e5593d8__3 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__512__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x15U));
                    vlSelf->__Vfunc_R__512__Vfuncout 
                        = vlSelf->__Vfunc_R__512__x;
                }(), (IData)(vlSelf->__Vfunc_R__512__Vfuncout)) 
                                                  << 1U));
    __Vfunc_R__513__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__513__Vfuncout = __Vfunc_R__513__x;
    vlSelf->__VdfgExtracted_hf058a02d__36 = __Vfunc_R__513__Vfuncout;
    __Vfunc_R__514__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__514__Vfuncout = __Vfunc_R__514__x;
    vlSelf->__VdfgExtracted_hf058a02d__37 = __Vfunc_R__514__Vfuncout;
    __Vfunc_R__515__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__515__Vfuncout = __Vfunc_R__515__x;
    vlSelf->__VdfgExtracted_hf058a02d__38 = __Vfunc_R__515__Vfuncout;
    __Vfunc_R__516__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__516__Vfuncout = __Vfunc_R__516__x;
    vlSelf->__VdfgExtracted_hf058a02d__39 = __Vfunc_R__516__Vfuncout;
    vlSelf->__VdfgExtracted_h926d5c33__4 = (1ULL | 
                                            ((QData)((IData)(
                                                             ([&]() {
                            vlSelf->__Vfunc_zx8__517__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_zx8__517__Vfuncout 
                                = vlSelf->__Vfunc_zx8__517__x;
                        }(), vlSelf->__Vfunc_zx8__517__Vfuncout))) 
                                             << 1U));
    vlSelf->__VdfgExtracted_h926d5c33__5 = (1ULL | 
                                            ((QData)((IData)(
                                                             ([&]() {
                            vlSelf->__Vfunc_zx8__518__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_zx8__518__Vfuncout 
                                = vlSelf->__Vfunc_zx8__518__x;
                        }(), vlSelf->__Vfunc_zx8__518__Vfuncout))) 
                                             << 1U));
    __Vfunc_R__519__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__519__Vfuncout = __Vfunc_R__519__x;
    vlSelf->__VdfgExtracted_hf058a02d__40 = __Vfunc_R__519__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__39 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__520__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__520__Vfuncout 
                        = vlSelf->__Vfunc_R__520__x;
                }(), (IData)(vlSelf->__Vfunc_R__520__Vfuncout)) 
                                                   << 1U));
    __Vfunc_R__521__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__521__Vfuncout = __Vfunc_R__521__x;
    vlSelf->__VdfgExtracted_hf058a02d__41 = __Vfunc_R__521__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__40 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__522__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__522__Vfuncout 
                        = vlSelf->__Vfunc_R__522__x;
                }(), (IData)(vlSelf->__Vfunc_R__522__Vfuncout)) 
                                                   << 1U));
    __Vfunc_R__523__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__523__Vfuncout = __Vfunc_R__523__x;
    vlSelf->__VdfgExtracted_hf058a02d__42 = __Vfunc_R__523__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__41 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__524__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__524__Vfuncout 
                        = vlSelf->__Vfunc_R__524__x;
                }(), (IData)(vlSelf->__Vfunc_R__524__Vfuncout)) 
                                                   << 1U));
    __Vfunc_R__525__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__525__Vfuncout = __Vfunc_R__525__x;
    vlSelf->__VdfgExtracted_hf058a02d__43 = __Vfunc_R__525__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__42 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__526__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__526__Vfuncout 
                        = vlSelf->__Vfunc_R__526__x;
                }(), (IData)(vlSelf->__Vfunc_R__526__Vfuncout)) 
                                                   << 1U));
    __Vfunc_R__527__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__527__Vfuncout = __Vfunc_R__527__x;
    vlSelf->__VdfgExtracted_h69b8961f__36 = __Vfunc_R__527__Vfuncout;
    vlSelf->__VdfgExtracted_h5e5593d8__4 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__528__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x15U));
                    vlSelf->__Vfunc_R__528__Vfuncout 
                        = vlSelf->__Vfunc_R__528__x;
                }(), (IData)(vlSelf->__Vfunc_R__528__Vfuncout)) 
                                                  << 1U));
    __Vfunc_R__529__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__529__Vfuncout = __Vfunc_R__529__x;
    vlSelf->__VdfgExtracted_h69b8961f__37 = __Vfunc_R__529__Vfuncout;
    __Vfunc_R__530__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__530__Vfuncout = __Vfunc_R__530__x;
    vlSelf->__VdfgExtracted_h69b8961f__38 = __Vfunc_R__530__Vfuncout;
    __Vfunc_R__531__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__531__Vfuncout = __Vfunc_R__531__x;
    vlSelf->__VdfgExtracted_hf058a02d__44 = __Vfunc_R__531__Vfuncout;
    __Vfunc_R__532__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__532__Vfuncout = __Vfunc_R__532__x;
    vlSelf->__VdfgExtracted_hf058a02d__45 = __Vfunc_R__532__Vfuncout;
    vlSelf->__VdfgExtracted_hab4f17e2__43 = (1U | (
                                                   ([&]() {
                    vlSelf->__Vfunc_R__533__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__533__Vfuncout 
                        = vlSelf->__Vfunc_R__533__x;
                }(), (IData)(vlSelf->__Vfunc_R__533__Vfuncout)) 
                                                   << 1U));
    __VdfgExtracted_hab4f17e2__0 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__390__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__390__Vfuncout 
                        = vlSelf->__Vfunc_R__390__x;
                }(), (IData)(vlSelf->__Vfunc_R__390__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__391__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__391__Vfuncout = __Vfunc_R__391__x;
    __VdfgExtracted_hf058a02d__0 = __Vfunc_R__391__Vfuncout;
    __Vfunc_R__392__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__392__Vfuncout = __Vfunc_R__392__x;
    __VdfgExtracted_hf058a02d__1 = __Vfunc_R__392__Vfuncout;
    __Vfunc_R__393__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__393__Vfuncout = __Vfunc_R__393__x;
    __VdfgExtracted_hf058a02d__2 = __Vfunc_R__393__Vfuncout;
    __Vfunc_R__394__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__394__Vfuncout = __Vfunc_R__394__x;
    __VdfgExtracted_hf058a02d__3 = __Vfunc_R__394__Vfuncout;
    __Vfunc_R__395__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__395__Vfuncout = __Vfunc_R__395__x;
    __VdfgExtracted_hf058a02d__4 = __Vfunc_R__395__Vfuncout;
    __Vfunc_R__396__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__396__Vfuncout = __Vfunc_R__396__x;
    __VdfgExtracted_hf058a02d__5 = __Vfunc_R__396__Vfuncout;
    __Vfunc_R__397__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__397__Vfuncout = __Vfunc_R__397__x;
    __VdfgExtracted_hf058a02d__6 = __Vfunc_R__397__Vfuncout;
    __Vfunc_R__398__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__398__Vfuncout = __Vfunc_R__398__x;
    __VdfgExtracted_hf058a02d__7 = __Vfunc_R__398__Vfuncout;
    __Vfunc_R__399__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__399__Vfuncout = __Vfunc_R__399__x;
    __VdfgExtracted_h69b8961f__0 = __Vfunc_R__399__Vfuncout;
    __Vfunc_R__400__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__400__Vfuncout = __Vfunc_R__400__x;
    __VdfgExtracted_hf058a02d__8 = __Vfunc_R__400__Vfuncout;
    __Vfunc_R__401__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__401__Vfuncout = __Vfunc_R__401__x;
    __VdfgExtracted_h69b8961f__1 = __Vfunc_R__401__Vfuncout;
    __VdfgExtracted_hab4f17e2__1 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__402__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__402__Vfuncout 
                        = vlSelf->__Vfunc_R__402__x;
                }(), (IData)(vlSelf->__Vfunc_R__402__Vfuncout)) 
                                          << 1U));
    __VdfgExtracted_hab4f17e2__2 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__403__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__403__Vfuncout 
                        = vlSelf->__Vfunc_R__403__x;
                }(), (IData)(vlSelf->__Vfunc_R__403__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__404__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__404__Vfuncout = __Vfunc_R__404__x;
    __VdfgExtracted_h69b8961f__2 = __Vfunc_R__404__Vfuncout;
    __VdfgExtracted_hab4f17e2__3 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__405__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__405__Vfuncout 
                        = vlSelf->__Vfunc_R__405__x;
                }(), (IData)(vlSelf->__Vfunc_R__405__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__406__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__406__Vfuncout = __Vfunc_R__406__x;
    __VdfgExtracted_hf058a02d__9 = __Vfunc_R__406__Vfuncout;
    __Vfunc_R__407__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__407__Vfuncout = __Vfunc_R__407__x;
    __VdfgExtracted_h69b8961f__3 = __Vfunc_R__407__Vfuncout;
    __Vfunc_R__408__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__408__Vfuncout = __Vfunc_R__408__x;
    __VdfgExtracted_hf058a02d__10 = __Vfunc_R__408__Vfuncout;
    __Vfunc_R__409__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__409__Vfuncout = __Vfunc_R__409__x;
    __VdfgExtracted_h69b8961f__4 = __Vfunc_R__409__Vfuncout;
    __Vfunc_R__410__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__410__Vfuncout = __Vfunc_R__410__x;
    __VdfgExtracted_hf058a02d__11 = __Vfunc_R__410__Vfuncout;
    __Vfunc_R__411__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__411__Vfuncout = __Vfunc_R__411__x;
    __VdfgExtracted_h69b8961f__5 = __Vfunc_R__411__Vfuncout;
    __VdfgExtracted_hab4f17e2__4 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__412__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__412__Vfuncout 
                        = vlSelf->__Vfunc_R__412__x;
                }(), (IData)(vlSelf->__Vfunc_R__412__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__413__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__413__Vfuncout = __Vfunc_R__413__x;
    __VdfgExtracted_hf058a02d__12 = __Vfunc_R__413__Vfuncout;
    __Vfunc_R__414__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__414__Vfuncout = __Vfunc_R__414__x;
    __VdfgExtracted_h69b8961f__6 = __Vfunc_R__414__Vfuncout;
    __Vfunc_R__415__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__415__Vfuncout = __Vfunc_R__415__x;
    __VdfgExtracted_hf058a02d__13 = __Vfunc_R__415__Vfuncout;
    __Vfunc_R__416__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__416__Vfuncout = __Vfunc_R__416__x;
    __VdfgExtracted_h69b8961f__7 = __Vfunc_R__416__Vfuncout;
    __Vfunc_R__417__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__417__Vfuncout = __Vfunc_R__417__x;
    __VdfgExtracted_hf058a02d__14 = __Vfunc_R__417__Vfuncout;
    __Vfunc_R__418__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__418__Vfuncout = __Vfunc_R__418__x;
    __VdfgExtracted_h69b8961f__8 = __Vfunc_R__418__Vfuncout;
    __VdfgExtracted_hab4f17e2__5 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__419__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__419__Vfuncout 
                        = vlSelf->__Vfunc_R__419__x;
                }(), (IData)(vlSelf->__Vfunc_R__419__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__420__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__420__Vfuncout = __Vfunc_R__420__x;
    __VdfgExtracted_hf058a02d__15 = __Vfunc_R__420__Vfuncout;
    __Vfunc_R__421__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__421__Vfuncout = __Vfunc_R__421__x;
    __VdfgExtracted_h69b8961f__9 = __Vfunc_R__421__Vfuncout;
    __VdfgExtracted_hab4f17e2__6 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__422__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__422__Vfuncout 
                        = vlSelf->__Vfunc_R__422__x;
                }(), (IData)(vlSelf->__Vfunc_R__422__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__423__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__423__Vfuncout = __Vfunc_R__423__x;
    __VdfgExtracted_hf058a02d__16 = __Vfunc_R__423__Vfuncout;
    __Vfunc_R__424__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__424__Vfuncout = __Vfunc_R__424__x;
    __VdfgExtracted_h69b8961f__10 = __Vfunc_R__424__Vfuncout;
    __VdfgExtracted_hab4f17e2__7 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__425__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__425__Vfuncout 
                        = vlSelf->__Vfunc_R__425__x;
                }(), (IData)(vlSelf->__Vfunc_R__425__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__426__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__426__Vfuncout = __Vfunc_R__426__x;
    __VdfgExtracted_hf058a02d__17 = __Vfunc_R__426__Vfuncout;
    __Vfunc_R__427__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__427__Vfuncout = __Vfunc_R__427__x;
    __VdfgExtracted_h69b8961f__11 = __Vfunc_R__427__Vfuncout;
    __Vfunc_R__428__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__428__Vfuncout = __Vfunc_R__428__x;
    __VdfgExtracted_hf058a02d__18 = __Vfunc_R__428__Vfuncout;
    __Vfunc_R__429__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__429__Vfuncout = __Vfunc_R__429__x;
    __VdfgExtracted_h69b8961f__12 = __Vfunc_R__429__Vfuncout;
    __VdfgExtracted_hab4f17e2__8 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__430__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__430__Vfuncout 
                        = vlSelf->__Vfunc_R__430__x;
                }(), (IData)(vlSelf->__Vfunc_R__430__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__431__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__431__Vfuncout = __Vfunc_R__431__x;
    __VdfgExtracted_hf058a02d__19 = __Vfunc_R__431__Vfuncout;
    __Vfunc_R__432__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__432__Vfuncout = __Vfunc_R__432__x;
    __VdfgExtracted_h69b8961f__13 = __Vfunc_R__432__Vfuncout;
    __Vfunc_R__433__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__433__Vfuncout = __Vfunc_R__433__x;
    __VdfgExtracted_hf058a02d__20 = __Vfunc_R__433__Vfuncout;
    __Vfunc_R__434__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__434__Vfuncout = __Vfunc_R__434__x;
    __VdfgExtracted_h69b8961f__14 = __Vfunc_R__434__Vfuncout;
    __Vfunc_R__435__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__435__Vfuncout = __Vfunc_R__435__x;
    __VdfgExtracted_hf058a02d__21 = __Vfunc_R__435__Vfuncout;
    __Vfunc_R__436__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__436__Vfuncout = __Vfunc_R__436__x;
    __VdfgExtracted_h69b8961f__15 = __Vfunc_R__436__Vfuncout;
    __VdfgExtracted_hab4f17e2__9 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__437__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__437__Vfuncout 
                        = vlSelf->__Vfunc_R__437__x;
                }(), (IData)(vlSelf->__Vfunc_R__437__Vfuncout)) 
                                          << 1U));
    __VdfgExtracted_hab4f17e2__10 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__438__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__438__Vfuncout 
                        = vlSelf->__Vfunc_R__438__x;
                }(), (IData)(vlSelf->__Vfunc_R__438__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hab4f17e2__11 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__439__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__439__Vfuncout 
                        = vlSelf->__Vfunc_R__439__x;
                }(), (IData)(vlSelf->__Vfunc_R__439__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hab4f17e2__12 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__440__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__440__Vfuncout 
                        = vlSelf->__Vfunc_R__440__x;
                }(), (IData)(vlSelf->__Vfunc_R__440__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hab4f17e2__13 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__441__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__441__Vfuncout 
                        = vlSelf->__Vfunc_R__441__x;
                }(), (IData)(vlSelf->__Vfunc_R__441__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hab4f17e2__14 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__442__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__442__Vfuncout 
                        = vlSelf->__Vfunc_R__442__x;
                }(), (IData)(vlSelf->__Vfunc_R__442__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hab4f17e2__15 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__443__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__443__Vfuncout 
                        = vlSelf->__Vfunc_R__443__x;
                }(), (IData)(vlSelf->__Vfunc_R__443__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__444__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__444__Vfuncout = __Vfunc_R__444__x;
    __VdfgExtracted_hf058a02d__22 = __Vfunc_R__444__Vfuncout;
    __VdfgExtracted_hab4f17e2__16 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__445__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__445__Vfuncout 
                        = vlSelf->__Vfunc_R__445__x;
                }(), (IData)(vlSelf->__Vfunc_R__445__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__446__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__446__Vfuncout = __Vfunc_R__446__x;
    __VdfgExtracted_hf058a02d__23 = __Vfunc_R__446__Vfuncout;
    __VdfgExtracted_hab4f17e2__17 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__447__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__447__Vfuncout 
                        = vlSelf->__Vfunc_R__447__x;
                }(), (IData)(vlSelf->__Vfunc_R__447__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__448__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__448__Vfuncout = __Vfunc_R__448__x;
    __VdfgExtracted_hf058a02d__24 = __Vfunc_R__448__Vfuncout;
    __VdfgExtracted_hab4f17e2__18 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__449__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__449__Vfuncout 
                        = vlSelf->__Vfunc_R__449__x;
                }(), (IData)(vlSelf->__Vfunc_R__449__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__450__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__450__Vfuncout = __Vfunc_R__450__x;
    __VdfgExtracted_hf058a02d__25 = __Vfunc_R__450__Vfuncout;
    __VdfgExtracted_hab4f17e2__19 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__451__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__451__Vfuncout 
                        = vlSelf->__Vfunc_R__451__x;
                }(), (IData)(vlSelf->__Vfunc_R__451__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__452__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__452__Vfuncout = __Vfunc_R__452__x;
    __VdfgExtracted_hf058a02d__26 = __Vfunc_R__452__Vfuncout;
    __Vfunc_R__453__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__453__Vfuncout = __Vfunc_R__453__x;
    __VdfgExtracted_hf058a02d__27 = __Vfunc_R__453__Vfuncout;
    __Vfunc_R__454__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__454__Vfuncout = __Vfunc_R__454__x;
    __VdfgExtracted_hf058a02d__28 = __Vfunc_R__454__Vfuncout;
    __Vfunc_R__455__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__455__Vfuncout = __Vfunc_R__455__x;
    __VdfgExtracted_hf058a02d__29 = __Vfunc_R__455__Vfuncout;
    __VdfgExtracted_hab530a83__0 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__456__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__456__Vfuncout 
                        = vlSelf->__Vfunc_R__456__x;
                }(), (IData)(vlSelf->__Vfunc_R__456__Vfuncout)) 
                                          << 2U));
    __Vfunc_R__457__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__457__Vfuncout = __Vfunc_R__457__x;
    __VdfgExtracted_h69b8961f__16 = __Vfunc_R__457__Vfuncout;
    __VdfgExtracted_hab4f17e2__20 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__458__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__458__Vfuncout 
                        = vlSelf->__Vfunc_R__458__x;
                }(), (IData)(vlSelf->__Vfunc_R__458__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__459__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__459__Vfuncout = __Vfunc_R__459__x;
    __VdfgExtracted_h69b8961f__17 = __Vfunc_R__459__Vfuncout;
    __VdfgExtracted_hab4f17e2__21 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__460__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__460__Vfuncout 
                        = vlSelf->__Vfunc_R__460__x;
                }(), (IData)(vlSelf->__Vfunc_R__460__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__461__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__461__Vfuncout = __Vfunc_R__461__x;
    __VdfgExtracted_h69b8961f__18 = __Vfunc_R__461__Vfuncout;
    __VdfgExtracted_hab4f17e2__22 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__462__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__462__Vfuncout 
                        = vlSelf->__Vfunc_R__462__x;
                }(), (IData)(vlSelf->__Vfunc_R__462__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__463__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__463__Vfuncout = __Vfunc_R__463__x;
    __VdfgExtracted_h69b8961f__19 = __Vfunc_R__463__Vfuncout;
    __VdfgExtracted_h5e5593d8__0 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__464__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x15U));
                    vlSelf->__Vfunc_R__464__Vfuncout 
                        = vlSelf->__Vfunc_R__464__x;
                }(), (IData)(vlSelf->__Vfunc_R__464__Vfuncout)) 
                                          << 1U));
    __VdfgExtracted_hab4f17e2__23 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__465__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__465__Vfuncout 
                        = vlSelf->__Vfunc_R__465__x;
                }(), (IData)(vlSelf->__Vfunc_R__465__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__466__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__466__Vfuncout = __Vfunc_R__466__x;
    __VdfgExtracted_h69b8961f__20 = __Vfunc_R__466__Vfuncout;
    __VdfgExtracted_hab4f17e2__24 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__467__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__467__Vfuncout 
                        = vlSelf->__Vfunc_R__467__x;
                }(), (IData)(vlSelf->__Vfunc_R__467__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__468__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__468__Vfuncout = __Vfunc_R__468__x;
    __VdfgExtracted_h69b8961f__21 = __Vfunc_R__468__Vfuncout;
    __VdfgExtracted_hab4f17e2__25 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__469__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__469__Vfuncout 
                        = vlSelf->__Vfunc_R__469__x;
                }(), (IData)(vlSelf->__Vfunc_R__469__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__470__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__470__Vfuncout = __Vfunc_R__470__x;
    __VdfgExtracted_h69b8961f__22 = __Vfunc_R__470__Vfuncout;
    __VdfgExtracted_hab4f17e2__26 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__471__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__471__Vfuncout 
                        = vlSelf->__Vfunc_R__471__x;
                }(), (IData)(vlSelf->__Vfunc_R__471__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__472__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__472__Vfuncout = __Vfunc_R__472__x;
    __VdfgExtracted_h69b8961f__23 = __Vfunc_R__472__Vfuncout;
    __VdfgExtracted_hab4f17e2__27 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__473__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__473__Vfuncout 
                        = vlSelf->__Vfunc_R__473__x;
                }(), (IData)(vlSelf->__Vfunc_R__473__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__474__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__474__Vfuncout = __Vfunc_R__474__x;
    __VdfgExtracted_h69b8961f__24 = __Vfunc_R__474__Vfuncout;
    __VdfgExtracted_hab4f17e2__28 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__475__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__475__Vfuncout 
                        = vlSelf->__Vfunc_R__475__x;
                }(), (IData)(vlSelf->__Vfunc_R__475__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__476__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__476__Vfuncout = __Vfunc_R__476__x;
    __VdfgExtracted_h69b8961f__25 = __Vfunc_R__476__Vfuncout;
    __VdfgExtracted_hab4f17e2__29 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__477__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__477__Vfuncout 
                        = vlSelf->__Vfunc_R__477__x;
                }(), (IData)(vlSelf->__Vfunc_R__477__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__478__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__478__Vfuncout = __Vfunc_R__478__x;
    __VdfgExtracted_h69b8961f__26 = __Vfunc_R__478__Vfuncout;
    __VdfgExtracted_hab4f17e2__30 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__479__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__479__Vfuncout 
                        = vlSelf->__Vfunc_R__479__x;
                }(), (IData)(vlSelf->__Vfunc_R__479__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__480__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__480__Vfuncout = __Vfunc_R__480__x;
    __VdfgExtracted_h69b8961f__27 = __Vfunc_R__480__Vfuncout;
    __VdfgExtracted_hab4f17e2__31 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__481__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__481__Vfuncout 
                        = vlSelf->__Vfunc_R__481__x;
                }(), (IData)(vlSelf->__Vfunc_R__481__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__482__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__482__Vfuncout = __Vfunc_R__482__x;
    __VdfgExtracted_h69b8961f__28 = __Vfunc_R__482__Vfuncout;
    __VdfgExtracted_hab4f17e2__32 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__483__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__483__Vfuncout 
                        = vlSelf->__Vfunc_R__483__x;
                }(), (IData)(vlSelf->__Vfunc_R__483__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__484__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__484__Vfuncout = __Vfunc_R__484__x;
    __VdfgExtracted_hf058a02d__30 = __Vfunc_R__484__Vfuncout;
    __VdfgExtracted_hf1510147__0 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_sx8__485__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_sx8__485__Vfuncout 
                                = (((- (IData)((1U 
                                                & ((IData)(vlSelf->__Vfunc_sx8__485__x) 
                                                   >> 7U)))) 
                                    << 8U) | (IData)(vlSelf->__Vfunc_sx8__485__x));
                        }(), vlSelf->__Vfunc_sx8__485__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_hab4f17e2__33 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__486__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__486__Vfuncout 
                        = vlSelf->__Vfunc_R__486__x;
                }(), (IData)(vlSelf->__Vfunc_R__486__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__487__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__487__Vfuncout = __Vfunc_R__487__x;
    __VdfgExtracted_h69b8961f__29 = __Vfunc_R__487__Vfuncout;
    __Vfunc_R__488__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__488__Vfuncout = __Vfunc_R__488__x;
    __VdfgExtracted_h69b8961f__30 = __Vfunc_R__488__Vfuncout;
    __VdfgExtracted_hf1510147__1 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_sx8__489__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_sx8__489__Vfuncout 
                                = (((- (IData)((1U 
                                                & ((IData)(vlSelf->__Vfunc_sx8__489__x) 
                                                   >> 7U)))) 
                                    << 8U) | (IData)(vlSelf->__Vfunc_sx8__489__x));
                        }(), vlSelf->__Vfunc_sx8__489__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_hab4f17e2__34 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__490__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__490__Vfuncout 
                        = vlSelf->__Vfunc_R__490__x;
                }(), (IData)(vlSelf->__Vfunc_R__490__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_h926d5c33__0 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_zx8__491__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_zx8__491__Vfuncout 
                                = vlSelf->__Vfunc_zx8__491__x;
                        }(), vlSelf->__Vfunc_zx8__491__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_h926d5c33__1 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_zx8__492__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_zx8__492__Vfuncout 
                                = vlSelf->__Vfunc_zx8__492__x;
                        }(), vlSelf->__Vfunc_zx8__492__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_h926d5c33__2 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_zx8__493__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_zx8__493__Vfuncout 
                                = vlSelf->__Vfunc_zx8__493__x;
                        }(), vlSelf->__Vfunc_zx8__493__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_h926d5c33__3 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_zx8__494__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_zx8__494__Vfuncout 
                                = vlSelf->__Vfunc_zx8__494__x;
                        }(), vlSelf->__Vfunc_zx8__494__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_hab4f17e2__35 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__495__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__495__Vfuncout 
                        = vlSelf->__Vfunc_R__495__x;
                }(), (IData)(vlSelf->__Vfunc_R__495__Vfuncout)) 
                                           << 1U));
    __VdfgExtracted_hf1510147__2 = (1ULL | ((QData)((IData)(
                                                            ([&]() {
                            vlSelf->__Vfunc_sx8__496__x 
                                = (0xffU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                            >> 0x11U));
                            vlSelf->__Vfunc_sx8__496__Vfuncout 
                                = (((- (IData)((1U 
                                                & ((IData)(vlSelf->__Vfunc_sx8__496__x) 
                                                   >> 7U)))) 
                                    << 8U) | (IData)(vlSelf->__Vfunc_sx8__496__x));
                        }(), vlSelf->__Vfunc_sx8__496__Vfuncout))) 
                                            << 1U));
    __VdfgExtracted_hab4f17e2__36 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__497__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__497__Vfuncout 
                        = vlSelf->__Vfunc_R__497__x;
                }(), (IData)(vlSelf->__Vfunc_R__497__Vfuncout)) 
                                           << 1U));
    __Vfunc_R__498__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__498__Vfuncout = __Vfunc_R__498__x;
    __VdfgExtracted_h69b8961f__31 = __Vfunc_R__498__Vfuncout;
    __Vfunc_R__499__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__499__Vfuncout = __Vfunc_R__499__x;
    __VdfgExtracted_hf058a02d__31 = __Vfunc_R__499__Vfuncout;
    __Vfunc_R__500__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__500__Vfuncout = __Vfunc_R__500__x;
    __VdfgExtracted_h69b8961f__32 = __Vfunc_R__500__Vfuncout;
    __Vfunc_R__501__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x15U));
    __Vfunc_R__501__Vfuncout = __Vfunc_R__501__x;
    __VdfgExtracted_h69b8961f__33 = __Vfunc_R__501__Vfuncout;
    __VdfgExtracted_h5e5593d8__1 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__502__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x15U));
                    vlSelf->__Vfunc_R__502__Vfuncout 
                        = vlSelf->__Vfunc_R__502__x;
                }(), (IData)(vlSelf->__Vfunc_R__502__Vfuncout)) 
                                          << 1U));
    __Vfunc_R__503__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__503__Vfuncout = __Vfunc_R__503__x;
    __VdfgExtracted_hf058a02d__32 = __Vfunc_R__503__Vfuncout;
    __Vfunc_R__504__x = (0xfU & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                 >> 0x19U));
    __Vfunc_R__504__Vfuncout = __Vfunc_R__504__x;
    __VdfgExtracted_hf058a02d__33 = __Vfunc_R__504__Vfuncout;
    __VdfgExtracted_hab4f17e2__37 = (1U | (([&]() {
                    vlSelf->__Vfunc_R__505__x = (0xfU 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0x19U));
                    vlSelf->__Vfunc_R__505__Vfuncout 
                        = vlSelf->__Vfunc_R__505__x;
                }(), (IData)(vlSelf->__Vfunc_R__505__Vfuncout)) 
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
                                        vlSelf->__Vfunc_sx12__366__x 
                                            = (0xfffU 
                                               & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                  >> 0x11U));
                                        vlSelf->__Vfunc_sx12__366__Vfuncout 
                                            = (((- (IData)(
                                                           (1U 
                                                            & ((IData)(vlSelf->__Vfunc_sx12__366__x) 
                                                               >> 0xbU)))) 
                                                << 0xcU) 
                                               | (IData)(vlSelf->__Vfunc_sx12__366__x));
                                    }(), vlSelf->__Vfunc_sx12__366__Vfuncout), 1U))));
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
                                        vlSelf->__Vfunc_sx12__367__x 
                                            = (0xfffU 
                                               & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                  >> 0x11U));
                                        vlSelf->__Vfunc_sx12__367__Vfuncout 
                                            = (((- (IData)(
                                                           (1U 
                                                            & ((IData)(vlSelf->__Vfunc_sx12__367__x) 
                                                               >> 0xbU)))) 
                                                << 0xcU) 
                                               | (IData)(vlSelf->__Vfunc_sx12__367__x));
                                    }(), vlSelf->__Vfunc_sx12__367__Vfuncout), 1U))));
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
                                                vlSelf->__Vfunc_sx8__368__x 
                                                    = 
                                                    (0xffU 
                                                     & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                        >> 0x11U));
                                                vlSelf->__Vfunc_sx8__368__Vfuncout 
                                                    = 
                                                    (((- (IData)(
                                                                 (1U 
                                                                  & ((IData)(vlSelf->__Vfunc_sx8__368__x) 
                                                                     >> 7U)))) 
                                                      << 8U) 
                                                     | (IData)(vlSelf->__Vfunc_sx8__368__x));
                                            }(), vlSelf->__Vfunc_sx8__368__Vfuncout), 1U))));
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
                                            vlSelf->__Vfunc_sx8__369__x 
                                                = (0xffU 
                                                   & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                      >> 0x11U));
                                            vlSelf->__Vfunc_sx8__369__Vfuncout 
                                                = (
                                                   ((- (IData)(
                                                               (1U 
                                                                & ((IData)(vlSelf->__Vfunc_sx8__369__x) 
                                                                   >> 7U)))) 
                                                    << 8U) 
                                                   | (IData)(vlSelf->__Vfunc_sx8__369__x));
                                        }(), vlSelf->__Vfunc_sx8__369__Vfuncout), 1U))));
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
                                            vlSelf->__Vfunc_sx8__370__x 
                                                = (0xffU 
                                                   & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                      >> 0x11U));
                                            vlSelf->__Vfunc_sx8__370__Vfuncout 
                                                = (
                                                   ((- (IData)(
                                                               (1U 
                                                                & ((IData)(vlSelf->__Vfunc_sx8__370__x) 
                                                                   >> 7U)))) 
                                                    << 8U) 
                                                   | (IData)(vlSelf->__Vfunc_sx8__370__x));
                                        }(), vlSelf->__Vfunc_sx8__370__Vfuncout), 1U))));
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
                                        vlSelf->__Vfunc_sx8__371__x 
                                            = (0xffU 
                                               & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                  >> 0x11U));
                                        vlSelf->__Vfunc_sx8__371__Vfuncout 
                                            = (((- (IData)(
                                                           (1U 
                                                            & ((IData)(vlSelf->__Vfunc_sx8__371__x) 
                                                               >> 7U)))) 
                                                << 8U) 
                                               | (IData)(vlSelf->__Vfunc_sx8__371__x));
                                    }(), vlSelf->__Vfunc_sx8__371__Vfuncout), 1U))));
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
                            vlSelf->__Vfunc_RB__374__x 
                                = (7U & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                         >> 0x15U));
                            vlSelf->__Vfunc_RB__374__Vfuncout 
                                = (0x20U | (IData)(vlSelf->__Vfunc_RB__374__x));
                            vlSelf->__PVT__d[3U] = 
                                ((0xffc0ffffU & vlSelf->__PVT__d[3U]) 
                                 | ((IData)(vlSelf->__Vfunc_RB__374__Vfuncout) 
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
                vlSelf->__Vfunc_RB__375__x = (7U & 
                                              (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                               >> 0x15U));
                vlSelf->__Vfunc_RB__375__Vfuncout = 
                    (0x20U | (IData)(vlSelf->__Vfunc_RB__375__x));
                vlSelf->__PVT__d[3U] = ((0x81ffffffU 
                                         & vlSelf->__PVT__d[3U]) 
                                        | ((IData)(vlSelf->__Vfunc_RB__375__Vfuncout) 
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
                                               ((IData)(2U) 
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
                    if ((0U == (7U & ((IData)(2U) + 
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
                                               ((IData)(2U) 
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
                                                   & ((IData)(2U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                                  : 
                                                 (1U 
                                                  == 
                                                  (7U 
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                                  : 
                                                 (1U 
                                                  == 
                                                  (7U 
                                                   & ((IData)(2U) 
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
                                                      & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         << 0xbU)))));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (0xffffff80U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                    << 7U) 
                                                   | (0x80U 
                                                      & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         << 6U)))));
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
                                                   & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                    & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                & ((IData)(2U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
                                      : (1U == (7U 
                                                & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                & ((IData)(2U) 
                                                   + 
                                                   ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     << 0x1fU) 
                                                    | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 1U)))))
                                      : (1U == (7U 
                                                & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                        & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                     & ((IData)(2U) 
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
                                                      & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         << 0xbU)))));
                            vlSelf->__PVT__s[0U] = 
                                ((0xfffff07fU & vlSelf->__PVT__s[0U]) 
                                 | (0xffffff80U & (
                                                   ((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                    << 7U) 
                                                   | (0x80U 
                                                      & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         << 6U)))));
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
                                                         & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            << 0xbU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            << 6U)))));
                    }
                }
            } else if ((1U & vlSelf->__PVT__d[0U])) {
                vlSelf->seq_last = (1U == (7U & ((IData)(2U) 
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
                                                  & ((IData)(2U) 
                                                     + 
                                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       << 0x1fU) 
                                                      | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         >> 1U)))))
                                                 : 
                                                (1U 
                                                 == 
                                                 (7U 
                                                  & ((IData)(2U) 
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
                                                  & ((IData)(2U) 
                                                     + 
                                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       << 0x1fU) 
                                                      | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         >> 1U)))))
                                                 : 
                                                (1U 
                                                 == 
                                                 (7U 
                                                  & ((IData)(2U) 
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
                                                         & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            << 0xbU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            << 6U)))));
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
                                               ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                               ((IData)(2U) 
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
                                                & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                  & ((IData)(2U) 
                                                     + 
                                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       << 0x1fU) 
                                                      | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         >> 1U)))))
                                                 : 
                                                (1U 
                                                 == 
                                                 (7U 
                                                  & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                  & ((IData)(2U) 
                                                     + 
                                                     ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                       << 0x1fU) 
                                                      | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                         >> 1U)))))
                                                 : 
                                                (1U 
                                                 == 
                                                 (7U 
                                                  & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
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
                                                    & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                 & ((IData)(2U) 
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
                                                         & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            << 0xbU)))));
                        vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                                 & vlSelf->__PVT__s[0U]) 
                                                | (0xffffff80U 
                                                   & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                       << 7U) 
                                                      | (0x80U 
                                                         & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                            << 6U)))));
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
                                                     & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0xbU)))));
                    vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                             & vlSelf->__PVT__s[0U]) 
                                            | (0xffffff80U 
                                               & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                                   << 7U) 
                                                  | (0x80U 
                                                     & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 6U)))));
                }
            }
        } else if ((0x2000U & vlSelf->__PVT__d[4U])) {
            if ((0x1000U & vlSelf->__PVT__d[4U])) {
                vlSelf->seq_last = (1U == (7U & ((IData)(2U) 
                                                 + 
                                                 ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   << 0x1fU) 
                                                  | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     >> 1U)))));
                if ((0U == (7U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
                    vlSelf->__Vfunc_RB__384__x = (7U 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x15U));
                    vlSelf->__Vfunc_RB__384__Vfuncout 
                        = (0x20U | (IData)(vlSelf->__Vfunc_RB__384__x));
                    vlSelf->__PVT__s[3U] = ((0x81ffffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__Vfunc_RB__384__Vfuncout) 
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
                vlSelf->seq_last = (1U == (7U & ((IData)(2U) 
                                                 + 
                                                 ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   << 0x1fU) 
                                                  | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                     >> 1U)))));
                if ((0U == (7U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
                    vlSelf->__Vfunc_RB__385__x = (7U 
                                                  & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[6U] 
                                                     >> 0x15U));
                    vlSelf->__Vfunc_RB__385__Vfuncout 
                        = (0x20U | (IData)(vlSelf->__Vfunc_RB__385__x));
                    vlSelf->__PVT__s[3U] = ((0xffc0ffffU 
                                             & vlSelf->__PVT__s[3U]) 
                                            | ((IData)(vlSelf->__Vfunc_RB__385__Vfuncout) 
                                               << 0x10U));
                }
            }
        } else if ((0x1000U & vlSelf->__PVT__d[4U])) {
            vlSelf->seq_last = (1U == (7U & ((IData)(2U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))));
            if ((0U == (7U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
            vlSelf->seq_last = (1U == (7U & ((IData)(2U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))));
            if ((0U == (7U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
            vlSelf->seq_last = (2U == (7U & ((IData)(2U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))));
            if ((0U == (7U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
            } else if ((1U == (7U & ((IData)(2U) + 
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
            vlSelf->seq_last = (2U == (7U & ((IData)(2U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))));
            if ((0U == (7U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
            } else if ((1U == (7U & ((IData)(2U) + 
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
            vlSelf->seq_last = (1U == (7U & ((IData)(2U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))));
            if ((0U == (7U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
            vlSelf->seq_last = (3U == (7U & ((IData)(2U) 
                                             + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                 << 0x1fU) 
                                                | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                   >> 1U)))));
            if ((0U == (7U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
            } else if ((1U == (7U & ((IData)(2U) + 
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
            } else if ((2U == (7U & ((IData)(2U) + 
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
            vlSelf->seq_last = (4U == (7U & ((IData)(2U) 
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
            if ((4U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
            } else if ((2U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                              << 0x1fU) 
                                             | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                >> 1U))))) {
                if ((2U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U])) {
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
            } else if ((2U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U])) {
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
        vlSelf->seq_last = (4U == (7U & ((IData)(2U) 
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
        if ((4U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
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
        } else if ((2U & ((IData)(2U) + ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                          << 0x1fU) 
                                         | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                            >> 1U))))) {
            if ((2U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U])) {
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
        } else if ((2U & vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U])) {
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
        vlSelf->seq_last = (1U == (7U & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                         : (1U == (7U 
                                                   & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                         : (1U == (7U 
                                                   & ((IData)(2U) 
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
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    << 0xbU)))));
                vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xffffff80U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                               << 7U) 
                                              | (0x80U 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    << 6U)))));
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
                             & (0U == (7U & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                             & (2U == (7U & ((IData)(2U) 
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
                                              ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                                      & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                         : (1U == (7U 
                                                   & ((IData)(2U) 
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
                                 & (0U == (7U & ((IData)(2U) 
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
                                 | (((0U == (7U & ((IData)(2U) 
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
                                 | (((0U == (7U & ((IData)(2U) 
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
                                 | (((0U == (7U & ((IData)(2U) 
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
                                 | (((1U == (7U & ((IData)(2U) 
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
                                 | (((1U == (7U & ((IData)(2U) 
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
                                                   & ((IData)(2U) 
                                                      + 
                                                      ((vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                        << 0x1fU) 
                                                       | (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                          >> 1U)))))
                                         : (1U == (7U 
                                                   & ((IData)(2U) 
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
                                 & (2U == (7U & ((IData)(2U) 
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
                                                  & ((IData)(2U) 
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
                                 | (((1U == (7U & ((IData)(2U) 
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
                                 | (((1U == (7U & ((IData)(2U) 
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
                                 | (((0U == (7U & ((IData)(2U) 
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
                                 | (((0U == (7U & ((IData)(2U) 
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
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    << 0xbU)))));
                vlSelf->__PVT__s[0U] = ((0xfffff07fU 
                                         & vlSelf->__PVT__s[0U]) 
                                        | (0xffffff80U 
                                           & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                               << 7U) 
                                              | (0x80U 
                                                 & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                    << 6U)))));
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
                                             & (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                                << 0xbU)))));
            vlSelf->__PVT__s[0U] = ((0xfffff07fU & 
                                     vlSelf->__PVT__s[0U]) 
                                    | (0xffffff80U 
                                       & (((IData)(vlSelf->__PVT__unnamedblk1__DOT__bm) 
                                           << 7U) | 
                                          (0x80U & 
                                           (vlSymsp->TOP.sh4_top__DOT__core__DOT__ib0[0U] 
                                            << 6U)))));
        }
    }
}
