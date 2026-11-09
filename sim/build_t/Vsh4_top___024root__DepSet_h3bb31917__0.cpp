// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_top.h for the primary calling header

#include "Vsh4_top__pch.h"
#include "Vsh4_top___024root.h"

VL_INLINE_OPT void Vsh4_top___024root___ico_sequent__TOP__0(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___ico_sequent__TOP__0\n"); );
    // Init
    CData/*0:0*/ sh4_top__DOT____VdfgTmp_h54e68e0f__0;
    sh4_top__DOT____VdfgTmp_h54e68e0f__0 = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__aerr_k;
    sh4_top__DOT__core__DOT__aerr_k = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__int_rdata;
    sh4_top__DOT__core__DOT__int_rdata = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__raw_ld;
    sh4_top__DOT__core__DOT__raw_ld = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__Vfuncout = 0;
    VlWide<5>/*151:0*/ __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u;
    VL_ZERO_W(152, __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u);
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__Vfuncout = 0;
    VlWide<5>/*151:0*/ __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u;
    VL_ZERO_W(152, __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u);
    // Body
    vlSelf->sh4_top__DOT__core__DOT__rst_any = (1U 
                                                & (~ 
                                                   ((IData)(vlSelf->man_rst_n) 
                                                    & (IData)(vlSelf->rst_n))));
    vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                << 0xdU) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                  >> 0x13U));
    vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                << 0xdU) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                  >> 0x13U));
    if (((3U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__st)) 
         & (IData)(vlSelf->sh4_top__DOT__dc__DOT__kind_fill))) {
        vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev = (IData)(vlSelf->rd_data);
        vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od = (IData)(
                                                          (vlSelf->rd_data 
                                                           >> 0x20U));
    }
    vlSelf->sh4_top__DOT__core__DOT__hw[0U] = (0xffffU 
                                               & ((IData)(vlSelf->big_endian)
                                                   ? 
                                                  ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__x 
                        = (0xffffU & (IData)(vlSelf->sh4_top__DOT__if_rdata));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__Vfuncout 
                        = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__x) 
                                       << 8U)) | (0xffU 
                                                  & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__x) 
                                                     >> 8U)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__Vfuncout))
                                                   : (IData)(vlSelf->sh4_top__DOT__if_rdata)));
    vlSelf->sh4_top__DOT__core__DOT__hw[1U] = (0xffffU 
                                               & ((IData)(vlSelf->big_endian)
                                                   ? 
                                                  ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__x 
                        = (0xffffU & (IData)((vlSelf->sh4_top__DOT__if_rdata 
                                              >> 0x10U)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__Vfuncout 
                        = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__x) 
                                       << 8U)) | (0xffU 
                                                  & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__x) 
                                                     >> 8U)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__Vfuncout))
                                                   : (IData)(
                                                             (vlSelf->sh4_top__DOT__if_rdata 
                                                              >> 0x10U))));
    vlSelf->sh4_top__DOT__core__DOT__hw[2U] = (0xffffU 
                                               & ((IData)(vlSelf->big_endian)
                                                   ? 
                                                  ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__x 
                        = (0xffffU & (IData)((vlSelf->sh4_top__DOT__if_rdata 
                                              >> 0x20U)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__Vfuncout 
                        = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__x) 
                                       << 8U)) | (0xffU 
                                                  & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__x) 
                                                     >> 8U)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__Vfuncout))
                                                   : (IData)(
                                                             (vlSelf->sh4_top__DOT__if_rdata 
                                                              >> 0x20U))));
    vlSelf->sh4_top__DOT__core__DOT__hw[3U] = (0xffffU 
                                               & ((IData)(vlSelf->big_endian)
                                                   ? 
                                                  ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__x 
                        = (0xffffU & (IData)((vlSelf->sh4_top__DOT__if_rdata 
                                              >> 0x30U)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__Vfuncout 
                        = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__x) 
                                       << 8U)) | (0xffU 
                                                  & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__x) 
                                                     >> 8U)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__35__Vfuncout))
                                                   : (IData)(
                                                             (vlSelf->sh4_top__DOT__if_rdata 
                                                              >> 0x30U))));
    vlSelf->sh4_top__DOT__dc__DOT__load_o = (1U & (
                                                   (~ (IData)(vlSelf->sh4_top__DOT__dc__DOT__o_v)) 
                                                   | (IData)(vlSelf->wr_ready)));
    sh4_top__DOT__core__DOT__int_rdata = ((0x4000000U 
                                           & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                           ? 0U : (
                                                   (0x2000000U 
                                                    & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                    ? 0U
                                                    : 
                                                   ((0x1000000U 
                                                     & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                     ? 
                                                    ((0x800000U 
                                                      & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                      ? 0U
                                                      : 
                                                     ((0x400000U 
                                                       & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                       ? 
                                                      ((0x200000U 
                                                        & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                        ? 0U
                                                        : vlSelf->sh4_top__DOT__core__DOT__reg_intevt)
                                                       : 
                                                      ((0x200000U 
                                                        & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                        ? vlSelf->sh4_top__DOT__core__DOT__reg_expevt
                                                        : vlSelf->sh4_top__DOT__core__DOT__reg_tra)))
                                                     : 
                                                    ((0x800000U 
                                                      & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                      ? 0U
                                                      : 
                                                     ((0x400000U 
                                                       & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                       ? 
                                                      ((0x200000U 
                                                        & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                        ? vlSelf->sh4_top__DOT__core__DOT__reg_tea
                                                        : 0U)
                                                       : 0U)))));
    sh4_top__DOT__core__DOT__raw_ld = ((0x10000000U 
                                        & vlSelf->sh4_top__DOT__core__DOT__m[0U])
                                        ? sh4_top__DOT__core__DOT__int_rdata
                                        : ((0x8000000U 
                                            & vlSelf->sh4_top__DOT__core__DOT__m[0U])
                                            ? vlSelf->sh4_top__DOT__creg_rdata
                                            : ((((- (IData)((IData)(vlSelf->sh4_top__DOT__dc__DOT__sel_ev))) 
                                                 & vlSelf->sh4_top__DOT__dc__DOT__ev_q) 
                                                | ((- (IData)((IData)(vlSelf->sh4_top__DOT__dc__DOT__sel_od))) 
                                                   & vlSelf->sh4_top__DOT__dc__DOT__od_q)) 
                                               | ((- (IData)((IData)(vlSelf->sh4_top__DOT__dc__DOT__sel_ub))) 
                                                  & ((IData)(vlSelf->sh4_top__DOT__dc__DOT____VdfgTmp_h3a196246__0)
                                                      ? 
                                                     vlSelf->sh4_top__DOT__dc__DOT__ub_d
                                                     [0U]
                                                      : 
                                                     vlSelf->sh4_top__DOT__dc__DOT__ub_d
                                                     [1U])))));
    if ((0U == (3U & (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                      >> 0x18U)))) {
        vlSelf->sh4_top__DOT__core__DOT__unnamedblk3__DOT__b 
            = (0xffU & (sh4_top__DOT__core__DOT__raw_ld 
                        >> (0x18U & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                     >> 0x10U))));
        vlSelf->sh4_top__DOT__core__DOT__ld_val = (
                                                   (0x800000U 
                                                    & vlSelf->sh4_top__DOT__core__DOT__m[0U])
                                                    ? 
                                                   (((- (IData)(
                                                                (1U 
                                                                 & ((IData)(vlSelf->sh4_top__DOT__core__DOT__unnamedblk3__DOT__b) 
                                                                    >> 7U)))) 
                                                     << 8U) 
                                                    | (IData)(vlSelf->sh4_top__DOT__core__DOT__unnamedblk3__DOT__b))
                                                    : (IData)(vlSelf->sh4_top__DOT__core__DOT__unnamedblk3__DOT__b));
    } else if ((1U == (3U & (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                             >> 0x18U)))) {
        vlSelf->sh4_top__DOT__core__DOT__unnamedblk4__DOT__h 
            = (0xffffU & ((0x100000U & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                           ? (sh4_top__DOT__core__DOT__raw_ld 
                              >> 0x10U) : sh4_top__DOT__core__DOT__raw_ld));
        if (vlSelf->big_endian) {
            vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__32__x 
                = vlSelf->sh4_top__DOT__core__DOT__unnamedblk4__DOT__h;
            vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__32__Vfuncout 
                = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__32__x) 
                               << 8U)) | (0xffU & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__32__x) 
                                                   >> 8U)));
            vlSelf->sh4_top__DOT__core__DOT__unnamedblk4__DOT__h 
                = vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__32__Vfuncout;
        }
        vlSelf->sh4_top__DOT__core__DOT__ld_val = (
                                                   (0x800000U 
                                                    & vlSelf->sh4_top__DOT__core__DOT__m[0U])
                                                    ? 
                                                   (((- (IData)(
                                                                (1U 
                                                                 & ((IData)(vlSelf->sh4_top__DOT__core__DOT__unnamedblk4__DOT__h) 
                                                                    >> 0xfU)))) 
                                                     << 0x10U) 
                                                    | (IData)(vlSelf->sh4_top__DOT__core__DOT__unnamedblk4__DOT__h))
                                                    : (IData)(vlSelf->sh4_top__DOT__core__DOT__unnamedblk4__DOT__h));
    } else {
        vlSelf->sh4_top__DOT__core__DOT__ld_val = ((IData)(vlSelf->big_endian)
                                                    ? 
                                                   ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__33__x 
                        = sh4_top__DOT__core__DOT__raw_ld;
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__33__Vfuncout 
                        = ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__33__x 
                            << 0x18U) | ((0xff0000U 
                                          & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__33__x 
                                             << 8U)) 
                                         | ((0xff00U 
                                             & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__33__x 
                                                >> 8U)) 
                                            | (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__33__x 
                                               >> 0x18U))));
                }(), vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__33__Vfuncout)
                                                    : sh4_top__DOT__core__DOT__raw_ld);
    }
    sh4_top__DOT____VdfgTmp_h54e68e0f__0 = ((IData)(vlSelf->rd_valid) 
                                            & (IData)(vlSelf->sh4_top__DOT__rd_busy));
    if ((0U == (3U & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                      >> 0x16U)))) {
        vlSelf->sh4_top__DOT__core__DOT__st_data_l 
            = ((vlSelf->sh4_top__DOT__core__DOT__ls_sd 
                << 0x18U) | ((0xff0000U & (vlSelf->sh4_top__DOT__core__DOT__ls_sd 
                                           << 0x10U)) 
                             | ((0xff00U & (vlSelf->sh4_top__DOT__core__DOT__ls_sd 
                                            << 8U)) 
                                | (0xffU & vlSelf->sh4_top__DOT__core__DOT__ls_sd))));
        vlSelf->sh4_top__DOT__core__DOT__st_be_l = 
            (0xfU & ((IData)(1U) << (3U & vlSelf->sh4_top__DOT__dr_addr)));
    } else if ((1U == (3U & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                             >> 0x16U)))) {
        vlSelf->sh4_top__DOT__core__DOT__st_data_l 
            = ((IData)(vlSelf->big_endian) ? VL_REPLICATE_III(16, 
                                                              ([&]() {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__21__x 
                            = (0xffffU & vlSelf->sh4_top__DOT__core__DOT__ls_sd);
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__21__Vfuncout 
                            = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__21__x) 
                                           << 8U)) 
                               | (0xffU & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__21__x) 
                                           >> 8U)));
                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__21__Vfuncout)), 2U)
                : ((vlSelf->sh4_top__DOT__core__DOT__ls_sd 
                    << 0x10U) | (0xffffU & vlSelf->sh4_top__DOT__core__DOT__ls_sd)));
        vlSelf->sh4_top__DOT__core__DOT__st_be_l = 
            ((2U & vlSelf->sh4_top__DOT__dr_addr) ? 0xcU
              : 3U);
    } else {
        vlSelf->sh4_top__DOT__core__DOT__st_data_l 
            = ((IData)(vlSelf->big_endian) ? ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__22__x 
                        = vlSelf->sh4_top__DOT__core__DOT__ls_sd;
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__22__Vfuncout 
                        = ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__22__x 
                            << 0x18U) | ((0xff0000U 
                                          & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__22__x 
                                             << 8U)) 
                                         | ((0xff00U 
                                             & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__22__x 
                                                >> 8U)) 
                                            | (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__22__x 
                                               >> 0x18U))));
                }(), vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__22__Vfuncout)
                : vlSelf->sh4_top__DOT__core__DOT__ls_sd);
        vlSelf->sh4_top__DOT__core__DOT__st_be_l = 0xfU;
    }
    vlSelf->sh4_top__DOT__dc__DOT__take = ((IData)(vlSelf->sh4_top__DOT__dc__DOT__c_v) 
                                           & (IData)(vlSelf->sh4_top__DOT__dc__DOT__load_o));
    vlSelf->sh4_top__DOT__core__DOT__wn1 = vlSelf->sh4_top__DOT__core__DOT__m_p1;
    vlSelf->sh4_top__DOT__core__DOT__wn1 = ((0x3fffffffffULL 
                                             & vlSelf->sh4_top__DOT__core__DOT__wn1) 
                                            | ((QData)((IData)(
                                                               (((IData)(
                                                                         (vlSelf->sh4_top__DOT__core__DOT__m_p1 
                                                                          >> 0x26U)) 
                                                                 & (IData)(vlSelf->sh4_top__DOT__core__DOT__ok)) 
                                                                & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__miss))))) 
                                               << 0x26U));
    vlSelf->sh4_top__DOT__core__DOT__wn1 = (0x5fffffffffULL 
                                            & vlSelf->sh4_top__DOT__core__DOT__wn1);
    vlSelf->sh4_top__DOT__core__DOT__wn1 = ((0x7f00000000ULL 
                                             & vlSelf->sh4_top__DOT__core__DOT__wn1) 
                                            | (IData)((IData)(vlSelf->sh4_top__DOT__core__DOT__ld_val)));
    vlSelf->sh4_top__DOT__core__DOT__ld_w = ((IData)(vlSelf->big_endian)
                                              ? ([&]() {
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__34__x 
                    = sh4_top__DOT__core__DOT__raw_ld;
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__34__Vfuncout 
                    = ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__34__x 
                        << 0x18U) | ((0xff0000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__34__x 
                                                   << 8U)) 
                                     | ((0xff00U & 
                                         (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__34__x 
                                          >> 8U)) | 
                                        (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__34__x 
                                         >> 0x18U))));
            }(), vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__34__Vfuncout)
                                              : sh4_top__DOT__core__DOT__raw_ld);
    vlSelf->sh4_top__DOT__i_rd_valid = ((IData)(sh4_top__DOT____VdfgTmp_h54e68e0f__0) 
                                        & (IData)(vlSelf->sh4_top__DOT__rd_own_i));
    vlSelf->sh4_top__DOT__d_rd_valid = ((~ (IData)(vlSelf->sh4_top__DOT__rd_own_i)) 
                                        & (IData)(sh4_top__DOT____VdfgTmp_h54e68e0f__0));
    sh4_top__DOT__core__DOT__aerr_k = vlSelf->sh4_top__DOT__core__DOT__ls_aerr;
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = 0U;
    vlSelf->sh4_top__DOT__core__DOT__m_n[1U] = 0U;
    vlSelf->sh4_top__DOT__core__DOT__m_n[2U] = 0U;
    vlSelf->sh4_top__DOT__core__DOT__m_n[3U] = 0U;
    vlSelf->sh4_top__DOT__core__DOT__m_n[4U] = 0U;
    vlSelf->sh4_top__DOT__core__DOT__m_n[5U] = 0U;
    vlSelf->sh4_top__DOT__core__DOT__m_n[5U] = ((0x7ffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[5U]) 
                                                | (0xfffU 
                                                   & ((IData)(
                                                              (((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                                 >> 0x16U) 
                                                                & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__e_kill))) 
                                                               & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start)))) 
                                                      << 0xbU)));
    vlSelf->sh4_top__DOT__core__DOT__m_n[4U] = ((0xffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[4U]) 
                                                | ((IData)(
                                                           ((0x7fffffffeULL 
                                                             & (((QData)((IData)(
                                                                                vlSelf->sh4_top__DOT__core__DOT__e[5U])) 
                                                                 << 5U) 
                                                                | (0x1ffffffffeULL 
                                                                   & ((QData)((IData)(
                                                                                vlSelf->sh4_top__DOT__core__DOT__e[4U])) 
                                                                      >> 0x1bU)))) 
                                                            | (QData)((IData)(
                                                                              (1U 
                                                                               & ((vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 0x1bU) 
                                                                                | (IData)(sh4_top__DOT__core__DOT__aerr_k))))))) 
                                                   << 8U));
    vlSelf->sh4_top__DOT__core__DOT__m_n[5U] = ((0x800U 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[5U]) 
                                                | (0xfffU 
                                                   & (((IData)(
                                                               ((0x7fffffffeULL 
                                                                 & (((QData)((IData)(
                                                                                vlSelf->sh4_top__DOT__core__DOT__e[5U])) 
                                                                     << 5U) 
                                                                    | (0x1ffffffffeULL 
                                                                       & ((QData)((IData)(
                                                                                vlSelf->sh4_top__DOT__core__DOT__e[4U])) 
                                                                          >> 0x1bU)))) 
                                                                | (QData)((IData)(
                                                                                (1U 
                                                                                & ((vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 0x1bU) 
                                                                                | (IData)(sh4_top__DOT__core__DOT__aerr_k))))))) 
                                                       >> 0x18U) 
                                                      | ((IData)(
                                                                 (((0x7fffffffeULL 
                                                                    & (((QData)((IData)(
                                                                                vlSelf->sh4_top__DOT__core__DOT__e[5U])) 
                                                                        << 5U) 
                                                                       | (0x1ffffffffeULL 
                                                                          & ((QData)((IData)(
                                                                                vlSelf->sh4_top__DOT__core__DOT__e[4U])) 
                                                                             >> 0x1bU)))) 
                                                                   | (QData)((IData)(
                                                                                (1U 
                                                                                & ((vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 0x1bU) 
                                                                                | (IData)(sh4_top__DOT__core__DOT__aerr_k)))))) 
                                                                  >> 0x20U)) 
                                                         << 8U))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xbfffffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0x40000000U 
                                                   & (((0xc0000000U 
                                                        & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                           << 3U)) 
                                                       | ((IData)(sh4_top__DOT__core__DOT__aerr_k) 
                                                          << 0x1eU)) 
                                                      | (0xc0000000U 
                                                         & vlSelf->sh4_top__DOT__core__DOT__e[6U]))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[3U] = ((0xfffffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[3U]) 
                                                | (((0x8000000U 
                                                     & vlSelf->sh4_top__DOT__core__DOT__e[4U])
                                                     ? 
                                                    ((vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                      << 0x11U) 
                                                     | (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                        >> 0xfU))
                                                     : 
                                                    ((0x1000000U 
                                                      & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                      ? 0x100U
                                                      : 0xe0U)) 
                                                   << 0x1cU));
    vlSelf->sh4_top__DOT__core__DOT__m_n[4U] = ((0xffffff00U 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[4U]) 
                                                | (0xffU 
                                                   & (((0x8000000U 
                                                        & vlSelf->sh4_top__DOT__core__DOT__e[4U])
                                                        ? 
                                                       ((vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                         << 0x11U) 
                                                        | (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                           >> 0xfU))
                                                        : 
                                                       ((0x1000000U 
                                                         & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                         ? 0x100U
                                                         : 0xe0U)) 
                                                      >> 4U)));
    vlSelf->sh4_top__DOT__core__DOT__m_n[2U] = ((0x7ffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[2U]) 
                                                | ((IData)(
                                                           (((QData)((IData)(
                                                                             (0x1ffU 
                                                                              & (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                                                                >> 0x16U)))) 
                                                             << 0x20U) 
                                                            | (QData)((IData)(
                                                                              ((0x8000000U 
                                                                                & vlSelf->sh4_top__DOT__core__DOT__e[4U])
                                                                                ? 
                                                                               ((vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                                                                << 2U) 
                                                                                | (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 0x1eU))
                                                                                : vlSelf->sh4_top__DOT__dr_addr))))) 
                                                   << 0x13U));
    vlSelf->sh4_top__DOT__core__DOT__m_n[3U] = ((0xf0000000U 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[3U]) 
                                                | (((IData)(
                                                            (((QData)((IData)(
                                                                              (0x1ffU 
                                                                               & (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                                                                >> 0x16U)))) 
                                                              << 0x20U) 
                                                             | (QData)((IData)(
                                                                               ((0x8000000U 
                                                                                & vlSelf->sh4_top__DOT__core__DOT__e[4U])
                                                                                 ? 
                                                                                ((vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                                                                << 2U) 
                                                                                | (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 0x1eU))
                                                                                 : vlSelf->sh4_top__DOT__dr_addr))))) 
                                                    >> 0xdU) 
                                                   | ((IData)(
                                                              ((((QData)((IData)(
                                                                                (0x1ffU 
                                                                                & (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                                                                >> 0x16U)))) 
                                                                 << 0x20U) 
                                                                | (QData)((IData)(
                                                                                ((0x8000000U 
                                                                                & vlSelf->sh4_top__DOT__core__DOT__e[4U])
                                                                                 ? 
                                                                                ((vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                                                                << 2U) 
                                                                                | (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 0x1eU))
                                                                                 : vlSelf->sh4_top__DOT__dr_addr)))) 
                                                               >> 0x20U)) 
                                                      << 0x13U)));
    vlSelf->sh4_top__DOT__core__DOT__m_n[1U] = ((0x7ffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[1U]) 
                                                | (((0x200U 
                                                     & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                     ? vlSelf->sh4_top__DOT__core__DOT__opa2
                                                     : vlSelf->sh4_top__DOT__core__DOT__st_data_l) 
                                                   << 0x13U));
    vlSelf->sh4_top__DOT__core__DOT__m_n[2U] = ((0xfff80000U 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[2U]) 
                                                | (((0x200U 
                                                     & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                     ? vlSelf->sh4_top__DOT__core__DOT__opa2
                                                     : vlSelf->sh4_top__DOT__core__DOT__st_data_l) 
                                                   >> 0xdU));
    VL_ASSIGNBIT_WI(0x32U, vlSelf->sh4_top__DOT__core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__Vfuncout)) 
                     & (((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                          >> 0x18U) | (1U == (7U & 
                                              (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                               >> 0xfU)))) 
                        | (2U == (7U & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                        >> 0xfU))))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[1U] = ((0xfffc3fffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[1U]) 
                                                | ((IData)(vlSelf->sh4_top__DOT__core__DOT__st_be_l) 
                                                   << 0xeU));
    vlSelf->sh4_top__DOT__core__DOT__m_n[1U] = ((0xffffc7ffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[1U]) 
                                                | (((0x1000000U 
                                                     & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                     ? 0U
                                                     : 
                                                    ((1U 
                                                      == 
                                                      (7U 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                          >> 0xfU)))
                                                      ? 1U
                                                      : 2U)) 
                                                   << 0xbU));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0x7fffffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0x80000000U 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                      << 7U)));
    vlSelf->sh4_top__DOT__core__DOT__m_n[1U] = ((0xfffff800U 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[1U]) 
                                                | (0x7ffU 
                                                   & ((0x7fffff80U 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                          << 7U)) 
                                                      | (vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                         >> 0x19U))));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u[0U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u[1U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u[2U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u[3U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u[4U] 
        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                         << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                   >> 0x1eU)));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__Vfuncout 
        = (IData)((0U != (0xc0e0000U & __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u[1U])));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xdfffffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__is_memop__26__Vfuncout) 
                                                   << 0x1dU));
    VL_ASSIGNBIT_WI(0x1cU, vlSelf->sh4_top__DOT__core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__Vfuncout)) 
                     & (IData)(vlSelf->sh4_top__DOT__core__DOT__ls_core_sel)));
    VL_ASSIGNBIT_WI(0x1bU, vlSelf->sh4_top__DOT__core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__Vfuncout)) 
                     & (((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__ls_core_sel)) 
                         & (0xff00U == (vlSelf->sh4_top__DOT__dr_addr 
                                        >> 0x10U))) 
                        | (0x1eU == (vlSelf->sh4_top__DOT__dr_addr 
                                     >> 0x1bU)))));
    VL_ASSIGNBIT_WI(0x1aU, vlSelf->sh4_top__DOT__core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__Vfuncout)) 
                     & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                        >> 0x19U)));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xfc7fffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0x3800000U 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                      << 2U)));
    VL_ASSIGNBIT_WI(0x16U, vlSelf->sh4_top__DOT__core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__Vfuncout)) 
                     & vlSelf->sh4_top__DOT__core__DOT__e[6U]));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xffc0ffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0xffff0000U 
                                                   & ((0x3e0000U 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                                          << 7U)) 
                                                      | (0x10000U 
                                                         & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                            >> 0xbU)))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xffff3fffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0xffffc000U 
                                                   & ((((0x20U 
                                                         & vlSelf->sh4_top__DOT__core__DOT__e[9U])
                                                         ? (IData)(vlSelf->sh4_top__DOT__core__DOT__alu_t)
                                                         : (IData)(vlSelf->sh4_top__DOT__core__DOT__mt_t)) 
                                                       << 0xfU) 
                                                      | (0x4000U 
                                                         & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                            >> 0xcU)))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xffffc7ffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0xfffff800U 
                                                   & (((IData)(vlSelf->sh4_top__DOT__core__DOT__alu_m) 
                                                       << 0xdU) 
                                                      | (((IData)(vlSelf->sh4_top__DOT__core__DOT__alu_q) 
                                                          << 0xcU) 
                                                         | (0x800U 
                                                            & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                               << 2U))))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xfffff83fU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0xffffffc0U 
                                                   & ((0x780U 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                          >> 3U)) 
                                                      | (0x40U 
                                                         & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                            << 3U)))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xffffffdfU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | ((IData)(
                                                           (0x2a0U 
                                                            == 
                                                            (0x2f0U 
                                                             & vlSelf->sh4_top__DOT__core__DOT__e[0xaU]))) 
                                                   << 5U));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xffffffe3U 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0xfffffffcU 
                                                   & ((0x10U 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                                          >> 0x1bU)) 
                                                      | ((8U 
                                                          & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                             << 3U)) 
                                                         | (4U 
                                                            & vlSelf->sh4_top__DOT__core__DOT__e[7U])))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xfffffffdU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (2U 
                                                   & vlSelf->sh4_top__DOT__core__DOT__e[7U]));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[0U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[1U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[2U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[3U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[4U] 
        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                         << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                   >> 0x1eU)));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__Vfuncout 
        = (1U & (((IData)(((0U != (0x16U & __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[1U])) 
                           | ((0x800U == (0xf800U & 
                                          __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[1U])) 
                              | (0xa80U == (0xbc0U 
                                            & __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[4U]))))) 
                  | (IData)((0xb800U == (0xf800U & 
                                         __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[1U])))) 
                 | ((__Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[0U] 
                     >> 0x17U) & ((0x16U == (0x1fU 
                                             & (__Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[0U] 
                                                >> 0x11U))) 
                                  | (0x17U == (0x1fU 
                                               & (__Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[0U] 
                                                  >> 0x11U)))))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xfffffffeU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (IData)(__Vfunc_sh4_top__DOT__core__DOT__srw_of__31__Vfuncout));
    vlSelf->sh4_top__DOT__dc__DOT__pop = ((2U > (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st)) 
                                          & (IData)(vlSelf->sh4_top__DOT__dc__DOT__take));
    vlSelf->sh4_top__DOT__ic__DOT__d_we = 0U;
    vlSelf->sh4_top__DOT__ic__DOT__tag_we = 0U;
    if ((((2U == (IData)(vlSelf->sh4_top__DOT__ic__DOT__st)) 
          & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_fill)) 
         & (IData)(vlSelf->sh4_top__DOT__i_rd_valid))) {
        vlSelf->sh4_top__DOT__ic__DOT__d_we = 1U;
        if (vlSelf->rd_last) {
            vlSelf->sh4_top__DOT__ic__DOT__tag_we = 1U;
        }
    }
    if ((5U == (IData)(vlSelf->sh4_top__DOT__ic__DOT__st))) {
        vlSelf->sh4_top__DOT__ic__DOT__tag_we = 1U;
    }
    vlSelf->sh4_top__DOT__dc__DOT__dw_en_od = 0U;
    vlSelf->sh4_top__DOT__dc__DOT__dw_en_ev = 0U;
    vlSelf->sh4_top__DOT__dc__DOT__tag_we = 0U;
    vlSelf->sh4_top__DOT__dc__DOT__tag_wd = 0U;
    vlSelf->sh4_top__DOT__dc__DOT__tag_wa = vlSelf->sh4_top__DOT__dc__DOT__fill_idx;
    if (((3U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__st)) 
         & (IData)(vlSelf->sh4_top__DOT__dc__DOT__kind_fill))) {
        vlSelf->sh4_top__DOT__dc__DOT__dw_en_od = vlSelf->sh4_top__DOT__d_rd_valid;
        vlSelf->sh4_top__DOT__dc__DOT__dw_en_ev = vlSelf->sh4_top__DOT__d_rd_valid;
        if (((IData)(vlSelf->sh4_top__DOT__d_rd_valid) 
             & (IData)(vlSelf->rd_last))) {
            vlSelf->sh4_top__DOT__dc__DOT__tag_we = 1U;
            vlSelf->sh4_top__DOT__dc__DOT__tag_wd = 
                (0x8000U | (IData)(vlSelf->sh4_top__DOT__dc__DOT__fill_tag));
            vlSelf->sh4_top__DOT__dc__DOT__tag_wa = vlSelf->sh4_top__DOT__dc__DOT__fill_idx;
        }
    } else {
        if ((4U != (IData)(vlSelf->sh4_top__DOT__dc__DOT__st))) {
            if (vlSelf->sh4_top__DOT__dc__DOT____VdfgExtracted_h0bdea7aa__0) {
                vlSelf->sh4_top__DOT__dc__DOT__dw_en_od 
                    = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                             >> 0x15U));
                vlSelf->sh4_top__DOT__dc__DOT__dw_en_ev 
                    = (1U & (~ (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                >> 0x15U)));
            }
        }
        if ((4U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__st))) {
            vlSelf->sh4_top__DOT__dc__DOT__tag_we = 1U;
            vlSelf->sh4_top__DOT__dc__DOT__tag_wd = 0U;
            vlSelf->sh4_top__DOT__dc__DOT__tag_wa = vlSelf->sh4_top__DOT__dc__DOT__inv_cnt;
        } else if (vlSelf->sh4_top__DOT__dc__DOT____VdfgExtracted_h503d5018__0) {
            vlSelf->sh4_top__DOT__dc__DOT__tag_we = 1U;
            vlSelf->sh4_top__DOT__dc__DOT__tag_wd = 0U;
            vlSelf->sh4_top__DOT__dc__DOT__tag_wa = 
                (0x1ffU & ((vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                            << 8U) | (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                      >> 0x18U)));
        }
    }
}

void Vsh4_top___024root___eval_triggers__ico(Vsh4_top___024root* vlSelf);
void Vsh4_top___024root___eval_ico(Vsh4_top___024root* vlSelf);

bool Vsh4_top___024root___eval_phase__ico(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_phase__ico\n"); );
    // Init
    CData/*0:0*/ __VicoExecute;
    // Body
    Vsh4_top___024root___eval_triggers__ico(vlSelf);
    __VicoExecute = vlSelf->__VicoTriggered.any();
    if (__VicoExecute) {
        Vsh4_top___024root___eval_ico(vlSelf);
    }
    return (__VicoExecute);
}

void Vsh4_top___024root___eval_act(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_act\n"); );
}

extern const VlWide<11>/*351:0*/ Vsh4_top__ConstPool__CONST_h9cb4abb4_0;

VL_INLINE_OPT void Vsh4_top___024root___nba_sequent__TOP__1(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___nba_sequent__TOP__1\n"); );
    // Init
    CData/*0:0*/ sh4_top__DOT__dr_mv;
    sh4_top__DOT__dr_mv = 0;
    CData/*0:0*/ sh4_top__DOT__dr_miss;
    sh4_top__DOT__dr_miss = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__srw_e;
    sh4_top__DOT__core__DOT__srw_e = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__srw_m;
    sh4_top__DOT__core__DOT__srw_m = 0;
    SData/*11:0*/ sh4_top__DOT__core__DOT__cr_w_e;
    sh4_top__DOT__core__DOT__cr_w_e = 0;
    SData/*11:0*/ sh4_top__DOT__core__DOT__cr_w_m;
    sh4_top__DOT__core__DOT__cr_w_m = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__hz_fp;
    sh4_top__DOT__core__DOT__hz_fp = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__rr_any;
    sh4_top__DOT__core__DOT__rr_any = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__irq_hold;
    sh4_top__DOT__core__DOT__irq_hold = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__ex_w0;
    sh4_top__DOT__core__DOT__ex_w0 = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__opa;
    sh4_top__DOT__core__DOT__opa = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__opb;
    sh4_top__DOT__core__DOT__opb = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__ev;
    sh4_top__DOT__core__DOT__ev = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__t_f;
    sh4_top__DOT__core__DOT__t_f = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__m_f;
    sh4_top__DOT__core__DOT__m_f = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__q_f;
    sh4_top__DOT__core__DOT__q_f = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__alu_res;
    sh4_top__DOT__core__DOT__alu_res = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__ls_szb;
    sh4_top__DOT__core__DOT__ls_szb = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__aerr_k;
    sh4_top__DOT__core__DOT__aerr_k = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__int_rdata;
    sh4_top__DOT__core__DOT__int_rdata = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__raw_ld;
    sh4_top__DOT__core__DOT__raw_ld = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__unnamedblk2__DOT__w0d;
    sh4_top__DOT__core__DOT__unnamedblk2__DOT__w0d = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT____VdfgTmp_hceb10569__0;
    sh4_top__DOT__core__DOT____VdfgTmp_hceb10569__0 = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT____VdfgTmp_h803084d5__0;
    sh4_top__DOT__core__DOT____VdfgTmp_h803084d5__0 = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT____VdfgTmp_h4e955a78__0;
    sh4_top__DOT__core__DOT____VdfgTmp_h4e955a78__0 = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__alu__DOT__ax;
    sh4_top__DOT__core__DOT__alu__DOT__ax = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__alu__DOT__bx;
    sh4_top__DOT__core__DOT__alu__DOT__bx = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__alu__DOT__cin;
    sh4_top__DOT__core__DOT__alu__DOT__cin = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__alu__DOT__div_sub;
    sh4_top__DOT__core__DOT__alu__DOT__div_sub = 0;
    QData/*32:0*/ sh4_top__DOT__core__DOT__alu__DOT__sum;
    sh4_top__DOT__core__DOT__alu__DOT__sum = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__alu__DOT__ovf;
    sh4_top__DOT__core__DOT__alu__DOT__ovf = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__alu__DOT__neg;
    sh4_top__DOT__core__DOT__alu__DOT__neg = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__alu__DOT__fill;
    sh4_top__DOT__core__DOT__alu__DOT__fill = 0;
    CData/*4:0*/ sh4_top__DOT__core__DOT__alu__DOT__amtx;
    sh4_top__DOT__core__DOT__alu__DOT__amtx = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__alu__DOT__rin;
    sh4_top__DOT__core__DOT__alu__DOT__rin = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__alu__DOT__rout;
    sh4_top__DOT__core__DOT__alu__DOT__rout = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__alu__DOT__sh_res;
    sh4_top__DOT__core__DOT__alu__DOT__sh_res = 0;
    QData/*32:0*/ sh4_top__DOT__core__DOT__alu__DOT__sx;
    sh4_top__DOT__core__DOT__alu__DOT__sx = 0;
    QData/*32:0*/ sh4_top__DOT__core__DOT__alu__DOT__sx1;
    sh4_top__DOT__core__DOT__alu__DOT__sx1 = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__alu__DOT__sel_sum;
    sh4_top__DOT__core__DOT__alu__DOT__sel_sum = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__alu__DOT__sel_shd;
    sh4_top__DOT__core__DOT__alu__DOT__sel_shd = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__alu__DOT__fres;
    sh4_top__DOT__core__DOT__alu__DOT__fres = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__alu__DOT__ft;
    sh4_top__DOT__core__DOT__alu__DOT__ft = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__alu__DOT__fm;
    sh4_top__DOT__core__DOT__alu__DOT__fm = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__alu__DOT__fq;
    sh4_top__DOT__core__DOT__alu__DOT__fq = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__alu__DOT__st_;
    sh4_top__DOT__core__DOT__alu__DOT__st_ = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__alu__DOT__sm_;
    sh4_top__DOT__core__DOT__alu__DOT__sm_ = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__alu__DOT__sq_;
    sh4_top__DOT__core__DOT__alu__DOT__sq_ = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__mt__DOT__eq;
    sh4_top__DOT__core__DOT__mt__DOT__eq = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__mt__DOT__lt_u;
    sh4_top__DOT__core__DOT__mt__DOT__lt_u = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__mt__DOT__lt_s;
    sh4_top__DOT__core__DOT__mt__DOT__lt_s = 0;
    CData/*3:0*/ sh4_top__DOT__core__DOT__mt__DOT__byt;
    sh4_top__DOT__core__DOT__mt__DOT__byt = 0;
    QData/*63:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn_v;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn_v = 0;
    QData/*63:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dm_v;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dm_v = 0;
    QData/*62:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__da;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__da = 0;
    QData/*62:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__db;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__db = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dza;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dza = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dzb;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dzb = 0;
    CData/*5:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__eff_fl;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__eff_fl = 0;
    CData/*2:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ka;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ka = 0;
    CData/*2:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kb;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kb = 0;
    CData/*2:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka = 0;
    CData/*2:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__kb;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__kb = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_z;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_z = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__b_z;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__b_z = 0;
    IData/*30:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__ma;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__ma = 0;
    IData/*30:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mb;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mb = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_snan;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_snan = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_qnan;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_qnan = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_den;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_den = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_pinf;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_pinf = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_ninf;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_ninf = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__inf0;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__inf0 = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__allz;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__allz = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__zs;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__zs = 0;
    CData/*0:0*/ sh4_top__DOT__dc__DOT__serve;
    sh4_top__DOT__dc__DOT__serve = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__Vfuncout = 0;
    VlWide<5>/*151:0*/ __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u;
    VL_ZERO_W(152, __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u);
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__Vfuncout = 0;
    VlWide<5>/*151:0*/ __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u;
    VL_ZERO_W(152, __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u);
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__p;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__p = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__op;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__op = 0;
    QData/*37:0*/ __Vfunc_d2s__47__Vfuncout;
    __Vfunc_d2s__47__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_d2s__47__d;
    __Vfunc_d2s__47__d = 0;
    CData/*0:0*/ __Vfunc_d2s__47__rm;
    __Vfunc_d2s__47__rm = 0;
    CData/*0:0*/ __Vfunc_d2s__47__dn;
    __Vfunc_d2s__47__dn = 0;
    CData/*0:0*/ __Vfunc_d2s__47__s;
    __Vfunc_d2s__47__s = 0;
    SData/*10:0*/ __Vfunc_d2s__47__e;
    __Vfunc_d2s__47__e = 0;
    QData/*51:0*/ __Vfunc_d2s__47__f;
    __Vfunc_d2s__47__f = 0;
    IData/*31:0*/ __Vfunc_d2s__47__r;
    __Vfunc_d2s__47__r = 0;
    CData/*5:0*/ __Vfunc_d2s__47__fl;
    __Vfunc_d2s__47__fl = 0;
    QData/*37:0*/ __Vfunc_d2s__49__Vfuncout;
    __Vfunc_d2s__49__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_d2s__49__d;
    __Vfunc_d2s__49__d = 0;
    CData/*0:0*/ __Vfunc_d2s__49__rm;
    __Vfunc_d2s__49__rm = 0;
    CData/*0:0*/ __Vfunc_d2s__49__dn;
    __Vfunc_d2s__49__dn = 0;
    CData/*0:0*/ __Vfunc_d2s__49__s;
    __Vfunc_d2s__49__s = 0;
    SData/*10:0*/ __Vfunc_d2s__49__e;
    __Vfunc_d2s__49__e = 0;
    QData/*51:0*/ __Vfunc_d2s__49__f;
    __Vfunc_d2s__49__f = 0;
    IData/*31:0*/ __Vfunc_d2s__49__r;
    __Vfunc_d2s__49__r = 0;
    CData/*5:0*/ __Vfunc_d2s__49__fl;
    __Vfunc_d2s__49__fl = 0;
    IData/*31:0*/ __Vfunc_s2d__51__x;
    __Vfunc_s2d__51__x = 0;
    CData/*7:0*/ __Vfunc_s2d__51__e;
    __Vfunc_s2d__51__e = 0;
    IData/*22:0*/ __Vfunc_s2d__51__f;
    __Vfunc_s2d__51__f = 0;
    CData/*2:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__x;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__x = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__dn;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__dn = 0;
    CData/*7:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__e;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__e = 0;
    IData/*22:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__f = 0;
    CData/*2:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__x;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__x = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__dn;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__dn = 0;
    CData/*7:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__e;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__e = 0;
    IData/*22:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__f = 0;
    CData/*2:0*/ __Vfunc_kind__107__Vfuncout;
    __Vfunc_kind__107__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_kind__107__x;
    __Vfunc_kind__107__x = 0;
    CData/*0:0*/ __Vfunc_kind__107__dn;
    __Vfunc_kind__107__dn = 0;
    CData/*7:0*/ __Vfunc_kind__107__e;
    __Vfunc_kind__107__e = 0;
    IData/*22:0*/ __Vfunc_kind__107__f;
    __Vfunc_kind__107__f = 0;
    CData/*2:0*/ __Vfunc_kind__108__Vfuncout;
    __Vfunc_kind__108__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_kind__108__x;
    __Vfunc_kind__108__x = 0;
    CData/*0:0*/ __Vfunc_kind__108__dn;
    __Vfunc_kind__108__dn = 0;
    CData/*7:0*/ __Vfunc_kind__108__e;
    __Vfunc_kind__108__e = 0;
    IData/*22:0*/ __Vfunc_kind__108__f;
    __Vfunc_kind__108__f = 0;
    IData/*31:0*/ __Vfunc_kind__112__x;
    __Vfunc_kind__112__x = 0;
    CData/*0:0*/ __Vfunc_kind__112__dn;
    __Vfunc_kind__112__dn = 0;
    CData/*7:0*/ __Vfunc_kind__112__e;
    __Vfunc_kind__112__e = 0;
    IData/*22:0*/ __Vfunc_kind__112__f;
    __Vfunc_kind__112__f = 0;
    QData/*37:0*/ __Vfunc_rnd_pack__113__Vfuncout;
    __Vfunc_rnd_pack__113__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__113__s;
    __Vfunc_rnd_pack__113__s = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__113__ex;
    __Vfunc_rnd_pack__113__ex = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__113__m24;
    __Vfunc_rnd_pack__113__m24 = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__113__guard;
    __Vfunc_rnd_pack__113__guard = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__113__sticky;
    __Vfunc_rnd_pack__113__sticky = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__113__rm;
    __Vfunc_rnd_pack__113__rm = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__113__up;
    __Vfunc_rnd_pack__113__up = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__113__carry;
    __Vfunc_rnd_pack__113__carry = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__113__mr;
    __Vfunc_rnd_pack__113__mr = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__113__e6;
    __Vfunc_rnd_pack__113__e6 = 0;
    CData/*5:0*/ __Vfunc_rnd_pack__113__fl;
    __Vfunc_rnd_pack__113__fl = 0;
    IData/*31:0*/ __Vfunc_rnd_pack__113__res;
    __Vfunc_rnd_pack__113__res = 0;
    // Body
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky[1U] 
        = vlSelf->__Vfunc_kind__112__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y[2U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y[2U];
    __Vfunc_kind__112__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__112__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
        [2U];
    __Vfunc_kind__112__e = (0xffU & (__Vfunc_kind__112__x 
                                     >> 0x17U));
    __Vfunc_kind__112__f = (0x7fffffU & __Vfunc_kind__112__x);
    vlSelf->__Vfunc_kind__112__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__112__e))
                                            ? ((0U 
                                                == __Vfunc_kind__112__f)
                                                ? 2U
                                                : (
                                                   (0x400000U 
                                                    & __Vfunc_kind__112__f)
                                                    ? 4U
                                                    : 3U))
                                            : ((0U 
                                                == (IData)(__Vfunc_kind__112__e))
                                                ? (
                                                   (0U 
                                                    == __Vfunc_kind__112__f)
                                                    ? 0U
                                                    : 
                                                   ((IData)(__Vfunc_kind__112__dn)
                                                     ? 0U
                                                     : 5U))
                                                : 1U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky[2U] 
        = vlSelf->__Vfunc_kind__112__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y[3U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y[3U];
    __Vfunc_kind__112__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__112__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
        [3U];
    __Vfunc_kind__112__e = (0xffU & (__Vfunc_kind__112__x 
                                     >> 0x17U));
    __Vfunc_kind__112__f = (0x7fffffU & __Vfunc_kind__112__x);
    vlSelf->__Vfunc_kind__112__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__112__e))
                                            ? ((0U 
                                                == __Vfunc_kind__112__f)
                                                ? 2U
                                                : (
                                                   (0x400000U 
                                                    & __Vfunc_kind__112__f)
                                                    ? 4U
                                                    : 3U))
                                            : ((0U 
                                                == (IData)(__Vfunc_kind__112__e))
                                                ? (
                                                   (0U 
                                                    == __Vfunc_kind__112__f)
                                                    ? 0U
                                                    : 
                                                   ((IData)(__Vfunc_kind__112__dn)
                                                     ? 0U
                                                     : 5U))
                                                : 1U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky[3U] 
        = vlSelf->__Vfunc_kind__112__Vfuncout;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__ma 
        = (0x7fffffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a);
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mb 
        = (0x7fffffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_b);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_nan 
        = (0x7f800000U < sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__ma);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__b_nan 
        = (0x7f800000U < sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mb);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_snan 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_nan) 
           & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a 
              >> 0x16U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__b_snan 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__b_nan) 
           & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_b 
              >> 0x16U));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_z 
        = (0U == sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__ma);
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__b_z 
        = (0U == sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mb);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__eq 
        = (((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_z) 
            & (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__b_z)) 
           | (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a 
              == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_b));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__gt 
        = (1U & (((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a 
                   >> 0x1fU) != (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_b 
                                 >> 0x1fU)) ? ((~ (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a 
                                                   >> 0x1fU)) 
                                               & (~ 
                                                  ((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_z) 
                                                   & (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__b_z))))
                  : ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a 
                      >> 0x1fU) ? (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__ma 
                                   < sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mb)
                      : (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__ma 
                         > sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mb))));
    __Vfunc_kind__107__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__107__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a;
    __Vfunc_kind__107__e = (0xffU & (__Vfunc_kind__107__x 
                                     >> 0x17U));
    __Vfunc_kind__107__f = (0x7fffffU & __Vfunc_kind__107__x);
    __Vfunc_kind__107__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__107__e))
                                    ? ((0U == __Vfunc_kind__107__f)
                                        ? 2U : ((0x400000U 
                                                 & __Vfunc_kind__107__f)
                                                 ? 4U
                                                 : 3U))
                                    : ((0U == (IData)(__Vfunc_kind__107__e))
                                        ? ((0U == __Vfunc_kind__107__f)
                                            ? 0U : 
                                           ((IData)(__Vfunc_kind__107__dn)
                                             ? 0U : 5U))
                                        : 1U));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka 
        = __Vfunc_kind__107__Vfuncout;
    __Vfunc_kind__108__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__108__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_b;
    __Vfunc_kind__108__e = (0xffU & (__Vfunc_kind__108__x 
                                     >> 0x17U));
    __Vfunc_kind__108__f = (0x7fffffU & __Vfunc_kind__108__x);
    __Vfunc_kind__108__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__108__e))
                                    ? ((0U == __Vfunc_kind__108__f)
                                        ? 2U : ((0x400000U 
                                                 & __Vfunc_kind__108__f)
                                                 ? 4U
                                                 : 3U))
                                    : ((0U == (IData)(__Vfunc_kind__108__e))
                                        ? ((0U == __Vfunc_kind__108__f)
                                            ? 0U : 
                                           ((IData)(__Vfunc_kind__108__dn)
                                             ? 0U : 5U))
                                        : 1U));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__kb 
        = __Vfunc_kind__108__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_v = 1U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_res = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl = 0U;
    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_sqrt) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__s_r 
            = (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a 
                     >> 0x1fU));
        if ((4U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_res = 0x7fbfffffU;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl 
                = (0x10U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl));
        } else if ((3U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_res = 0x7fbfffffU;
        } else if ((5U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl 
                = (0x20U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl));
        } else if ((0U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_res 
                = (0x80000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a);
        } else if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a 
                    >> 0x1fU)) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_res = 0x7fbfffffU;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl 
                = (0x10U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl));
        } else if ((2U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_res 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a;
        } else {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_v = 0U;
        }
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__s_r 
            = (1U & ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a 
                      ^ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_b) 
                     >> 0x1fU));
        if (((4U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka)) 
             | (4U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__kb)))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_res = 0x7fbfffffU;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl 
                = (0x10U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl));
        } else if (((3U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka)) 
                    | (3U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__kb)))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_res = 0x7fbfffffU;
        } else if (((5U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka)) 
                    | (5U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__kb)))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl 
                = (0x20U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl));
        } else if ((((0U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka)) 
                     & (0U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__kb))) 
                    | ((2U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka)) 
                       & (2U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__kb))))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_res = 0x7fbfffffU;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl 
                = (0x10U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl));
        } else if ((2U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_res 
                = (0x7f800000U | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__s_r) 
                                  << 0x1fU));
        } else if ((2U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__kb))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_res 
                = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__s_r) 
                   << 0x1fU);
        } else if ((0U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__kb))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_res 
                = (0x7f800000U | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__s_r) 
                                  << 0x1fU));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl 
                = (8U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl));
        } else if ((0U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_res 
                = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__s_r) 
                   << 0x1fU);
        } else {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_v = 0U;
        }
    }
    if ((0U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_op))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pa 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_b;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pb = 0x3f800000U;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cc 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_a;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__has_c = 1U;
    } else if ((1U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_op))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pa 
            = (((~ (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_b 
                    >> 0x1fU)) << 0x1fU) | (0x7fffffffU 
                                            & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_b));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pb = 0x3f800000U;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cc 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_a;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__has_c = 1U;
    } else if ((2U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_op))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pa 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_a;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pb 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_b;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cc = 0U;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__has_c = 0U;
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pa 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_a;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pb 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_b;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cc 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_c;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__has_c = 1U;
    }
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__dn 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__x 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pa;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__e 
        = (0xffU & (__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__x 
                    >> 0x17U));
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__f 
        = (0x7fffffU & __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__x);
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__Vfuncout 
        = ((0xffU == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__e))
            ? ((0U == __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__f)
                ? 2U : ((0x400000U & __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__f)
                         ? 4U : 3U)) : ((0U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__e))
                                         ? ((0U == __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__f)
                                             ? 0U : 
                                            ((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__dn)
                                              ? 0U : 5U))
                                         : 1U));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ka 
        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__104__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__dn 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__x 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__e 
        = (0xffU & (__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__x 
                    >> 0x17U));
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__f 
        = (0x7fffffU & __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__x);
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__Vfuncout 
        = ((0xffU == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__e))
            ? ((0U == __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__f)
                ? 2U : ((0x400000U & __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__f)
                         ? 4U : 3U)) : ((0U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__e))
                                         ? ((0U == __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__f)
                                             ? 0U : 
                                            ((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__dn)
                                              ? 0U : 5U))
                                         : 1U));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kb 
        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__105__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kc 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__has_c)
            ? ([&]() {
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__106__dn 
                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__106__x 
                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cc;
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__106__e 
                    = (0xffU & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__106__x 
                                >> 0x17U));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__106__f 
                    = (0x7fffffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__106__x);
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__106__Vfuncout 
                    = ((0xffU == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__106__e))
                        ? ((0U == vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__106__f)
                            ? 2U : ((0x400000U & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__106__f)
                                     ? 4U : 3U)) : 
                       ((0U == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__106__e))
                         ? ((0U == vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__106__f)
                             ? 0U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__106__dn)
                                      ? 0U : 5U)) : 1U));
            }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__106__Vfuncout))
            : 0U);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_s 
        = ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pa 
            ^ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pb) 
           >> 0x1fU);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sc_s 
        = (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cc 
           >> 0x1fU);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_v = 1U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_res = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_fl = 0U;
    if ((((4U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ka)) 
          | (4U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kb))) 
         | (4U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kc)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_res = 0x7fbfffffU;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_fl 
            = (0x10U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_fl));
    } else if ((((3U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ka)) 
                 | (3U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kb))) 
                | (3U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kc)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_res = 0x7fbfffffU;
    } else if ((((5U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ka)) 
                 | (5U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kb))) 
                | (5U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kc)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_fl 
            = (0x20U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_fl));
    } else if ((((2U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ka)) 
                 & (0U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kb))) 
                | ((0U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ka)) 
                   & (2U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kb))))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_res = 0x7fbfffffU;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_fl 
            = (0x10U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_fl));
    } else if (((2U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ka)) 
                | (2U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kb)))) {
        if (((2U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kc)) 
             & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sc_s) 
                != (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_s)))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_res = 0x7fbfffffU;
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_fl 
                = (0x10U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_fl));
        } else {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_res 
                = (0x7f800000U | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_s) 
                                  << 0x1fU));
        }
    } else if ((2U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kc))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_res 
            = (0x7f800000U | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sc_s) 
                              << 0x1fU));
    } else if (((0U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ka)) 
                | (0U == (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kb)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_res 
            = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__has_c)
                ? ((0U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kc))
                    ? (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_s) 
                        & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sc_s)) 
                       << 0x1fU) : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cc)
                : ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_s) 
                   << 0x1fU));
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_v = 0U;
    }
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__op 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__p 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__Vfuncout 
        = ((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__p) 
           & (((((((((1U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__op)) 
                     | (2U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__op))) 
                    | (3U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__op))) 
                   | (4U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__op))) 
                  | (9U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__op))) 
                 | (5U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__op))) 
                | (6U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__op))) 
               | (8U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__op))) 
              | (0x15U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__op))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_dbl 
        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__46__Vfuncout;
    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ph) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ln 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__opn_r;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lm 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__opm_r;
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ln 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
            [0U];
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lm 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
            [1U];
    }
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn_v 
        = (((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
                            [0U])) << 0x20U) | (QData)((IData)(
                                                               vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
                                                               [1U])));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dm_v 
        = (((QData)((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
                            [2U])) << 0x20U) | (QData)((IData)(
                                                               vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
                                                               [3U])));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_t = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_v = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_fl = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res = 0U;
    if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st) 
                  >> 3U)))) {
        if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
            if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st) 
                          >> 1U)))) {
                if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_t 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_t;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_fl 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_fl;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_res;
                } else {
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_t 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_t;
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_fl 
                        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_fl) 
                           | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_cf));
                    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_res;
                }
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_v 
                    = ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st)) 
                       || (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_ov));
            }
        } else if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
            if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_v 
                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_ov;
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_fl 
                    = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__fl_o) 
                       | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_cf));
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res 
                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__res_o;
            } else {
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_v 
                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_ov;
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_fl 
                    = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_fl) 
                       | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_cf));
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res 
                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_res;
            }
        }
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri[0U] 
        = (0x1fU & vlSelf->sh4_top__DOT__core__DOT____Vcellinp__g_fpu__DOT__fpu__i_ri);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri[1U] 
        = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT____Vcellinp__g_fpu__DOT__fpu__i_ri 
                    >> 5U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri[2U] 
        = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT____Vcellinp__g_fpu__DOT__fpu__i_ri 
                    >> 0xaU));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri[3U] 
        = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT____Vcellinp__g_fpu__DOT__fpu__i_ri 
                    >> 0xfU));
    if ((6U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri[0U] 
            = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fvm_r) 
               << 2U);
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri[1U] 
            = (1U | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fvm_r) 
                     << 2U));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri[2U] 
            = (2U | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fvm_r) 
                     << 2U));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri[3U] 
            = (3U | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fvm_r) 
                     << 2U));
    }
    if ((8U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri[0U] 
            = (0x10U | (3U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row)));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri[1U] 
            = (0x14U | (3U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row)));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri[2U] 
            = (0x18U | (3U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row)));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri[3U] 
            = (0x1cU | (3U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row)));
    }
    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp10) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_res 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres10;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_fl 
            = (0x3fU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl10));
    } else if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__z10) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_res = 0U;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_fl 
            = (0x3fU & 1U);
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_res 
            = (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rp);
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_fl 
            = (0x3fU & (1U | (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rp 
                                      >> 0x20U))));
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__go_r 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__fp_go) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_ov 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v10) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__kill_r 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__x_start) 
           | ((IData)(vlSelf->sh4_top__DOT__core__DOT__miss) 
              | (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fn 
        = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                    >> 0xaU));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_pc 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[5U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                      >> 0x1eU));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fvn 
        = (3U & (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                 >> 3U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fvm 
        = (3U & (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                 >> 1U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop 
        = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                    >> 0xfU));
    __Vfunc_d2s__47__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_d2s__47__rm = (1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rm));
    __Vfunc_d2s__47__d = sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn_v;
    __Vfunc_d2s__47__s = (1U & (IData)((__Vfunc_d2s__47__d 
                                        >> 0x3fU)));
    __Vfunc_d2s__47__e = (0x7ffU & (IData)((__Vfunc_d2s__47__d 
                                            >> 0x34U)));
    __Vfunc_d2s__47__f = (0xfffffffffffffULL & __Vfunc_d2s__47__d);
    __Vfunc_d2s__47__fl = 0U;
    __Vfunc_d2s__47__r = 0U;
    if ((0x7ffU == (IData)(__Vfunc_d2s__47__e))) {
        if ((0ULL == __Vfunc_d2s__47__f)) {
            __Vfunc_d2s__47__r = (0x7f800000U | ((IData)(__Vfunc_d2s__47__s) 
                                                 << 0x1fU));
        } else {
            __Vfunc_d2s__47__r = (0x7f800000U | (((IData)(__Vfunc_d2s__47__s) 
                                                  << 0x1fU) 
                                                 | (0x7fffffU 
                                                    & (IData)(
                                                              (__Vfunc_d2s__47__f 
                                                               >> 0x1dU)))));
            if ((0U == (0x7fffffU & (IData)((__Vfunc_d2s__47__f 
                                             >> 0x1dU))))) {
                __Vfunc_d2s__47__r = (1U | __Vfunc_d2s__47__r);
            }
        }
    } else if ((0U == (IData)(__Vfunc_d2s__47__e))) {
        __Vfunc_d2s__47__r = ((IData)(__Vfunc_d2s__47__s) 
                              << 0x1fU);
        if (((0ULL != __Vfunc_d2s__47__f) & (~ (IData)(__Vfunc_d2s__47__dn)))) {
            __Vfunc_d2s__47__fl = (0x20U | (IData)(__Vfunc_d2s__47__fl));
        }
    } else {
        vlSelf->__Vfunc_d2s__47__ex = (0x1fffU & ((IData)(__Vfunc_d2s__47__e) 
                                                  - (IData)(0x380U)));
        if (VL_LTES_III(13, 0xffU, (IData)(vlSelf->__Vfunc_d2s__47__ex))) {
            __Vfunc_d2s__47__r = ((IData)(__Vfunc_d2s__47__rm)
                                   ? (0x7f7fffffU | 
                                      ((IData)(__Vfunc_d2s__47__s) 
                                       << 0x1fU)) : 
                                  (0x7f800000U | ((IData)(__Vfunc_d2s__47__s) 
                                                  << 0x1fU)));
            __Vfunc_d2s__47__fl = (4U | (IData)(__Vfunc_d2s__47__fl));
            __Vfunc_d2s__47__fl = (1U | (IData)(__Vfunc_d2s__47__fl));
        } else if (VL_GTES_III(13, 0U, (IData)(vlSelf->__Vfunc_d2s__47__ex))) {
            __Vfunc_d2s__47__r = ((IData)(__Vfunc_d2s__47__s) 
                                  << 0x1fU);
            __Vfunc_d2s__47__fl = (3U | (IData)(__Vfunc_d2s__47__fl));
        } else {
            vlSelf->__Vfunc_rnd_pack__48__rm = __Vfunc_d2s__47__rm;
            vlSelf->__Vfunc_rnd_pack__48__sticky = 
                (0U != (0xfffffffU & (IData)(__Vfunc_d2s__47__f)));
            vlSelf->__Vfunc_rnd_pack__48__guard = (1U 
                                                   & (IData)(
                                                             (__Vfunc_d2s__47__f 
                                                              >> 0x1cU)));
            vlSelf->__Vfunc_rnd_pack__48__m24 = (0x800000U 
                                                 | (0x7fffffU 
                                                    & (IData)(
                                                              (__Vfunc_d2s__47__f 
                                                               >> 0x1dU))));
            vlSelf->__Vfunc_rnd_pack__48__ex = (0x3ffU 
                                                & (IData)(vlSelf->__Vfunc_d2s__47__ex));
            vlSelf->__Vfunc_rnd_pack__48__s = __Vfunc_d2s__47__s;
            vlSelf->__Vfunc_rnd_pack__48__up = (((~ (IData)(vlSelf->__Vfunc_rnd_pack__48__rm)) 
                                                 & (IData)(vlSelf->__Vfunc_rnd_pack__48__guard)) 
                                                & ((IData)(vlSelf->__Vfunc_rnd_pack__48__sticky) 
                                                   | vlSelf->__Vfunc_rnd_pack__48__m24));
            vlSelf->__Vfunc_rnd_pack__48__carry = (1U 
                                                   & ((vlSelf->__Vfunc_rnd_pack__48__m24 
                                                       + (IData)(vlSelf->__Vfunc_rnd_pack__48__up)) 
                                                      >> 0x18U));
            vlSelf->__Vfunc_rnd_pack__48__mr = (0xffffffU 
                                                & (vlSelf->__Vfunc_rnd_pack__48__m24 
                                                   + (IData)(vlSelf->__Vfunc_rnd_pack__48__up)));
            if (vlSelf->__Vfunc_rnd_pack__48__carry) {
                vlSelf->__Vfunc_rnd_pack__48__e6 = 
                    (0x3ffU & ((IData)(1U) + (IData)(vlSelf->__Vfunc_rnd_pack__48__ex)));
                vlSelf->__Vfunc_rnd_pack__48__mr = 0x800000U;
            } else {
                vlSelf->__Vfunc_rnd_pack__48__e6 = 
                    (0x3ffU & (IData)(vlSelf->__Vfunc_rnd_pack__48__ex));
            }
            vlSelf->__Vfunc_rnd_pack__48__fl = 0U;
            vlSelf->__Vfunc_rnd_pack__48__res = 0U;
            if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(vlSelf->__Vfunc_rnd_pack__48__e6)))) {
                vlSelf->__Vfunc_rnd_pack__48__res = 
                    ((IData)(vlSelf->__Vfunc_rnd_pack__48__s) 
                     << 0x1fU);
                vlSelf->__Vfunc_rnd_pack__48__fl = 
                    (3U | (IData)(vlSelf->__Vfunc_rnd_pack__48__fl));
            } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(vlSelf->__Vfunc_rnd_pack__48__e6)))) {
                vlSelf->__Vfunc_rnd_pack__48__res = 
                    ((IData)(vlSelf->__Vfunc_rnd_pack__48__rm)
                      ? (0x7f7fffffU | ((IData)(vlSelf->__Vfunc_rnd_pack__48__s) 
                                        << 0x1fU)) : 
                     (0x7f800000U | ((IData)(vlSelf->__Vfunc_rnd_pack__48__s) 
                                     << 0x1fU)));
                vlSelf->__Vfunc_rnd_pack__48__fl = 
                    (4U | (IData)(vlSelf->__Vfunc_rnd_pack__48__fl));
                vlSelf->__Vfunc_rnd_pack__48__fl = 
                    (1U | (IData)(vlSelf->__Vfunc_rnd_pack__48__fl));
            } else {
                vlSelf->__Vfunc_rnd_pack__48__res = 
                    (((IData)(vlSelf->__Vfunc_rnd_pack__48__s) 
                      << 0x1fU) | ((0x7f800000U & ((IData)(vlSelf->__Vfunc_rnd_pack__48__e6) 
                                                   << 0x17U)) 
                                   | (0x7fffffU & vlSelf->__Vfunc_rnd_pack__48__mr)));
                vlSelf->__Vfunc_rnd_pack__48__fl = 
                    ((0x3eU & (IData)(vlSelf->__Vfunc_rnd_pack__48__fl)) 
                     | ((IData)(vlSelf->__Vfunc_rnd_pack__48__guard) 
                        | (IData)(vlSelf->__Vfunc_rnd_pack__48__sticky)));
            }
            vlSelf->__Vfunc_rnd_pack__48__Vfuncout 
                = (((QData)((IData)(vlSelf->__Vfunc_rnd_pack__48__fl)) 
                    << 0x20U) | (QData)((IData)(vlSelf->__Vfunc_rnd_pack__48__res)));
            vlSelf->__Vfunc_d2s__47__rp = vlSelf->__Vfunc_rnd_pack__48__Vfuncout;
            __Vfunc_d2s__47__r = (IData)(vlSelf->__Vfunc_d2s__47__rp);
            __Vfunc_d2s__47__fl = (0x3fU & (IData)(
                                                   (vlSelf->__Vfunc_d2s__47__rp 
                                                    >> 0x20U)));
        }
    }
    __Vfunc_d2s__47__Vfuncout = (((QData)((IData)(__Vfunc_d2s__47__fl)) 
                                  << 0x20U) | (QData)((IData)(__Vfunc_d2s__47__r)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvn 
        = __Vfunc_d2s__47__Vfuncout;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__da 
        = (((QData)((IData)((0x7fffffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
                             [0U]))) << 0x20U) | (QData)((IData)(
                                                                 vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
                                                                 [1U])));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__db 
        = (((QData)((IData)((0x7fffffffU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
                             [2U]))) << 0x20U) | (QData)((IData)(
                                                                 vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
                                                                 [3U])));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_nan 
        = ((0x7ff0000000000000ULL < sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__da) 
           | (0x7ff0000000000000ULL < sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__db));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_snan 
        = (((0x7ff0000000000000ULL < sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__da) 
            & (IData)((sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn_v 
                       >> 0x33U))) | ((0x7ff0000000000000ULL 
                                       < sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__db) 
                                      & (IData)((sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dm_v 
                                                 >> 0x33U))));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dza 
        = (0ULL == sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__da);
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dzb 
        = (0ULL == sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__db);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_eq 
        = (((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dza) 
            & (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dzb)) 
           | (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn_v 
              == sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dm_v));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_gt 
        = (1U & (((1U & (IData)((sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn_v 
                                 >> 0x3fU))) != (1U 
                                                 & (IData)(
                                                           (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dm_v 
                                                            >> 0x3fU))))
                  ? ((~ (IData)((sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn_v 
                                 >> 0x3fU))) & (~ ((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dza) 
                                                   & (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dzb))))
                  : ((1U & (IData)((sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn_v 
                                    >> 0x3fU))) ? (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__da 
                                                   < sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__db)
                      : (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__da 
                         > sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__db))));
    __Vfunc_d2s__49__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_d2s__49__rm = (1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rm));
    __Vfunc_d2s__49__d = sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dm_v;
    __Vfunc_d2s__49__s = (1U & (IData)((__Vfunc_d2s__49__d 
                                        >> 0x3fU)));
    __Vfunc_d2s__49__e = (0x7ffU & (IData)((__Vfunc_d2s__49__d 
                                            >> 0x34U)));
    __Vfunc_d2s__49__f = (0xfffffffffffffULL & __Vfunc_d2s__49__d);
    __Vfunc_d2s__49__fl = 0U;
    __Vfunc_d2s__49__r = 0U;
    if ((0x7ffU == (IData)(__Vfunc_d2s__49__e))) {
        if ((0ULL == __Vfunc_d2s__49__f)) {
            __Vfunc_d2s__49__r = (0x7f800000U | ((IData)(__Vfunc_d2s__49__s) 
                                                 << 0x1fU));
        } else {
            __Vfunc_d2s__49__r = (0x7f800000U | (((IData)(__Vfunc_d2s__49__s) 
                                                  << 0x1fU) 
                                                 | (0x7fffffU 
                                                    & (IData)(
                                                              (__Vfunc_d2s__49__f 
                                                               >> 0x1dU)))));
            if ((0U == (0x7fffffU & (IData)((__Vfunc_d2s__49__f 
                                             >> 0x1dU))))) {
                __Vfunc_d2s__49__r = (1U | __Vfunc_d2s__49__r);
            }
        }
    } else if ((0U == (IData)(__Vfunc_d2s__49__e))) {
        __Vfunc_d2s__49__r = ((IData)(__Vfunc_d2s__49__s) 
                              << 0x1fU);
        if (((0ULL != __Vfunc_d2s__49__f) & (~ (IData)(__Vfunc_d2s__49__dn)))) {
            __Vfunc_d2s__49__fl = (0x20U | (IData)(__Vfunc_d2s__49__fl));
        }
    } else {
        vlSelf->__Vfunc_d2s__49__ex = (0x1fffU & ((IData)(__Vfunc_d2s__49__e) 
                                                  - (IData)(0x380U)));
        if (VL_LTES_III(13, 0xffU, (IData)(vlSelf->__Vfunc_d2s__49__ex))) {
            __Vfunc_d2s__49__r = ((IData)(__Vfunc_d2s__49__rm)
                                   ? (0x7f7fffffU | 
                                      ((IData)(__Vfunc_d2s__49__s) 
                                       << 0x1fU)) : 
                                  (0x7f800000U | ((IData)(__Vfunc_d2s__49__s) 
                                                  << 0x1fU)));
            __Vfunc_d2s__49__fl = (4U | (IData)(__Vfunc_d2s__49__fl));
            __Vfunc_d2s__49__fl = (1U | (IData)(__Vfunc_d2s__49__fl));
        } else if (VL_GTES_III(13, 0U, (IData)(vlSelf->__Vfunc_d2s__49__ex))) {
            __Vfunc_d2s__49__r = ((IData)(__Vfunc_d2s__49__s) 
                                  << 0x1fU);
            __Vfunc_d2s__49__fl = (3U | (IData)(__Vfunc_d2s__49__fl));
        } else {
            vlSelf->__Vfunc_rnd_pack__50__rm = __Vfunc_d2s__49__rm;
            vlSelf->__Vfunc_rnd_pack__50__sticky = 
                (0U != (0xfffffffU & (IData)(__Vfunc_d2s__49__f)));
            vlSelf->__Vfunc_rnd_pack__50__guard = (1U 
                                                   & (IData)(
                                                             (__Vfunc_d2s__49__f 
                                                              >> 0x1cU)));
            vlSelf->__Vfunc_rnd_pack__50__m24 = (0x800000U 
                                                 | (0x7fffffU 
                                                    & (IData)(
                                                              (__Vfunc_d2s__49__f 
                                                               >> 0x1dU))));
            vlSelf->__Vfunc_rnd_pack__50__ex = (0x3ffU 
                                                & (IData)(vlSelf->__Vfunc_d2s__49__ex));
            vlSelf->__Vfunc_rnd_pack__50__s = __Vfunc_d2s__49__s;
            vlSelf->__Vfunc_rnd_pack__50__up = (((~ (IData)(vlSelf->__Vfunc_rnd_pack__50__rm)) 
                                                 & (IData)(vlSelf->__Vfunc_rnd_pack__50__guard)) 
                                                & ((IData)(vlSelf->__Vfunc_rnd_pack__50__sticky) 
                                                   | vlSelf->__Vfunc_rnd_pack__50__m24));
            vlSelf->__Vfunc_rnd_pack__50__carry = (1U 
                                                   & ((vlSelf->__Vfunc_rnd_pack__50__m24 
                                                       + (IData)(vlSelf->__Vfunc_rnd_pack__50__up)) 
                                                      >> 0x18U));
            vlSelf->__Vfunc_rnd_pack__50__mr = (0xffffffU 
                                                & (vlSelf->__Vfunc_rnd_pack__50__m24 
                                                   + (IData)(vlSelf->__Vfunc_rnd_pack__50__up)));
            if (vlSelf->__Vfunc_rnd_pack__50__carry) {
                vlSelf->__Vfunc_rnd_pack__50__e6 = 
                    (0x3ffU & ((IData)(1U) + (IData)(vlSelf->__Vfunc_rnd_pack__50__ex)));
                vlSelf->__Vfunc_rnd_pack__50__mr = 0x800000U;
            } else {
                vlSelf->__Vfunc_rnd_pack__50__e6 = 
                    (0x3ffU & (IData)(vlSelf->__Vfunc_rnd_pack__50__ex));
            }
            vlSelf->__Vfunc_rnd_pack__50__fl = 0U;
            vlSelf->__Vfunc_rnd_pack__50__res = 0U;
            if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(vlSelf->__Vfunc_rnd_pack__50__e6)))) {
                vlSelf->__Vfunc_rnd_pack__50__res = 
                    ((IData)(vlSelf->__Vfunc_rnd_pack__50__s) 
                     << 0x1fU);
                vlSelf->__Vfunc_rnd_pack__50__fl = 
                    (3U | (IData)(vlSelf->__Vfunc_rnd_pack__50__fl));
            } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(vlSelf->__Vfunc_rnd_pack__50__e6)))) {
                vlSelf->__Vfunc_rnd_pack__50__res = 
                    ((IData)(vlSelf->__Vfunc_rnd_pack__50__rm)
                      ? (0x7f7fffffU | ((IData)(vlSelf->__Vfunc_rnd_pack__50__s) 
                                        << 0x1fU)) : 
                     (0x7f800000U | ((IData)(vlSelf->__Vfunc_rnd_pack__50__s) 
                                     << 0x1fU)));
                vlSelf->__Vfunc_rnd_pack__50__fl = 
                    (4U | (IData)(vlSelf->__Vfunc_rnd_pack__50__fl));
                vlSelf->__Vfunc_rnd_pack__50__fl = 
                    (1U | (IData)(vlSelf->__Vfunc_rnd_pack__50__fl));
            } else {
                vlSelf->__Vfunc_rnd_pack__50__res = 
                    (((IData)(vlSelf->__Vfunc_rnd_pack__50__s) 
                      << 0x1fU) | ((0x7f800000U & ((IData)(vlSelf->__Vfunc_rnd_pack__50__e6) 
                                                   << 0x17U)) 
                                   | (0x7fffffU & vlSelf->__Vfunc_rnd_pack__50__mr)));
                vlSelf->__Vfunc_rnd_pack__50__fl = 
                    ((0x3eU & (IData)(vlSelf->__Vfunc_rnd_pack__50__fl)) 
                     | ((IData)(vlSelf->__Vfunc_rnd_pack__50__guard) 
                        | (IData)(vlSelf->__Vfunc_rnd_pack__50__sticky)));
            }
            vlSelf->__Vfunc_rnd_pack__50__Vfuncout 
                = (((QData)((IData)(vlSelf->__Vfunc_rnd_pack__50__fl)) 
                    << 0x20U) | (QData)((IData)(vlSelf->__Vfunc_rnd_pack__50__res)));
            vlSelf->__Vfunc_d2s__49__rp = vlSelf->__Vfunc_rnd_pack__50__Vfuncout;
            __Vfunc_d2s__49__r = (IData)(vlSelf->__Vfunc_d2s__49__rp);
            __Vfunc_d2s__49__fl = (0x3fU & (IData)(
                                                   (vlSelf->__Vfunc_d2s__49__rp 
                                                    >> 0x20U)));
        }
    }
    __Vfunc_d2s__49__Vfuncout = (((QData)((IData)(__Vfunc_d2s__49__fl)) 
                                  << 0x20U) | (QData)((IData)(__Vfunc_d2s__49__r)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvm 
        = __Vfunc_d2s__49__Vfuncout;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__eff_fl 
        = ((9U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))
            ? (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__facc)
            : (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_fl));
    __Vfunc_s2d__51__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
    __Vfunc_s2d__51__e = (0xffU & (__Vfunc_s2d__51__x 
                                   >> 0x17U));
    __Vfunc_s2d__51__f = (0x7fffffU & __Vfunc_s2d__51__x);
    if ((0xffU == (IData)(__Vfunc_s2d__51__e))) {
        vlSelf->__Vfunc_s2d__51__Vfuncout = (0x7ff0000000000000ULL 
                                             | (((QData)((IData)(
                                                                 (__Vfunc_s2d__51__x 
                                                                  >> 0x1fU))) 
                                                 << 0x3fU) 
                                                | ((QData)((IData)(__Vfunc_s2d__51__f)) 
                                                   << 0x1dU)));
    } else if ((0U == (IData)(__Vfunc_s2d__51__e))) {
        vlSelf->__Vfunc_s2d__51__Vfuncout = ((QData)((IData)(
                                                             (__Vfunc_s2d__51__x 
                                                              >> 0x1fU))) 
                                             << 0x3fU);
    } else {
        vlSelf->__Vfunc_s2d__51__ed = (0x7ffU & ((IData)(0x380U) 
                                                 + (IData)(__Vfunc_s2d__51__e)));
        vlSelf->__Vfunc_s2d__51__Vfuncout = (((QData)((IData)(
                                                              (__Vfunc_s2d__51__x 
                                                               >> 0x1fU))) 
                                              << 0x3fU) 
                                             | (((QData)((IData)(vlSelf->__Vfunc_s2d__51__ed)) 
                                                 << 0x34U) 
                                                | ((QData)((IData)(__Vfunc_s2d__51__f)) 
                                                   << 0x1dU)));
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
        = vlSelf->__Vfunc_s2d__51__Vfuncout;
    if (vlSelf->sh4_top__DOT__core__DOT__rst_any) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__pr = 0U;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__enable = 0U;
    } else if (vlSelf->sh4_top__DOT__core__DOT__fpscr_wr) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__pr 
            = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                     >> 6U));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__enable 
            = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                        >> 0x1aU));
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rd_idx 
        = ((([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__42__frb 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__42__f 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri
                        [3U];
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__42__Vfuncout 
                        = (((IData)((((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__42__f) 
                                      >> 4U) ^ (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__42__frb))) 
                            << 4U) | (0xfU & (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__42__f)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__42__Vfuncout)) 
            << 0xfU) | ((([&]() {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__43__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__43__f 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri
                            [2U];
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__43__Vfuncout 
                            = (((IData)((((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__43__f) 
                                          >> 4U) ^ (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__43__frb))) 
                                << 4U) | (0xfU & (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__43__f)));
                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__43__Vfuncout)) 
                         << 0xaU) | ((([&]() {
                            vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__44__frb 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                            vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__44__f 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri
                                [1U];
                            vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__44__Vfuncout 
                                = (((IData)((((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__44__f) 
                                              >> 4U) 
                                             ^ (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__44__frb))) 
                                    << 4U) | (0xfU 
                                              & (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__44__f)));
                        }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__44__Vfuncout)) 
                                      << 5U) | ([&]() {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__45__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__45__f 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri
                            [0U];
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__45__Vfuncout 
                            = (((IData)((((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__45__f) 
                                          >> 4U) ^ (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__45__frb))) 
                                << 4U) | (0xfU & (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__45__f)));
                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__45__Vfuncout)))));
    if (vlSelf->sh4_top__DOT__core__DOT__rst_any) {
        vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[0U] 
            = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[0U];
        vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[1U] 
            = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[1U];
        vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[2U] 
            = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[2U];
        vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[3U] 
            = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[3U];
        vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[4U] 
            = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[4U];
        vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[5U] 
            = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[5U];
        vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[6U] 
            = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[6U];
        vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[7U] 
            = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[7U];
        vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[8U] 
            = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[8U];
        vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[9U] 
            = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[9U];
        vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[0xaU] 
            = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[0xaU];
        vlSelf->sh4_top__DOT__core__DOT__m[0U] = 0U;
        vlSelf->sh4_top__DOT__core__DOT__m[1U] = 0U;
        vlSelf->sh4_top__DOT__core__DOT__m[2U] = 0U;
        vlSelf->sh4_top__DOT__core__DOT__m[3U] = 0U;
        vlSelf->sh4_top__DOT__core__DOT__m[4U] = 0U;
        vlSelf->sh4_top__DOT__core__DOT__m[5U] = 0U;
        vlSelf->sh4_top__DOT__core__DOT__m_p0 = 0ULL;
        vlSelf->sh4_top__DOT__core__DOT__m_p1 = 0ULL;
        vlSelf->sh4_top__DOT__core__DOT__e_kill = 0U;
        vlSelf->sh4_top__DOT__core__DOT__rr_e_v = 0U;
        vlSelf->__Vdly__sh4_top__DOT__core__DOT__rp_wait = 0U;
        vlSelf->sh4_top__DOT__core__DOT__rp_v = 0U;
    } else {
        vlSelf->sh4_top__DOT__core__DOT__e_kill = (
                                                   ((((IData)(vlSelf->sh4_top__DOT__core__DOT__br_redir) 
                                                      & (~ 
                                                         (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                          >> 8U))) 
                                                     & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start))) 
                                                    & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v))) 
                                                   & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__miss)));
        vlSelf->sh4_top__DOT__core__DOT__m[0U] = vlSelf->sh4_top__DOT__core__DOT__m_n[0U];
        vlSelf->sh4_top__DOT__core__DOT__m[1U] = vlSelf->sh4_top__DOT__core__DOT__m_n[1U];
        vlSelf->sh4_top__DOT__core__DOT__m[2U] = vlSelf->sh4_top__DOT__core__DOT__m_n[2U];
        vlSelf->sh4_top__DOT__core__DOT__m[3U] = vlSelf->sh4_top__DOT__core__DOT__m_n[3U];
        vlSelf->sh4_top__DOT__core__DOT__m[4U] = vlSelf->sh4_top__DOT__core__DOT__m_n[4U];
        vlSelf->sh4_top__DOT__core__DOT__m[5U] = vlSelf->sh4_top__DOT__core__DOT__m_n[5U];
        vlSelf->sh4_top__DOT__core__DOT__rr_e_v = (
                                                   (((IData)(vlSelf->sh4_top__DOT__core__DOT__br_redir) 
                                                     & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start))) 
                                                    & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v))) 
                                                   & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__miss)));
        if (((IData)(vlSelf->sh4_top__DOT__core__DOT__x_start) 
             | (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v))) {
            vlSelf->sh4_top__DOT__core__DOT__m_p0 = 0ULL;
            vlSelf->sh4_top__DOT__core__DOT__m_p1 = 0ULL;
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[0U] 
                = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[0U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[1U] 
                = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[1U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[2U] 
                = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[2U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[3U] 
                = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[3U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[4U] 
                = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[4U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[5U] 
                = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[5U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[6U] 
                = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[6U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[7U] 
                = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[7U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[8U] 
                = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[8U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[9U] 
                = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[9U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[0xaU] 
                = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[0xaU];
        } else {
            vlSelf->sh4_top__DOT__core__DOT__m_p0 = vlSelf->sh4_top__DOT__core__DOT__mp0_n;
            vlSelf->sh4_top__DOT__core__DOT__m_p1 = vlSelf->sh4_top__DOT__core__DOT__mp1_n;
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[0U] 
                = vlSelf->sh4_top__DOT__core__DOT__e_n[0U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[1U] 
                = vlSelf->sh4_top__DOT__core__DOT__e_n[1U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[2U] 
                = vlSelf->sh4_top__DOT__core__DOT__e_n[2U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[3U] 
                = vlSelf->sh4_top__DOT__core__DOT__e_n[3U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[4U] 
                = vlSelf->sh4_top__DOT__core__DOT__e_n[4U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[5U] 
                = vlSelf->sh4_top__DOT__core__DOT__e_n[5U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[6U] 
                = vlSelf->sh4_top__DOT__core__DOT__e_n[6U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[7U] 
                = vlSelf->sh4_top__DOT__core__DOT__e_n[7U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[8U] 
                = vlSelf->sh4_top__DOT__core__DOT__e_n[8U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[9U] 
                = vlSelf->sh4_top__DOT__core__DOT__e_n[9U];
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[0xaU] 
                = vlSelf->sh4_top__DOT__core__DOT__e_n[0xaU];
        }
        if (vlSelf->sh4_top__DOT__core__DOT__rp_v) {
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__rp_wait = 1U;
        }
        if ((((IData)(vlSelf->sh4_top__DOT__core__DOT__rp_wait) 
              & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rh_r))) 
             & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v)))) {
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__rp_wait = 0U;
        }
        if (vlSelf->sh4_top__DOT__core__DOT__x_start) {
            vlSelf->sh4_top__DOT__core__DOT__m[0U] = 0U;
            vlSelf->sh4_top__DOT__core__DOT__m[1U] = 0U;
            vlSelf->sh4_top__DOT__core__DOT__m[2U] = 0U;
            vlSelf->sh4_top__DOT__core__DOT__m[3U] = 0U;
            vlSelf->sh4_top__DOT__core__DOT__m[4U] = 0U;
            vlSelf->sh4_top__DOT__core__DOT__m[5U] = 0U;
            vlSelf->sh4_top__DOT__core__DOT__m_p0 = 0ULL;
            vlSelf->sh4_top__DOT__core__DOT__m_p1 = 0ULL;
        }
        if (vlSelf->sh4_top__DOT__core__DOT__rp_v) {
            vlSelf->sh4_top__DOT__core__DOT__m[0U] = 0U;
            vlSelf->sh4_top__DOT__core__DOT__m[1U] = 0U;
            vlSelf->sh4_top__DOT__core__DOT__m[2U] = 0U;
            vlSelf->sh4_top__DOT__core__DOT__m[3U] = 0U;
            vlSelf->sh4_top__DOT__core__DOT__m[4U] = 0U;
            vlSelf->sh4_top__DOT__core__DOT__m[5U] = 0U;
        }
        vlSelf->sh4_top__DOT__core__DOT__rp_v = vlSelf->sh4_top__DOT__core__DOT__miss;
        if (vlSelf->sh4_top__DOT__core__DOT__x_start) {
            vlSelf->sh4_top__DOT__core__DOT__rr_e_v = 0U;
            vlSelf->__Vdly__sh4_top__DOT__core__DOT__rp_wait = 0U;
            vlSelf->sh4_top__DOT__core__DOT__rp_v = 0U;
        }
    }
    __Vfunc_rnd_pack__113__rm = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm10;
    __Vfunc_rnd_pack__113__sticky = (0U != (0x1fffffffU 
                                            & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mag10)));
    __Vfunc_rnd_pack__113__guard = (1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mag10 
                                                  >> 0x1dU)));
    __Vfunc_rnd_pack__113__m24 = (0xffffffU & (IData)(
                                                      (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mag10 
                                                       >> 0x1eU)));
    __Vfunc_rnd_pack__113__ex = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ex10;
    __Vfunc_rnd_pack__113__s = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s10;
    __Vfunc_rnd_pack__113__up = (((~ (IData)(__Vfunc_rnd_pack__113__rm)) 
                                  & (IData)(__Vfunc_rnd_pack__113__guard)) 
                                 & ((IData)(__Vfunc_rnd_pack__113__sticky) 
                                    | __Vfunc_rnd_pack__113__m24));
    __Vfunc_rnd_pack__113__carry = (1U & ((__Vfunc_rnd_pack__113__m24 
                                           + (IData)(__Vfunc_rnd_pack__113__up)) 
                                          >> 0x18U));
    __Vfunc_rnd_pack__113__mr = (0xffffffU & (__Vfunc_rnd_pack__113__m24 
                                              + (IData)(__Vfunc_rnd_pack__113__up)));
    if (__Vfunc_rnd_pack__113__carry) {
        __Vfunc_rnd_pack__113__e6 = (0x3ffU & ((IData)(1U) 
                                               + (IData)(__Vfunc_rnd_pack__113__ex)));
        __Vfunc_rnd_pack__113__mr = 0x800000U;
    } else {
        __Vfunc_rnd_pack__113__e6 = (0x3ffU & (IData)(__Vfunc_rnd_pack__113__ex));
    }
    __Vfunc_rnd_pack__113__fl = 0U;
    __Vfunc_rnd_pack__113__res = 0U;
    if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__113__e6)))) {
        __Vfunc_rnd_pack__113__res = ((IData)(__Vfunc_rnd_pack__113__s) 
                                      << 0x1fU);
        __Vfunc_rnd_pack__113__fl = (3U | (IData)(__Vfunc_rnd_pack__113__fl));
    } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__113__e6)))) {
        __Vfunc_rnd_pack__113__res = ((IData)(__Vfunc_rnd_pack__113__rm)
                                       ? (0x7f7fffffU 
                                          | ((IData)(__Vfunc_rnd_pack__113__s) 
                                             << 0x1fU))
                                       : (0x7f800000U 
                                          | ((IData)(__Vfunc_rnd_pack__113__s) 
                                             << 0x1fU)));
        __Vfunc_rnd_pack__113__fl = (4U | (IData)(__Vfunc_rnd_pack__113__fl));
        __Vfunc_rnd_pack__113__fl = (1U | (IData)(__Vfunc_rnd_pack__113__fl));
    } else {
        __Vfunc_rnd_pack__113__res = (((IData)(__Vfunc_rnd_pack__113__s) 
                                       << 0x1fU) | 
                                      ((0x7f800000U 
                                        & ((IData)(__Vfunc_rnd_pack__113__e6) 
                                           << 0x17U)) 
                                       | (0x7fffffU 
                                          & __Vfunc_rnd_pack__113__mr)));
        __Vfunc_rnd_pack__113__fl = ((0x3eU & (IData)(__Vfunc_rnd_pack__113__fl)) 
                                     | ((IData)(__Vfunc_rnd_pack__113__guard) 
                                        | (IData)(__Vfunc_rnd_pack__113__sticky)));
    }
    __Vfunc_rnd_pack__113__Vfuncout = (((QData)((IData)(__Vfunc_rnd_pack__113__fl)) 
                                        << 0x20U) | (QData)((IData)(__Vfunc_rnd_pack__113__res)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rp 
        = __Vfunc_rnd_pack__113__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvcf 
        = (0x3fU & ((IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvn 
                             >> 0x20U)) | (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvm 
                                                   >> 0x20U))));
    if ((9U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvcf 
            = (0x3fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvn 
                                >> 0x20U)));
    }
    if (((8U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop)) 
         | (0x15U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvcf 
            = (0x3fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvm 
                                >> 0x20U)));
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres10 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres9;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__facc_n 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_fl) 
           | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__facc));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__z10 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__z9;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl10 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl9;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp10 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp9;
    vlSelf->sh4_top__DOT__core__DOT__fpu_busy = ((0U 
                                                  != (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st)) 
                                                 | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ldpend) 
                                                    | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0) 
                                                       | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__go_r) 
                                                          | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1)))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v10 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v9) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cur_ex 
        = (IData)((((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__eff_fl) 
                    >> 5U) | (0U != ((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__eff_fl) 
                                     & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__enable)))));
    vlSelf->sh4_top__DOT__core__DOT__fpu_ser = (1U 
                                                & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn)) 
                                                   | (0U 
                                                      != (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__enable))));
    vlSelf->sh4_top__DOT__core__DOT__fpscr_o = (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr) 
                                                 << 0x15U) 
                                                | (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__sz) 
                                                    << 0x14U) 
                                                   | (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__pr) 
                                                       << 0x13U) 
                                                      | (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn) 
                                                          << 0x12U) 
                                                         | (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cause) 
                                                             << 0xcU) 
                                                            | (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__enable) 
                                                                << 7U) 
                                                               | (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr) 
                                                                   << 2U) 
                                                                  | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rm))))))));
    vlSelf->sh4_top__DOT__core__DOT__rp_wait = vlSelf->__Vdly__sh4_top__DOT__core__DOT__rp_wait;
    vlSelf->sh4_top__DOT__core__DOT__e[0U] = vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[0U];
    vlSelf->sh4_top__DOT__core__DOT__e[1U] = vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[1U];
    vlSelf->sh4_top__DOT__core__DOT__e[2U] = vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[2U];
    vlSelf->sh4_top__DOT__core__DOT__e[3U] = vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[3U];
    vlSelf->sh4_top__DOT__core__DOT__e[4U] = vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[4U];
    vlSelf->sh4_top__DOT__core__DOT__e[5U] = vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[5U];
    vlSelf->sh4_top__DOT__core__DOT__e[6U] = vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[6U];
    vlSelf->sh4_top__DOT__core__DOT__e[7U] = vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[7U];
    vlSelf->sh4_top__DOT__core__DOT__e[8U] = vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[8U];
    vlSelf->sh4_top__DOT__core__DOT__e[9U] = vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[9U];
    vlSelf->sh4_top__DOT__core__DOT__e[0xaU] = vlSelf->__Vdly__sh4_top__DOT__core__DOT__e[0xaU];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres9 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres8;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__z9 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__z8;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl9 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl8;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp9 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp8;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v9 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v8) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__rh_r = (0U != (IData)(vlSelf->sh4_top__DOT__dc__DOT__st));
    sh4_top__DOT__core__DOT____VdfgTmp_h4e955a78__0 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__rr_e_v) 
           | (IData)(vlSelf->sh4_top__DOT__core__DOT__rr_i_v));
    vlSelf->trc_pc = ((vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                       << 0x15U) | (vlSelf->sh4_top__DOT__core__DOT__m[4U] 
                                    >> 0xbU));
    vlSelf->sh4_top__DOT__creg_rdata = ((7U == (0x3fU 
                                                & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                   >> 0x15U)))
                                         ? vlSelf->sh4_top__DOT__dc__DOT__ccr
                                         : ((0xeU == 
                                             (0x3fU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                 >> 0x15U)))
                                             ? vlSelf->sh4_top__DOT__dc__DOT__qacr0
                                             : ((0xfU 
                                                 == 
                                                 (0x3fU 
                                                  & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                     >> 0x15U)))
                                                 ? vlSelf->sh4_top__DOT__dc__DOT__qacr1
                                                 : 0U)));
    if ((0xff0000U != (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                     << 5U) | (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                               >> 0x1bU))))) {
        vlSelf->sh4_top__DOT__creg_rdata = 0U;
    }
    vlSelf->sh4_top__DOT__dc__DOT__st_hit = (vlSelf->sh4_top__DOT__dc__DOT__ccr 
                                             & ((7U 
                                                 != 
                                                 (7U 
                                                  & (vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                                     >> 0x10U))) 
                                                & ((5U 
                                                    != 
                                                    (7U 
                                                     & (vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                                        >> 0x10U))) 
                                                   & (IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_hit))));
    sh4_top__DOT__core__DOT__cr_w_m = ((0x800U & vlSelf->sh4_top__DOT__core__DOT__m[5U])
                                        ? (0xfffU & 
                                           ((vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                             << 1U) 
                                            | (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                               >> 0x1fU)))
                                        : 0U);
    vlSelf->sh4_top__DOT__core__DOT__m_fplong = ((vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                                  >> 0x16U) 
                                                 & (vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                                                    >> 0xbU));
    sh4_top__DOT__core__DOT__srw_m = (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                      & (vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                                         >> 0xbU));
    vlSelf->sh4_top__DOT__core__DOT__take = ((vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                              >> 0x1eU) 
                                             & (vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                                                >> 0xbU));
    sh4_top__DOT__core__DOT__m_f = vlSelf->sh4_top__DOT__core__DOT__sr_m;
    sh4_top__DOT__core__DOT__q_f = vlSelf->sh4_top__DOT__core__DOT__sr_q;
    if (((vlSelf->sh4_top__DOT__core__DOT__m[0U] >> 0xeU) 
         & (vlSelf->sh4_top__DOT__core__DOT__m[5U] 
            >> 0xbU))) {
        sh4_top__DOT__core__DOT__m_f = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                              >> 0xdU));
        sh4_top__DOT__core__DOT__q_f = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                              >> 0xcU));
    }
    sh4_top__DOT__core__DOT__t_f = vlSelf->sh4_top__DOT__core__DOT__sr_t;
    if (((vlSelf->sh4_top__DOT__core__DOT__m[0U] >> 0x10U) 
         & (vlSelf->sh4_top__DOT__core__DOT__m[5U] 
            >> 0xbU))) {
        sh4_top__DOT__core__DOT__t_f = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                              >> 0xfU));
    }
    sh4_top__DOT__core__DOT__ex_w0 = (((~ (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                           >> 0x1bU)) 
                                       & (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                          >> 0xdU)) 
                                      & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         >> 0x16U));
    sh4_top__DOT__core__DOT__ev = (((~ (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                        >> 0x1bU)) 
                                    & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                       >> 0x16U)) & 
                                   (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__e_kill)));
    vlSelf->sh4_top__DOT__core__DOT__opb2 = ((0U == 
                                              (3U & 
                                               (vlSelf->sh4_top__DOT__core__DOT__e[0U] 
                                                >> 6U)))
                                              ? ((vlSelf->sh4_top__DOT__core__DOT__e[2U] 
                                                  << 0x16U) 
                                                 | (vlSelf->sh4_top__DOT__core__DOT__e[1U] 
                                                    >> 0xaU))
                                              : ((1U 
                                                  == 
                                                  (3U 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__e[0U] 
                                                      >> 6U)))
                                                  ? (IData)(vlSelf->sh4_top__DOT__core__DOT__m_p0)
                                                  : 
                                                 ((2U 
                                                   == 
                                                   (3U 
                                                    & (vlSelf->sh4_top__DOT__core__DOT__e[0U] 
                                                       >> 6U)))
                                                   ? (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p0)
                                                   : (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p1))));
    sh4_top__DOT__core__DOT__cr_w_e = ((0x400000U & 
                                        vlSelf->sh4_top__DOT__core__DOT__e[0xaU])
                                        ? (0xfffU & 
                                           ((vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                             << 8U) 
                                            | (vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                               >> 0x18U)))
                                        : 0U);
    sh4_top__DOT__core__DOT__srw_e = ((vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                       >> 0xaU) & (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                   >> 0x16U));
    vlSelf->sh4_top__DOT__core__DOT__opa2 = ((0U == 
                                              (3U & 
                                               (vlSelf->sh4_top__DOT__core__DOT__e[0U] 
                                                >> 8U)))
                                              ? ((vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                  << 0x16U) 
                                                 | (vlSelf->sh4_top__DOT__core__DOT__e[2U] 
                                                    >> 0xaU))
                                              : ((1U 
                                                  == 
                                                  (3U 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__e[0U] 
                                                      >> 8U)))
                                                  ? (IData)(vlSelf->sh4_top__DOT__core__DOT__m_p0)
                                                  : 
                                                 ((2U 
                                                   == 
                                                   (3U 
                                                    & (vlSelf->sh4_top__DOT__core__DOT__e[0U] 
                                                       >> 8U)))
                                                   ? (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p0)
                                                   : (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p1))));
    sh4_top__DOT__core__DOT__opa = ((0U == (3U & (vlSelf->sh4_top__DOT__core__DOT__e[0U] 
                                                  >> 4U)))
                                     ? ((vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                         << 0x16U) 
                                        | (vlSelf->sh4_top__DOT__core__DOT__e[2U] 
                                           >> 0xaU))
                                     : ((1U == (3U 
                                                & (vlSelf->sh4_top__DOT__core__DOT__e[0U] 
                                                   >> 4U)))
                                         ? (IData)(vlSelf->sh4_top__DOT__core__DOT__m_p0)
                                         : ((2U == 
                                             (3U & 
                                              (vlSelf->sh4_top__DOT__core__DOT__e[0U] 
                                               >> 4U)))
                                             ? (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p0)
                                             : (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p1))));
    sh4_top__DOT__core__DOT__opb = ((0U == (3U & (vlSelf->sh4_top__DOT__core__DOT__e[0U] 
                                                  >> 2U)))
                                     ? ((vlSelf->sh4_top__DOT__core__DOT__e[2U] 
                                         << 0x16U) 
                                        | (vlSelf->sh4_top__DOT__core__DOT__e[1U] 
                                           >> 0xaU))
                                     : ((1U == (3U 
                                                & (vlSelf->sh4_top__DOT__core__DOT__e[0U] 
                                                   >> 2U)))
                                         ? (IData)(vlSelf->sh4_top__DOT__core__DOT__m_p0)
                                         : ((2U == 
                                             (3U & 
                                              (vlSelf->sh4_top__DOT__core__DOT__e[0U] 
                                               >> 2U)))
                                             ? (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p0)
                                             : (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p1))));
    vlSelf->sh4_top__DOT__dc__DOT__st = vlSelf->__Vdly__sh4_top__DOT__dc__DOT__st;
    sh4_top__DOT__core__DOT__int_rdata = ((0x4000000U 
                                           & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                           ? 0U : (
                                                   (0x2000000U 
                                                    & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                    ? 0U
                                                    : 
                                                   ((0x1000000U 
                                                     & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                     ? 
                                                    ((0x800000U 
                                                      & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                      ? 0U
                                                      : 
                                                     ((0x400000U 
                                                       & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                       ? 
                                                      ((0x200000U 
                                                        & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                        ? 0U
                                                        : vlSelf->sh4_top__DOT__core__DOT__reg_intevt)
                                                       : 
                                                      ((0x200000U 
                                                        & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                        ? vlSelf->sh4_top__DOT__core__DOT__reg_expevt
                                                        : vlSelf->sh4_top__DOT__core__DOT__reg_tra)))
                                                     : 
                                                    ((0x800000U 
                                                      & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                      ? 0U
                                                      : 
                                                     ((0x400000U 
                                                       & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                       ? 
                                                      ((0x200000U 
                                                        & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                                                        ? vlSelf->sh4_top__DOT__core__DOT__reg_tea
                                                        : 0U)
                                                       : 0U)))));
    sh4_top__DOT__core__DOT__raw_ld = ((0x10000000U 
                                        & vlSelf->sh4_top__DOT__core__DOT__m[0U])
                                        ? sh4_top__DOT__core__DOT__int_rdata
                                        : ((0x8000000U 
                                            & vlSelf->sh4_top__DOT__core__DOT__m[0U])
                                            ? vlSelf->sh4_top__DOT__creg_rdata
                                            : ((((- (IData)((IData)(vlSelf->sh4_top__DOT__dc__DOT__sel_ev))) 
                                                 & vlSelf->sh4_top__DOT__dc__DOT__ev_q) 
                                                | ((- (IData)((IData)(vlSelf->sh4_top__DOT__dc__DOT__sel_od))) 
                                                   & vlSelf->sh4_top__DOT__dc__DOT__od_q)) 
                                               | ((- (IData)((IData)(vlSelf->sh4_top__DOT__dc__DOT__sel_ub))) 
                                                  & ((IData)(vlSelf->sh4_top__DOT__dc__DOT____VdfgTmp_h3a196246__0)
                                                      ? 
                                                     vlSelf->sh4_top__DOT__dc__DOT__ub_d
                                                     [0U]
                                                      : 
                                                     vlSelf->sh4_top__DOT__dc__DOT__ub_d
                                                     [1U])))));
    sh4_top__DOT__core__DOT__ls_szb = ((0U == (3U & 
                                               (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                >> 0x16U)))
                                        ? 1U : ((1U 
                                                 == 
                                                 (3U 
                                                  & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                     >> 0x16U)))
                                                 ? 2U
                                                 : 4U));
    if ((0U == (3U & (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                      >> 0x18U)))) {
        vlSelf->sh4_top__DOT__core__DOT__unnamedblk3__DOT__b 
            = (0xffU & (sh4_top__DOT__core__DOT__raw_ld 
                        >> (0x18U & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                     >> 0x10U))));
        vlSelf->sh4_top__DOT__core__DOT__ld_val = (
                                                   (0x800000U 
                                                    & vlSelf->sh4_top__DOT__core__DOT__m[0U])
                                                    ? 
                                                   (((- (IData)(
                                                                (1U 
                                                                 & ((IData)(vlSelf->sh4_top__DOT__core__DOT__unnamedblk3__DOT__b) 
                                                                    >> 7U)))) 
                                                     << 8U) 
                                                    | (IData)(vlSelf->sh4_top__DOT__core__DOT__unnamedblk3__DOT__b))
                                                    : (IData)(vlSelf->sh4_top__DOT__core__DOT__unnamedblk3__DOT__b));
    } else if ((1U == (3U & (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                             >> 0x18U)))) {
        vlSelf->sh4_top__DOT__core__DOT__unnamedblk4__DOT__h 
            = (0xffffU & ((0x100000U & vlSelf->sh4_top__DOT__core__DOT__m[2U])
                           ? (sh4_top__DOT__core__DOT__raw_ld 
                              >> 0x10U) : sh4_top__DOT__core__DOT__raw_ld));
        if (vlSelf->big_endian) {
            vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__32__x 
                = vlSelf->sh4_top__DOT__core__DOT__unnamedblk4__DOT__h;
            vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__32__Vfuncout 
                = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__32__x) 
                               << 8U)) | (0xffU & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__32__x) 
                                                   >> 8U)));
            vlSelf->sh4_top__DOT__core__DOT__unnamedblk4__DOT__h 
                = vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__32__Vfuncout;
        }
        vlSelf->sh4_top__DOT__core__DOT__ld_val = (
                                                   (0x800000U 
                                                    & vlSelf->sh4_top__DOT__core__DOT__m[0U])
                                                    ? 
                                                   (((- (IData)(
                                                                (1U 
                                                                 & ((IData)(vlSelf->sh4_top__DOT__core__DOT__unnamedblk4__DOT__h) 
                                                                    >> 0xfU)))) 
                                                     << 0x10U) 
                                                    | (IData)(vlSelf->sh4_top__DOT__core__DOT__unnamedblk4__DOT__h))
                                                    : (IData)(vlSelf->sh4_top__DOT__core__DOT__unnamedblk4__DOT__h));
    } else {
        vlSelf->sh4_top__DOT__core__DOT__ld_val = ((IData)(vlSelf->big_endian)
                                                    ? 
                                                   ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__33__x 
                        = sh4_top__DOT__core__DOT__raw_ld;
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__33__Vfuncout 
                        = ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__33__x 
                            << 0x18U) | ((0xff0000U 
                                          & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__33__x 
                                             << 8U)) 
                                         | ((0xff00U 
                                             & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__33__x 
                                                >> 8U)) 
                                            | (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__33__x 
                                               >> 0x18U))));
                }(), vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__33__Vfuncout)
                                                    : sh4_top__DOT__core__DOT__raw_ld);
    }
    sh4_top__DOT__core__DOT__hz_fp = (1U & (((vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                              >> 0x16U) 
                                             & ((((IData)(vlSelf->sh4_top__DOT__core__DOT__fpu_busy) 
                                                  | ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                      >> 0x16U) 
                                                     & (vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                        >> 0x10U))) 
                                                 | (IData)(vlSelf->sh4_top__DOT__core__DOT__m_fplong)) 
                                                | (((vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                                     >> 0x15U) 
                                                    & (IData)(vlSelf->sh4_top__DOT__core__DOT__fpu_ser)) 
                                                   & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__pe_r))))) 
                                            | (([&]() {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__14__u[0U] 
                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                          >> 0x1fU));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__14__u[1U] 
                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                          >> 0x1fU));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__14__u[2U] 
                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                          >> 0x1fU));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__14__u[3U] 
                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                          >> 0x1fU));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__14__u[4U] 
                            = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                             << 1U) 
                                            | (vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                               >> 0x1fU)));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__14__Vfuncout 
                            = (IData)(((0U != (0x70000000U 
                                               & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__14__u[1U])) 
                                       | ((0x400U == 
                                           (0xf400U 
                                            & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__14__u[1U])) 
                                          | (0x800U 
                                             == (0xf800U 
                                                 & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__14__u[1U])))));
                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__14__Vfuncout)) 
                                               & ((((0U 
                                                     != (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st)) 
                                                    & ((5U 
                                                        == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop)) 
                                                       | (6U 
                                                          == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop)))) 
                                                   | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__go_r) 
                                                      & ((5U 
                                                          == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop)) 
                                                         | (6U 
                                                            == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop))))) 
                                                  | ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                      >> 0x16U) 
                                                     & (vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                        >> 0x11U))))));
    vlSelf->sh4_top__DOT__core__DOT__fpx_go = ((IData)(vlSelf->sh4_top__DOT__core__DOT__fpu_exc_v) 
                                               & ((0U 
                                                   == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt)) 
                                                  & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__take)) 
                                                     & (IData)(vlSelf->sh4_top__DOT__core__DOT__pe_r))));
    vlSelf->sh4_top__DOT__core__DOT__br_taken = ((3U 
                                                  == 
                                                  (0xfU 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                      >> 4U)))
                                                  ? (IData)(sh4_top__DOT__core__DOT__t_f)
                                                  : 
                                                 ((4U 
                                                   != 
                                                   (0xfU 
                                                    & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                       >> 4U))) 
                                                  || (1U 
                                                      & (~ (IData)(sh4_top__DOT__core__DOT__t_f)))));
    vlSelf->sh4_top__DOT__core__DOT__mp1_n = (0x2000000000ULL 
                                              | (((QData)((IData)(
                                                                  ((IData)(sh4_top__DOT__core__DOT__ev) 
                                                                   & (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                                      >> 6U)))) 
                                                  << 0x26U) 
                                                 | ((QData)((IData)(
                                                                    (0x1fU 
                                                                     & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                        >> 4U)))) 
                                                    << 0x20U)));
    vlSelf->sh4_top__DOT__core__DOT__fp_go = ((IData)(sh4_top__DOT__core__DOT__ev) 
                                              & (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                                 >> 0x15U));
    vlSelf->sh4_top__DOT__core__DOT__ls_sd = ((vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                               >> 0x1fU)
                                               ? vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
                                              [0U] : vlSelf->sh4_top__DOT__core__DOT__opb2);
    vlSelf->sh4_top__DOT__dr_addr = (vlSelf->sh4_top__DOT__core__DOT__opa2 
                                     + ((0U == (3U 
                                                & vlSelf->sh4_top__DOT__core__DOT__e[0U]))
                                         ? ((vlSelf->sh4_top__DOT__core__DOT__e[1U] 
                                             << 0x16U) 
                                            | (vlSelf->sh4_top__DOT__core__DOT__e[0U] 
                                               >> 0xaU))
                                         : ((1U == 
                                             (3U & 
                                              vlSelf->sh4_top__DOT__core__DOT__e[0U]))
                                             ? (IData)(vlSelf->sh4_top__DOT__core__DOT__m_p0)
                                             : ((2U 
                                                 == 
                                                 (3U 
                                                  & vlSelf->sh4_top__DOT__core__DOT__e[0U]))
                                                 ? (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p0)
                                                 : (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p1)))));
    sh4_top__DOT__core__DOT__mt__DOT__eq = (sh4_top__DOT__core__DOT__opa 
                                            == sh4_top__DOT__core__DOT__opb);
    sh4_top__DOT__core__DOT__mt__DOT__lt_u = (sh4_top__DOT__core__DOT__opa 
                                              < sh4_top__DOT__core__DOT__opb);
    sh4_top__DOT__core__DOT__mt__DOT__lt_s = VL_LTS_III(32, sh4_top__DOT__core__DOT__opa, sh4_top__DOT__core__DOT__opb);
    sh4_top__DOT__core__DOT__mt__DOT__byt = ((((sh4_top__DOT__core__DOT__opa 
                                                >> 0x18U) 
                                               == (sh4_top__DOT__core__DOT__opb 
                                                   >> 0x18U)) 
                                              << 3U) 
                                             | ((((0xffU 
                                                   & (sh4_top__DOT__core__DOT__opa 
                                                      >> 0x10U)) 
                                                  == 
                                                  (0xffU 
                                                   & (sh4_top__DOT__core__DOT__opb 
                                                      >> 0x10U))) 
                                                 << 2U) 
                                                | ((((0xffU 
                                                      & (sh4_top__DOT__core__DOT__opa 
                                                         >> 8U)) 
                                                     == 
                                                     (0xffU 
                                                      & (sh4_top__DOT__core__DOT__opb 
                                                         >> 8U))) 
                                                    << 1U) 
                                                   | ((0xffU 
                                                       & sh4_top__DOT__core__DOT__opa) 
                                                      == 
                                                      (0xffU 
                                                       & sh4_top__DOT__core__DOT__opb)))));
    vlSelf->sh4_top__DOT__core__DOT__mt_t = ((1U & 
                                              (~ (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                  >> 3U))) 
                                             && ((1U 
                                                  & (~ 
                                                     (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                      >> 2U))) 
                                                 && (1U 
                                                     & ((2U 
                                                         & vlSelf->sh4_top__DOT__core__DOT__e[9U])
                                                         ? 
                                                        ((1U 
                                                          & (~ 
                                                             vlSelf->sh4_top__DOT__core__DOT__e[9U])) 
                                                         && ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                              >> 0x1fU)
                                                              ? 
                                                             ((1U 
                                                               & (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                                  >> 0x1eU)) 
                                                              || (0U 
                                                                  == 
                                                                  (sh4_top__DOT__core__DOT__opa 
                                                                   & sh4_top__DOT__core__DOT__opb)))
                                                              : 
                                                             ((0x40000000U 
                                                               & vlSelf->sh4_top__DOT__core__DOT__e[8U])
                                                               ? 
                                                              (0U 
                                                               != (IData)(sh4_top__DOT__core__DOT__mt__DOT__byt))
                                                               : 
                                                              ((~ 
                                                                (sh4_top__DOT__core__DOT__opa 
                                                                 >> 0x1fU)) 
                                                               & (0U 
                                                                  != sh4_top__DOT__core__DOT__opa)))))
                                                         : 
                                                        ((1U 
                                                          & vlSelf->sh4_top__DOT__core__DOT__e[9U])
                                                          ? 
                                                         ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                           >> 0x1fU)
                                                           ? 
                                                          ((0x40000000U 
                                                            & vlSelf->sh4_top__DOT__core__DOT__e[8U])
                                                            ? 
                                                           (~ 
                                                            (sh4_top__DOT__core__DOT__opa 
                                                             >> 0x1fU))
                                                            : 
                                                           ((~ (IData)(sh4_top__DOT__core__DOT__mt__DOT__lt_s)) 
                                                            & (~ (IData)(sh4_top__DOT__core__DOT__mt__DOT__eq))))
                                                           : 
                                                          ((0x40000000U 
                                                            & vlSelf->sh4_top__DOT__core__DOT__e[8U])
                                                            ? 
                                                           ((~ (IData)(sh4_top__DOT__core__DOT__mt__DOT__lt_u)) 
                                                            & (~ (IData)(sh4_top__DOT__core__DOT__mt__DOT__eq)))
                                                            : 
                                                           (~ (IData)(sh4_top__DOT__core__DOT__mt__DOT__lt_s))))
                                                          : 
                                                         ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                           >> 0x1fU) 
                                                          && (1U 
                                                              & ((0x40000000U 
                                                                  & vlSelf->sh4_top__DOT__core__DOT__e[8U])
                                                                  ? 
                                                                 (~ (IData)(sh4_top__DOT__core__DOT__mt__DOT__lt_u))
                                                                  : (IData)(sh4_top__DOT__core__DOT__mt__DOT__eq)))))))));
    sh4_top__DOT__core__DOT__alu__DOT__neg = (sh4_top__DOT__core__DOT__opb 
                                              >> 0x1fU);
    sh4_top__DOT__core__DOT__alu__DOT__fill = (((0x27U 
                                                 == 
                                                 (0x3fU 
                                                  & ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                      << 2U) 
                                                     | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                        >> 0x1eU)))) 
                                                & (IData)(sh4_top__DOT__core__DOT__alu__DOT__neg)) 
                                               & (sh4_top__DOT__core__DOT__opa 
                                                  >> 0x1fU));
    sh4_top__DOT__core__DOT__alu__DOT__rin = sh4_top__DOT__core__DOT__opa;
    sh4_top__DOT__core__DOT__alu__DOT__amtx = (0x1fU 
                                               & ((IData)(sh4_top__DOT__core__DOT__alu__DOT__neg)
                                                   ? 
                                                  (~ sh4_top__DOT__core__DOT__opb)
                                                   : sh4_top__DOT__core__DOT__opb));
    sh4_top__DOT__core__DOT__alu__DOT__sx1 = (0x1ffffffffULL 
                                              & VL_SHIFTRS_QQI(33,33,5, 
                                                               (((QData)((IData)(sh4_top__DOT__core__DOT__alu__DOT__fill)) 
                                                                 << 0x20U) 
                                                                | (QData)((IData)(sh4_top__DOT__core__DOT__alu__DOT__rin))), (IData)(sh4_top__DOT__core__DOT__alu__DOT__amtx)));
    sh4_top__DOT__core__DOT__alu__DOT__sx = (0x1ffffffffULL 
                                             & ((IData)(sh4_top__DOT__core__DOT__alu__DOT__neg)
                                                 ? 
                                                VL_SHIFTRS_QQI(33,33,32, sh4_top__DOT__core__DOT__alu__DOT__sx1, 1U)
                                                 : sh4_top__DOT__core__DOT__alu__DOT__sx1));
    sh4_top__DOT__core__DOT__alu__DOT__rout = (IData)(sh4_top__DOT__core__DOT__alu__DOT__sx);
    sh4_top__DOT__core__DOT__alu__DOT__sh_res = ((IData)(sh4_top__DOT__core__DOT__alu__DOT__neg)
                                                  ? sh4_top__DOT__core__DOT__alu__DOT__rout
                                                  : 
                                                 ([&]() {
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                    = sh4_top__DOT__core__DOT__alu__DOT__rout;
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout 
                    = ((0xfffffff8U & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout) 
                       | ((4U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                 >> 0x1bU)) | ((2U 
                                                & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                                   >> 0x1dU)) 
                                               | (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                                  >> 0x1fU))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout 
                    = ((0xffffffc7U & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout) 
                       | ((0x20U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                    >> 0x15U)) | ((0x10U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                                      >> 0x17U)) 
                                                  | (8U 
                                                     & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                                        >> 0x19U)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout 
                    = ((0xfffffe3fU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout) 
                       | ((0x100U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                     >> 0xfU)) | ((0x80U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                                      >> 0x11U)) 
                                                  | (0x40U 
                                                     & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                                        >> 0x13U)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout 
                    = ((0xfffff1ffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout) 
                       | ((0x800U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                     >> 9U)) | ((0x400U 
                                                 & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                                    >> 0xbU)) 
                                                | (0x200U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                                      >> 0xdU)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout 
                    = ((0xffff8fffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout) 
                       | ((0x4000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                      >> 3U)) | ((0x2000U 
                                                  & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                                     >> 5U)) 
                                                 | (0x1000U 
                                                    & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                                       >> 7U)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout 
                    = ((0xfffc7fffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout) 
                       | ((0x20000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                       << 3U)) | ((0x10000U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                                      << 1U)) 
                                                  | (0x8000U 
                                                     & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                                        >> 1U)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout 
                    = ((0xffe3ffffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout) 
                       | ((0x100000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                        << 9U)) | (
                                                   (0x80000U 
                                                    & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                                       << 7U)) 
                                                   | (0x40000U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                                         << 5U)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout 
                    = ((0xff1fffffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout) 
                       | ((0x800000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                        << 0xfU)) | 
                          ((0x400000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                         << 0xdU)) 
                           | (0x200000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                           << 0xbU)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout 
                    = ((0xf8ffffffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout) 
                       | ((0x4000000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                         << 0x15U)) 
                          | ((0x2000000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                            << 0x13U)) 
                             | (0x1000000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                              << 0x11U)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout 
                    = ((0xc7ffffffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout) 
                       | ((0x20000000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                          << 0x1bU)) 
                          | ((0x10000000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                             << 0x19U)) 
                             | (0x8000000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                              << 0x17U)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout 
                    = ((0x3fffffffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout) 
                       | ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                           << 0x1fU) | (0x40000000U 
                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__x 
                                           << 0x1dU))));
            }(), vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__40__Vfuncout));
    sh4_top__DOT__core__DOT__alu__DOT__div_sub = ((IData)(sh4_top__DOT__core__DOT__q_f) 
                                                  == (IData)(sh4_top__DOT__core__DOT__m_f));
    sh4_top__DOT__core__DOT__alu__DOT__bx = ((0x200000U 
                                              & vlSelf->sh4_top__DOT__core__DOT__e[3U])
                                              ? 0xffffffffU
                                              : ((1U 
                                                  & ((vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                      >> 0x17U) 
                                                     | ((vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                         >> 0x14U) 
                                                        & (IData)(sh4_top__DOT__core__DOT__alu__DOT__div_sub))))
                                                  ? 
                                                 (~ sh4_top__DOT__core__DOT__opb)
                                                  : sh4_top__DOT__core__DOT__opb));
    sh4_top__DOT__core__DOT__alu__DOT__cin = ((0U != 
                                               (3U 
                                                & (vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                   >> 0x12U))) 
                                              && ((1U 
                                                   == 
                                                   (3U 
                                                    & (vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                       >> 0x12U))) 
                                                  || (1U 
                                                      & ((2U 
                                                          == 
                                                          (3U 
                                                           & (vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                              >> 0x12U)))
                                                          ? (IData)(sh4_top__DOT__core__DOT__t_f)
                                                          : 
                                                         (~ (IData)(sh4_top__DOT__core__DOT__t_f))))));
    if ((0x100000U & vlSelf->sh4_top__DOT__core__DOT__e[3U])) {
        sh4_top__DOT__core__DOT__alu__DOT__ax = ((sh4_top__DOT__core__DOT__opa 
                                                  << 1U) 
                                                 | (IData)(sh4_top__DOT__core__DOT__t_f));
        sh4_top__DOT__core__DOT__alu__DOT__cin = sh4_top__DOT__core__DOT__alu__DOT__div_sub;
    } else {
        sh4_top__DOT__core__DOT__alu__DOT__ax = ((0x400000U 
                                                  & vlSelf->sh4_top__DOT__core__DOT__e[3U])
                                                  ? 0U
                                                  : sh4_top__DOT__core__DOT__opa);
    }
    sh4_top__DOT__core__DOT__alu__DOT__sum = (0x1ffffffffULL 
                                              & (((QData)((IData)(sh4_top__DOT__core__DOT__alu__DOT__ax)) 
                                                  + (QData)((IData)(sh4_top__DOT__core__DOT__alu__DOT__bx))) 
                                                 + (QData)((IData)(sh4_top__DOT__core__DOT__alu__DOT__cin))));
    sh4_top__DOT__core__DOT__alu__DOT__ovf = (((sh4_top__DOT__core__DOT__alu__DOT__ax 
                                                >> 0x1fU) 
                                               == (sh4_top__DOT__core__DOT__alu__DOT__bx 
                                                   >> 0x1fU)) 
                                              & ((1U 
                                                  & (IData)(
                                                            (sh4_top__DOT__core__DOT__alu__DOT__sum 
                                                             >> 0x1fU))) 
                                                 != 
                                                 (sh4_top__DOT__core__DOT__alu__DOT__ax 
                                                  >> 0x1fU)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres8 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres7;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__z8 
        = (0ULL == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sum7);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl8 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl7;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp8 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp7;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v8 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v7) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__dc__DOT__dw_be_ev = (0xfU 
                                               & (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                  >> 0xeU));
    vlSelf->sh4_top__DOT__dc__DOT__dw_be_od = (0xfU 
                                               & (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                  >> 0xeU));
    vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                << 0xdU) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                  >> 0x13U));
    vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                << 0xdU) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                  >> 0x13U));
    vlSelf->sh4_top__DOT__dc__DOT__dw_wa = (0x7ffU 
                                            & ((vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                                << 0xaU) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                  >> 0x16U)));
    vlSelf->sh4_top__DOT__grant_i = ((~ (IData)(vlSelf->sh4_top__DOT__rd_busy)) 
                                     & ((2U != (IData)(vlSelf->sh4_top__DOT__dc__DOT__st)) 
                                        & (1U == (IData)(vlSelf->sh4_top__DOT__ic__DOT__st))));
    vlSelf->sh4_top__DOT__grant_d = ((~ (IData)(vlSelf->sh4_top__DOT__rd_busy)) 
                                     & (2U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__st)));
    vlSelf->sh4_top__DOT__core__DOT__k0 = (((vlSelf->sh4_top__DOT__core__DOT__ib0[8U] 
                                             >> 1U) 
                                            & (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                               >> 0x17U)) 
                                           & ((1U != (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt)) 
                                              & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v))));
    vlSelf->sh4_top__DOT__core__DOT__tgt_f = ((1U == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt))
                                               ? ((2U 
                                                   == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_kind))
                                                   ? 0xa0000000U
                                                   : 
                                                  (vlSelf->sh4_top__DOT__core__DOT__vbr 
                                                   + vlSelf->sh4_top__DOT__core__DOT__x_offv))
                                               : ((IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v)
                                                   ? vlSelf->sh4_top__DOT__core__DOT__rp_pc
                                                   : 
                                                  ((IData)(vlSelf->sh4_top__DOT__core__DOT__rr_e_v)
                                                    ? vlSelf->sh4_top__DOT__core__DOT__rr_e_tgt
                                                    : 
                                                   ((IData)(vlSelf->sh4_top__DOT__core__DOT__rr_i_v)
                                                     ? vlSelf->sh4_top__DOT__core__DOT__rr_i_tgt
                                                     : 
                                                    (((IData)(vlSelf->sh4_top__DOT__core__DOT__rp_wait) 
                                                      & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rh_r)))
                                                      ? vlSelf->sh4_top__DOT__core__DOT__rp_pc
                                                      : 0U)))));
    vlSelf->sh4_top__DOT__core__DOT__fe_redir = 1U;
    if ((1U != (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt))) {
        if ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v)))) {
            if ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rr_e_v)))) {
                if ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rr_i_v)))) {
                    if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__rp_wait) 
                                  & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rh_r)))))) {
                        vlSelf->sh4_top__DOT__core__DOT__fe_redir = 0U;
                    }
                }
            }
        }
    }
    sh4_top__DOT__core__DOT____VdfgTmp_hceb10569__0 
        = (1U & ((~ (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                     >> 0x1eU)) & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v))));
    sh4_top__DOT__core__DOT__rr_any = ((IData)(sh4_top__DOT__core__DOT____VdfgTmp_h4e955a78__0) 
                                       | (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v));
    if (((3U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__st)) 
         & (IData)(vlSelf->sh4_top__DOT__dc__DOT__kind_fill))) {
        vlSelf->sh4_top__DOT__dc__DOT__dw_be_ev = 0xfU;
        vlSelf->sh4_top__DOT__dc__DOT__dw_be_od = 0xfU;
        vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev = (IData)(vlSelf->rd_data);
        vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od = (IData)(
                                                          (vlSelf->rd_data 
                                                           >> 0x20U));
        vlSelf->sh4_top__DOT__dc__DOT__dw_wa = (((IData)(vlSelf->sh4_top__DOT__dc__DOT__fill_idx) 
                                                 << 2U) 
                                                | (IData)(vlSelf->sh4_top__DOT__dc__DOT__beat));
    }
    vlSelf->sh4_top__DOT__core__DOT__ld_w = ((IData)(vlSelf->big_endian)
                                              ? ([&]() {
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__34__x 
                    = sh4_top__DOT__core__DOT__raw_ld;
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__34__Vfuncout 
                    = ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__34__x 
                        << 0x18U) | ((0xff0000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__34__x 
                                                   << 8U)) 
                                     | ((0xff00U & 
                                         (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__34__x 
                                          >> 8U)) | 
                                        (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__34__x 
                                         >> 0x18U))));
            }(), vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__34__Vfuncout)
                                              : sh4_top__DOT__core__DOT__raw_ld);
    vlSelf->sh4_top__DOT__core__DOT__br_redir = ((IData)(sh4_top__DOT__core__DOT__ev) 
                                                 & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                     >> 9U) 
                                                    & ((0xbU 
                                                        != 
                                                        (0xfU 
                                                         & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                            >> 4U))) 
                                                       & ((5U 
                                                           == 
                                                           (0xfU 
                                                            & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                               >> 4U))) 
                                                          | ((6U 
                                                              == 
                                                              (0xfU 
                                                               & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                                  >> 4U))) 
                                                             | ((7U 
                                                                 == 
                                                                 (0xfU 
                                                                  & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                                     >> 4U))) 
                                                                | ((8U 
                                                                    == 
                                                                    (0xfU 
                                                                     & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                                        >> 4U))) 
                                                                   | ((9U 
                                                                       == 
                                                                       (0xfU 
                                                                        & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                                           >> 4U))) 
                                                                      | ((0xaU 
                                                                          == 
                                                                          (0xfU 
                                                                           & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                                              >> 4U))) 
                                                                         | (((3U 
                                                                              == 
                                                                              (0xfU 
                                                                               & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                                                >> 4U))) 
                                                                             | (4U 
                                                                                == 
                                                                                (0xfU 
                                                                                & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                                                >> 4U)))) 
                                                                            & ((IData)(vlSelf->sh4_top__DOT__core__DOT__br_taken) 
                                                                               != 
                                                                               (1U 
                                                                                & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 0xeU)))))))))))));
    vlSelf->sh4_top__DOT__core__DOT__ls_core_sel = 
        ((0xff0000U == (vlSelf->sh4_top__DOT__dr_addr 
                        >> 8U)) & ((3U == (0x3fU & 
                                           (vlSelf->sh4_top__DOT__dr_addr 
                                            >> 2U))) 
                                   | ((8U == (0x3fU 
                                              & (vlSelf->sh4_top__DOT__dr_addr 
                                                 >> 2U))) 
                                      | ((9U == (0x3fU 
                                                 & (vlSelf->sh4_top__DOT__dr_addr 
                                                    >> 2U))) 
                                         | (0xaU == 
                                            (0x3fU 
                                             & (vlSelf->sh4_top__DOT__dr_addr 
                                                >> 2U)))))));
    vlSelf->sh4_top__DOT__core__DOT__ls_aerr = (((IData)(sh4_top__DOT__core__DOT__ev) 
                                                 & ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__20__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__20__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__20__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__20__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__20__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__20__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__20__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__20__Vfuncout))) 
                                                & (((IData)(
                                                            (0U 
                                                             != 
                                                             (0x3000000U 
                                                              & vlSelf->sh4_top__DOT__core__DOT__e[7U]))) 
                                                    & ((IData)(
                                                               ((0x400000U 
                                                                 == 
                                                                 (0xc00000U 
                                                                  & vlSelf->sh4_top__DOT__core__DOT__e[7U])) 
                                                                & vlSelf->sh4_top__DOT__dr_addr)) 
                                                       | (IData)(
                                                                 ((0x800000U 
                                                                   == 
                                                                   (0xc00000U 
                                                                    & vlSelf->sh4_top__DOT__core__DOT__e[7U])) 
                                                                  & (0U 
                                                                     != 
                                                                     (3U 
                                                                      & vlSelf->sh4_top__DOT__dr_addr)))))) 
                                                   | ((((IData)(
                                                                (0U 
                                                                 != 
                                                                 (0x3000000U 
                                                                  & vlSelf->sh4_top__DOT__core__DOT__e[7U]))) 
                                                        | (1U 
                                                           == 
                                                           (7U 
                                                            & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                               >> 0xfU)))) 
                                                       | (2U 
                                                          == 
                                                          (7U 
                                                           & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                              >> 0xfU)))) 
                                                      & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_md)) 
                                                         & ((vlSelf->sh4_top__DOT__dr_addr 
                                                             >> 0x1fU) 
                                                            & (0x38U 
                                                               != 
                                                               (vlSelf->sh4_top__DOT__dr_addr 
                                                                >> 0x1aU)))))));
    if ((0U == (3U & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                      >> 0x16U)))) {
        vlSelf->sh4_top__DOT__core__DOT__st_data_l 
            = ((vlSelf->sh4_top__DOT__core__DOT__ls_sd 
                << 0x18U) | ((0xff0000U & (vlSelf->sh4_top__DOT__core__DOT__ls_sd 
                                           << 0x10U)) 
                             | ((0xff00U & (vlSelf->sh4_top__DOT__core__DOT__ls_sd 
                                            << 8U)) 
                                | (0xffU & vlSelf->sh4_top__DOT__core__DOT__ls_sd))));
        vlSelf->sh4_top__DOT__core__DOT__st_be_l = 
            (0xfU & ((IData)(1U) << (3U & vlSelf->sh4_top__DOT__dr_addr)));
    } else if ((1U == (3U & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                             >> 0x16U)))) {
        vlSelf->sh4_top__DOT__core__DOT__st_data_l 
            = ((IData)(vlSelf->big_endian) ? VL_REPLICATE_III(16, 
                                                              ([&]() {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__21__x 
                            = (0xffffU & vlSelf->sh4_top__DOT__core__DOT__ls_sd);
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__21__Vfuncout 
                            = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__21__x) 
                                           << 8U)) 
                               | (0xffU & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__21__x) 
                                           >> 8U)));
                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__21__Vfuncout)), 2U)
                : ((vlSelf->sh4_top__DOT__core__DOT__ls_sd 
                    << 0x10U) | (0xffffU & vlSelf->sh4_top__DOT__core__DOT__ls_sd)));
        vlSelf->sh4_top__DOT__core__DOT__st_be_l = 
            ((2U & vlSelf->sh4_top__DOT__dr_addr) ? 0xcU
              : 3U);
    } else {
        vlSelf->sh4_top__DOT__core__DOT__st_data_l 
            = ((IData)(vlSelf->big_endian) ? ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__22__x 
                        = vlSelf->sh4_top__DOT__core__DOT__ls_sd;
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__22__Vfuncout 
                        = ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__22__x 
                            << 0x18U) | ((0xff0000U 
                                          & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__22__x 
                                             << 8U)) 
                                         | ((0xff00U 
                                             & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__22__x 
                                                >> 8U)) 
                                            | (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__22__x 
                                               >> 0x18U))));
                }(), vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__22__Vfuncout)
                : vlSelf->sh4_top__DOT__core__DOT__ls_sd);
        vlSelf->sh4_top__DOT__core__DOT__st_be_l = 0xfU;
    }
    sh4_top__DOT__core__DOT__alu__DOT__sel_sum = ((
                                                   ((((((((1U 
                                                           == 
                                                           (0x3fU 
                                                            & ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                                << 2U) 
                                                               | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                                  >> 0x1eU)))) 
                                                          | (2U 
                                                             == 
                                                             (0x3fU 
                                                              & ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                                  << 2U) 
                                                                 | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                                    >> 0x1eU))))) 
                                                         | (3U 
                                                            == 
                                                            (0x3fU 
                                                             & ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                                 << 2U) 
                                                                | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                                   >> 0x1eU))))) 
                                                        | (4U 
                                                           == 
                                                           (0x3fU 
                                                            & ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                                << 2U) 
                                                               | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                                  >> 0x1eU))))) 
                                                       | (5U 
                                                          == 
                                                          (0x3fU 
                                                           & ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                               << 2U) 
                                                              | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                                 >> 0x1eU))))) 
                                                      | (6U 
                                                         == 
                                                         (0x3fU 
                                                          & ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                              << 2U) 
                                                             | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                                >> 0x1eU))))) 
                                                     | (7U 
                                                        == 
                                                        (0x3fU 
                                                         & ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                             << 2U) 
                                                            | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                               >> 0x1eU))))) 
                                                    | (8U 
                                                       == 
                                                       (0x3fU 
                                                        & ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                            << 2U) 
                                                           | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                              >> 0x1eU))))) 
                                                   | (0x18U 
                                                      == 
                                                      (0x3fU 
                                                       & ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                           << 2U) 
                                                          | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                             >> 0x1eU))))) 
                                                  | (0x17U 
                                                     == 
                                                     (0x3fU 
                                                      & ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                          << 2U) 
                                                         | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                            >> 0x1eU)))));
    sh4_top__DOT__core__DOT__alu__DOT__sel_shd = ((0x27U 
                                                   == 
                                                   (0x3fU 
                                                    & ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                        << 2U) 
                                                       | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                          >> 0x1eU)))) 
                                                  | (0x28U 
                                                     == 
                                                     (0x3fU 
                                                      & ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                          << 2U) 
                                                         | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                                            >> 0x1eU)))));
    sh4_top__DOT__core__DOT__alu__DOT__st_ = sh4_top__DOT__core__DOT__t_f;
    sh4_top__DOT__core__DOT__alu__DOT__sm_ = sh4_top__DOT__core__DOT__m_f;
    sh4_top__DOT__core__DOT__alu__DOT__sq_ = sh4_top__DOT__core__DOT__q_f;
    if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                  >> 3U)))) {
        if ((4U & vlSelf->sh4_top__DOT__core__DOT__e[9U])) {
            if ((2U & vlSelf->sh4_top__DOT__core__DOT__e[9U])) {
                if ((1U & (~ vlSelf->sh4_top__DOT__core__DOT__e[9U]))) {
                    if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                  >> 0x1fU)))) {
                        if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU)))) {
                            sh4_top__DOT__core__DOT__alu__DOT__st_ 
                                = (0U == (IData)(sh4_top__DOT__core__DOT__alu__DOT__sum));
                        }
                    }
                }
            } else if ((1U & vlSelf->sh4_top__DOT__core__DOT__e[9U])) {
                if ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                     >> 0x1fU)) {
                    if ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])) {
                        sh4_top__DOT__core__DOT__alu__DOT__sq_ 
                            = (1U & (((sh4_top__DOT__core__DOT__opa 
                                       >> 0x1fU) == (IData)(sh4_top__DOT__core__DOT__m_f))
                                      ? ((IData)(sh4_top__DOT__core__DOT__alu__DOT__div_sub)
                                          ? (~ (IData)(
                                                       (sh4_top__DOT__core__DOT__alu__DOT__sum 
                                                        >> 0x20U)))
                                          : (IData)(
                                                    (sh4_top__DOT__core__DOT__alu__DOT__sum 
                                                     >> 0x20U)))
                                      : ((IData)(sh4_top__DOT__core__DOT__alu__DOT__div_sub)
                                          ? (IData)(
                                                    (sh4_top__DOT__core__DOT__alu__DOT__sum 
                                                     >> 0x20U))
                                          : (~ (IData)(
                                                       (sh4_top__DOT__core__DOT__alu__DOT__sum 
                                                        >> 0x20U))))));
                        sh4_top__DOT__core__DOT__alu__DOT__st_ 
                            = ((IData)(sh4_top__DOT__core__DOT__alu__DOT__sq_) 
                               == (IData)(sh4_top__DOT__core__DOT__m_f));
                    }
                }
            }
        } else if ((2U & vlSelf->sh4_top__DOT__core__DOT__e[9U])) {
            if ((1U & (~ vlSelf->sh4_top__DOT__core__DOT__e[9U]))) {
                if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                              >> 0x1fU)))) {
                    if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                  >> 0x1eU)))) {
                        sh4_top__DOT__core__DOT__alu__DOT__st_ 
                            = (1U & (~ (IData)((sh4_top__DOT__core__DOT__alu__DOT__sum 
                                                >> 0x20U))));
                    }
                }
            }
        } else if ((1U & vlSelf->sh4_top__DOT__core__DOT__e[9U])) {
            if ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                 >> 0x1fU)) {
                if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                              >> 0x1eU)))) {
                    sh4_top__DOT__core__DOT__alu__DOT__st_ 
                        = sh4_top__DOT__core__DOT__alu__DOT__ovf;
                }
            } else if ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])) {
                sh4_top__DOT__core__DOT__alu__DOT__st_ 
                    = (1U & (~ (IData)((sh4_top__DOT__core__DOT__alu__DOT__sum 
                                        >> 0x20U))));
            }
        } else if ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                    >> 0x1fU)) {
            sh4_top__DOT__core__DOT__alu__DOT__st_ 
                = (1U & ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])
                          ? (IData)(sh4_top__DOT__core__DOT__alu__DOT__ovf)
                          : (IData)((sh4_top__DOT__core__DOT__alu__DOT__sum 
                                     >> 0x20U))));
        }
    }
    sh4_top__DOT__core__DOT__alu__DOT__fres = 0U;
    sh4_top__DOT__core__DOT__alu__DOT__ft = sh4_top__DOT__core__DOT__t_f;
    sh4_top__DOT__core__DOT__alu__DOT__fm = sh4_top__DOT__core__DOT__m_f;
    sh4_top__DOT__core__DOT__alu__DOT__fq = sh4_top__DOT__core__DOT__q_f;
    if ((8U & vlSelf->sh4_top__DOT__core__DOT__e[9U])) {
        if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                      >> 2U)))) {
            if ((2U & vlSelf->sh4_top__DOT__core__DOT__e[9U])) {
                if ((1U & (~ vlSelf->sh4_top__DOT__core__DOT__e[9U]))) {
                    if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                  >> 0x1fU)))) {
                        if ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])) {
                            sh4_top__DOT__core__DOT__alu__DOT__fres 
                                = ((sh4_top__DOT__core__DOT__opb 
                                    >> 0x1fU) ? sh4_top__DOT__core__DOT__opa
                                    : ([&]() {
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                            = sh4_top__DOT__core__DOT__opa;
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout 
                                            = ((0xfffffff8U 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout) 
                                               | ((4U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                      >> 0x1bU)) 
                                                  | ((2U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                         >> 0x1dU)) 
                                                     | (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                        >> 0x1fU))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout 
                                            = ((0xffffffc7U 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout) 
                                               | ((0x20U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                      >> 0x15U)) 
                                                  | ((0x10U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                         >> 0x17U)) 
                                                     | (8U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                           >> 0x19U)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout 
                                            = ((0xfffffe3fU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout) 
                                               | ((0x100U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                      >> 0xfU)) 
                                                  | ((0x80U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                         >> 0x11U)) 
                                                     | (0x40U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                           >> 0x13U)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout 
                                            = ((0xfffff1ffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout) 
                                               | ((0x800U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                      >> 9U)) 
                                                  | ((0x400U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                         >> 0xbU)) 
                                                     | (0x200U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                           >> 0xdU)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout 
                                            = ((0xffff8fffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout) 
                                               | ((0x4000U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                      >> 3U)) 
                                                  | ((0x2000U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                         >> 5U)) 
                                                     | (0x1000U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                           >> 7U)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout 
                                            = ((0xfffc7fffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout) 
                                               | ((0x20000U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                      << 3U)) 
                                                  | ((0x10000U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                         << 1U)) 
                                                     | (0x8000U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                           >> 1U)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout 
                                            = ((0xffe3ffffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout) 
                                               | ((0x100000U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                      << 9U)) 
                                                  | ((0x80000U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                         << 7U)) 
                                                     | (0x40000U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                           << 5U)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout 
                                            = ((0xff1fffffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout) 
                                               | ((0x800000U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                      << 0xfU)) 
                                                  | ((0x400000U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                         << 0xdU)) 
                                                     | (0x200000U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                           << 0xbU)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout 
                                            = ((0xf8ffffffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout) 
                                               | ((0x4000000U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                      << 0x15U)) 
                                                  | ((0x2000000U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                         << 0x13U)) 
                                                     | (0x1000000U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                           << 0x11U)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout 
                                            = ((0xc7ffffffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout) 
                                               | ((0x20000000U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                      << 0x1bU)) 
                                                  | ((0x10000000U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                         << 0x19U)) 
                                                     | (0x8000000U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                           << 0x17U)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout 
                                            = ((0x3fffffffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout) 
                                               | ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                   << 0x1fU) 
                                                  | (0x40000000U 
                                                     & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__x 
                                                        << 0x1dU))));
                                    }(), vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__41__Vfuncout));
                        }
                    }
                }
            } else if ((1U & vlSelf->sh4_top__DOT__core__DOT__e[9U])) {
                if ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                     >> 0x1fU)) {
                    if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                  >> 0x1eU)))) {
                        sh4_top__DOT__core__DOT__alu__DOT__fres 
                            = (sh4_top__DOT__core__DOT__opa 
                               >> 0x10U);
                    }
                } else {
                    sh4_top__DOT__core__DOT__alu__DOT__fres 
                        = ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])
                            ? (sh4_top__DOT__core__DOT__opa 
                               << 0x10U) : (sh4_top__DOT__core__DOT__opa 
                                            >> 8U));
                }
            } else if ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                        >> 0x1fU)) {
                sh4_top__DOT__core__DOT__alu__DOT__fres 
                    = ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])
                        ? (sh4_top__DOT__core__DOT__opa 
                           << 8U) : (sh4_top__DOT__core__DOT__opa 
                                     >> 2U));
            } else if ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])) {
                sh4_top__DOT__core__DOT__alu__DOT__fres 
                    = (sh4_top__DOT__core__DOT__opa 
                       << 2U);
            } else {
                sh4_top__DOT__core__DOT__alu__DOT__fres 
                    = (((IData)(sh4_top__DOT__core__DOT__t_f) 
                        << 0x1fU) | (sh4_top__DOT__core__DOT__opa 
                                     >> 1U));
                sh4_top__DOT__core__DOT__alu__DOT__ft 
                    = (1U & sh4_top__DOT__core__DOT__opa);
            }
        }
    } else if ((4U & vlSelf->sh4_top__DOT__core__DOT__e[9U])) {
        if ((2U & vlSelf->sh4_top__DOT__core__DOT__e[9U])) {
            if ((1U & vlSelf->sh4_top__DOT__core__DOT__e[9U])) {
                if ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                     >> 0x1fU)) {
                    if ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])) {
                        sh4_top__DOT__core__DOT__alu__DOT__fres 
                            = ((sh4_top__DOT__core__DOT__opa 
                                << 1U) | (IData)(sh4_top__DOT__core__DOT__t_f));
                        sh4_top__DOT__core__DOT__alu__DOT__ft 
                            = (sh4_top__DOT__core__DOT__opa 
                               >> 0x1fU);
                    } else {
                        sh4_top__DOT__core__DOT__alu__DOT__fres 
                            = ((sh4_top__DOT__core__DOT__opa 
                                << 0x1fU) | (sh4_top__DOT__core__DOT__opa 
                                             >> 1U));
                        sh4_top__DOT__core__DOT__alu__DOT__ft 
                            = (1U & sh4_top__DOT__core__DOT__opa);
                    }
                } else if ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])) {
                    sh4_top__DOT__core__DOT__alu__DOT__fres 
                        = ((sh4_top__DOT__core__DOT__opa 
                            << 1U) | (sh4_top__DOT__core__DOT__opa 
                                      >> 0x1fU));
                    sh4_top__DOT__core__DOT__alu__DOT__ft 
                        = (sh4_top__DOT__core__DOT__opa 
                           >> 0x1fU);
                } else {
                    sh4_top__DOT__core__DOT__alu__DOT__fres 
                        = ((0x80000000U & sh4_top__DOT__core__DOT__opa) 
                           | (sh4_top__DOT__core__DOT__opa 
                              >> 1U));
                    sh4_top__DOT__core__DOT__alu__DOT__ft 
                        = (1U & sh4_top__DOT__core__DOT__opa);
                }
            } else if ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                        >> 0x1fU)) {
                if ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])) {
                    sh4_top__DOT__core__DOT__alu__DOT__fres 
                        = (sh4_top__DOT__core__DOT__opa 
                           >> 1U);
                    sh4_top__DOT__core__DOT__alu__DOT__ft 
                        = (1U & sh4_top__DOT__core__DOT__opa);
                } else {
                    sh4_top__DOT__core__DOT__alu__DOT__fres 
                        = (sh4_top__DOT__core__DOT__opa 
                           << 1U);
                    sh4_top__DOT__core__DOT__alu__DOT__ft 
                        = (sh4_top__DOT__core__DOT__opa 
                           >> 0x1fU);
                }
            } else if ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])) {
                sh4_top__DOT__core__DOT__alu__DOT__fres 
                    = sh4_top__DOT__core__DOT__t_f;
            }
        } else if ((1U & vlSelf->sh4_top__DOT__core__DOT__e[9U])) {
            if ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                 >> 0x1fU)) {
                if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                              >> 0x1eU)))) {
                    sh4_top__DOT__core__DOT__alu__DOT__fq = 0U;
                    sh4_top__DOT__core__DOT__alu__DOT__fm = 0U;
                    sh4_top__DOT__core__DOT__alu__DOT__ft = 0U;
                }
            } else if ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])) {
                sh4_top__DOT__core__DOT__alu__DOT__fq 
                    = (sh4_top__DOT__core__DOT__opa 
                       >> 0x1fU);
                sh4_top__DOT__core__DOT__alu__DOT__fm 
                    = (sh4_top__DOT__core__DOT__opb 
                       >> 0x1fU);
                sh4_top__DOT__core__DOT__alu__DOT__ft 
                    = ((sh4_top__DOT__core__DOT__opa 
                        ^ sh4_top__DOT__core__DOT__opb) 
                       >> 0x1fU);
            } else {
                sh4_top__DOT__core__DOT__alu__DOT__fres 
                    = ((sh4_top__DOT__core__DOT__opb 
                        << 0x10U) | (sh4_top__DOT__core__DOT__opa 
                                     >> 0x10U));
            }
        } else {
            sh4_top__DOT__core__DOT__alu__DOT__fres 
                = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                    >> 0x1fU) ? ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])
                                  ? ((sh4_top__DOT__core__DOT__opb 
                                      << 0x10U) | (sh4_top__DOT__core__DOT__opb 
                                                   >> 0x10U))
                                  : ((0xffff0000U & sh4_top__DOT__core__DOT__opb) 
                                     | ((0xff00U & 
                                         (sh4_top__DOT__core__DOT__opb 
                                          << 8U)) | 
                                        (0xffU & (sh4_top__DOT__core__DOT__opb 
                                                  >> 8U)))))
                    : ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])
                        ? (0xffffU & sh4_top__DOT__core__DOT__opb)
                        : (0xffU & sh4_top__DOT__core__DOT__opb)));
        }
    } else if ((2U & vlSelf->sh4_top__DOT__core__DOT__e[9U])) {
        if ((1U & vlSelf->sh4_top__DOT__core__DOT__e[9U])) {
            sh4_top__DOT__core__DOT__alu__DOT__fres 
                = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                    >> 0x1fU) ? ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])
                                  ? (((- (IData)((1U 
                                                  & (sh4_top__DOT__core__DOT__opb 
                                                     >> 0xfU)))) 
                                      << 0x10U) | (0xffffU 
                                                   & sh4_top__DOT__core__DOT__opb))
                                  : (((- (IData)((1U 
                                                  & (sh4_top__DOT__core__DOT__opb 
                                                     >> 7U)))) 
                                      << 8U) | (0xffU 
                                                & sh4_top__DOT__core__DOT__opb)))
                    : ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])
                        ? sh4_top__DOT__core__DOT__opb
                        : (~ sh4_top__DOT__core__DOT__opb)));
        } else if ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                    >> 0x1fU)) {
            sh4_top__DOT__core__DOT__alu__DOT__fres 
                = ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])
                    ? (sh4_top__DOT__core__DOT__opa 
                       ^ sh4_top__DOT__core__DOT__opb)
                    : (sh4_top__DOT__core__DOT__opa 
                       | sh4_top__DOT__core__DOT__opb));
        } else if ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__e[8U])) {
            sh4_top__DOT__core__DOT__alu__DOT__fres 
                = (sh4_top__DOT__core__DOT__opa & sh4_top__DOT__core__DOT__opb);
        }
    }
    if (sh4_top__DOT__core__DOT__alu__DOT__sel_sum) {
        sh4_top__DOT__core__DOT__alu_res = (IData)(sh4_top__DOT__core__DOT__alu__DOT__sum);
        vlSelf->sh4_top__DOT__core__DOT__alu_t = sh4_top__DOT__core__DOT__alu__DOT__st_;
        vlSelf->sh4_top__DOT__core__DOT__alu_m = sh4_top__DOT__core__DOT__alu__DOT__sm_;
        vlSelf->sh4_top__DOT__core__DOT__alu_q = sh4_top__DOT__core__DOT__alu__DOT__sq_;
    } else {
        sh4_top__DOT__core__DOT__alu_res = ((IData)(sh4_top__DOT__core__DOT__alu__DOT__sel_shd)
                                             ? sh4_top__DOT__core__DOT__alu__DOT__sh_res
                                             : sh4_top__DOT__core__DOT__alu__DOT__fres);
        vlSelf->sh4_top__DOT__core__DOT__alu_t = sh4_top__DOT__core__DOT__alu__DOT__ft;
        vlSelf->sh4_top__DOT__core__DOT__alu_m = sh4_top__DOT__core__DOT__alu__DOT__fm;
        vlSelf->sh4_top__DOT__core__DOT__alu_q = sh4_top__DOT__core__DOT__alu__DOT__fq;
    }
    vlSelf->rd_req = ((IData)(vlSelf->sh4_top__DOT__grant_d) 
                      | (IData)(vlSelf->sh4_top__DOT__grant_i));
    if (vlSelf->sh4_top__DOT__grant_d) {
        if (vlSelf->sh4_top__DOT__dc__DOT__kind_fill) {
            vlSelf->rd_burst = 1U;
            vlSelf->rd_addr = (((IData)(vlSelf->sh4_top__DOT__dc__DOT__fill_tag) 
                                << 0xeU) | ((IData)(vlSelf->sh4_top__DOT__dc__DOT__fill_idx) 
                                            << 5U));
        } else {
            vlSelf->rd_burst = 0U;
            vlSelf->rd_addr = (0x1ffffff8U & vlSelf->sh4_top__DOT__dc__DOT__u_addr);
        }
    } else if (vlSelf->sh4_top__DOT__ic__DOT__a_fill) {
        vlSelf->rd_burst = 1U;
        vlSelf->rd_addr = (0x1fffffe0U & vlSelf->sh4_top__DOT__ic__DOT__a_addr);
    } else {
        vlSelf->rd_burst = 0U;
        vlSelf->rd_addr = (0x1ffffff8U & vlSelf->sh4_top__DOT__ic__DOT__a_addr);
    }
    vlSelf->sh4_top__DOT__core__DOT__tgt_fault = ((1U 
                                                   != (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt)) 
                                                  & (vlSelf->sh4_top__DOT__core__DOT__tgt_f 
                                                     | ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_md)) 
                                                        & (vlSelf->sh4_top__DOT__core__DOT__tgt_f 
                                                           >> 0x1fU))));
    sh4_top__DOT__dr_mv = ((vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                            >> 0xbU) & ((vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                         >> 0x1aU) 
                                        & (IData)(sh4_top__DOT__core__DOT____VdfgTmp_hceb10569__0)));
    vlSelf->sh4_top__DOT__core__DOT__ok = ((vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                                            >> 0xbU) 
                                           & (IData)(sh4_top__DOT__core__DOT____VdfgTmp_hceb10569__0));
    sh4_top__DOT__core__DOT__irq_hold = (((IData)(vlSelf->sh4_top__DOT__core__DOT__sleep_q)
                                           ? ((IData)(vlSelf->sh4_top__DOT__core__DOT__nmi_in) 
                                              | (IData)(vlSelf->sh4_top__DOT__core__DOT__lvl_ok))
                                           : (((IData)(vlSelf->sh4_top__DOT__core__DOT__nmi_in) 
                                               & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_bl)) 
                                                  | (IData)(vlSelf->sh4_top__DOT__core__DOT__nmi_bl_en_r))) 
                                              | ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_bl)) 
                                                 & (IData)(vlSelf->sh4_top__DOT__core__DOT__lvl_ok)))) 
                                         & ((0U == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt)) 
                                            & ((~ (
                                                   vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                                   >> 0x17U)) 
                                               & ((~ 
                                                   ((vlSelf->sh4_top__DOT__core__DOT__ib0[8U] 
                                                     >> 1U) 
                                                    & ((vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                        >> 4U) 
                                                       & (0U 
                                                          != 
                                                          (7U 
                                                           & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                              >> 1U)))))) 
                                                  & ((~ (IData)(sh4_top__DOT__core__DOT__rr_any)) 
                                                     & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_wait)))))));
    sh4_top__DOT__core__DOT__unnamedblk2__DOT__w0d 
        = (([&]() {
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__24__u[0U] 
                    = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                        << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                  >> 0x1eU));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__24__u[1U] 
                    = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                        << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                  >> 0x1eU));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__24__u[2U] 
                    = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                        << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                  >> 0x1eU));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__24__u[3U] 
                    = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                        << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                  >> 0x1eU));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__24__u[4U] 
                    = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                     << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                               >> 0x1eU)));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__24__Vfuncout 
                    = (IData)((0U != (0xc0e0000U & 
                                      vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__24__u[1U])));
            }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__24__Vfuncout))
            ? (vlSelf->sh4_top__DOT__core__DOT__opa2 
               + ((2U == (7U & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                >> 0x12U))) ? (- sh4_top__DOT__core__DOT__ls_szb)
                   : sh4_top__DOT__core__DOT__ls_szb))
            : ((0x20U & vlSelf->sh4_top__DOT__core__DOT__e[9U])
                ? sh4_top__DOT__core__DOT__alu_res : 
               ((0x10U & vlSelf->sh4_top__DOT__core__DOT__e[9U])
                 ? sh4_top__DOT__core__DOT__opb : (
                                                   (0x100U 
                                                    & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                    ? 
                                                   ((0x2000U 
                                                     & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                     ? 
                                                    ((0x1000U 
                                                      & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                      ? 0U
                                                      : 
                                                     ((0x800U 
                                                       & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                       ? 
                                                      ((0x400U 
                                                        & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                        ? vlSelf->sh4_top__DOT__core__DOT__fpscr_o
                                                        : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul)
                                                       : 
                                                      ((0x400U 
                                                        & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                        ? vlSelf->sh4_top__DOT__core__DOT__pr_r
                                                        : vlSelf->sh4_top__DOT__core__DOT__macl)))
                                                     : 
                                                    ((0x1000U 
                                                      & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                      ? 
                                                     ((0x800U 
                                                       & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                       ? 
                                                      ((0x400U 
                                                        & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                        ? vlSelf->sh4_top__DOT__core__DOT__mach
                                                        : vlSelf->sh4_top__DOT__core__DOT__dbr)
                                                       : 
                                                      ((0x400U 
                                                        & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                        ? vlSelf->sh4_top__DOT__core__DOT__sgr
                                                        : vlSelf->sh4_top__DOT__core__DOT__spc))
                                                      : 
                                                     ((0x800U 
                                                       & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                       ? 
                                                      ((0x400U 
                                                        & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                        ? vlSelf->sh4_top__DOT__core__DOT__ssr
                                                        : vlSelf->sh4_top__DOT__core__DOT__vbr)
                                                       : 
                                                      ((0x400U 
                                                        & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                        ? vlSelf->sh4_top__DOT__core__DOT__gbr
                                                        : 
                                                       ((0xfffffc00U 
                                                         & vlSelf->sh4_top__DOT__core__DOT__sr_val) 
                                                        | (((IData)(sh4_top__DOT__core__DOT__m_f) 
                                                            << 9U) 
                                                           | (((IData)(sh4_top__DOT__core__DOT__q_f) 
                                                               << 8U) 
                                                              | ((0xfeU 
                                                                  & vlSelf->sh4_top__DOT__core__DOT__sr_val) 
                                                                 | (IData)(sh4_top__DOT__core__DOT__t_f)))))))))
                                                    : 0U))));
    vlSelf->sh4_top__DOT__core__DOT__mp0_n = (((QData)((IData)(
                                                               ((IData)(sh4_top__DOT__core__DOT__ev) 
                                                                & (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                                   >> 0xdU)))) 
                                               << 0x26U) 
                                              | (((QData)((IData)(
                                                                  (0x1fU 
                                                                   & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                      >> 9U)))) 
                                                  << 0x20U) 
                                                 | (QData)((IData)(sh4_top__DOT__core__DOT__unnamedblk2__DOT__w0d))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres7 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres6;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sum7 
        = (0x3fffffffffffffULL & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s01 
                                  + vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s23));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl7 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl6;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp7 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp6;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v7 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v6) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    sh4_top__DOT__dc__DOT__serve = ((IData)(vlSelf->sh4_top__DOT__dc__DOT__p4) 
                                    | ((IData)(vlSelf->sh4_top__DOT__dc__DOT__cacheable)
                                        ? (((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_hit) 
                                            & (~ (IData)(vlSelf->sh4_top__DOT__dc__DOT__conflict))) 
                                           & (0U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__st)))
                                        : (((IData)(vlSelf->sh4_top__DOT__dc__DOT____VdfgTmp_h3a196246__0) 
                                            | (((IData)(vlSelf->sh4_top__DOT__dc__DOT__ub_v) 
                                                >> 1U) 
                                               & (vlSelf->sh4_top__DOT__dc__DOT__ub_a
                                                  [1U] 
                                                  == 
                                                  (0x7ffffffU 
                                                   & (vlSelf->sh4_top__DOT__dc__DOT__ea_q 
                                                      >> 2U))))) 
                                           & (0U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__st)))));
    sh4_top__DOT__dr_miss = ((IData)(sh4_top__DOT__dr_mv) 
                             & (~ (IData)(sh4_top__DOT__dc__DOT__serve)));
    vlSelf->sh4_top__DOT__core__DOT__fpscr_wr = ((IData)(vlSelf->sh4_top__DOT__core__DOT__ok) 
                                                 & (0xd80U 
                                                    == 
                                                    (0xf80U 
                                                     & vlSelf->sh4_top__DOT__core__DOT__m[0U])));
    sh4_top__DOT__core__DOT____VdfgTmp_h803084d5__0 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__ok) 
           & (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
              >> 0x12U));
    vlSelf->sh4_top__DOT__core__DOT__x_start = ((0U 
                                                 == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt)) 
                                                & ((IData)(vlSelf->sh4_top__DOT__core__DOT__take) 
                                                   | ((IData)(vlSelf->sh4_top__DOT__core__DOT__fpx_go) 
                                                      | ((IData)(sh4_top__DOT__core__DOT__irq_hold) 
                                                         & (IData)(vlSelf->sh4_top__DOT__core__DOT__pe_r)))));
    vlSelf->sh4_top__DOT__dc__DOT____VdfgTmp_hf5a78ebd__0 
        = ((~ ((IData)(sh4_top__DOT__dc__DOT__serve) 
               | (0U != (IData)(vlSelf->sh4_top__DOT__dc__DOT__st)))) 
           & (IData)(sh4_top__DOT__dr_mv));
    vlSelf->sh4_top__DOT__core__DOT__miss = ((IData)(sh4_top__DOT__dr_mv) 
                                             & (IData)(sh4_top__DOT__dr_miss));
    vlSelf->sh4_top__DOT__creg_we = ((IData)(sh4_top__DOT__core__DOT____VdfgTmp_h803084d5__0) 
                                     & ((vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                         >> 0x1bU) 
                                        & (0U == (0x3800U 
                                                  & vlSelf->sh4_top__DOT__core__DOT__m[1U]))));
    vlSelf->sh4_top__DOT__dw_req = ((~ (IData)((0U 
                                                != 
                                                (0x18000000U 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m[0U])))) 
                                    & (IData)(sh4_top__DOT__core__DOT____VdfgTmp_h803084d5__0));
    vlSelf->sh4_top__DOT__core__DOT__resp_ok = ((IData)(vlSelf->sh4_top__DOT__if_rvalid) 
                                                & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start)) 
                                                   & (0U 
                                                      == (IData)(vlSelf->sh4_top__DOT__core__DOT__f_stale))));
    vlSelf->sh4_top__DOT__core__DOT__fe_fast = ((IData)(sh4_top__DOT__core__DOT____VdfgTmp_h4e955a78__0) 
                                                & ((1U 
                                                    != (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt)) 
                                                   & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v)) 
                                                      & ((0U 
                                                          == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt)) 
                                                         & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start)) 
                                                            & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__tgt_fault)))))));
    sh4_top__DOT__core__DOT__aerr_k = vlSelf->sh4_top__DOT__core__DOT__ls_aerr;
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = 0U;
    vlSelf->sh4_top__DOT__core__DOT__m_n[1U] = 0U;
    vlSelf->sh4_top__DOT__core__DOT__m_n[2U] = 0U;
    vlSelf->sh4_top__DOT__core__DOT__m_n[3U] = 0U;
    vlSelf->sh4_top__DOT__core__DOT__m_n[4U] = 0U;
    vlSelf->sh4_top__DOT__core__DOT__m_n[5U] = 0U;
    vlSelf->sh4_top__DOT__core__DOT__m_n[5U] = ((0x7ffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[5U]) 
                                                | (0xfffU 
                                                   & ((IData)(
                                                              (((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                                 >> 0x16U) 
                                                                & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__e_kill))) 
                                                               & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start)))) 
                                                      << 0xbU)));
    vlSelf->sh4_top__DOT__core__DOT__m_n[4U] = ((0xffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[4U]) 
                                                | ((IData)(
                                                           ((0x7fffffffeULL 
                                                             & (((QData)((IData)(
                                                                                vlSelf->sh4_top__DOT__core__DOT__e[5U])) 
                                                                 << 5U) 
                                                                | (0x1ffffffffeULL 
                                                                   & ((QData)((IData)(
                                                                                vlSelf->sh4_top__DOT__core__DOT__e[4U])) 
                                                                      >> 0x1bU)))) 
                                                            | (QData)((IData)(
                                                                              (1U 
                                                                               & ((vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 0x1bU) 
                                                                                | (IData)(sh4_top__DOT__core__DOT__aerr_k))))))) 
                                                   << 8U));
    vlSelf->sh4_top__DOT__core__DOT__m_n[5U] = ((0x800U 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[5U]) 
                                                | (0xfffU 
                                                   & (((IData)(
                                                               ((0x7fffffffeULL 
                                                                 & (((QData)((IData)(
                                                                                vlSelf->sh4_top__DOT__core__DOT__e[5U])) 
                                                                     << 5U) 
                                                                    | (0x1ffffffffeULL 
                                                                       & ((QData)((IData)(
                                                                                vlSelf->sh4_top__DOT__core__DOT__e[4U])) 
                                                                          >> 0x1bU)))) 
                                                                | (QData)((IData)(
                                                                                (1U 
                                                                                & ((vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 0x1bU) 
                                                                                | (IData)(sh4_top__DOT__core__DOT__aerr_k))))))) 
                                                       >> 0x18U) 
                                                      | ((IData)(
                                                                 (((0x7fffffffeULL 
                                                                    & (((QData)((IData)(
                                                                                vlSelf->sh4_top__DOT__core__DOT__e[5U])) 
                                                                        << 5U) 
                                                                       | (0x1ffffffffeULL 
                                                                          & ((QData)((IData)(
                                                                                vlSelf->sh4_top__DOT__core__DOT__e[4U])) 
                                                                             >> 0x1bU)))) 
                                                                   | (QData)((IData)(
                                                                                (1U 
                                                                                & ((vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 0x1bU) 
                                                                                | (IData)(sh4_top__DOT__core__DOT__aerr_k)))))) 
                                                                  >> 0x20U)) 
                                                         << 8U))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xbfffffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0x40000000U 
                                                   & (((0xc0000000U 
                                                        & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                           << 3U)) 
                                                       | ((IData)(sh4_top__DOT__core__DOT__aerr_k) 
                                                          << 0x1eU)) 
                                                      | (0xc0000000U 
                                                         & vlSelf->sh4_top__DOT__core__DOT__e[6U]))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[3U] = ((0xfffffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[3U]) 
                                                | (((0x8000000U 
                                                     & vlSelf->sh4_top__DOT__core__DOT__e[4U])
                                                     ? 
                                                    ((vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                      << 0x11U) 
                                                     | (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                        >> 0xfU))
                                                     : 
                                                    ((0x1000000U 
                                                      & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                      ? 0x100U
                                                      : 0xe0U)) 
                                                   << 0x1cU));
    vlSelf->sh4_top__DOT__core__DOT__m_n[4U] = ((0xffffff00U 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[4U]) 
                                                | (0xffU 
                                                   & (((0x8000000U 
                                                        & vlSelf->sh4_top__DOT__core__DOT__e[4U])
                                                        ? 
                                                       ((vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                         << 0x11U) 
                                                        | (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                           >> 0xfU))
                                                        : 
                                                       ((0x1000000U 
                                                         & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                         ? 0x100U
                                                         : 0xe0U)) 
                                                      >> 4U)));
    vlSelf->sh4_top__DOT__core__DOT__m_n[2U] = ((0x7ffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[2U]) 
                                                | ((IData)(
                                                           (((QData)((IData)(
                                                                             (0x1ffU 
                                                                              & (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                                                                >> 0x16U)))) 
                                                             << 0x20U) 
                                                            | (QData)((IData)(
                                                                              ((0x8000000U 
                                                                                & vlSelf->sh4_top__DOT__core__DOT__e[4U])
                                                                                ? 
                                                                               ((vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                                                                << 2U) 
                                                                                | (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 0x1eU))
                                                                                : vlSelf->sh4_top__DOT__dr_addr))))) 
                                                   << 0x13U));
    vlSelf->sh4_top__DOT__core__DOT__m_n[3U] = ((0xf0000000U 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[3U]) 
                                                | (((IData)(
                                                            (((QData)((IData)(
                                                                              (0x1ffU 
                                                                               & (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                                                                >> 0x16U)))) 
                                                              << 0x20U) 
                                                             | (QData)((IData)(
                                                                               ((0x8000000U 
                                                                                & vlSelf->sh4_top__DOT__core__DOT__e[4U])
                                                                                 ? 
                                                                                ((vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                                                                << 2U) 
                                                                                | (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 0x1eU))
                                                                                 : vlSelf->sh4_top__DOT__dr_addr))))) 
                                                    >> 0xdU) 
                                                   | ((IData)(
                                                              ((((QData)((IData)(
                                                                                (0x1ffU 
                                                                                & (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                                                                >> 0x16U)))) 
                                                                 << 0x20U) 
                                                                | (QData)((IData)(
                                                                                ((0x8000000U 
                                                                                & vlSelf->sh4_top__DOT__core__DOT__e[4U])
                                                                                 ? 
                                                                                ((vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                                                                << 2U) 
                                                                                | (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 0x1eU))
                                                                                 : vlSelf->sh4_top__DOT__dr_addr)))) 
                                                               >> 0x20U)) 
                                                      << 0x13U)));
    vlSelf->sh4_top__DOT__core__DOT__m_n[1U] = ((0x7ffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[1U]) 
                                                | (((0x200U 
                                                     & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                     ? vlSelf->sh4_top__DOT__core__DOT__opa2
                                                     : vlSelf->sh4_top__DOT__core__DOT__st_data_l) 
                                                   << 0x13U));
    vlSelf->sh4_top__DOT__core__DOT__m_n[2U] = ((0xfff80000U 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[2U]) 
                                                | (((0x200U 
                                                     & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                     ? vlSelf->sh4_top__DOT__core__DOT__opa2
                                                     : vlSelf->sh4_top__DOT__core__DOT__st_data_l) 
                                                   >> 0xdU));
    VL_ASSIGNBIT_WI(0x32U, vlSelf->sh4_top__DOT__core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__25__Vfuncout)) 
                     & (((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                          >> 0x18U) | (1U == (7U & 
                                              (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                               >> 0xfU)))) 
                        | (2U == (7U & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                        >> 0xfU))))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[1U] = ((0xfffc3fffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[1U]) 
                                                | ((IData)(vlSelf->sh4_top__DOT__core__DOT__st_be_l) 
                                                   << 0xeU));
    vlSelf->sh4_top__DOT__core__DOT__m_n[1U] = ((0xffffc7ffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[1U]) 
                                                | (((0x1000000U 
                                                     & vlSelf->sh4_top__DOT__core__DOT__e[7U])
                                                     ? 0U
                                                     : 
                                                    ((1U 
                                                      == 
                                                      (7U 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                          >> 0xfU)))
                                                      ? 1U
                                                      : 2U)) 
                                                   << 0xbU));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0x7fffffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0x80000000U 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                      << 7U)));
    vlSelf->sh4_top__DOT__core__DOT__m_n[1U] = ((0xfffff800U 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[1U]) 
                                                | (0x7ffU 
                                                   & ((0x7fffff80U 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                          << 7U)) 
                                                      | (vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                         >> 0x19U))));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u[0U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u[1U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u[2U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u[3U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u[4U] 
        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                         << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                   >> 0x1eU)));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__Vfuncout 
        = (IData)((0U != (0xc0e0000U & __Vfunc_sh4_top__DOT__core__DOT__is_memop__26__u[1U])));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xdfffffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__is_memop__26__Vfuncout) 
                                                   << 0x1dU));
    VL_ASSIGNBIT_WI(0x1cU, vlSelf->sh4_top__DOT__core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__27__Vfuncout)) 
                     & (IData)(vlSelf->sh4_top__DOT__core__DOT__ls_core_sel)));
    VL_ASSIGNBIT_WI(0x1bU, vlSelf->sh4_top__DOT__core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__Vfuncout)) 
                     & (((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__ls_core_sel)) 
                         & (0xff00U == (vlSelf->sh4_top__DOT__dr_addr 
                                        >> 0x10U))) 
                        | (0x1eU == (vlSelf->sh4_top__DOT__dr_addr 
                                     >> 0x1bU)))));
    VL_ASSIGNBIT_WI(0x1aU, vlSelf->sh4_top__DOT__core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__29__Vfuncout)) 
                     & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                        >> 0x19U)));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xfc7fffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0x3800000U 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                      << 2U)));
    VL_ASSIGNBIT_WI(0x16U, vlSelf->sh4_top__DOT__core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__30__Vfuncout)) 
                     & vlSelf->sh4_top__DOT__core__DOT__e[6U]));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xffc0ffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0xffff0000U 
                                                   & ((0x3e0000U 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                                          << 7U)) 
                                                      | (0x10000U 
                                                         & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                            >> 0xbU)))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xffff3fffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0xffffc000U 
                                                   & ((((0x20U 
                                                         & vlSelf->sh4_top__DOT__core__DOT__e[9U])
                                                         ? (IData)(vlSelf->sh4_top__DOT__core__DOT__alu_t)
                                                         : (IData)(vlSelf->sh4_top__DOT__core__DOT__mt_t)) 
                                                       << 0xfU) 
                                                      | (0x4000U 
                                                         & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                            >> 0xcU)))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xffffc7ffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0xfffff800U 
                                                   & (((IData)(vlSelf->sh4_top__DOT__core__DOT__alu_m) 
                                                       << 0xdU) 
                                                      | (((IData)(vlSelf->sh4_top__DOT__core__DOT__alu_q) 
                                                          << 0xcU) 
                                                         | (0x800U 
                                                            & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                               << 2U))))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xfffff83fU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0xffffffc0U 
                                                   & ((0x780U 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                          >> 3U)) 
                                                      | (0x40U 
                                                         & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                            << 3U)))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xffffffdfU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | ((IData)(
                                                           (0x2a0U 
                                                            == 
                                                            (0x2f0U 
                                                             & vlSelf->sh4_top__DOT__core__DOT__e[0xaU]))) 
                                                   << 5U));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xffffffe3U 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0xfffffffcU 
                                                   & ((0x10U 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                                          >> 0x1bU)) 
                                                      | ((8U 
                                                          & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                             << 3U)) 
                                                         | (4U 
                                                            & vlSelf->sh4_top__DOT__core__DOT__e[7U])))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xfffffffdU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (2U 
                                                   & vlSelf->sh4_top__DOT__core__DOT__e[7U]));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[0U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[1U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[2U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[3U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[4U] 
        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                         << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                   >> 0x1eU)));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__Vfuncout 
        = (1U & (((IData)(((0U != (0x16U & __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[1U])) 
                           | ((0x800U == (0xf800U & 
                                          __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[1U])) 
                              | (0xa80U == (0xbc0U 
                                            & __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[4U]))))) 
                  | (IData)((0xb800U == (0xf800U & 
                                         __Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[1U])))) 
                 | ((__Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[0U] 
                     >> 0x17U) & ((0x16U == (0x1fU 
                                             & (__Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[0U] 
                                                >> 0x11U))) 
                                  | (0x17U == (0x1fU 
                                               & (__Vfunc_sh4_top__DOT__core__DOT__srw_of__31__u[0U] 
                                                  >> 0x11U)))))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xfffffffeU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (IData)(__Vfunc_sh4_top__DOT__core__DOT__srw_of__31__Vfuncout));
    vlSelf->sh4_top__DOT__core__DOT__dec_take = ((IData)(vlSelf->sh4_top__DOT__core__DOT__dq_v) 
                                                 & (((~ 
                                                      (vlSelf->sh4_top__DOT__core__DOT__ib0[8U] 
                                                       >> 1U)) 
                                                     | (~ 
                                                        (vlSelf->sh4_top__DOT__core__DOT__ib1[8U] 
                                                         >> 1U))) 
                                                    & ((~ 
                                                        (((vlSelf->sh4_top__DOT__core__DOT__ib0[8U] 
                                                           >> 1U) 
                                                          & (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                                             >> 0x1dU)) 
                                                         | (((vlSelf->sh4_top__DOT__core__DOT__ib1[8U] 
                                                              >> 1U) 
                                                             & (vlSelf->sh4_top__DOT__core__DOT__ib1[5U] 
                                                                >> 0x1dU)) 
                                                            | ((IData)(sh4_top__DOT__core__DOT__srw_e) 
                                                               | (IData)(sh4_top__DOT__core__DOT__srw_m))))) 
                                                       & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__fe_redir)) 
                                                          & ((0U 
                                                              == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt)) 
                                                             & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start)) 
                                                                & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_wait)) 
                                                                   & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v)))))))));
    vlSelf->sh4_top__DOT__core__DOT__iss = ((vlSelf->sh4_top__DOT__core__DOT__ib0[8U] 
                                             >> 1U) 
                                            & ((0U 
                                                == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt)) 
                                               & ((~ (IData)(sh4_top__DOT__core__DOT__irq_hold)) 
                                                  & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__sleep_q)) 
                                                     & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__fp_ser_act)) 
                                                        & ((~ 
                                                            ((IData)(sh4_top__DOT__core__DOT__srw_e) 
                                                             | ((IData)(sh4_top__DOT__core__DOT__srw_m) 
                                                                | (((vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                                                     >> 0x17U) 
                                                                    & (((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                                         >> 0x16U) 
                                                                        & (vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                                           >> 0xbU)) 
                                                                       | ((vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                                                                           >> 0xbU) 
                                                                          & (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                                                             >> 5U)))) 
                                                                   | (((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__ib0_ex)) 
                                                                       & ((((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                                             >> 0x16U) 
                                                                            & (vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                                               >> 0xeU)) 
                                                                           & ((((vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                                                                >> 0x17U) 
                                                                                & ((0x1fU 
                                                                                & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                                                >> 0x1aU)) 
                                                                                == 
                                                                                (0x1fU 
                                                                                & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 4U)))) 
                                                                               | ((vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                                                                >> 0x16U) 
                                                                                & ((0x1fU 
                                                                                & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                                                >> 0x15U)) 
                                                                                == 
                                                                                (0x1fU 
                                                                                & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 4U))))) 
                                                                              | ((vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                                                                >> 0x15U) 
                                                                                & ((0x1fU 
                                                                                & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                                                >> 0x10U)) 
                                                                                == 
                                                                                (0x1fU 
                                                                                & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                                                                >> 4U)))))) 
                                                                          | ((0U 
                                                                              != 
                                                                              (((vlSelf->sh4_top__DOT__core__DOT__ib0[6U] 
                                                                                << 2U) 
                                                                                | (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                                                                >> 0x1eU)) 
                                                                               & ((IData)(sh4_top__DOT__core__DOT__cr_w_e) 
                                                                                | (IData)(sh4_top__DOT__core__DOT__cr_w_m)))) 
                                                                             | (((((vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                                                >> 4U) 
                                                                                & ((0U 
                                                                                == 
                                                                                (0xfU 
                                                                                & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                                                >> 5U))) 
                                                                                | (8U 
                                                                                == 
                                                                                (0xfU 
                                                                                & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                                                >> 5U))))) 
                                                                                & (((IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__v1) 
                                                                                | ((IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__v2) 
                                                                                | ((IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__v3) 
                                                                                | (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__vq)))) 
                                                                                | ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                                                >> 0x16U) 
                                                                                & (vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                                                >> 0xcU)))) 
                                                                                | ((IData)(
                                                                                (0U 
                                                                                != 
                                                                                (0x1f0U 
                                                                                & vlSelf->sh4_top__DOT__core__DOT__ib0[2U]))) 
                                                                                & (IData)(
                                                                                ((0U 
                                                                                != 
                                                                                (0x180U 
                                                                                & (IData)(sh4_top__DOT__core__DOT__cr_w_e))) 
                                                                                | (0U 
                                                                                != 
                                                                                (0x180U 
                                                                                & (IData)(sh4_top__DOT__core__DOT__cr_w_m))))))) 
                                                                                | ((IData)(sh4_top__DOT__core__DOT__hz_fp) 
                                                                                | ((((0U 
                                                                                != 
                                                                                (0xfU 
                                                                                & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                                                >> 5U))) 
                                                                                | (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                                                                >> 0x16U)) 
                                                                                & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                                                >> 0x16U) 
                                                                                & (vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                                                                >> 0xdU))) 
                                                                                | ((IData)(
                                                                                (0U 
                                                                                != 
                                                                                (0x2070000U 
                                                                                & vlSelf->sh4_top__DOT__core__DOT__ib0[2U]))) 
                                                                                & ((5U 
                                                                                <= (IData)(vlSelf->sh4_top__DOT__dc__DOT__wf_n)) 
                                                                                | (0U 
                                                                                != (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st)))))))))) 
                                                                      | ((~ 
                                                                          (vlSelf->sh4_top__DOT__core__DOT__ib1[8U] 
                                                                           >> 1U)) 
                                                                         & (IData)(
                                                                                ((0x600U 
                                                                                == 
                                                                                (0x600U 
                                                                                & vlSelf->sh4_top__DOT__core__DOT__ib0[5U])) 
                                                                                & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__ib0_ex)))))))))) 
                                                           & ((~ 
                                                               ((~ 
                                                                 (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                                                  >> 0x17U)) 
                                                                & (IData)(sh4_top__DOT__core__DOT__rr_any))) 
                                                              & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_wait)) 
                                                                 & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start))))))))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres6 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres5;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s01 
        = (0x3fffffffffffffULL & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__t
                                  [0U] + vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__t
                                  [1U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s23 
        = (0x3fffffffffffffULL & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__t
                                  [2U] + vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__t
                                  [3U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl6 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl5;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp6 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp5;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v6 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v5) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__wn0 = vlSelf->sh4_top__DOT__core__DOT__m_p0;
    vlSelf->sh4_top__DOT__core__DOT__wn0 = ((0x3fffffffffULL 
                                             & vlSelf->sh4_top__DOT__core__DOT__wn0) 
                                            | ((QData)((IData)(
                                                               (((IData)(
                                                                         (vlSelf->sh4_top__DOT__core__DOT__m_p0 
                                                                          >> 0x26U)) 
                                                                 & (IData)(vlSelf->sh4_top__DOT__core__DOT__ok)) 
                                                                & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__miss))))) 
                                               << 0x26U));
    vlSelf->sh4_top__DOT__core__DOT__fpu_ld_v = (((IData)(vlSelf->sh4_top__DOT__core__DOT__ok) 
                                                  & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__miss))) 
                                                 & (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                                    >> 0x16U));
    vlSelf->sh4_top__DOT__core__DOT__wn1 = vlSelf->sh4_top__DOT__core__DOT__m_p1;
    vlSelf->sh4_top__DOT__core__DOT__wn1 = ((0x3fffffffffULL 
                                             & vlSelf->sh4_top__DOT__core__DOT__wn1) 
                                            | ((QData)((IData)(
                                                               (((IData)(
                                                                         (vlSelf->sh4_top__DOT__core__DOT__m_p1 
                                                                          >> 0x26U)) 
                                                                 & (IData)(vlSelf->sh4_top__DOT__core__DOT__ok)) 
                                                                & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__miss))))) 
                                               << 0x26U));
    vlSelf->sh4_top__DOT__core__DOT__wn1 = (0x5fffffffffULL 
                                            & vlSelf->sh4_top__DOT__core__DOT__wn1);
    vlSelf->sh4_top__DOT__core__DOT__wn1 = ((0x7f00000000ULL 
                                             & vlSelf->sh4_top__DOT__core__DOT__wn1) 
                                            | (IData)((IData)(vlSelf->sh4_top__DOT__core__DOT__ld_val)));
    vlSelf->sh4_top__DOT__core__DOT__mul_start = ((IData)(sh4_top__DOT__core__DOT__ev) 
                                                  & ((0U 
                                                      != 
                                                      (0xfU 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                          >> 4U))) 
                                                     & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start)) 
                                                        & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v)) 
                                                           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__miss))))));
    vlSelf->trc_v = ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__miss)) 
                     & (IData)(vlSelf->sh4_top__DOT__core__DOT__ok));
    vlSelf->sh4_top__DOT__dc__DOT__st_commit = ((IData)(vlSelf->sh4_top__DOT__dw_req) 
                                                & (0U 
                                                   == 
                                                   (0x3800U 
                                                    & vlSelf->sh4_top__DOT__core__DOT__m[1U])));
    vlSelf->sh4_top__DOT__dc__DOT__ocbi_commit = ((IData)(vlSelf->sh4_top__DOT__dw_req) 
                                                  & (0x800U 
                                                     == 
                                                     (0x3800U 
                                                      & vlSelf->sh4_top__DOT__core__DOT__m[1U])));
    if (vlSelf->sh4_top__DOT__core__DOT__resp_ok) {
        vlSelf->sh4_top__DOT__core__DOT__enq_n = (7U 
                                                  & ((IData)(4U) 
                                                     - 
                                                     (3U 
                                                      & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_tag))));
        vlSelf->sh4_top__DOT__core__DOT__byp = ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__pzw)) 
                                                & (0U 
                                                   == (IData)(vlSelf->sh4_top__DOT__core__DOT__qc)));
    } else {
        vlSelf->sh4_top__DOT__core__DOT__enq_n = 0U;
        vlSelf->sh4_top__DOT__core__DOT__byp = 0U;
    }
    vlSelf->sh4_top__DOT__if_addr = ((IData)(vlSelf->sh4_top__DOT__core__DOT__fe_fast)
                                      ? (0xfffffff8U 
                                         & vlSelf->sh4_top__DOT__core__DOT__tgt_f)
                                      : (vlSelf->sh4_top__DOT__core__DOT__fa 
                                         << 3U));
    vlSelf->sh4_top__DOT__if_req = ((IData)(vlSelf->sh4_top__DOT__core__DOT__fe_fast) 
                                    | ((IData)(vlSelf->sh4_top__DOT__core__DOT____VdfgTmp_h9987c21c__0) 
                                       & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__iaerr_seq)) 
                                          & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_wait)))));
    vlSelf->sh4_top__DOT__core__DOT__e_n[0U] = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[0U];
    vlSelf->sh4_top__DOT__core__DOT__e_n[1U] = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[1U];
    vlSelf->sh4_top__DOT__core__DOT__e_n[2U] = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[2U];
    vlSelf->sh4_top__DOT__core__DOT__e_n[3U] = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[3U];
    vlSelf->sh4_top__DOT__core__DOT__e_n[4U] = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[4U];
    vlSelf->sh4_top__DOT__core__DOT__e_n[5U] = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[5U];
    vlSelf->sh4_top__DOT__core__DOT__e_n[6U] = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[6U];
    vlSelf->sh4_top__DOT__core__DOT__e_n[7U] = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[7U];
    vlSelf->sh4_top__DOT__core__DOT__e_n[8U] = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[8U];
    vlSelf->sh4_top__DOT__core__DOT__e_n[9U] = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[9U];
    vlSelf->sh4_top__DOT__core__DOT__e_n[0xaU] = Vsh4_top__ConstPool__CONST_h9cb4abb4_0[0xaU];
    vlSelf->sh4_top__DOT__core__DOT__e_n[4U] = ((0x3fffffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__e_n[4U]) 
                                                | (0xc0000000U 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__ib0[7U] 
                                                      << 0x1dU)));
    vlSelf->sh4_top__DOT__core__DOT__e_n[5U] = (((0x20000000U 
                                                  & (vlSelf->sh4_top__DOT__core__DOT__ib0[8U] 
                                                     << 0x1dU)) 
                                                 | (vlSelf->sh4_top__DOT__core__DOT__ib0[7U] 
                                                    >> 3U)) 
                                                | ((vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                                    << 0x1fU) 
                                                   | (0x40000000U 
                                                      & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                         >> 1U))));
    vlSelf->sh4_top__DOT__core__DOT__e_n[6U] = ((0x3fffffffU 
                                                 & (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                                    >> 1U)) 
                                                | ((vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                    << 0x1fU) 
                                                   | (0x40000000U 
                                                      & (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                                         >> 1U))));
    vlSelf->sh4_top__DOT__core__DOT__e_n[7U] = ((0x3fffffffU 
                                                 & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                    >> 1U)) 
                                                | ((vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                                    << 0x1fU) 
                                                   | (0x40000000U 
                                                      & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                         >> 1U))));
    vlSelf->sh4_top__DOT__core__DOT__e_n[8U] = ((0x3fffffffU 
                                                 & (vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                                    >> 1U)) 
                                                | ((vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                                    << 0x1fU) 
                                                   | (0x40000000U 
                                                      & (vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                                         >> 1U))));
    vlSelf->sh4_top__DOT__core__DOT__e_n[9U] = ((0x3fffffffU 
                                                 & (vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                                    >> 1U)) 
                                                | (0xc0000000U 
                                                   & ((vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                                       << 0x1fU) 
                                                      | (0x40000000U 
                                                         & (vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                                            >> 1U)))));
    vlSelf->sh4_top__DOT__core__DOT__e_n[0xaU] = (0x7fffffU 
                                                  & ((0x3fc00000U 
                                                      & ((IData)(vlSelf->sh4_top__DOT__core__DOT__iss) 
                                                         << 0x16U)) 
                                                     | (0x3fffffU 
                                                        & (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                                           >> 1U))));
    vlSelf->sh4_top__DOT__core__DOT__e_n[4U] = ((0xc7ffffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__e_n[4U]) 
                                                | (0xf8000000U 
                                                   & ((0x20000000U 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                                          << 6U)) 
                                                      | ((0x10000000U 
                                                          & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                             << 0x1cU)) 
                                                         | ((IData)(vlSelf->sh4_top__DOT__core__DOT__ib0_ex) 
                                                            << 0x1bU)))));
    vlSelf->sh4_top__DOT__core__DOT__e_n[4U] = ((0xf80001ffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__e_n[4U]) 
                                                | (0xfffffe00U 
                                                   & ((((0x10000U 
                                                         & vlSelf->sh4_top__DOT__core__DOT__ib0[6U])
                                                         ? 0xe0U
                                                         : 
                                                        ((1U 
                                                          & ((vlSelf->sh4_top__DOT__core__DOT__ib0[6U] 
                                                              >> 0xfU) 
                                                             | (IData)(vlSelf->sh4_top__DOT__core__DOT____VdfgTmp_h5e00f49d__0)))
                                                          ? 
                                                         ((0x800000U 
                                                           & vlSelf->sh4_top__DOT__core__DOT__ib0[5U])
                                                           ? 0x1a0U
                                                           : 0x180U)
                                                          : 
                                                         ((0x800000U 
                                                           & vlSelf->sh4_top__DOT__core__DOT__ib0[5U])
                                                           ? 0x820U
                                                           : 0x800U))) 
                                                       << 0xfU) 
                                                      | ((0x4000U 
                                                          & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                             << 9U)) 
                                                         | (0x3e00U 
                                                            & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                               >> 2U))))));
    VL_ASSIGNSEL_WI(343,17,0x78U, vlSelf->sh4_top__DOT__core__DOT__e_n, 
                    ((0x1f000U & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                  << 6U)) | ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                            << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                      >> 0x1fU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                            << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                      >> 0x1fU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                            << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                      >> 0x1fU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                            << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                      >> 0x1fU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                         << 1U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                                   >> 0x1fU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__mk = 0U;
                    if ((0x800U & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__u[1U])) {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__mk 
                            = (0xfffU & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__mk) 
                                         | ((IData)(1U) 
                                            << (0xfU 
                                                & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__u[1U] 
                                                   >> 0xcU)))));
                    }
                    if ((0x20U & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__u[4U])) {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__mk 
                            = (0x200U | (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__mk));
                    }
                    if ((IData)((0xa80U == (0xbc0U 
                                            & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__u[4U])))) {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__mk 
                            = (1U | (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__mk));
                    }
                    if ((IData)((0U != (6U & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__u[1U])))) {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__mk 
                            = (1U | (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__mk));
                    }
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__Vfuncout 
                        = vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__mk;
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__15__Vfuncout))));
    vlSelf->sh4_top__DOT__core__DOT__e_n[3U] = ((0xff0003ffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__e_n[3U]) 
                                                | (0xfffffc00U 
                                                   & (((IData)(vlSelf->sh4_top__DOT__core__DOT____VdfgExtracted_h778379f7__0) 
                                                       << 0x12U) 
                                                      | ((IData)(vlSelf->sh4_top__DOT__core__DOT____VdfgExtracted_h7b9ce107__0) 
                                                         << 0xaU))));
    vlSelf->sh4_top__DOT__core__DOT__e_n[3U] = ((0xfffc3fffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__e_n[3U]) 
                                                | (0x3c000U 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__e_n[3U] 
                                                      & ((- (IData)(
                                                                    (1U 
                                                                     & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__ib0_ex))))) 
                                                         << 0xeU))));
    vlSelf->sh4_top__DOT__core__DOT__e_n[2U] = ((0x3ffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__e_n[2U]) 
                                                | (((1U 
                                                     == 
                                                     (3U 
                                                      & (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                                         >> 0x1bU)))
                                                     ? vlSelf->sh4_top__DOT__core__DOT__gbr
                                                     : 
                                                    ((2U 
                                                      == 
                                                      (3U 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                                          >> 0x1bU)))
                                                      ? 0U
                                                      : vlSelf->sh4_top__DOT__core__DOT__bva)) 
                                                   << 0xaU));
    vlSelf->sh4_top__DOT__core__DOT__e_n[3U] = ((0xfffffc00U 
                                                 & vlSelf->sh4_top__DOT__core__DOT__e_n[3U]) 
                                                | (((1U 
                                                     == 
                                                     (3U 
                                                      & (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                                         >> 0x1bU)))
                                                     ? vlSelf->sh4_top__DOT__core__DOT__gbr
                                                     : 
                                                    ((2U 
                                                      == 
                                                      (3U 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                                          >> 0x1bU)))
                                                      ? 0U
                                                      : vlSelf->sh4_top__DOT__core__DOT__bva)) 
                                                   >> 0x16U));
    VL_ASSIGNSEL_WI(343,2,4U, vlSelf->sh4_top__DOT__core__DOT__e_n, 
                    ((0U != (3U & (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                   >> 0x1bU))) ? 0U
                      : ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__mp1 
                        = vlSelf->sh4_top__DOT__core__DOT__m_p1;
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__mp0 
                        = vlSelf->sh4_top__DOT__core__DOT__m_p0;
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__ex_i0 
                        = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                    >> 9U));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__ex_w0 
                        = sh4_top__DOT__core__DOT__ex_w0;
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__idx 
                        = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                    >> 0x1aU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__s_m0 
                        = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__ex_w0) 
                           & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__ex_i0) 
                              == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__idx)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__s_w1 
                        = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__mp1 
                                    >> 0x26U)) & ((0x1fU 
                                                   & (IData)(
                                                             (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__mp1 
                                                              >> 0x20U))) 
                                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__idx)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__s_w0 
                        = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__mp0 
                                    >> 0x26U)) & ((0x1fU 
                                                   & (IData)(
                                                             (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__mp0 
                                                              >> 0x20U))) 
                                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__idx)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__Vfuncout 
                        = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__s_m0)
                            ? 1U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__s_w1)
                                     ? 3U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__s_w0)
                                              ? 2U : 0U)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__16__Vfuncout))));
    vlSelf->sh4_top__DOT__core__DOT__e_n[1U] = ((0x3ffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__e_n[1U]) 
                                                | (((0x40000000U 
                                                     & vlSelf->sh4_top__DOT__core__DOT__ib0[2U])
                                                     ? 
                                                    ((vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                                      << 1U) 
                                                     | (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                        >> 0x1fU))
                                                     : 
                                                    ((0x8000U 
                                                      & vlSelf->sh4_top__DOT__core__DOT__ib0[2U])
                                                      ? vlSelf->sh4_top__DOT__core__DOT__bvr
                                                      : vlSelf->sh4_top__DOT__core__DOT__bvb)) 
                                                   << 0xaU));
    vlSelf->sh4_top__DOT__core__DOT__e_n[2U] = ((0xfffffc00U 
                                                 & vlSelf->sh4_top__DOT__core__DOT__e_n[2U]) 
                                                | (((0x40000000U 
                                                     & vlSelf->sh4_top__DOT__core__DOT__ib0[2U])
                                                     ? 
                                                    ((vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                                      << 1U) 
                                                     | (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                        >> 0x1fU))
                                                     : 
                                                    ((0x8000U 
                                                      & vlSelf->sh4_top__DOT__core__DOT__ib0[2U])
                                                      ? vlSelf->sh4_top__DOT__core__DOT__bvr
                                                      : vlSelf->sh4_top__DOT__core__DOT__bvb)) 
                                                   >> 0x16U));
    VL_ASSIGNSEL_WI(343,2,2U, vlSelf->sh4_top__DOT__core__DOT__e_n, 
                    ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__ib0[2U])
                      ? 0U : ((0x8000U & vlSelf->sh4_top__DOT__core__DOT__ib0[2U])
                               ? ([&]() {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__mp1 
                            = vlSelf->sh4_top__DOT__core__DOT__m_p1;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__mp0 
                            = vlSelf->sh4_top__DOT__core__DOT__m_p0;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__ex_i0 
                            = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                        >> 9U));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__ex_w0 
                            = sh4_top__DOT__core__DOT__ex_w0;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__idx 
                            = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                        >> 0x10U));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__s_m0 
                            = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__ex_w0) 
                               & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__ex_i0) 
                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__idx)));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__s_w1 
                            = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__mp1 
                                        >> 0x26U)) 
                               & ((0x1fU & (IData)(
                                                   (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__mp1 
                                                    >> 0x20U))) 
                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__idx)));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__s_w0 
                            = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__mp0 
                                        >> 0x26U)) 
                               & ((0x1fU & (IData)(
                                                   (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__mp0 
                                                    >> 0x20U))) 
                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__idx)));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__s_m0)
                                ? 1U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__s_w1)
                                         ? 3U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__s_w0)
                                                  ? 2U
                                                  : 0U)));
                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__17__Vfuncout))
                               : ([&]() {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__mp1 
                            = vlSelf->sh4_top__DOT__core__DOT__m_p1;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__mp0 
                            = vlSelf->sh4_top__DOT__core__DOT__m_p0;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__ex_i0 
                            = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                        >> 9U));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__ex_w0 
                            = sh4_top__DOT__core__DOT__ex_w0;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__idx 
                            = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                        >> 0x15U));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__s_m0 
                            = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__ex_w0) 
                               & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__ex_i0) 
                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__idx)));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__s_w1 
                            = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__mp1 
                                        >> 0x26U)) 
                               & ((0x1fU & (IData)(
                                                   (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__mp1 
                                                    >> 0x20U))) 
                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__idx)));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__s_w0 
                            = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__mp0 
                                        >> 0x26U)) 
                               & ((0x1fU & (IData)(
                                                   (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__mp0 
                                                    >> 0x20U))) 
                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__idx)));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__s_m0)
                                ? 1U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__s_w1)
                                         ? 3U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__s_w0)
                                                  ? 2U
                                                  : 0U)));
                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__18__Vfuncout)))));
    if ((0x400U & vlSelf->sh4_top__DOT__core__DOT__ib0[5U])) {
        if ((0x100U & vlSelf->sh4_top__DOT__core__DOT__ib0[5U])) {
            if ((0x80U & vlSelf->sh4_top__DOT__core__DOT__ib0[5U])) {
                vlSelf->sh4_top__DOT__core__DOT__e_n[2U] 
                    = ((0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[2U]) 
                       | (0xfffffc00U & ((vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                          << 0xbU) 
                                         | (0x400U 
                                            & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                               >> 0x15U)))));
                vlSelf->sh4_top__DOT__core__DOT__e_n[3U] 
                    = ((0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[3U]) 
                       | (0x3ffU & (vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                    >> 0x15U)));
                vlSelf->sh4_top__DOT__core__DOT__e_n[0U] 
                    = (0xffffffcfU & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
                vlSelf->sh4_top__DOT__core__DOT__e_n[1U] 
                    = (0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[1U]);
                vlSelf->sh4_top__DOT__core__DOT__e_n[2U] 
                    = (0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[2U]);
                vlSelf->sh4_top__DOT__core__DOT__e_n[0U] 
                    = (0xfffffff3U & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
            } else if ((0x40U & vlSelf->sh4_top__DOT__core__DOT__ib0[5U])) {
                if ((1U & (~ (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                              >> 5U)))) {
                    vlSelf->sh4_top__DOT__core__DOT__e_n[2U] 
                        = ((0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[2U]) 
                           | (vlSelf->sh4_top__DOT__core__DOT__spc 
                              << 0xaU));
                    vlSelf->sh4_top__DOT__core__DOT__e_n[3U] 
                        = ((0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[3U]) 
                           | (vlSelf->sh4_top__DOT__core__DOT__spc 
                              >> 0x16U));
                    vlSelf->sh4_top__DOT__core__DOT__e_n[0U] 
                        = (0xffffffcfU & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
                    vlSelf->sh4_top__DOT__core__DOT__e_n[1U] 
                        = (0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[1U]);
                    vlSelf->sh4_top__DOT__core__DOT__e_n[2U] 
                        = (0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[2U]);
                    vlSelf->sh4_top__DOT__core__DOT__e_n[0U] 
                        = (0xfffffff3U & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
                }
            } else {
                vlSelf->sh4_top__DOT__core__DOT__e_n[1U] 
                    = ((0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[1U]) 
                       | (((IData)(4U) + ((vlSelf->sh4_top__DOT__core__DOT__ib0[8U] 
                                           << 0x1fU) 
                                          | (vlSelf->sh4_top__DOT__core__DOT__ib0[7U] 
                                             >> 1U))) 
                          << 0xaU));
                vlSelf->sh4_top__DOT__core__DOT__e_n[2U] 
                    = ((0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[2U]) 
                       | (((IData)(4U) + ((vlSelf->sh4_top__DOT__core__DOT__ib0[8U] 
                                           << 0x1fU) 
                                          | (vlSelf->sh4_top__DOT__core__DOT__ib0[7U] 
                                             >> 1U))) 
                          >> 0x16U));
                vlSelf->sh4_top__DOT__core__DOT__e_n[0U] 
                    = (0xfffffff3U & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
            }
        } else if ((0x80U & vlSelf->sh4_top__DOT__core__DOT__ib0[5U])) {
            if ((0x40U & vlSelf->sh4_top__DOT__core__DOT__ib0[5U])) {
                if ((0x20U & vlSelf->sh4_top__DOT__core__DOT__ib0[5U])) {
                    vlSelf->sh4_top__DOT__core__DOT__e_n[2U] 
                        = ((0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[2U]) 
                           | (vlSelf->sh4_top__DOT__core__DOT__pr_r 
                              << 0xaU));
                    vlSelf->sh4_top__DOT__core__DOT__e_n[3U] 
                        = ((0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[3U]) 
                           | (vlSelf->sh4_top__DOT__core__DOT__pr_r 
                              >> 0x16U));
                    vlSelf->sh4_top__DOT__core__DOT__e_n[0U] 
                        = (0xffffffcfU & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
                    vlSelf->sh4_top__DOT__core__DOT__e_n[1U] 
                        = (0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[1U]);
                    vlSelf->sh4_top__DOT__core__DOT__e_n[2U] 
                        = (0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[2U]);
                    vlSelf->sh4_top__DOT__core__DOT__e_n[0U] 
                        = (0xfffffff3U & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
                } else {
                    vlSelf->sh4_top__DOT__core__DOT__e_n[1U] 
                        = (0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[1U]);
                    vlSelf->sh4_top__DOT__core__DOT__e_n[2U] 
                        = (0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[2U]);
                    vlSelf->sh4_top__DOT__core__DOT__e_n[0U] 
                        = (0xfffffff3U & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
                }
            } else if ((0x20U & vlSelf->sh4_top__DOT__core__DOT__ib0[5U])) {
                vlSelf->sh4_top__DOT__core__DOT__e_n[1U] 
                    = (0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[1U]);
                vlSelf->sh4_top__DOT__core__DOT__e_n[2U] 
                    = (0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[2U]);
                vlSelf->sh4_top__DOT__core__DOT__e_n[0U] 
                    = (0xfffffff3U & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
            } else {
                vlSelf->sh4_top__DOT__core__DOT__e_n[2U] 
                    = ((0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[2U]) 
                       | (0xfffffc00U & ((vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                          << 0xbU) 
                                         | (0x400U 
                                            & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                               >> 0x15U)))));
                vlSelf->sh4_top__DOT__core__DOT__e_n[3U] 
                    = ((0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[3U]) 
                       | (0x3ffU & (vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                    >> 0x15U)));
                vlSelf->sh4_top__DOT__core__DOT__e_n[0U] 
                    = (0xffffffcfU & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
                vlSelf->sh4_top__DOT__core__DOT__e_n[1U] 
                    = (0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[1U]);
                vlSelf->sh4_top__DOT__core__DOT__e_n[2U] 
                    = (0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[2U]);
                vlSelf->sh4_top__DOT__core__DOT__e_n[0U] 
                    = (0xfffffff3U & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
            }
        } else {
            vlSelf->sh4_top__DOT__core__DOT__e_n[2U] 
                = ((0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[2U]) 
                   | (0xfffffc00U & ((vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                      << 0xbU) | (0x400U 
                                                  & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                     >> 0x15U)))));
            vlSelf->sh4_top__DOT__core__DOT__e_n[3U] 
                = ((0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[3U]) 
                   | (0x3ffU & (vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                >> 0x15U)));
            vlSelf->sh4_top__DOT__core__DOT__e_n[0U] 
                = (0xffffffcfU & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
            vlSelf->sh4_top__DOT__core__DOT__e_n[1U] 
                = (0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[1U]);
            vlSelf->sh4_top__DOT__core__DOT__e_n[2U] 
                = (0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[2U]);
            vlSelf->sh4_top__DOT__core__DOT__e_n[0U] 
                = (0xfffffff3U & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
        }
    }
    if ((2U == (7U & (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                      >> 0x18U)))) {
        vlSelf->sh4_top__DOT__core__DOT__e_n[0U] = 
            ((0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]) 
             | (vlSelf->sh4_top__DOT__core__DOT__bvr 
                << 0xaU));
        vlSelf->sh4_top__DOT__core__DOT__e_n[1U] = 
            ((0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[1U]) 
             | (vlSelf->sh4_top__DOT__core__DOT__bvr 
                >> 0x16U));
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__mp1 
            = vlSelf->sh4_top__DOT__core__DOT__m_p1;
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__mp0 
            = vlSelf->sh4_top__DOT__core__DOT__m_p0;
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__ex_i0 
            = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                        >> 9U));
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__ex_w0 
            = sh4_top__DOT__core__DOT__ex_w0;
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__idx 
            = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                        >> 0x10U));
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__s_m0 
            = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__ex_w0) 
               & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__ex_i0) 
                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__idx)));
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__s_w1 
            = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__mp1 
                        >> 0x26U)) & ((0x1fU & (IData)(
                                                       (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__mp1 
                                                        >> 0x20U))) 
                                      == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__idx)));
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__s_w0 
            = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__mp0 
                        >> 0x26U)) & ((0x1fU & (IData)(
                                                       (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__mp0 
                                                        >> 0x20U))) 
                                      == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__idx)));
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__Vfuncout 
            = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__s_m0)
                ? 1U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__s_w1)
                         ? 3U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__s_w0)
                                  ? 2U : 0U)));
        vlSelf->sh4_top__DOT__core__DOT__e_n[0U] = 
            ((0xfffffffcU & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]) 
             | (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__19__Vfuncout));
    } else if ((1U == (7U & (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                             >> 0x18U)))) {
        vlSelf->sh4_top__DOT__core__DOT__e_n[0U] = 
            ((0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]) 
             | (0xfffffc00U & ((vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                << 0xbU) | (0x400U 
                                            & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                               >> 0x15U)))));
        vlSelf->sh4_top__DOT__core__DOT__e_n[1U] = 
            ((0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[1U]) 
             | (0x3ffU & (vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                          >> 0x15U)));
        vlSelf->sh4_top__DOT__core__DOT__e_n[0U] = 
            (0xfffffffcU & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
    } else if ((3U == (7U & (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                             >> 0x18U)))) {
        vlSelf->sh4_top__DOT__core__DOT__e_n[0U] = 
            ((0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]) 
             | (((0U == (3U & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                               >> 0x17U))) ? 0xffffffffU
                  : ((1U == (3U & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                   >> 0x17U))) ? 0xfffffffeU
                      : 0xfffffffcU)) << 0xaU));
        vlSelf->sh4_top__DOT__core__DOT__e_n[1U] = 
            ((0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[1U]) 
             | (((0U == (3U & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                               >> 0x17U))) ? 0xffffffffU
                  : ((1U == (3U & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                   >> 0x17U))) ? 0xfffffffeU
                      : 0xfffffffcU)) >> 0x16U));
        vlSelf->sh4_top__DOT__core__DOT__e_n[0U] = 
            (0xfffffffcU & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
    } else {
        vlSelf->sh4_top__DOT__core__DOT__e_n[0U] = 
            (0x3ffU & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
        vlSelf->sh4_top__DOT__core__DOT__e_n[1U] = 
            (0xfffffc00U & vlSelf->sh4_top__DOT__core__DOT__e_n[1U]);
        vlSelf->sh4_top__DOT__core__DOT__e_n[0U] = 
            (0xfffffffcU & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]);
    }
    vlSelf->sh4_top__DOT__core__DOT__e_n[0U] = ((0xfffffcffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]) 
                                                | (0x300U 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__e_n[0U] 
                                                      << 4U)));
    vlSelf->sh4_top__DOT__core__DOT__e_n[0U] = ((0xffffff3fU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]) 
                                                | (0xc0U 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__e_n[0U] 
                                                      << 4U)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__t[0U] 
        = (0x3fffffffffffffULL & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5
                                  [0U] ? (- vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5
                                          [0U]) : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5
                                  [0U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__t[1U] 
        = (0x3fffffffffffffULL & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5
                                  [1U] ? (- vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5
                                          [1U]) : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5
                                  [1U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__t[2U] 
        = (0x3fffffffffffffULL & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5
                                  [2U] ? (- vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5
                                          [2U]) : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5
                                  [2U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__t[3U] 
        = (0x3fffffffffffffULL & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5
                                  [3U] ? (- vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5
                                          [3U]) : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5
                                  [3U]));
    vlSelf->sh4_top__DOT____Vcellinp__dc__m_last = 
        ((IData)(vlSelf->trc_v) & (vlSelf->sh4_top__DOT__core__DOT__m[4U] 
                                   >> 9U));
    vlSelf->sh4_top__DOT__dc__DOT__push = ((7U != (7U 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                                      >> 0x10U))) 
                                           & (IData)(vlSelf->sh4_top__DOT__dc__DOT__st_commit));
    vlSelf->sh4_top__DOT__dc__DOT____VdfgExtracted_h0bdea7aa__0 
        = ((IData)(vlSelf->sh4_top__DOT__dc__DOT__st_commit) 
           & (IData)(vlSelf->sh4_top__DOT__dc__DOT__st_hit));
    vlSelf->sh4_top__DOT__dc__DOT____VdfgExtracted_h503d5018__0 
        = ((IData)(vlSelf->sh4_top__DOT__dc__DOT__ocbi_commit) 
           & (IData)(vlSelf->sh4_top__DOT__dc__DOT__st_hit));
    vlSelf->sh4_top__DOT__core__DOT__dq_load = (((0U 
                                                  != (IData)(vlSelf->sh4_top__DOT__core__DOT__qc)) 
                                                 | (IData)(vlSelf->sh4_top__DOT__core__DOT__byp)) 
                                                & (((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__dq_v)) 
                                                    | (IData)(vlSelf->sh4_top__DOT__core__DOT__dec_take)) 
                                                   & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__fe_redir)) 
                                                      & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start)))));
    vlSelf->sh4_top__DOT__ic__DOT__ra_addr = ((3U == (IData)(vlSelf->sh4_top__DOT__ic__DOT__st))
                                               ? vlSelf->sh4_top__DOT__ic__DOT__a_addr
                                               : vlSelf->sh4_top__DOT__if_addr);
    vlSelf->sh4_top__DOT__core__DOT__f_infl_n = (7U 
                                                 & (((IData)(vlSelf->sh4_top__DOT__core__DOT__f_infl) 
                                                     + 
                                                     ((IData)(vlSelf->sh4_top__DOT__if_req) 
                                                      & (IData)(vlSelf->sh4_top__DOT__if_ready))) 
                                                    - (IData)(vlSelf->sh4_top__DOT__if_rvalid)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres5 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres4;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl5 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl4;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp5 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp4;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v5 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v4) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->ret_n = ((IData)(vlSelf->sh4_top__DOT____Vcellinp__dc__m_last)
                      ? 1U : 0U);
    vlSelf->sh4_top__DOT__dc__DOT__dw_en_od = 0U;
    vlSelf->sh4_top__DOT__dc__DOT__dw_en_ev = 0U;
    vlSelf->sh4_top__DOT__dc__DOT__tag_we = 0U;
    vlSelf->sh4_top__DOT__dc__DOT__tag_wd = 0U;
    vlSelf->sh4_top__DOT__dc__DOT__tag_wa = vlSelf->sh4_top__DOT__dc__DOT__fill_idx;
    if (((3U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__st)) 
         & (IData)(vlSelf->sh4_top__DOT__dc__DOT__kind_fill))) {
        vlSelf->sh4_top__DOT__dc__DOT__dw_en_od = vlSelf->sh4_top__DOT__d_rd_valid;
        vlSelf->sh4_top__DOT__dc__DOT__dw_en_ev = vlSelf->sh4_top__DOT__d_rd_valid;
        if (((IData)(vlSelf->sh4_top__DOT__d_rd_valid) 
             & (IData)(vlSelf->rd_last))) {
            vlSelf->sh4_top__DOT__dc__DOT__tag_we = 1U;
            vlSelf->sh4_top__DOT__dc__DOT__tag_wd = 
                (0x8000U | (IData)(vlSelf->sh4_top__DOT__dc__DOT__fill_tag));
            vlSelf->sh4_top__DOT__dc__DOT__tag_wa = vlSelf->sh4_top__DOT__dc__DOT__fill_idx;
        }
    } else {
        if ((4U != (IData)(vlSelf->sh4_top__DOT__dc__DOT__st))) {
            if (vlSelf->sh4_top__DOT__dc__DOT____VdfgExtracted_h0bdea7aa__0) {
                vlSelf->sh4_top__DOT__dc__DOT__dw_en_od 
                    = (1U & (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                             >> 0x15U));
                vlSelf->sh4_top__DOT__dc__DOT__dw_en_ev 
                    = (1U & (~ (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                >> 0x15U)));
            }
        }
        if ((4U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__st))) {
            vlSelf->sh4_top__DOT__dc__DOT__tag_we = 1U;
            vlSelf->sh4_top__DOT__dc__DOT__tag_wd = 0U;
            vlSelf->sh4_top__DOT__dc__DOT__tag_wa = vlSelf->sh4_top__DOT__dc__DOT__inv_cnt;
        } else if (vlSelf->sh4_top__DOT__dc__DOT____VdfgExtracted_h503d5018__0) {
            vlSelf->sh4_top__DOT__dc__DOT__tag_we = 1U;
            vlSelf->sh4_top__DOT__dc__DOT__tag_wd = 0U;
            vlSelf->sh4_top__DOT__dc__DOT__tag_wa = 
                (0x1ffU & ((vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                            << 8U) | (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                      >> 0x18U)));
        }
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres4 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl4 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp4 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp3;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v4 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v3) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp3 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp2;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v3 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v2) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_res;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_fl;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp2 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_v;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v2 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v1) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_snan = 0U;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_qnan = 0U;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_den = 0U;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_pinf = 0U;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_ninf = 0U;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__inf0 = 0U;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__allz = 1U;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__zs = 1U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pinf[0U] 
        = ((2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
            [0U]) | (2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                     [0U]));
    if (((4U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
          [0U]) | (4U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                   [0U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_snan = 1U;
    }
    if (((3U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
          [0U]) | (3U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                   [0U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_qnan = 1U;
    }
    if (((5U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
          [0U]) | (5U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                   [0U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_den = 1U;
    }
    if ((((2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
           [0U]) & (0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                    [0U])) | ((0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
                               [0U]) & (2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                                        [0U])))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__inf0 = 1U;
    }
    if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pinf
         [0U] & (~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
                 [0U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_pinf = 1U;
    }
    if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pinf
         [0U] & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
         [0U])) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_ninf = 1U;
    }
    if ((1U & (~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1
               [0U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__allz = 0U;
    }
    if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1
         [0U] & (~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
                 [0U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__zs = 0U;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pinf[1U] 
        = ((2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
            [1U]) | (2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                     [1U]));
    if (((4U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
          [1U]) | (4U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                   [1U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_snan = 1U;
    }
    if (((3U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
          [1U]) | (3U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                   [1U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_qnan = 1U;
    }
    if (((5U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
          [1U]) | (5U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                   [1U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_den = 1U;
    }
    if ((((2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
           [1U]) & (0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                    [1U])) | ((0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
                               [1U]) & (2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                                        [1U])))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__inf0 = 1U;
    }
    if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pinf
         [1U] & (~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
                 [1U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_pinf = 1U;
    }
    if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pinf
         [1U] & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
         [1U])) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_ninf = 1U;
    }
    if ((1U & (~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1
               [1U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__allz = 0U;
    }
    if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1
         [1U] & (~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
                 [1U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__zs = 0U;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pinf[2U] 
        = ((2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
            [2U]) | (2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                     [2U]));
    if (((4U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
          [2U]) | (4U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                   [2U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_snan = 1U;
    }
    if (((3U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
          [2U]) | (3U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                   [2U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_qnan = 1U;
    }
    if (((5U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
          [2U]) | (5U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                   [2U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_den = 1U;
    }
    if ((((2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
           [2U]) & (0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                    [2U])) | ((0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
                               [2U]) & (2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                                        [2U])))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__inf0 = 1U;
    }
    if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pinf
         [2U] & (~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
                 [2U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_pinf = 1U;
    }
    if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pinf
         [2U] & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
         [2U])) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_ninf = 1U;
    }
    if ((1U & (~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1
               [2U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__allz = 0U;
    }
    if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1
         [2U] & (~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
                 [2U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__zs = 0U;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pinf[3U] 
        = ((2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
            [3U]) | (2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                     [3U]));
    if (((4U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
          [3U]) | (4U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                   [3U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_snan = 1U;
    }
    if (((3U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
          [3U]) | (3U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                   [3U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_qnan = 1U;
    }
    if (((5U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
          [3U]) | (5U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                   [3U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_den = 1U;
    }
    if ((((2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
           [3U]) & (0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                    [3U])) | ((0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
                               [3U]) & (2U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                                        [3U])))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__inf0 = 1U;
    }
    if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pinf
         [3U] & (~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
                 [3U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_pinf = 1U;
    }
    if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pinf
         [3U] & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
         [3U])) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_ninf = 1U;
    }
    if ((1U & (~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1
               [3U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__allz = 0U;
    }
    if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1
         [3U] & (~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1
                 [3U]))) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__zs = 0U;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_v = 1U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_res = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_fl = 0U;
    if (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_snan) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_res = 0x7fbfffffU;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_fl 
            = (0x10U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_fl));
    } else if (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_qnan) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_res = 0x7fbfffffU;
    } else if (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_den) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_fl 
            = (0x20U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_fl));
    } else if (((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__inf0) 
                | ((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_pinf) 
                   & (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_ninf)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_res = 0x7fbfffffU;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_fl 
            = (0x10U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_fl));
    } else if (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_pinf) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_res = 0x7f800000U;
    } else if (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__any_ninf) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_res = 0xff800000U;
    } else if (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__allz) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_res 
            = ((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__zs) 
               << 0x1fU);
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_v = 0U;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v1 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_v) 
           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rst_any)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_v 
        = vlSelf->__Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_v;
}

void Vsh4_top___024root___eval_triggers__act(Vsh4_top___024root* vlSelf);

bool Vsh4_top___024root___eval_phase__act(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_phase__act\n"); );
    // Init
    VlTriggerVec<1> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vsh4_top___024root___eval_triggers__act(vlSelf);
    __VactExecute = vlSelf->__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelf->__VactTriggered, vlSelf->__VnbaTriggered);
        vlSelf->__VnbaTriggered.thisOr(vlSelf->__VactTriggered);
        Vsh4_top___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

void Vsh4_top___024root___eval_nba(Vsh4_top___024root* vlSelf);

bool Vsh4_top___024root___eval_phase__nba(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_phase__nba\n"); );
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelf->__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vsh4_top___024root___eval_nba(vlSelf);
        vlSelf->__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsh4_top___024root___dump_triggers__ico(Vsh4_top___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vsh4_top___024root___dump_triggers__nba(Vsh4_top___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vsh4_top___024root___dump_triggers__act(Vsh4_top___024root* vlSelf);
#endif  // VL_DEBUG

void Vsh4_top___024root___eval(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval\n"); );
    // Init
    IData/*31:0*/ __VicoIterCount;
    CData/*0:0*/ __VicoContinue;
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VicoIterCount = 0U;
    vlSelf->__VicoFirstIteration = 1U;
    __VicoContinue = 1U;
    while (__VicoContinue) {
        if (VL_UNLIKELY((0x64U < __VicoIterCount))) {
#ifdef VL_DEBUG
            Vsh4_top___024root___dump_triggers__ico(vlSelf);
#endif
            VL_FATAL_MT("../rtl/sh4_top.sv", 3, "", "Input combinational region did not converge.");
        }
        __VicoIterCount = ((IData)(1U) + __VicoIterCount);
        __VicoContinue = 0U;
        if (Vsh4_top___024root___eval_phase__ico(vlSelf)) {
            __VicoContinue = 1U;
        }
        vlSelf->__VicoFirstIteration = 0U;
    }
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vsh4_top___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("../rtl/sh4_top.sv", 3, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelf->__VactIterCount = 0U;
        vlSelf->__VactContinue = 1U;
        while (vlSelf->__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelf->__VactIterCount))) {
#ifdef VL_DEBUG
                Vsh4_top___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("../rtl/sh4_top.sv", 3, "", "Active region did not converge.");
            }
            vlSelf->__VactIterCount = ((IData)(1U) 
                                       + vlSelf->__VactIterCount);
            vlSelf->__VactContinue = 0U;
            if (Vsh4_top___024root___eval_phase__act(vlSelf)) {
                vlSelf->__VactContinue = 1U;
            }
        }
        if (Vsh4_top___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vsh4_top___024root___eval_debug_assertions(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_debug_assertions\n"); );
    // Body
    if (VL_UNLIKELY((vlSelf->clk & 0xfeU))) {
        Verilated::overWidthError("clk");}
    if (VL_UNLIKELY((vlSelf->rst_n & 0xfeU))) {
        Verilated::overWidthError("rst_n");}
    if (VL_UNLIKELY((vlSelf->man_rst_n & 0xfeU))) {
        Verilated::overWidthError("man_rst_n");}
    if (VL_UNLIKELY((vlSelf->big_endian & 0xfeU))) {
        Verilated::overWidthError("big_endian");}
    if (VL_UNLIKELY((vlSelf->irq_req & 0xfeU))) {
        Verilated::overWidthError("irq_req");}
    if (VL_UNLIKELY((vlSelf->irq_lvl & 0xf0U))) {
        Verilated::overWidthError("irq_lvl");}
    if (VL_UNLIKELY((vlSelf->irq_code & 0xf000U))) {
        Verilated::overWidthError("irq_code");}
    if (VL_UNLIKELY((vlSelf->nmi_req & 0xfeU))) {
        Verilated::overWidthError("nmi_req");}
    if (VL_UNLIKELY((vlSelf->nmi_bl_en & 0xfeU))) {
        Verilated::overWidthError("nmi_bl_en");}
    if (VL_UNLIKELY((vlSelf->rd_ready & 0xfeU))) {
        Verilated::overWidthError("rd_ready");}
    if (VL_UNLIKELY((vlSelf->rd_valid & 0xfeU))) {
        Verilated::overWidthError("rd_valid");}
    if (VL_UNLIKELY((vlSelf->rd_last & 0xfeU))) {
        Verilated::overWidthError("rd_last");}
    if (VL_UNLIKELY((vlSelf->wr_ready & 0xfeU))) {
        Verilated::overWidthError("wr_ready");}
}
#endif  // VL_DEBUG
