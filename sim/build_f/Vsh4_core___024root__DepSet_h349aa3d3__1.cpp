// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_core.h for the primary calling header

#include "Vsh4_core__pch.h"
#include "Vsh4_core___024root.h"

extern const VlWide<14>/*447:0*/ Vsh4_core__ConstPool__CONST_hb6a272d7_0;

VL_INLINE_OPT void Vsh4_core___024root___ico_comb__TOP__0(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___ico_comb__TOP__0\n"); );
    // Init
    IData/*31:0*/ __Vtemp_8;
    IData/*31:0*/ __Vtemp_9;
    // Body
    vlSelf->sh4_core__DOT__e_n[0U] = Vsh4_core__ConstPool__CONST_hb6a272d7_0[0U];
    vlSelf->sh4_core__DOT__e_n[1U] = Vsh4_core__ConstPool__CONST_hb6a272d7_0[1U];
    vlSelf->sh4_core__DOT__e_n[2U] = Vsh4_core__ConstPool__CONST_hb6a272d7_0[2U];
    vlSelf->sh4_core__DOT__e_n[3U] = Vsh4_core__ConstPool__CONST_hb6a272d7_0[3U];
    vlSelf->sh4_core__DOT__e_n[4U] = Vsh4_core__ConstPool__CONST_hb6a272d7_0[4U];
    vlSelf->sh4_core__DOT__e_n[5U] = Vsh4_core__ConstPool__CONST_hb6a272d7_0[5U];
    vlSelf->sh4_core__DOT__e_n[6U] = Vsh4_core__ConstPool__CONST_hb6a272d7_0[6U];
    vlSelf->sh4_core__DOT__e_n[7U] = Vsh4_core__ConstPool__CONST_hb6a272d7_0[7U];
    vlSelf->sh4_core__DOT__e_n[8U] = Vsh4_core__ConstPool__CONST_hb6a272d7_0[8U];
    vlSelf->sh4_core__DOT__e_n[9U] = Vsh4_core__ConstPool__CONST_hb6a272d7_0[9U];
    vlSelf->sh4_core__DOT__e_n[0xaU] = Vsh4_core__ConstPool__CONST_hb6a272d7_0[0xaU];
    vlSelf->sh4_core__DOT__e_n[0xbU] = Vsh4_core__ConstPool__CONST_hb6a272d7_0[0xbU];
    vlSelf->sh4_core__DOT__e_n[0xcU] = Vsh4_core__ConstPool__CONST_hb6a272d7_0[0xcU];
    vlSelf->sh4_core__DOT__e_n[0xdU] = Vsh4_core__ConstPool__CONST_hb6a272d7_0[0xdU];
    vlSelf->sh4_core__DOT__e_n[7U] = ((0x7ffffU & vlSelf->sh4_core__DOT__e_n[7U]) 
                                      | (0xfff80000U 
                                         & (vlSelf->sh4_core__DOT__ib0[7U] 
                                            << 2U)));
    vlSelf->sh4_core__DOT__e_n[8U] = (((0x7fffcU & 
                                        (vlSelf->sh4_core__DOT__ib0[8U] 
                                         << 2U)) | 
                                       (vlSelf->sh4_core__DOT__ib0[7U] 
                                        >> 0x1eU)) 
                                      | (vlSelf->sh4_core__DOT__u[0U] 
                                         << 0x13U));
    vlSelf->sh4_core__DOT__e_n[9U] = ((vlSelf->sh4_core__DOT__u[0U] 
                                       >> 0xdU) | (
                                                   vlSelf->sh4_core__DOT__u[1U] 
                                                   << 0x13U));
    vlSelf->sh4_core__DOT__e_n[0xaU] = ((vlSelf->sh4_core__DOT__u[1U] 
                                         >> 0xdU) | 
                                        (vlSelf->sh4_core__DOT__u[2U] 
                                         << 0x13U));
    vlSelf->sh4_core__DOT__e_n[0xbU] = ((vlSelf->sh4_core__DOT__u[2U] 
                                         >> 0xdU) | 
                                        (vlSelf->sh4_core__DOT__u[3U] 
                                         << 0x13U));
    vlSelf->sh4_core__DOT__e_n[0xcU] = ((vlSelf->sh4_core__DOT__u[3U] 
                                         >> 0xdU) | 
                                        (vlSelf->sh4_core__DOT__u[4U] 
                                         << 0x13U));
    vlSelf->sh4_core__DOT__e_n[0xdU] = (0xfU & ((0x7fff8U 
                                                 & ((IData)(vlSelf->sh4_core__DOT__iss) 
                                                    << 3U)) 
                                                | (vlSelf->sh4_core__DOT__u[4U] 
                                                   >> 0xdU)));
    vlSelf->sh4_core__DOT__e_n[7U] = ((0xfff8ffffU 
                                       & vlSelf->sh4_core__DOT__e_n[7U]) 
                                      | (0xffff0000U 
                                         & ((0x40000U 
                                             & (vlSelf->sh4_core__DOT__ib0[5U] 
                                                << 3U)) 
                                            | ((0x20000U 
                                                & (vlSelf->sh4_core__DOT__ib0[0U] 
                                                   << 0x11U)) 
                                               | ((IData)(vlSelf->sh4_core__DOT__ib0_ex) 
                                                  << 0x10U)))));
    VL_ASSIGNSEL_WI(420,6,0xeaU, vlSelf->sh4_core__DOT__e_n, 
                    ((([&]() {
                        vlSelf->__Vfunc_ecode_c__37__c 
                            = vlSelf->sh4_core__DOT__ib0_ecode;
                        vlSelf->__Vfunc_ecode_c__37__Vfuncout 
                            = ((0x10U & ((IData)(vlSelf->__Vfunc_ecode_c__37__c) 
                                         >> 7U)) | 
                               (0xfU & ((IData)(vlSelf->__Vfunc_ecode_c__37__c) 
                                        >> 5U)));
                    }(), (IData)(vlSelf->__Vfunc_ecode_c__37__Vfuncout)) 
                      << 1U) | (1U & ((vlSelf->sh4_core__DOT__ib0[0U] 
                                       >> 5U) | (IData)(vlSelf->sh4_core__DOT__jp_iss)))));
    vlSelf->sh4_core__DOT__e_n[7U] = ((0xfffffc00U 
                                       & vlSelf->sh4_core__DOT__e_n[7U]) 
                                      | (0x3ffU & (
                                                   vlSelf->sh4_core__DOT__ib0[0U] 
                                                   >> 6U)));
    vlSelf->sh4_core__DOT__e_n[6U] = ((0xe00007ffU 
                                       & vlSelf->sh4_core__DOT__e_n[6U]) 
                                      | (0xfffff800U 
                                         & (((IData)(vlSelf->sh4_core__DOT____VdfgExtracted_h56ada434__0) 
                                             << 0x11U) 
                                            | ((IData)(vlSelf->sh4_core__DOT____VdfgExtracted_h778e27c4__0) 
                                               << 0xbU))));
    vlSelf->sh4_core__DOT__e_n[5U] = ((0xffffc03fU 
                                       & vlSelf->sh4_core__DOT__e_n[5U]) 
                                      | ((IData)(vlSelf->sh4_core__DOT____VdfgExtracted_hda1ce87d__0) 
                                         << 6U));
    vlSelf->sh4_core__DOT__e_n[5U] = ((0xffffc3ffU 
                                       & vlSelf->sh4_core__DOT__e_n[5U]) 
                                      | (0x3c00U & 
                                         (vlSelf->sh4_core__DOT__e_n[5U] 
                                          & ((- (IData)(
                                                        (1U 
                                                         & (~ (IData)(vlSelf->sh4_core__DOT__ib0_ex))))) 
                                             << 0xaU))));
    vlSelf->sh4_core__DOT__e_n[5U] = ((0xffffffcfU 
                                       & vlSelf->sh4_core__DOT__e_n[5U]) 
                                      | (((2U == (7U 
                                                  & (vlSelf->sh4_core__DOT__ib0[6U] 
                                                     >> 2U)))
                                           ? ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__pser_o)
                                               ? 0U
                                               : 2U)
                                           : ((1U == 
                                               (7U 
                                                & (vlSelf->sh4_core__DOT__ib0[6U] 
                                                   >> 2U)))
                                               ? 1U
                                               : 0U)) 
                                         << 4U));
    vlSelf->sh4_core__DOT__e_n[4U] = ((0x7fffffffU 
                                       & vlSelf->sh4_core__DOT__e_n[4U]) 
                                      | ((8U == (IData)(vlSelf->sh4_core__DOT__dbg_ifop)) 
                                         << 0x1fU));
    vlSelf->sh4_core__DOT__e_n[5U] = ((0xfffffff0U 
                                       & vlSelf->sh4_core__DOT__e_n[5U]) 
                                      | (0x7fffffffU 
                                         & (((0x7ffffff8U 
                                              & ((8U 
                                                  == (IData)(vlSelf->sh4_core__DOT__dbg_ifop)) 
                                                 << 3U)) 
                                             | (0x7ffffffcU 
                                                & ((7U 
                                                    == (IData)(vlSelf->sh4_core__DOT__dbg_ifop)) 
                                                   << 2U))) 
                                            | ((((1U 
                                                  == (IData)(vlSelf->sh4_core__DOT__dbg_ifop)) 
                                                 | (8U 
                                                    == (IData)(vlSelf->sh4_core__DOT__dbg_ifop)))
                                                 ? 0U
                                                 : 
                                                ((2U 
                                                  == (IData)(vlSelf->sh4_core__DOT__dbg_ifop))
                                                  ? 1U
                                                  : 
                                                 ((3U 
                                                   == (IData)(vlSelf->sh4_core__DOT__dbg_ifop))
                                                   ? 2U
                                                   : 3U))) 
                                               | ((8U 
                                                   == (IData)(vlSelf->sh4_core__DOT__dbg_ifop)) 
                                                  >> 1U)))));
    vlSelf->sh4_core__DOT__e_n[4U] = ((0xbfffffffU 
                                       & vlSelf->sh4_core__DOT__e_n[4U]) 
                                      | (0xc0000000U 
                                         & ((((IData)(vlSelf->sh4_core__DOT__iss) 
                                              << 0x1eU) 
                                             & (vlSelf->sh4_core__DOT__u[0U] 
                                                << 7U)) 
                                            & ((~ (
                                                   (1U 
                                                    == 
                                                    (7U 
                                                     & (vlSelf->sh4_core__DOT__ib0[6U] 
                                                        >> 2U))) 
                                                   | (IData)(
                                                             ((8U 
                                                               == 
                                                               (0x1cU 
                                                                & vlSelf->sh4_core__DOT__ib0[6U])) 
                                                              & (~ (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__pser_o)))))) 
                                               << 0x1eU))));
    vlSelf->sh4_core__DOT__e_n[4U] = ((0xf3ffffffU 
                                       & vlSelf->sh4_core__DOT__e_n[4U]) 
                                      | (0xfc000000U 
                                         & ((0x8000000U 
                                             & (vlSelf->sh4_core__DOT__ib0[5U] 
                                                << 4U)) 
                                            | (0x4000000U 
                                               & (vlSelf->sh4_core__DOT__ib0[6U] 
                                                  << 0x15U)))));
    vlSelf->sh4_core__DOT__e_n[4U] = ((0xdfffffffU 
                                       & vlSelf->sh4_core__DOT__e_n[4U]) 
                                      | (((((IData)(vlSelf->sh4_core__DOT__iss) 
                                            & (8U == 
                                               (0x1cU 
                                                & vlSelf->sh4_core__DOT__ib0[6U]))) 
                                           & (~ (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__pser_o))) 
                                          & ((((((1U 
                                                  == 
                                                  (0x1fU 
                                                   & (vlSelf->sh4_core__DOT__u[0U] 
                                                      >> 0x11U))) 
                                                 | (2U 
                                                    == 
                                                    (0x1fU 
                                                     & (vlSelf->sh4_core__DOT__u[0U] 
                                                        >> 0x11U)))) 
                                                | (3U 
                                                   == 
                                                   (0x1fU 
                                                    & (vlSelf->sh4_core__DOT__u[0U] 
                                                       >> 0x11U)))) 
                                               | (0xaU 
                                                  == 
                                                  (0x1fU 
                                                   & (vlSelf->sh4_core__DOT__u[0U] 
                                                      >> 0x11U)))) 
                                              | (7U 
                                                 == 
                                                 (0x1fU 
                                                  & (vlSelf->sh4_core__DOT__u[0U] 
                                                     >> 0x11U)))) 
                                             | (8U 
                                                == 
                                                (0x1fU 
                                                 & (vlSelf->sh4_core__DOT__u[0U] 
                                                    >> 0x11U))))) 
                                         << 0x1dU));
    vlSelf->sh4_core__DOT__e_n[4U] = (0xefffffffU & 
                                      vlSelf->sh4_core__DOT__e_n[4U]);
    vlSelf->sh4_core__DOT__e_n[2U] = ((0x3ffffffU & 
                                       vlSelf->sh4_core__DOT__e_n[2U]) 
                                      | (((1U == (3U 
                                                  & (vlSelf->sh4_core__DOT__ib0[5U] 
                                                     >> 0x13U)))
                                           ? vlSelf->sh4_core__DOT__gbr
                                           : ((2U == 
                                               (3U 
                                                & (vlSelf->sh4_core__DOT__ib0[5U] 
                                                   >> 0x13U)))
                                               ? 0U
                                               : vlSelf->sh4_core__DOT__bva)) 
                                         << 0x1aU));
    vlSelf->sh4_core__DOT__e_n[3U] = ((0xfc000000U 
                                       & vlSelf->sh4_core__DOT__e_n[3U]) 
                                      | (((1U == (3U 
                                                  & (vlSelf->sh4_core__DOT__ib0[5U] 
                                                     >> 0x13U)))
                                           ? vlSelf->sh4_core__DOT__gbr
                                           : ((2U == 
                                               (3U 
                                                & (vlSelf->sh4_core__DOT__ib0[5U] 
                                                   >> 0x13U)))
                                               ? 0U
                                               : vlSelf->sh4_core__DOT__bva)) 
                                         >> 6U));
    VL_ASSIGNSEL_WI(420,2,4U, vlSelf->sh4_core__DOT__e_n, 
                    ((0U != (3U & (vlSelf->sh4_core__DOT__ib0[5U] 
                                   >> 0x13U))) ? 0U
                      : ([&]() {
                    vlSelf->__Vfunc_sh4_core__DOT__fsel__38__mp1 
                        = vlSelf->sh4_core__DOT__m_p1;
                    vlSelf->__Vfunc_sh4_core__DOT__fsel__38__mp0 
                        = vlSelf->sh4_core__DOT__m_p0;
                    vlSelf->__Vfunc_sh4_core__DOT__fsel__38__ex_i0 
                        = (0x1fU & (vlSelf->sh4_core__DOT__e[7U] 
                                    >> 5U));
                    vlSelf->__Vfunc_sh4_core__DOT__fsel__38__ex_w0 
                        = vlSelf->sh4_core__DOT__ex_w0;
                    vlSelf->__Vfunc_sh4_core__DOT__fsel__38__idx 
                        = (0x1fU & (vlSelf->sh4_core__DOT__ib0[0U] 
                                    >> 0x1aU));
                    vlSelf->__Vfunc_sh4_core__DOT__fsel__38__s_m0 
                        = ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__38__ex_w0) 
                           & ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__38__ex_i0) 
                              == (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__38__idx)));
                    vlSelf->__Vfunc_sh4_core__DOT__fsel__38__s_w1 
                        = ((IData)((vlSelf->__Vfunc_sh4_core__DOT__fsel__38__mp1 
                                    >> 0x26U)) & ((0x1fU 
                                                   & (IData)(
                                                             (vlSelf->__Vfunc_sh4_core__DOT__fsel__38__mp1 
                                                              >> 0x20U))) 
                                                  == (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__38__idx)));
                    vlSelf->__Vfunc_sh4_core__DOT__fsel__38__s_w0 
                        = ((IData)((vlSelf->__Vfunc_sh4_core__DOT__fsel__38__mp0 
                                    >> 0x26U)) & ((0x1fU 
                                                   & (IData)(
                                                             (vlSelf->__Vfunc_sh4_core__DOT__fsel__38__mp0 
                                                              >> 0x20U))) 
                                                  == (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__38__idx)));
                    vlSelf->__Vfunc_sh4_core__DOT__fsel__38__Vfuncout 
                        = ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__38__s_m0)
                            ? 1U : ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__38__s_w1)
                                     ? 3U : ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__38__s_w0)
                                              ? 2U : 0U)));
                }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__38__Vfuncout))));
    vlSelf->sh4_core__DOT__e_n[1U] = ((0x3ffffffU & 
                                       vlSelf->sh4_core__DOT__e_n[1U]) 
                                      | (((0x800000U 
                                           & vlSelf->sh4_core__DOT__u[1U])
                                           ? ((vlSelf->sh4_core__DOT__u[2U] 
                                               << 8U) 
                                              | (vlSelf->sh4_core__DOT__u[1U] 
                                                 >> 0x18U))
                                           : ((0x100U 
                                               & vlSelf->sh4_core__DOT__u[1U])
                                               ? vlSelf->sh4_core__DOT__bvr
                                               : vlSelf->sh4_core__DOT__bvb)) 
                                         << 0x1aU));
    vlSelf->sh4_core__DOT__e_n[2U] = ((0xfc000000U 
                                       & vlSelf->sh4_core__DOT__e_n[2U]) 
                                      | (((0x800000U 
                                           & vlSelf->sh4_core__DOT__u[1U])
                                           ? ((vlSelf->sh4_core__DOT__u[2U] 
                                               << 8U) 
                                              | (vlSelf->sh4_core__DOT__u[1U] 
                                                 >> 0x18U))
                                           : ((0x100U 
                                               & vlSelf->sh4_core__DOT__u[1U])
                                               ? vlSelf->sh4_core__DOT__bvr
                                               : vlSelf->sh4_core__DOT__bvb)) 
                                         >> 6U));
    VL_ASSIGNSEL_WI(420,2,2U, vlSelf->sh4_core__DOT__e_n, 
                    ((0x800000U & vlSelf->sh4_core__DOT__u[1U])
                      ? 0U : ((0x100U & vlSelf->sh4_core__DOT__u[1U])
                               ? ([&]() {
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__39__mp1 
                            = vlSelf->sh4_core__DOT__m_p1;
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__39__mp0 
                            = vlSelf->sh4_core__DOT__m_p0;
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__39__ex_i0 
                            = (0x1fU & (vlSelf->sh4_core__DOT__e[7U] 
                                        >> 5U));
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__39__ex_w0 
                            = vlSelf->sh4_core__DOT__ex_w0;
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__39__idx 
                            = (0x1fU & (vlSelf->sh4_core__DOT__ib0[0U] 
                                        >> 0x10U));
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__39__s_m0 
                            = ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__39__ex_w0) 
                               & ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__39__ex_i0) 
                                  == (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__39__idx)));
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__39__s_w1 
                            = ((IData)((vlSelf->__Vfunc_sh4_core__DOT__fsel__39__mp1 
                                        >> 0x26U)) 
                               & ((0x1fU & (IData)(
                                                   (vlSelf->__Vfunc_sh4_core__DOT__fsel__39__mp1 
                                                    >> 0x20U))) 
                                  == (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__39__idx)));
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__39__s_w0 
                            = ((IData)((vlSelf->__Vfunc_sh4_core__DOT__fsel__39__mp0 
                                        >> 0x26U)) 
                               & ((0x1fU & (IData)(
                                                   (vlSelf->__Vfunc_sh4_core__DOT__fsel__39__mp0 
                                                    >> 0x20U))) 
                                  == (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__39__idx)));
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__39__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__39__s_m0)
                                ? 1U : ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__39__s_w1)
                                         ? 3U : ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__39__s_w0)
                                                  ? 2U
                                                  : 0U)));
                    }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__39__Vfuncout))
                               : ([&]() {
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__40__mp1 
                            = vlSelf->sh4_core__DOT__m_p1;
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__40__mp0 
                            = vlSelf->sh4_core__DOT__m_p0;
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__40__ex_i0 
                            = (0x1fU & (vlSelf->sh4_core__DOT__e[7U] 
                                        >> 5U));
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__40__ex_w0 
                            = vlSelf->sh4_core__DOT__ex_w0;
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__40__idx 
                            = (0x1fU & (vlSelf->sh4_core__DOT__ib0[0U] 
                                        >> 0x15U));
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__40__s_m0 
                            = ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__40__ex_w0) 
                               & ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__40__ex_i0) 
                                  == (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__40__idx)));
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__40__s_w1 
                            = ((IData)((vlSelf->__Vfunc_sh4_core__DOT__fsel__40__mp1 
                                        >> 0x26U)) 
                               & ((0x1fU & (IData)(
                                                   (vlSelf->__Vfunc_sh4_core__DOT__fsel__40__mp1 
                                                    >> 0x20U))) 
                                  == (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__40__idx)));
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__40__s_w0 
                            = ((IData)((vlSelf->__Vfunc_sh4_core__DOT__fsel__40__mp0 
                                        >> 0x26U)) 
                               & ((0x1fU & (IData)(
                                                   (vlSelf->__Vfunc_sh4_core__DOT__fsel__40__mp0 
                                                    >> 0x20U))) 
                                  == (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__40__idx)));
                        vlSelf->__Vfunc_sh4_core__DOT__fsel__40__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__40__s_m0)
                                ? 1U : ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__40__s_w1)
                                         ? 3U : ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__40__s_w0)
                                                  ? 2U
                                                  : 0U)));
                    }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__40__Vfuncout)))));
    if ((2U == (7U & (vlSelf->sh4_core__DOT__ib0[5U] 
                      >> 0x10U)))) {
        vlSelf->sh4_core__DOT__e_n[0U] = ((0x3ffffffU 
                                           & vlSelf->sh4_core__DOT__e_n[0U]) 
                                          | (vlSelf->sh4_core__DOT__bvr 
                                             << 0x1aU));
        vlSelf->sh4_core__DOT__e_n[1U] = ((0xfc000000U 
                                           & vlSelf->sh4_core__DOT__e_n[1U]) 
                                          | (vlSelf->sh4_core__DOT__bvr 
                                             >> 6U));
        vlSelf->__Vfunc_sh4_core__DOT__fsel__41__mp1 
            = vlSelf->sh4_core__DOT__m_p1;
        vlSelf->__Vfunc_sh4_core__DOT__fsel__41__mp0 
            = vlSelf->sh4_core__DOT__m_p0;
        vlSelf->__Vfunc_sh4_core__DOT__fsel__41__ex_i0 
            = (0x1fU & (vlSelf->sh4_core__DOT__e[7U] 
                        >> 5U));
        vlSelf->__Vfunc_sh4_core__DOT__fsel__41__ex_w0 
            = vlSelf->sh4_core__DOT__ex_w0;
        vlSelf->__Vfunc_sh4_core__DOT__fsel__41__idx 
            = (0x1fU & (vlSelf->sh4_core__DOT__ib0[0U] 
                        >> 0x10U));
        vlSelf->__Vfunc_sh4_core__DOT__fsel__41__s_m0 
            = ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__41__ex_w0) 
               & ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__41__ex_i0) 
                  == (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__41__idx)));
        vlSelf->__Vfunc_sh4_core__DOT__fsel__41__s_w1 
            = ((IData)((vlSelf->__Vfunc_sh4_core__DOT__fsel__41__mp1 
                        >> 0x26U)) & ((0x1fU & (IData)(
                                                       (vlSelf->__Vfunc_sh4_core__DOT__fsel__41__mp1 
                                                        >> 0x20U))) 
                                      == (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__41__idx)));
        vlSelf->__Vfunc_sh4_core__DOT__fsel__41__s_w0 
            = ((IData)((vlSelf->__Vfunc_sh4_core__DOT__fsel__41__mp0 
                        >> 0x26U)) & ((0x1fU & (IData)(
                                                       (vlSelf->__Vfunc_sh4_core__DOT__fsel__41__mp0 
                                                        >> 0x20U))) 
                                      == (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__41__idx)));
        vlSelf->__Vfunc_sh4_core__DOT__fsel__41__Vfuncout 
            = ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__41__s_m0)
                ? 1U : ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__41__s_w1)
                         ? 3U : ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__41__s_w0)
                                  ? 2U : 0U)));
        vlSelf->sh4_core__DOT__e_n[0U] = ((0xfffffffcU 
                                           & vlSelf->sh4_core__DOT__e_n[0U]) 
                                          | (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__41__Vfuncout));
    } else if ((1U == (7U & (vlSelf->sh4_core__DOT__ib0[5U] 
                             >> 0x10U)))) {
        vlSelf->sh4_core__DOT__e_n[0U] = ((0x3ffffffU 
                                           & vlSelf->sh4_core__DOT__e_n[0U]) 
                                          | (0xfc000000U 
                                             & (vlSelf->sh4_core__DOT__ib0[2U] 
                                                << 3U)));
        vlSelf->sh4_core__DOT__e_n[1U] = ((0xfc000000U 
                                           & vlSelf->sh4_core__DOT__e_n[1U]) 
                                          | (0x3ffffffU 
                                             & ((0x3fffff8U 
                                                 & (vlSelf->sh4_core__DOT__ib0[3U] 
                                                    << 3U)) 
                                                | (vlSelf->sh4_core__DOT__ib0[2U] 
                                                   >> 0x1dU))));
        vlSelf->sh4_core__DOT__e_n[0U] = (0xfffffffcU 
                                          & vlSelf->sh4_core__DOT__e_n[0U]);
    } else if ((3U == (7U & (vlSelf->sh4_core__DOT__ib0[5U] 
                             >> 0x10U)))) {
        vlSelf->sh4_core__DOT__e_n[0U] = ((0x3ffffffU 
                                           & vlSelf->sh4_core__DOT__e_n[0U]) 
                                          | (((0U == 
                                               (3U 
                                                & (vlSelf->sh4_core__DOT__ib0[2U] 
                                                   >> 0xfU)))
                                               ? 0xffffffffU
                                               : ((1U 
                                                   == 
                                                   (3U 
                                                    & (vlSelf->sh4_core__DOT__ib0[2U] 
                                                       >> 0xfU)))
                                                   ? 0xfffffffeU
                                                   : 0xfffffffcU)) 
                                             << 0x1aU));
        vlSelf->sh4_core__DOT__e_n[1U] = ((0xfc000000U 
                                           & vlSelf->sh4_core__DOT__e_n[1U]) 
                                          | (((0U == 
                                               (3U 
                                                & (vlSelf->sh4_core__DOT__ib0[2U] 
                                                   >> 0xfU)))
                                               ? 0xffffffffU
                                               : ((1U 
                                                   == 
                                                   (3U 
                                                    & (vlSelf->sh4_core__DOT__ib0[2U] 
                                                       >> 0xfU)))
                                                   ? 0xfffffffeU
                                                   : 0xfffffffcU)) 
                                             >> 6U));
        vlSelf->sh4_core__DOT__e_n[0U] = (0xfffffffcU 
                                          & vlSelf->sh4_core__DOT__e_n[0U]);
    } else {
        vlSelf->sh4_core__DOT__e_n[0U] = (0x3ffffffU 
                                          & vlSelf->sh4_core__DOT__e_n[0U]);
        vlSelf->sh4_core__DOT__e_n[1U] = (0xfc000000U 
                                          & vlSelf->sh4_core__DOT__e_n[1U]);
        vlSelf->sh4_core__DOT__e_n[0U] = (0xfffffffcU 
                                          & vlSelf->sh4_core__DOT__e_n[0U]);
    }
    if ((4U & vlSelf->sh4_core__DOT__ib0[5U])) {
        vlSelf->sh4_core__DOT__e_n[0U] = ((0x3ffffffU 
                                           & vlSelf->sh4_core__DOT__e_n[0U]) 
                                          | ((((8U 
                                                == 
                                                (0xfU 
                                                 & ((vlSelf->sh4_core__DOT__u[4U] 
                                                     << 2U) 
                                                    | (vlSelf->sh4_core__DOT__u[3U] 
                                                       >> 0x1eU)))) 
                                               | (9U 
                                                  == 
                                                  (0xfU 
                                                   & ((vlSelf->sh4_core__DOT__u[4U] 
                                                       << 2U) 
                                                      | (vlSelf->sh4_core__DOT__u[3U] 
                                                         >> 0x1eU)))))
                                               ? ((IData)(4U) 
                                                  + 
                                                  ((vlSelf->sh4_core__DOT__ib0[8U] 
                                                    << 0xfU) 
                                                   | (vlSelf->sh4_core__DOT__ib0[7U] 
                                                      >> 0x11U)))
                                               : 0U) 
                                             << 0x1aU));
        vlSelf->sh4_core__DOT__e_n[1U] = ((0xfc000000U 
                                           & vlSelf->sh4_core__DOT__e_n[1U]) 
                                          | ((((8U 
                                                == 
                                                (0xfU 
                                                 & ((vlSelf->sh4_core__DOT__u[4U] 
                                                     << 2U) 
                                                    | (vlSelf->sh4_core__DOT__u[3U] 
                                                       >> 0x1eU)))) 
                                               | (9U 
                                                  == 
                                                  (0xfU 
                                                   & ((vlSelf->sh4_core__DOT__u[4U] 
                                                       << 2U) 
                                                      | (vlSelf->sh4_core__DOT__u[3U] 
                                                         >> 0x1eU)))))
                                               ? ((IData)(4U) 
                                                  + 
                                                  ((vlSelf->sh4_core__DOT__ib0[8U] 
                                                    << 0xfU) 
                                                   | (vlSelf->sh4_core__DOT__ib0[7U] 
                                                      >> 0x11U)))
                                               : 0U) 
                                             >> 6U));
        vlSelf->sh4_core__DOT__e_n[0U] = (0xfffffffcU 
                                          & vlSelf->sh4_core__DOT__e_n[0U]);
        if ((2U & vlSelf->sh4_core__DOT__u[4U])) {
            if ((1U & vlSelf->sh4_core__DOT__u[4U])) {
                vlSelf->sh4_core__DOT__e_n[2U] = ((0x3ffffffU 
                                                   & vlSelf->sh4_core__DOT__e_n[2U]) 
                                                  | (0xfc000000U 
                                                     & (vlSelf->sh4_core__DOT__ib0[2U] 
                                                        << 3U)));
                vlSelf->sh4_core__DOT__e_n[3U] = ((0xfc000000U 
                                                   & vlSelf->sh4_core__DOT__e_n[3U]) 
                                                  | (0x3ffffffU 
                                                     & ((0x3fffff8U 
                                                         & (vlSelf->sh4_core__DOT__ib0[3U] 
                                                            << 3U)) 
                                                        | (vlSelf->sh4_core__DOT__ib0[2U] 
                                                           >> 0x1dU))));
                vlSelf->sh4_core__DOT__e_n[0U] = (0xffffffcfU 
                                                  & vlSelf->sh4_core__DOT__e_n[0U]);
            } else if ((vlSelf->sh4_core__DOT__u[3U] 
                        >> 0x1fU)) {
                if ((1U & (~ (vlSelf->sh4_core__DOT__u[3U] 
                              >> 0x1eU)))) {
                    vlSelf->sh4_core__DOT__e_n[2U] 
                        = ((0x3ffffffU & vlSelf->sh4_core__DOT__e_n[2U]) 
                           | (vlSelf->sh4_core__DOT__spc 
                              << 0x1aU));
                    vlSelf->sh4_core__DOT__e_n[3U] 
                        = ((0xfc000000U & vlSelf->sh4_core__DOT__e_n[3U]) 
                           | (vlSelf->sh4_core__DOT__spc 
                              >> 6U));
                    vlSelf->sh4_core__DOT__e_n[0U] 
                        = (0xffffffcfU & vlSelf->sh4_core__DOT__e_n[0U]);
                }
            }
        } else if ((1U & vlSelf->sh4_core__DOT__u[4U])) {
            if ((vlSelf->sh4_core__DOT__u[3U] >> 0x1fU)) {
                if ((0x40000000U & vlSelf->sh4_core__DOT__u[3U])) {
                    vlSelf->sh4_core__DOT__e_n[2U] 
                        = ((0x3ffffffU & vlSelf->sh4_core__DOT__e_n[2U]) 
                           | (vlSelf->sh4_core__DOT__pr_r 
                              << 0x1aU));
                    vlSelf->sh4_core__DOT__e_n[3U] 
                        = ((0xfc000000U & vlSelf->sh4_core__DOT__e_n[3U]) 
                           | (vlSelf->sh4_core__DOT__pr_r 
                              >> 6U));
                    vlSelf->sh4_core__DOT__e_n[0U] 
                        = (0xffffffcfU & vlSelf->sh4_core__DOT__e_n[0U]);
                }
            } else if ((1U & (~ (vlSelf->sh4_core__DOT__u[3U] 
                                 >> 0x1eU)))) {
                vlSelf->sh4_core__DOT__e_n[2U] = ((0x3ffffffU 
                                                   & vlSelf->sh4_core__DOT__e_n[2U]) 
                                                  | (0xfc000000U 
                                                     & (vlSelf->sh4_core__DOT__ib0[2U] 
                                                        << 3U)));
                vlSelf->sh4_core__DOT__e_n[3U] = ((0xfc000000U 
                                                   & vlSelf->sh4_core__DOT__e_n[3U]) 
                                                  | (0x3ffffffU 
                                                     & ((0x3fffff8U 
                                                         & (vlSelf->sh4_core__DOT__ib0[3U] 
                                                            << 3U)) 
                                                        | (vlSelf->sh4_core__DOT__ib0[2U] 
                                                           >> 0x1dU))));
                vlSelf->sh4_core__DOT__e_n[0U] = (0xffffffcfU 
                                                  & vlSelf->sh4_core__DOT__e_n[0U]);
            }
        } else {
            vlSelf->sh4_core__DOT__e_n[2U] = ((0x3ffffffU 
                                               & vlSelf->sh4_core__DOT__e_n[2U]) 
                                              | (0xfc000000U 
                                                 & (vlSelf->sh4_core__DOT__ib0[2U] 
                                                    << 3U)));
            vlSelf->sh4_core__DOT__e_n[3U] = ((0xfc000000U 
                                               & vlSelf->sh4_core__DOT__e_n[3U]) 
                                              | (0x3ffffffU 
                                                 & ((0x3fffff8U 
                                                     & (vlSelf->sh4_core__DOT__ib0[3U] 
                                                        << 3U)) 
                                                    | (vlSelf->sh4_core__DOT__ib0[2U] 
                                                       >> 0x1dU))));
            vlSelf->sh4_core__DOT__e_n[0U] = (0xffffffcfU 
                                              & vlSelf->sh4_core__DOT__e_n[0U]);
        }
    }
    vlSelf->sh4_core__DOT__e_n[0U] = ((0xfffffcffU 
                                       & vlSelf->sh4_core__DOT__e_n[0U]) 
                                      | (0x300U & (
                                                   vlSelf->sh4_core__DOT__e_n[0U] 
                                                   << 4U)));
    vlSelf->sh4_core__DOT__e_n[0U] = ((0xffffff3fU 
                                       & vlSelf->sh4_core__DOT__e_n[0U]) 
                                      | (0xc0U & (vlSelf->sh4_core__DOT__e_n[0U] 
                                                  << 4U)));
    vlSelf->sh4_core__DOT__e_n[6U] = ((0x1fffffffU 
                                       & vlSelf->sh4_core__DOT__e_n[6U]) 
                                      | (0xe0000000U 
                                         & (vlSelf->sh4_core__DOT__ib0[0U] 
                                            << 0x1cU)));
    vlSelf->sh4_core__DOT__e_n[0U] = ((0xfc03ffffU 
                                       & vlSelf->sh4_core__DOT__e_n[0U]) 
                                      | (0x3fc0000U 
                                         & ((0x3000000U 
                                             & (vlSelf->sh4_core__DOT__e_n[0U] 
                                                << 0x14U)) 
                                            | ((0xc00000U 
                                                & (vlSelf->sh4_core__DOT__e_n[0U] 
                                                   << 0x12U)) 
                                               | ((0x300000U 
                                                   & (vlSelf->sh4_core__DOT__e_n[0U] 
                                                      << 0x10U)) 
                                                  | (0xc0000U 
                                                     & (vlSelf->sh4_core__DOT__e_n[0U] 
                                                        << 0xeU)))))));
    vlSelf->sh4_core__DOT__e_n[0U] = ((0xfffc03ffU 
                                       & vlSelf->sh4_core__DOT__e_n[0U]) 
                                      | (0x3fc00U & 
                                         ((0x30000U 
                                           & (vlSelf->sh4_core__DOT__e_n[0U] 
                                              << 0xeU)) 
                                          | ((0xc000U 
                                              & (vlSelf->sh4_core__DOT__e_n[0U] 
                                                 << 0xcU)) 
                                             | ((0x3000U 
                                                 & (vlSelf->sh4_core__DOT__e_n[0U] 
                                                    << 0xaU)) 
                                                | (0xc00U 
                                                   & (vlSelf->sh4_core__DOT__e_n[0U] 
                                                      << 8U)))))));
    __Vtemp_8 = ((vlSelf->sh4_core__DOT__e_n[2U] << 6U) 
                 | (vlSelf->sh4_core__DOT__e_n[1U] 
                    >> 0x1aU));
    vlSelf->sh4_core__DOT__e_n[3U] = ((0x3ffffffU & 
                                       vlSelf->sh4_core__DOT__e_n[3U]) 
                                      | (0xfc000000U 
                                         & vlSelf->sh4_core__DOT__e_n[1U]));
    vlSelf->sh4_core__DOT__e_n[4U] = ((0xfc000000U 
                                       & vlSelf->sh4_core__DOT__e_n[4U]) 
                                      | (__Vtemp_8 
                                         >> 6U));
    if ((2U & vlSelf->sh4_core__DOT__ib0[2U])) {
        vlSelf->sh4_core__DOT__e_n[3U] = ((0x3ffffffU 
                                           & vlSelf->sh4_core__DOT__e_n[3U]) 
                                          | (vlSelf->sh4_core__DOT__cr_iss 
                                             << 0x1aU));
        vlSelf->sh4_core__DOT__e_n[4U] = ((0xfc000000U 
                                           & vlSelf->sh4_core__DOT__e_n[4U]) 
                                          | (vlSelf->sh4_core__DOT__cr_iss 
                                             >> 6U));
        vlSelf->sh4_core__DOT__e_n[0U] = (0xfffc03ffU 
                                          & vlSelf->sh4_core__DOT__e_n[0U]);
        vlSelf->sh4_core__DOT__e_n[0xbU] = (0x6800U 
                                            | (0xfffe07ffU 
                                               & vlSelf->sh4_core__DOT__e_n[0xbU]));
    }
    if (vlSelf->sh4_core__DOT____VdfgExtracted_h7b13c72e__0) {
        __Vtemp_9 = ((vlSelf->sh4_core__DOT__e_n[1U] 
                      << 6U) | (vlSelf->sh4_core__DOT__e_n[0U] 
                                >> 0x1aU));
        vlSelf->sh4_core__DOT__e_n[3U] = ((0x3ffffffU 
                                           & vlSelf->sh4_core__DOT__e_n[3U]) 
                                          | (0xfc000000U 
                                             & vlSelf->sh4_core__DOT__e_n[0U]));
        vlSelf->sh4_core__DOT__e_n[4U] = ((0xfc000000U 
                                           & vlSelf->sh4_core__DOT__e_n[4U]) 
                                          | (__Vtemp_9 
                                             >> 6U));
        vlSelf->sh4_core__DOT__e_n[0U] = (0xfffc03ffU 
                                          & vlSelf->sh4_core__DOT__e_n[0U]);
        vlSelf->sh4_core__DOT__e_n[0xbU] = (0x800U 
                                            | (0xfffe07ffU 
                                               & vlSelf->sh4_core__DOT__e_n[0xbU]));
    }
    vlSelf->sh4_core__DOT__unnamedblk2__DOT__shb = 
        (((IData)((vlSelf->sh4_core__DOT__m_p0 >> 0x26U)) 
          & ((0x1fU & (IData)((vlSelf->sh4_core__DOT__m_p0 
                               >> 0x20U))) == (0x1fU 
                                               & (vlSelf->sh4_core__DOT__ib0[0U] 
                                                  >> 0x15U))))
          ? (IData)(vlSelf->sh4_core__DOT__m_p0) : vlSelf->sh4_core__DOT__bvb);
    vlSelf->sh4_core__DOT__e_n[6U] = ((0xfffffbffU 
                                       & vlSelf->sh4_core__DOT__e_n[6U]) 
                                      | (0x400U & (vlSelf->sh4_core__DOT__unnamedblk2__DOT__shb 
                                                   >> 0x15U)));
    vlSelf->sh4_core__DOT__e_n[6U] = ((0xfffffe0fU 
                                       & vlSelf->sh4_core__DOT__e_n[6U]) 
                                      | (0x1f0U & (
                                                   ((vlSelf->sh4_core__DOT__unnamedblk2__DOT__shb 
                                                     >> 0x1fU)
                                                     ? 
                                                    (~ vlSelf->sh4_core__DOT__unnamedblk2__DOT__shb)
                                                     : vlSelf->sh4_core__DOT__unnamedblk2__DOT__shb) 
                                                   << 4U)));
    vlSelf->sh4_core__DOT__e_n[6U] = ((0xfffffdffU 
                                       & vlSelf->sh4_core__DOT__e_n[6U]) 
                                      | (((vlSelf->sh4_core__DOT__unnamedblk2__DOT__shb 
                                           >> 0x1fU) 
                                          & (0x13800U 
                                             == (0x1f800U 
                                                 & vlSelf->sh4_core__DOT__e_n[0xbU]))) 
                                         << 9U));
    vlSelf->sh4_core__DOT__jp_iss = ((vlSelf->sh4_core__DOT__u[4U] 
                                      >> 3U) & ((7U 
                                                 == 
                                                 (0xfU 
                                                  & ((vlSelf->sh4_core__DOT__u[4U] 
                                                      << 2U) 
                                                     | (vlSelf->sh4_core__DOT__u[3U] 
                                                        >> 0x1eU)))) 
                                                | (((5U 
                                                     == 
                                                     (0xfU 
                                                      & ((vlSelf->sh4_core__DOT__u[4U] 
                                                          << 2U) 
                                                         | (vlSelf->sh4_core__DOT__u[3U] 
                                                            >> 0x1eU)))) 
                                                    | (6U 
                                                       == 
                                                       (0xfU 
                                                        & ((vlSelf->sh4_core__DOT__u[4U] 
                                                            << 2U) 
                                                           | (vlSelf->sh4_core__DOT__u[3U] 
                                                              >> 0x1eU))))) 
                                                   & (0U 
                                                      == 
                                                      ([&]() {
                            vlSelf->__Vfunc_sh4_core__DOT__fsel__42__mp1 
                                = vlSelf->sh4_core__DOT__m_p1;
                            vlSelf->__Vfunc_sh4_core__DOT__fsel__42__mp0 
                                = vlSelf->sh4_core__DOT__m_p0;
                            vlSelf->__Vfunc_sh4_core__DOT__fsel__42__ex_i0 
                                = (0x1fU & (vlSelf->sh4_core__DOT__e[7U] 
                                            >> 5U));
                            vlSelf->__Vfunc_sh4_core__DOT__fsel__42__ex_w0 
                                = vlSelf->sh4_core__DOT__ex_w0;
                            vlSelf->__Vfunc_sh4_core__DOT__fsel__42__idx 
                                = (0x1fU & (vlSelf->sh4_core__DOT__ib0[0U] 
                                            >> 0x1aU));
                            vlSelf->__Vfunc_sh4_core__DOT__fsel__42__s_m0 
                                = ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__42__ex_w0) 
                                   & ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__42__ex_i0) 
                                      == (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__42__idx)));
                            vlSelf->__Vfunc_sh4_core__DOT__fsel__42__s_w1 
                                = ((IData)((vlSelf->__Vfunc_sh4_core__DOT__fsel__42__mp1 
                                            >> 0x26U)) 
                                   & ((0x1fU & (IData)(
                                                       (vlSelf->__Vfunc_sh4_core__DOT__fsel__42__mp1 
                                                        >> 0x20U))) 
                                      == (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__42__idx)));
                            vlSelf->__Vfunc_sh4_core__DOT__fsel__42__s_w0 
                                = ((IData)((vlSelf->__Vfunc_sh4_core__DOT__fsel__42__mp0 
                                            >> 0x26U)) 
                                   & ((0x1fU & (IData)(
                                                       (vlSelf->__Vfunc_sh4_core__DOT__fsel__42__mp0 
                                                        >> 0x20U))) 
                                      == (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__42__idx)));
                            vlSelf->__Vfunc_sh4_core__DOT__fsel__42__Vfuncout 
                                = ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__42__s_m0)
                                    ? 1U : ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__42__s_w1)
                                             ? 3U : 
                                            ((IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__42__s_w0)
                                              ? 2U : 0U)));
                        }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__fsel__42__Vfuncout))))));
    vlSelf->sh4_core__DOT__e_n[7U] = ((0xfffffbffU 
                                       & vlSelf->sh4_core__DOT__e_n[7U]) 
                                      | (0x400U & (
                                                   (0xfffffc00U 
                                                    & (vlSelf->sh4_core__DOT__ib0[0U] 
                                                       << 5U)) 
                                                   | ((IData)(vlSelf->sh4_core__DOT__jp_iss) 
                                                      << 0xaU))));
    vlSelf->sh4_core__DOT__unnamedblk3__DOT__s_sum 
        = ((1U == (0x3fU & (vlSelf->sh4_core__DOT__ib0[3U] 
                            >> 0x17U))) | ((2U == (0x3fU 
                                                   & (vlSelf->sh4_core__DOT__ib0[3U] 
                                                      >> 0x17U))) 
                                           | ((3U == 
                                               (0x3fU 
                                                & (vlSelf->sh4_core__DOT__ib0[3U] 
                                                   >> 0x17U))) 
                                              | ((4U 
                                                  == 
                                                  (0x3fU 
                                                   & (vlSelf->sh4_core__DOT__ib0[3U] 
                                                      >> 0x17U))) 
                                                 | ((5U 
                                                     == 
                                                     (0x3fU 
                                                      & (vlSelf->sh4_core__DOT__ib0[3U] 
                                                         >> 0x17U))) 
                                                    | ((6U 
                                                        == 
                                                        (0x3fU 
                                                         & (vlSelf->sh4_core__DOT__ib0[3U] 
                                                            >> 0x17U))) 
                                                       | ((7U 
                                                           == 
                                                           (0x3fU 
                                                            & (vlSelf->sh4_core__DOT__ib0[3U] 
                                                               >> 0x17U))) 
                                                          | ((8U 
                                                              == 
                                                              (0x3fU 
                                                               & (vlSelf->sh4_core__DOT__ib0[3U] 
                                                                  >> 0x17U))) 
                                                             | ((0x18U 
                                                                 == 
                                                                 (0x3fU 
                                                                  & (vlSelf->sh4_core__DOT__ib0[3U] 
                                                                     >> 0x17U))) 
                                                                | (0x17U 
                                                                   == 
                                                                   (0x3fU 
                                                                    & (vlSelf->sh4_core__DOT__ib0[3U] 
                                                                       >> 0x17U))))))))))));
    vlSelf->sh4_core__DOT__unnamedblk3__DOT__s_shd 
        = ((0x27U == (0x3fU & (vlSelf->sh4_core__DOT__ib0[3U] 
                               >> 0x17U))) | (0x28U 
                                              == (0x3fU 
                                                  & (vlSelf->sh4_core__DOT__ib0[3U] 
                                                     >> 0x17U))));
    vlSelf->sh4_core__DOT__e_n[5U] = (0xc0003fffU & 
                                      vlSelf->sh4_core__DOT__e_n[5U]);
    if ((0x40000000U & vlSelf->sh4_core__DOT__ib0[3U])) {
        vlSelf->sh4_core__DOT__e_n[5U] = ((0x20000000U 
                                           & vlSelf->sh4_core__DOT__u[2U])
                                           ? (0x80000U 
                                              | vlSelf->sh4_core__DOT__e_n[5U])
                                           : ((0x10000000U 
                                               & vlSelf->sh4_core__DOT__u[2U])
                                               ? ((0x8000000U 
                                                   & vlSelf->sh4_core__DOT__u[2U])
                                                   ? 
                                                  ((0x4000000U 
                                                    & vlSelf->sh4_core__DOT__u[2U])
                                                    ? 
                                                   (0x80000U 
                                                    | vlSelf->sh4_core__DOT__e_n[5U])
                                                    : 
                                                   ((0x2000000U 
                                                     & vlSelf->sh4_core__DOT__u[2U])
                                                     ? 
                                                    (0x80000U 
                                                     | vlSelf->sh4_core__DOT__e_n[5U])
                                                     : 
                                                    ((0x1000000U 
                                                      & vlSelf->sh4_core__DOT__u[2U])
                                                      ? 
                                                     (0x80000U 
                                                      | vlSelf->sh4_core__DOT__e_n[5U])
                                                      : 
                                                     (0x20000U 
                                                      | vlSelf->sh4_core__DOT__e_n[5U]))))
                                                   : 
                                                  ((0x4000000U 
                                                    & vlSelf->sh4_core__DOT__u[2U])
                                                    ? 
                                                   ((0x2000000U 
                                                     & vlSelf->sh4_core__DOT__u[2U])
                                                     ? 
                                                    ((0x1000000U 
                                                      & vlSelf->sh4_core__DOT__u[2U])
                                                      ? 
                                                     (0x40000U 
                                                      | vlSelf->sh4_core__DOT__e_n[5U])
                                                      : 
                                                     (0x80000U 
                                                      | vlSelf->sh4_core__DOT__e_n[5U]))
                                                     : 
                                                    (0x80000U 
                                                     | vlSelf->sh4_core__DOT__e_n[5U]))
                                                    : 
                                                   (0x80000U 
                                                    | vlSelf->sh4_core__DOT__e_n[5U])))
                                               : ((0x8000000U 
                                                   & vlSelf->sh4_core__DOT__u[2U])
                                                   ? 
                                                  ((0x4000000U 
                                                    & vlSelf->sh4_core__DOT__u[2U])
                                                    ? 
                                                   (0x80000U 
                                                    | vlSelf->sh4_core__DOT__e_n[5U])
                                                    : 
                                                   ((0x2000000U 
                                                     & vlSelf->sh4_core__DOT__u[2U])
                                                     ? 
                                                    (0x80000U 
                                                     | vlSelf->sh4_core__DOT__e_n[5U])
                                                     : 
                                                    ((0x1000000U 
                                                      & vlSelf->sh4_core__DOT__u[2U])
                                                      ? 
                                                     (0x80000U 
                                                      | vlSelf->sh4_core__DOT__e_n[5U])
                                                      : 
                                                     (0x8000U 
                                                      | vlSelf->sh4_core__DOT__e_n[5U]))))
                                                   : 
                                                  ((0x4000000U 
                                                    & vlSelf->sh4_core__DOT__u[2U])
                                                    ? 
                                                   ((0x2000000U 
                                                     & vlSelf->sh4_core__DOT__u[2U])
                                                     ? 
                                                    ((0x1000000U 
                                                      & vlSelf->sh4_core__DOT__u[2U])
                                                      ? 
                                                     (0x80000U 
                                                      | vlSelf->sh4_core__DOT__e_n[5U])
                                                      : 
                                                     (0x10000U 
                                                      | vlSelf->sh4_core__DOT__e_n[5U]))
                                                     : 
                                                    ((0x1000000U 
                                                      & vlSelf->sh4_core__DOT__u[2U])
                                                      ? 
                                                     (0x8000U 
                                                      | vlSelf->sh4_core__DOT__e_n[5U])
                                                      : 
                                                     (0x80000U 
                                                      | vlSelf->sh4_core__DOT__e_n[5U])))
                                                    : 
                                                   ((0x2000000U 
                                                     & vlSelf->sh4_core__DOT__u[2U])
                                                     ? 
                                                    ((0x1000000U 
                                                      & vlSelf->sh4_core__DOT__u[2U])
                                                      ? 
                                                     (0x10000U 
                                                      | vlSelf->sh4_core__DOT__e_n[5U])
                                                      : 
                                                     (0x4000U 
                                                      | vlSelf->sh4_core__DOT__e_n[5U]))
                                                     : 
                                                    (0x80000U 
                                                     | vlSelf->sh4_core__DOT__e_n[5U]))))));
    } else if ((1U & (~ (vlSelf->sh4_core__DOT__u[2U] 
                         >> 0x1dU)))) {
        if ((1U & (~ (vlSelf->sh4_core__DOT__u[2U] 
                      >> 0x1cU)))) {
            if ((0x8000000U & vlSelf->sh4_core__DOT__u[2U])) {
                if ((1U & (~ (vlSelf->sh4_core__DOT__u[2U] 
                              >> 0x1aU)))) {
                    vlSelf->sh4_core__DOT__e_n[5U] 
                        = ((0x2000000U & vlSelf->sh4_core__DOT__u[2U])
                            ? ((0x1000000U & vlSelf->sh4_core__DOT__u[2U])
                                ? (0x20000000U | vlSelf->sh4_core__DOT__e_n[5U])
                                : (0x10000000U | vlSelf->sh4_core__DOT__e_n[5U]))
                            : ((0x1000000U & vlSelf->sh4_core__DOT__u[2U])
                                ? (0x8000000U | vlSelf->sh4_core__DOT__e_n[5U])
                                : (0x4000000U | vlSelf->sh4_core__DOT__e_n[5U])));
                }
            } else if ((0x4000000U & vlSelf->sh4_core__DOT__u[2U])) {
                vlSelf->sh4_core__DOT__e_n[5U] = ((0x2000000U 
                                                   & vlSelf->sh4_core__DOT__u[2U])
                                                   ? 
                                                  ((0x1000000U 
                                                    & vlSelf->sh4_core__DOT__u[2U])
                                                    ? 
                                                   (0x2000000U 
                                                    | vlSelf->sh4_core__DOT__e_n[5U])
                                                    : 
                                                   (0x1000000U 
                                                    | vlSelf->sh4_core__DOT__e_n[5U]))
                                                   : 
                                                  ((0x1000000U 
                                                    & vlSelf->sh4_core__DOT__u[2U])
                                                    ? 
                                                   (0x800000U 
                                                    | vlSelf->sh4_core__DOT__e_n[5U])
                                                    : 
                                                   (0x400000U 
                                                    | vlSelf->sh4_core__DOT__e_n[5U])));
            } else if ((0x2000000U & vlSelf->sh4_core__DOT__u[2U])) {
                vlSelf->sh4_core__DOT__e_n[5U] = ((0x1000000U 
                                                   & vlSelf->sh4_core__DOT__u[2U])
                                                   ? 
                                                  (0x200000U 
                                                   | vlSelf->sh4_core__DOT__e_n[5U])
                                                   : 
                                                  (0x100000U 
                                                   | vlSelf->sh4_core__DOT__e_n[5U]));
            }
        }
    }
    VL_ASSIGNSEL_WI(420,6,0xbeU, vlSelf->sh4_core__DOT__e_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__43__u[0U] 
                        = vlSelf->sh4_core__DOT__u[0U];
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__43__u[1U] 
                        = vlSelf->sh4_core__DOT__u[1U];
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__43__u[2U] 
                        = vlSelf->sh4_core__DOT__u[2U];
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__43__u[3U] 
                        = vlSelf->sh4_core__DOT__u[3U];
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__43__u[4U] 
                        = vlSelf->sh4_core__DOT__u[4U];
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__43__Vfuncout 
                        = (IData)((0U != (0xc0e00U 
                                          & vlSelf->__Vfunc_sh4_core__DOT__is_memop__43__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__is_memop__43__Vfuncout))
                      ? 1U : ((vlSelf->sh4_core__DOT__u[2U] 
                               >> 0x1fU) ? ((IData)(vlSelf->sh4_core__DOT__unnamedblk3__DOT__s_sum)
                                             ? 1U : 
                                            ((IData)(vlSelf->sh4_core__DOT__unnamedblk3__DOT__s_shd)
                                              ? 2U : 4U))
                               : ((4U & vlSelf->sh4_core__DOT__u[1U])
                                   ? 4U : 0U))));
    vlSelf->sh4_core__DOT__br_iss = ((IData)(vlSelf->sh4_core__DOT__iss) 
                                     & ((vlSelf->sh4_core__DOT__ib0[5U] 
                                         >> 2U) & (
                                                   (~ (IData)(vlSelf->sh4_core__DOT__ib0_ex)) 
                                                   & (IData)(vlSelf->sh4_core__DOT__jp_iss))));
    vlSelf->sh4_core__DOT__br_ik = ((IData)(vlSelf->sh4_core__DOT__br_iss) 
                                    & ((~ (IData)(vlSelf->dr_xflush)) 
                                       & (vlSelf->sh4_core__DOT__ib0[5U] 
                                          >> 1U)));
}

void Vsh4_core___024root___ico_sequent__TOP__0(Vsh4_core___024root* vlSelf);
void Vsh4_core___024root___ico_sequent__TOP__1(Vsh4_core___024root* vlSelf);

void Vsh4_core___024root___eval_ico(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___eval_ico\n"); );
    // Body
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        Vsh4_core___024root___ico_sequent__TOP__0(vlSelf);
        Vsh4_core___024root___ico_sequent__TOP__1(vlSelf);
    }
    if ((3ULL & vlSelf->__VicoTriggered.word(0U))) {
        Vsh4_core___024root___ico_comb__TOP__0(vlSelf);
    }
}

void Vsh4_core___024root___eval_triggers__ico(Vsh4_core___024root* vlSelf);

bool Vsh4_core___024root___eval_phase__ico(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___eval_phase__ico\n"); );
    // Init
    CData/*0:0*/ __VicoExecute;
    // Body
    Vsh4_core___024root___eval_triggers__ico(vlSelf);
    __VicoExecute = vlSelf->__VicoTriggered.any();
    if (__VicoExecute) {
        Vsh4_core___024root___eval_ico(vlSelf);
    }
    return (__VicoExecute);
}

void Vsh4_core___024root___eval_act(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___eval_act\n"); );
    // Body
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        Vsh4_core___024root___ico_comb__TOP__0(vlSelf);
    }
}

VL_INLINE_OPT void Vsh4_core___024root___nba_sequent__TOP__2(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___nba_sequent__TOP__2\n"); );
    // Init
    CData/*0:0*/ sh4_core__DOT____Vcellinp__mt__strict;
    sh4_core__DOT____Vcellinp__mt__strict = 0;
    CData/*0:0*/ sh4_core__DOT____Vcellinp__mt__sgn;
    sh4_core__DOT____Vcellinp__mt__sgn = 0;
    CData/*0:0*/ sh4_core__DOT____VdfgTmp_h0bb2c032__0;
    sh4_core__DOT____VdfgTmp_h0bb2c032__0 = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__sum_eq24__44__Vfuncout;
    __Vfunc_sh4_core__DOT__sum_eq24__44__Vfuncout = 0;
    IData/*23:0*/ __Vfunc_sh4_core__DOT__sum_eq24__44__x;
    __Vfunc_sh4_core__DOT__sum_eq24__44__x = 0;
    IData/*23:0*/ __Vfunc_sh4_core__DOT__sum_eq24__44__y;
    __Vfunc_sh4_core__DOT__sum_eq24__44__y = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__sum_eq24__44__c;
    __Vfunc_sh4_core__DOT__sum_eq24__44__c = 0;
    IData/*23:0*/ __Vfunc_sh4_core__DOT__sum_eq24__44__d;
    __Vfunc_sh4_core__DOT__sum_eq24__44__d = 0;
    IData/*23:0*/ __Vfunc_sh4_core__DOT__sum_eq24__44__g;
    __Vfunc_sh4_core__DOT__sum_eq24__44__g = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__sum_eq16__45__Vfuncout;
    __Vfunc_sh4_core__DOT__sum_eq16__45__Vfuncout = 0;
    SData/*15:0*/ __Vfunc_sh4_core__DOT__sum_eq16__45__x;
    __Vfunc_sh4_core__DOT__sum_eq16__45__x = 0;
    SData/*15:0*/ __Vfunc_sh4_core__DOT__sum_eq16__45__y;
    __Vfunc_sh4_core__DOT__sum_eq16__45__y = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__sum_eq16__45__c;
    __Vfunc_sh4_core__DOT__sum_eq16__45__c = 0;
    SData/*15:0*/ __Vfunc_sh4_core__DOT__sum_eq16__45__d;
    __Vfunc_sh4_core__DOT__sum_eq16__45__d = 0;
    SData/*15:0*/ __Vfunc_sh4_core__DOT__sum_eq16__45__g;
    __Vfunc_sh4_core__DOT__sum_eq16__45__g = 0;
    IData/*31:0*/ __Vtemp_33;
    // Body
    vlSelf->sh4_core__DOT__dec__DOT__up[0U] = vlSelf->sh4_core__DOT__dec__DOT__d[0U];
    vlSelf->sh4_core__DOT__dec__DOT__up[1U] = vlSelf->sh4_core__DOT__dec__DOT__d[1U];
    vlSelf->sh4_core__DOT__dec__DOT__up[2U] = vlSelf->sh4_core__DOT__dec__DOT__d[2U];
    vlSelf->sh4_core__DOT__dec__DOT__up[3U] = vlSelf->sh4_core__DOT__dec__DOT__d[3U];
    vlSelf->sh4_core__DOT__dec__DOT__up[4U] = vlSelf->sh4_core__DOT__dec__DOT__d[4U];
    vlSelf->sh4_core__DOT__mulu__DOT__v1 = ((1U & (~ (IData)(vlSelf->sh4_core__DOT__rst_any))) 
                                            && (IData)(vlSelf->sh4_core__DOT__mul_start));
    vlSelf->sh4_core__DOT__mulu__DOT__s1 = vlSelf->sh4_core__DOT__sr_s;
    vlSelf->sh4_core__DOT__mulu__DOT__k1 = (0xfU & 
                                            (vlSelf->sh4_core__DOT__e[9U] 
                                             >> 0x11U));
    vlSelf->sh4_core__DOT__qt_pz = (7U & ((IData)(vlSelf->sh4_core__DOT__qt) 
                                          + (IData)(vlSelf->sh4_core__DOT__pzw)));
    if (vlSelf->sh4_core__DOT__qc_resp) {
        vlSelf->sh4_core__DOT__qc_ok = (1U & ((~ (IData)(vlSelf->sh4_core__DOT__pzw)) 
                                              | (IData)(vlSelf->sh4_core__DOT__qc_nz)));
        vlSelf->sh4_core__DOT__byp = ((~ (IData)(vlSelf->sh4_core__DOT__pzw)) 
                                      & (0U == (IData)(vlSelf->sh4_core__DOT__qc)));
    } else {
        vlSelf->sh4_core__DOT__qc_ok = (1U & (IData)(vlSelf->sh4_core__DOT__qc_nz));
        vlSelf->sh4_core__DOT__byp = 0U;
    }
    vlSelf->sh4_core__DOT__irq_ok = ((IData)(vlSelf->sh4_core__DOT__sleep_q)
                                      ? ((IData)(vlSelf->sh4_core__DOT__nmi_in) 
                                         | (IData)(vlSelf->sh4_core__DOT__lvl_ok))
                                      : (((IData)(vlSelf->sh4_core__DOT__nmi_in) 
                                          & ((~ (IData)(vlSelf->sh4_core__DOT__sr_bl)) 
                                             | (IData)(vlSelf->sh4_core__DOT__nmi_bl_en_r))) 
                                         | ((~ (IData)(vlSelf->sh4_core__DOT__sr_bl)) 
                                            & (IData)(vlSelf->sh4_core__DOT__lvl_ok))));
    sh4_core__DOT____VdfgTmp_h0bb2c032__0 = ((IData)(vlSelf->sh4_core__DOT__fe_dg) 
                                             | (IData)(vlSelf->sh4_core__DOT__fe_qg));
    vlSelf->sh4_core__DOT__dr_done = vlSelf->dr_done;
    vlSelf->sh4_core__DOT__wn0 = vlSelf->sh4_core__DOT__m_p0;
    vlSelf->sh4_core__DOT__wn0 = ((0x3fffffffffULL 
                                   & vlSelf->sh4_core__DOT__wn0) 
                                  | ((QData)((IData)(
                                                     (((IData)(
                                                               (vlSelf->sh4_core__DOT__m_p0 
                                                                >> 0x26U)) 
                                                       & (IData)(vlSelf->sh4_core__DOT__ok)) 
                                                      & (~ (IData)(vlSelf->sh4_core__DOT__miss))))) 
                                     << 0x26U));
    vlSelf->sh4_core__DOT__wn1 = vlSelf->sh4_core__DOT__m_p1;
    vlSelf->sh4_core__DOT__wn1 = ((0x3fffffffffULL 
                                   & vlSelf->sh4_core__DOT__wn1) 
                                  | ((QData)((IData)(
                                                     (((IData)(
                                                               (vlSelf->sh4_core__DOT__m_p1 
                                                                >> 0x26U)) 
                                                       & (IData)(vlSelf->sh4_core__DOT__ok)) 
                                                      & (~ (IData)(vlSelf->sh4_core__DOT__miss))))) 
                                     << 0x26U));
    vlSelf->sh4_core__DOT__wn1 = (0x5fffffffffULL & vlSelf->sh4_core__DOT__wn1);
    vlSelf->sh4_core__DOT__wn1 = ((0x7f00000000ULL 
                                   & vlSelf->sh4_core__DOT__wn1) 
                                  | (IData)((IData)(vlSelf->sh4_core__DOT__ld_val)));
    vlSelf->sh4_core__DOT__fpu_ld_v = (((IData)(vlSelf->sh4_core__DOT__ok) 
                                        & (~ (IData)(vlSelf->sh4_core__DOT__miss))) 
                                       & (vlSelf->sh4_core__DOT__m[0U] 
                                          >> 0x17U));
    vlSelf->trc_v = ((~ (IData)(vlSelf->sh4_core__DOT__miss)) 
                     & (IData)(vlSelf->sh4_core__DOT__ok));
    vlSelf->sh4_core__DOT__mulu__DOT__wr_h = vlSelf->sh4_core__DOT__mul_wr_h;
    vlSelf->sh4_core__DOT__mulu__DOT__wr_l = vlSelf->sh4_core__DOT__mul_wr_l;
    vlSelf->sh4_core__DOT__creg_re = vlSelf->creg_re;
    vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__fpul_wr 
        = ((IData)(vlSelf->sh4_core__DOT__fpul_wr) 
           & (IData)(vlSelf->sh4_core__DOT__ftl));
    vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__fpscr_wr 
        = ((IData)(vlSelf->sh4_core__DOT__fpscr_wr) 
           & (IData)(vlSelf->sh4_core__DOT__ftl));
    vlSelf->creg_we = ((IData)(vlSelf->sh4_core__DOT____VdfgTmp_h6f2b929d__0) 
                       & ((IData)(vlSelf->sh4_core__DOT__m_creg) 
                          & (0U == (IData)(vlSelf->dw_op))));
    vlSelf->dw_req = ((~ ((IData)(vlSelf->sh4_core__DOT__m_mem_int) 
                          | ((IData)(vlSelf->sh4_core__DOT__m_creg) 
                             | (IData)(vlSelf->sh4_core__DOT__sq_conf)))) 
                      & (IData)(vlSelf->sh4_core__DOT____VdfgTmp_h6f2b929d__0));
    vlSelf->sh4_core__DOT__dq_keep = ((IData)(vlSelf->sh4_core__DOT__kd) 
                                      | (((IData)(vlSelf->sh4_core__DOT__fe_dg) 
                                          & (IData)(vlSelf->sh4_core__DOT__rr_d_dly)) 
                                         | (IData)(vlSelf->sh4_core__DOT__fe_qg)));
    vlSelf->sh4_core__DOT__irq_go = ((IData)(vlSelf->sh4_core__DOT__irq_hold) 
                                     & (IData)(vlSelf->sh4_core__DOT__pe_r));
    vlSelf->sh4_core__DOT__dsl = vlSelf->sh4_core__DOT__dec__DOT__seq_last;
    vlSelf->sh4_core__DOT__dec__DOT__us[0U] = vlSelf->sh4_core__DOT__dec__DOT__s[0U];
    vlSelf->sh4_core__DOT__dec__DOT__us[1U] = vlSelf->sh4_core__DOT__dec__DOT__s[1U];
    vlSelf->sh4_core__DOT__dec__DOT__us[2U] = vlSelf->sh4_core__DOT__dec__DOT__s[2U];
    vlSelf->sh4_core__DOT__dec__DOT__us[3U] = vlSelf->sh4_core__DOT__dec__DOT__s[3U];
    vlSelf->sh4_core__DOT__dec__DOT__us[4U] = vlSelf->sh4_core__DOT__dec__DOT__s[4U];
    vlSelf->sh4_core__DOT__dp[0U] = vlSelf->sh4_core__DOT__dec__DOT__up[0U];
    vlSelf->sh4_core__DOT__dp[1U] = vlSelf->sh4_core__DOT__dec__DOT__up[1U];
    vlSelf->sh4_core__DOT__dp[2U] = vlSelf->sh4_core__DOT__dec__DOT__up[2U];
    vlSelf->sh4_core__DOT__dp[3U] = vlSelf->sh4_core__DOT__dec__DOT__up[3U];
    vlSelf->sh4_core__DOT__dp[4U] = vlSelf->sh4_core__DOT__dec__DOT__up[4U];
    vlSelf->sh4_core__DOT__sr_s = vlSelf->__Vdly__sh4_core__DOT__sr_s;
    vlSelf->sh4_core__DOT__e[0U] = vlSelf->__Vdly__sh4_core__DOT__e[0U];
    vlSelf->sh4_core__DOT__e[1U] = vlSelf->__Vdly__sh4_core__DOT__e[1U];
    vlSelf->sh4_core__DOT__e[2U] = vlSelf->__Vdly__sh4_core__DOT__e[2U];
    vlSelf->sh4_core__DOT__e[3U] = vlSelf->__Vdly__sh4_core__DOT__e[3U];
    vlSelf->sh4_core__DOT__e[4U] = vlSelf->__Vdly__sh4_core__DOT__e[4U];
    vlSelf->sh4_core__DOT__e[5U] = vlSelf->__Vdly__sh4_core__DOT__e[5U];
    vlSelf->sh4_core__DOT__e[6U] = vlSelf->__Vdly__sh4_core__DOT__e[6U];
    vlSelf->sh4_core__DOT__e[7U] = vlSelf->__Vdly__sh4_core__DOT__e[7U];
    vlSelf->sh4_core__DOT__e[8U] = vlSelf->__Vdly__sh4_core__DOT__e[8U];
    vlSelf->sh4_core__DOT__e[9U] = vlSelf->__Vdly__sh4_core__DOT__e[9U];
    vlSelf->sh4_core__DOT__e[0xaU] = vlSelf->__Vdly__sh4_core__DOT__e[0xaU];
    vlSelf->sh4_core__DOT__e[0xbU] = vlSelf->__Vdly__sh4_core__DOT__e[0xbU];
    vlSelf->sh4_core__DOT__e[0xcU] = vlSelf->__Vdly__sh4_core__DOT__e[0xcU];
    vlSelf->sh4_core__DOT__e[0xdU] = vlSelf->__Vdly__sh4_core__DOT__e[0xdU];
    vlSelf->sh4_core__DOT__lv_l0 = ((IData)(vlSelf->sh4_core__DOT__dc_q0) 
                                    & (IData)(vlSelf->sh4_core__DOT__qc_ok));
    vlSelf->sh4_core__DOT__ld_pz = ((~ (IData)(vlSelf->sh4_core__DOT__byp)) 
                                    & (IData)(vlSelf->sh4_core__DOT____VdfgTmp_h67e98488__0));
    vlSelf->sh4_core__DOT__dq_pb = ((IData)(vlSelf->sh4_core__DOT__qc_nz) 
                                    | (IData)(vlSelf->sh4_core__DOT__byp));
    vlSelf->sh4_core__DOT__ib_flush = ((~ (IData)(sh4_core__DOT____VdfgTmp_h0bb2c032__0)) 
                                       & (IData)(vlSelf->sh4_core__DOT__fe_redir));
    vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__ld_v 
        = ((IData)(vlSelf->sh4_core__DOT__fpu_ld_v) 
           & (IData)(vlSelf->sh4_core__DOT__ftl));
    vlSelf->sh4_core__DOT__trc_v = vlSelf->trc_v;
    vlSelf->ret_n = (((IData)(vlSelf->trc_v) & (vlSelf->sh4_core__DOT__m[4U] 
                                                >> 0xeU))
                      ? 1U : 0U);
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__fpul_wr 
        = vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__fpul_wr;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__fpscr_wr 
        = vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__fpscr_wr;
    vlSelf->sh4_core__DOT__creg_we = vlSelf->creg_we;
    vlSelf->sh4_core__DOT__dw_req = vlSelf->dw_req;
    vlSelf->sh4_core__DOT__dt_r = ((~ (IData)(vlSelf->sh4_core__DOT__dq_keep)) 
                                   & (IData)(vlSelf->sh4_core__DOT__fe_redir));
    vlSelf->sh4_core__DOT__dsu[0U] = vlSelf->sh4_core__DOT__dec__DOT__us[0U];
    vlSelf->sh4_core__DOT__dsu[1U] = vlSelf->sh4_core__DOT__dec__DOT__us[1U];
    vlSelf->sh4_core__DOT__dsu[2U] = vlSelf->sh4_core__DOT__dec__DOT__us[2U];
    vlSelf->sh4_core__DOT__dsu[3U] = vlSelf->sh4_core__DOT__dec__DOT__us[3U];
    vlSelf->sh4_core__DOT__dsu[4U] = vlSelf->sh4_core__DOT__dec__DOT__us[4U];
    vlSelf->sh4_core__DOT__mulu__DOT__busy = ((IData)(vlSelf->sh4_core__DOT__mulu__DOT__v1) 
                                              | ((IData)(vlSelf->sh4_core__DOT__mulu__DOT__v2) 
                                                 | ((IData)(vlSelf->sh4_core__DOT__mulu__DOT__v3) 
                                                    | (IData)(vlSelf->sh4_core__DOT__mulu__DOT__vq))));
    vlSelf->sh4_core__DOT__mulu__DOT__sbit = vlSelf->sh4_core__DOT__sr_s;
    vlSelf->sh4_core__DOT__sr_val = (((IData)(vlSelf->sh4_core__DOT__sr_md) 
                                      << 0x1eU) | (
                                                   ((IData)(vlSelf->sh4_core__DOT__sr_rb) 
                                                    << 0x1dU) 
                                                   | (((IData)(vlSelf->sh4_core__DOT__sr_bl) 
                                                       << 0x1cU) 
                                                      | (((IData)(vlSelf->sh4_core__DOT__sr_fd) 
                                                          << 0xfU) 
                                                         | (((IData)(vlSelf->sh4_core__DOT__sr_m) 
                                                             << 9U) 
                                                            | (((IData)(vlSelf->sh4_core__DOT__sr_q) 
                                                                << 8U) 
                                                               | (((IData)(vlSelf->sh4_core__DOT__sr_imask) 
                                                                   << 4U) 
                                                                  | (((IData)(vlSelf->sh4_core__DOT__sr_s) 
                                                                      << 1U) 
                                                                     | (IData)(vlSelf->sh4_core__DOT__sr_t)))))))));
    vlSelf->sh4_core__DOT__e_fplong = ((vlSelf->sh4_core__DOT__e[5U] 
                                        >> 0xbU) & 
                                       (vlSelf->sh4_core__DOT__e[0xdU] 
                                        >> 3U));
    vlSelf->sh4_core__DOT__alu__DOT__op = (0x3fU & 
                                           (((0U == 0xbU)
                                              ? 0U : 
                                             (vlSelf->sh4_core__DOT__e[
                                              (((IData)(5U) 
                                                + (IData)(0x16bU)) 
                                               >> 5U)] 
                                              << ((IData)(0x20U) 
                                                  - (IData)(0xbU)))) 
                                            | (vlSelf->sh4_core__DOT__e[0xbU] 
                                               >> 0xbU)));
    vlSelf->sh4_core__DOT__alu__DOT__c_inv = (1U & 
                                              (vlSelf->sh4_core__DOT__e[6U] 
                                               >> 0x10U));
    vlSelf->sh4_core__DOT__alu__DOT__c_zero = (1U & 
                                               (vlSelf->sh4_core__DOT__e[6U] 
                                                >> 0xfU));
    vlSelf->sh4_core__DOT__alu__DOT__c_ones = (1U & 
                                               (vlSelf->sh4_core__DOT__e[6U] 
                                                >> 0xeU));
    vlSelf->sh4_core__DOT__alu__DOT__c_div = (1U & 
                                              (vlSelf->sh4_core__DOT__e[6U] 
                                               >> 0xdU));
    vlSelf->sh4_core__DOT__alu__DOT__sh_neg = (1U & 
                                               (vlSelf->sh4_core__DOT__e[6U] 
                                                >> 0xaU));
    vlSelf->sh4_core__DOT__alu__DOT__sh_sgn = (1U & 
                                               (vlSelf->sh4_core__DOT__e[6U] 
                                                >> 9U));
    vlSelf->sh4_core__DOT__alu__DOT__sh_amt = (0x1fU 
                                               & (((0U 
                                                    == 4U)
                                                    ? 0U
                                                    : 
                                                   (vlSelf->sh4_core__DOT__e[
                                                    (((IData)(4U) 
                                                      + (IData)(0xc4U)) 
                                                     >> 5U)] 
                                                    << 
                                                    ((IData)(0x20U) 
                                                     - (IData)(4U)))) 
                                                  | (vlSelf->sh4_core__DOT__e[6U] 
                                                     >> 4U)));
    vlSelf->sh4_core__DOT__alu__DOT__c_cin = (3U & 
                                              (((0U 
                                                 == 0xbU)
                                                 ? 0U
                                                 : 
                                                (vlSelf->sh4_core__DOT__e[
                                                 (((IData)(1U) 
                                                   + (IData)(0xcbU)) 
                                                  >> 5U)] 
                                                 << 
                                                 ((IData)(0x20U) 
                                                  - (IData)(0xbU)))) 
                                               | (vlSelf->sh4_core__DOT__e[6U] 
                                                  >> 0xbU)));
    vlSelf->sh4_core__DOT__alu__DOT__rs_shd = (1U & 
                                               (vlSelf->sh4_core__DOT__e[5U] 
                                                >> 0x1fU));
    vlSelf->sh4_core__DOT__alu__DOT__rs_oth = (1U & 
                                               (vlSelf->sh4_core__DOT__e[6U] 
                                                >> 0U));
    vlSelf->sh4_core__DOT__mulu__DOT__kind = (0xfU 
                                              & (((0U 
                                                   == 0x11U)
                                                   ? 0U
                                                   : 
                                                  (vlSelf->sh4_core__DOT__e[
                                                   (((IData)(3U) 
                                                     + (IData)(0x131U)) 
                                                    >> 5U)] 
                                                   << 
                                                   ((IData)(0x20U) 
                                                    - (IData)(0x11U)))) 
                                                 | (vlSelf->sh4_core__DOT__e[9U] 
                                                    >> 0x11U)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_fop 
        = (0x1fU & (((0U == 4U) ? 0U : (vlSelf->sh4_core__DOT__e[
                                        (((IData)(4U) 
                                          + (IData)(0x124U)) 
                                         >> 5U)] << 
                                        ((IData)(0x20U) 
                                         - (IData)(4U)))) 
                    | (vlSelf->sh4_core__DOT__e[9U] 
                       >> 4U)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_fn 
        = (0x1fU & (((0U == 0x1fU) ? 0U : (vlSelf->sh4_core__DOT__e[
                                           (((IData)(4U) 
                                             + (IData)(0x11fU)) 
                                            >> 5U)] 
                                           << ((IData)(0x20U) 
                                               - (IData)(0x1fU)))) 
                    | (vlSelf->sh4_core__DOT__e[8U] 
                       >> 0x1fU)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_fm 
        = (0x1fU & (((0U == 0x1aU) ? 0U : (vlSelf->sh4_core__DOT__e[
                                           (((IData)(4U) 
                                             + (IData)(0x11aU)) 
                                            >> 5U)] 
                                           << ((IData)(0x20U) 
                                               - (IData)(0x1aU)))) 
                    | (vlSelf->sh4_core__DOT__e[8U] 
                       >> 0x1aU)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_fvn 
        = (3U & (((0U == 0x18U) ? 0U : (vlSelf->sh4_core__DOT__e[
                                        (((IData)(1U) 
                                          + (IData)(0x118U)) 
                                         >> 5U)] << 
                                        ((IData)(0x20U) 
                                         - (IData)(0x18U)))) 
                 | (vlSelf->sh4_core__DOT__e[8U] >> 0x18U)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_fvm 
        = (3U & (((0U == 0x16U) ? 0U : (vlSelf->sh4_core__DOT__e[
                                        (((IData)(1U) 
                                          + (IData)(0x116U)) 
                                         >> 5U)] << 
                                        ((IData)(0x20U) 
                                         - (IData)(0x16U)))) 
                 | (vlSelf->sh4_core__DOT__e[8U] >> 0x16U)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_cls 
        = (3U & (((0U == 4U) ? 0U : (vlSelf->sh4_core__DOT__e[
                                     (((IData)(1U) 
                                       + (IData)(0xa4U)) 
                                      >> 5U)] << ((IData)(0x20U) 
                                                  - (IData)(4U)))) 
                 | (vlSelf->sh4_core__DOT__e[5U] >> 4U)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_kind 
        = (3U & (((0U == 2U) ? 0U : (vlSelf->sh4_core__DOT__e[
                                     (((IData)(1U) 
                                       + (IData)(0xa2U)) 
                                      >> 5U)] << ((IData)(0x20U) 
                                                  - (IData)(2U)))) 
                 | (vlSelf->sh4_core__DOT__e[5U] >> 2U)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_fmaop 
        = (3U & (((0U == 0U) ? 0U : (vlSelf->sh4_core__DOT__e[
                                     (((IData)(1U) 
                                       + (IData)(0xa0U)) 
                                      >> 5U)] << ((IData)(0x20U) 
                                                  - (IData)(0U)))) 
                 | (vlSelf->sh4_core__DOT__e[5U] >> 0U)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_ftrc 
        = (1U & (vlSelf->sh4_core__DOT__e[4U] >> 0x1fU));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_x 
        = (1U & (vlSelf->sh4_core__DOT__e[4U] >> 0x1eU));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_sf 
        = (1U & (vlSelf->sh4_core__DOT__e[4U] >> 0x1dU));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_sm 
        = (1U & (vlSelf->sh4_core__DOT__e[4U] >> 0x1cU));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_ov 
        = (1U & (vlSelf->sh4_core__DOT__e[4U] >> 0x1bU));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__cmpu__DOT__gt 
        = (6U == (0x1fU & (((0U == 4U) ? 0U : (vlSelf->sh4_core__DOT__e[
                                               (((IData)(4U) 
                                                 + (IData)(0x124U)) 
                                                >> 5U)] 
                                               << ((IData)(0x20U) 
                                                   - (IData)(4U)))) 
                           | (vlSelf->sh4_core__DOT__e[9U] 
                              >> 4U))));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__cmpu32__DOT__gt 
        = (6U == (0x1fU & (((0U == 4U) ? 0U : (vlSelf->sh4_core__DOT__e[
                                               (((IData)(4U) 
                                                 + (IData)(0x124U)) 
                                                >> 5U)] 
                                               << ((IData)(0x20U) 
                                                   - (IData)(4U)))) 
                           | (vlSelf->sh4_core__DOT__e[9U] 
                              >> 4U))));
    vlSelf->sh4_core__DOT__e_ldw = ((vlSelf->sh4_core__DOT__e[5U] 
                                     >> 0xaU) & (vlSelf->sh4_core__DOT__e[0xdU] 
                                                 >> 3U));
    vlSelf->sh4_core__DOT__e_ldi = (0x1fU & vlSelf->sh4_core__DOT__e[7U]);
    vlSelf->sh4_core__DOT__e_u[0U] = ((vlSelf->sh4_core__DOT__e[9U] 
                                       << 0xdU) | (
                                                   vlSelf->sh4_core__DOT__e[8U] 
                                                   >> 0x13U));
    vlSelf->sh4_core__DOT__e_u[1U] = ((vlSelf->sh4_core__DOT__e[0xaU] 
                                       << 0xdU) | (
                                                   vlSelf->sh4_core__DOT__e[9U] 
                                                   >> 0x13U));
    vlSelf->sh4_core__DOT__e_u[2U] = ((vlSelf->sh4_core__DOT__e[0xbU] 
                                       << 0xdU) | (
                                                   vlSelf->sh4_core__DOT__e[0xaU] 
                                                   >> 0x13U));
    vlSelf->sh4_core__DOT__e_u[3U] = ((vlSelf->sh4_core__DOT__e[0xcU] 
                                       << 0xdU) | (
                                                   vlSelf->sh4_core__DOT__e[0xbU] 
                                                   >> 0x13U));
    vlSelf->sh4_core__DOT__e_u[4U] = (0xffffU & ((vlSelf->sh4_core__DOT__e[0xdU] 
                                                  << 0xdU) 
                                                 | (vlSelf->sh4_core__DOT__e[0xcU] 
                                                    >> 0x13U)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_isp 
        = (2U == (3U & (vlSelf->sh4_core__DOT__e[5U] 
                        >> 4U)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_fmaop_v 
        = (1U == (3U & (vlSelf->sh4_core__DOT__e[5U] 
                        >> 2U)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_msop_v 
        = (2U == (3U & (vlSelf->sh4_core__DOT__e[5U] 
                        >> 2U)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_isx 
        = (0U == (3U & (vlSelf->sh4_core__DOT__e[5U] 
                        >> 4U)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_isq 
        = (1U == (3U & (vlSelf->sh4_core__DOT__e[5U] 
                        >> 4U)));
    vlSelf->dr_st = (1U & (~ (vlSelf->sh4_core__DOT__e[0xaU] 
                              >> 6U)));
    vlSelf->dr_size = (3U & (vlSelf->sh4_core__DOT__e[0xaU] 
                             >> 3U));
    vlSelf->sh4_core__DOT__e_pcd = (((vlSelf->sh4_core__DOT__e[8U] 
                                      << 0xdU) | (vlSelf->sh4_core__DOT__e[7U] 
                                                  >> 0x13U)) 
                                    + ((0x200000U & 
                                        vlSelf->sh4_core__DOT__e[0xcU])
                                        ? 4U : ((0x400U 
                                                 & vlSelf->sh4_core__DOT__e[9U])
                                                 ? 0xfffffffeU
                                                 : 2U)));
    vlSelf->sh4_core__DOT__e_fp = ((vlSelf->sh4_core__DOT__e[5U] 
                                    >> 0xcU) & (vlSelf->sh4_core__DOT__e[0xdU] 
                                                >> 3U));
    vlSelf->sh4_core__DOT__br_cond = ((3U == (0xfU 
                                              & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                 >> 0x11U))) 
                                      | (4U == (0xfU 
                                                & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                   >> 0x11U))));
    vlSelf->sh4_core__DOT____VdfgTmp_h5e93aa4d__0 = 
        ((5U == (0xfU & (vlSelf->sh4_core__DOT__e[0xcU] 
                         >> 0x11U))) | (6U == (0xfU 
                                               & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                  >> 0x11U))));
    vlSelf->sh4_core__DOT__br_taken = ((3U == (0xfU 
                                               & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                  >> 0x11U)))
                                        ? (IData)(vlSelf->sh4_core__DOT__t_f)
                                        : ((4U != (0xfU 
                                                   & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                      >> 0x11U))) 
                                           || (1U & 
                                               (~ (IData)(vlSelf->sh4_core__DOT__t_f)))));
    vlSelf->sh4_core__DOT__tgt_hx = ((IData)(vlSelf->sh4_core__DOT__x_fire)
                                      ? ([&]() {
                vlSelf->__Vfunc_sh4_core__DOT__hx__59__a 
                    = vlSelf->sh4_core__DOT__x_tgt;
                vlSelf->__Vfunc_sh4_core__DOT__hx__59__Vfuncout 
                    = (0x1fU & ((vlSelf->__Vfunc_sh4_core__DOT__hx__59__a 
                                 >> 0xaU) ^ (vlSelf->__Vfunc_sh4_core__DOT__hx__59__a 
                                             >> 0xfU)));
            }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__hx__59__Vfuncout))
                                      : ((IData)(vlSelf->sh4_core__DOT__rp_v)
                                          ? ([&]() {
                    vlSelf->__Vfunc_sh4_core__DOT__hx__60__a 
                        = vlSelf->sh4_core__DOT__rp_pc;
                    vlSelf->__Vfunc_sh4_core__DOT__hx__60__Vfuncout 
                        = (0x1fU & ((vlSelf->__Vfunc_sh4_core__DOT__hx__60__a 
                                     >> 0xaU) ^ (vlSelf->__Vfunc_sh4_core__DOT__hx__60__a 
                                                 >> 0xfU)));
                }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__hx__60__Vfuncout))
                                          : ((IData)(vlSelf->sh4_core__DOT__rr_e_v)
                                              ? ([&]() {
                        vlSelf->__Vfunc_sh4_core__DOT__hx__61__a 
                            = vlSelf->sh4_core__DOT__rr_e_tgt;
                        vlSelf->__Vfunc_sh4_core__DOT__hx__61__Vfuncout 
                            = (0x1fU & ((vlSelf->__Vfunc_sh4_core__DOT__hx__61__a 
                                         >> 0xaU) ^ 
                                        (vlSelf->__Vfunc_sh4_core__DOT__hx__61__a 
                                         >> 0xfU)));
                    }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__hx__61__Vfuncout))
                                              : ((IData)(vlSelf->sh4_core__DOT__rr_i_v)
                                                  ? 
                                                 ([&]() {
                            vlSelf->__Vfunc_sh4_core__DOT__hx__62__a 
                                = ((vlSelf->sh4_core__DOT__e[3U] 
                                    << 6U) | (vlSelf->sh4_core__DOT__e[2U] 
                                              >> 0x1aU));
                            vlSelf->__Vfunc_sh4_core__DOT__hx__62__Vfuncout 
                                = (0x1fU & ((vlSelf->__Vfunc_sh4_core__DOT__hx__62__a 
                                             >> 0xaU) 
                                            ^ (vlSelf->__Vfunc_sh4_core__DOT__hx__62__a 
                                               >> 0xfU)));
                        }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__hx__62__Vfuncout))
                                                  : 
                                                 (((IData)(vlSelf->sh4_core__DOT__rp_fe) 
                                                   & (~ (IData)(vlSelf->sh4_core__DOT__rh_r)))
                                                   ? 
                                                  ([&]() {
                                vlSelf->__Vfunc_sh4_core__DOT__hx__63__a 
                                    = vlSelf->sh4_core__DOT__rp_pc;
                                vlSelf->__Vfunc_sh4_core__DOT__hx__63__Vfuncout 
                                    = (0x1fU & ((vlSelf->__Vfunc_sh4_core__DOT__hx__63__a 
                                                 >> 0xaU) 
                                                ^ (vlSelf->__Vfunc_sh4_core__DOT__hx__63__a 
                                                   >> 0xfU)));
                            }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__hx__63__Vfuncout))
                                                   : 
                                                  ((IData)(vlSelf->sh4_core__DOT__rr_q_v)
                                                    ? 
                                                   ([&]() {
                                    vlSelf->__Vfunc_sh4_core__DOT__hx__64__a 
                                        = vlSelf->sh4_core__DOT__rr_q_tgt;
                                    vlSelf->__Vfunc_sh4_core__DOT__hx__64__Vfuncout 
                                        = (0x1fU & 
                                           ((vlSelf->__Vfunc_sh4_core__DOT__hx__64__a 
                                             >> 0xaU) 
                                            ^ (vlSelf->__Vfunc_sh4_core__DOT__hx__64__a 
                                               >> 0xfU)));
                                }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__hx__64__Vfuncout))
                                                    : 
                                                   ((IData)(vlSelf->sh4_core__DOT__d_go)
                                                     ? 
                                                    ([&]() {
                                        vlSelf->__Vfunc_sh4_core__DOT__hx__65__a 
                                            = vlSelf->sh4_core__DOT__rr_id_tgt;
                                        vlSelf->__Vfunc_sh4_core__DOT__hx__65__Vfuncout 
                                            = (0x1fU 
                                               & ((vlSelf->__Vfunc_sh4_core__DOT__hx__65__a 
                                                   >> 0xaU) 
                                                  ^ 
                                                  (vlSelf->__Vfunc_sh4_core__DOT__hx__65__a 
                                                   >> 0xfU)));
                                    }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__hx__65__Vfuncout))
                                                     : 0U)))))));
    vlSelf->sh4_core__DOT__tgt_f = ((IData)(vlSelf->sh4_core__DOT__x_fire)
                                     ? vlSelf->sh4_core__DOT__x_tgt
                                     : ((IData)(vlSelf->sh4_core__DOT__rp_v)
                                         ? vlSelf->sh4_core__DOT__rp_pc
                                         : ((IData)(vlSelf->sh4_core__DOT__rr_e_v)
                                             ? vlSelf->sh4_core__DOT__rr_e_tgt
                                             : ((IData)(vlSelf->sh4_core__DOT__rr_i_v)
                                                 ? 
                                                ((vlSelf->sh4_core__DOT__e[3U] 
                                                  << 6U) 
                                                 | (vlSelf->sh4_core__DOT__e[2U] 
                                                    >> 0x1aU))
                                                 : 
                                                (((IData)(vlSelf->sh4_core__DOT__rp_fe) 
                                                  & (~ (IData)(vlSelf->sh4_core__DOT__rh_r)))
                                                  ? vlSelf->sh4_core__DOT__rp_pc
                                                  : 
                                                 ((IData)(vlSelf->sh4_core__DOT__rr_q_v)
                                                   ? vlSelf->sh4_core__DOT__rr_q_tgt
                                                   : 
                                                  ((IData)(vlSelf->sh4_core__DOT__d_go)
                                                    ? vlSelf->sh4_core__DOT__rr_id_tgt
                                                    : 0U)))))));
    sh4_core__DOT____Vcellinp__mt__sgn = (IData)((0U 
                                                  != 
                                                  (0x1400000U 
                                                   & vlSelf->sh4_core__DOT__e[5U])));
    sh4_core__DOT____Vcellinp__mt__strict = (IData)(
                                                    (0U 
                                                     != 
                                                     (0x1800000U 
                                                      & vlSelf->sh4_core__DOT__e[5U])));
    vlSelf->sh4_core__DOT__ex_w0 = (((~ (vlSelf->sh4_core__DOT__e[7U] 
                                         >> 0x10U)) 
                                     & (vlSelf->sh4_core__DOT__e[0xbU] 
                                        >> 0x1aU)) 
                                    & (vlSelf->sh4_core__DOT__e[0xdU] 
                                       >> 3U));
    vlSelf->sh4_core__DOT__opb2 = ((0U == (3U & (vlSelf->sh4_core__DOT__e[0U] 
                                                 >> 6U)))
                                    ? ((vlSelf->sh4_core__DOT__e[2U] 
                                        << 6U) | (vlSelf->sh4_core__DOT__e[1U] 
                                                  >> 0x1aU))
                                    : ((1U == (3U & 
                                               (vlSelf->sh4_core__DOT__e[0U] 
                                                >> 6U)))
                                        ? (IData)(vlSelf->sh4_core__DOT__m_p0)
                                        : ((2U == (3U 
                                                   & (vlSelf->sh4_core__DOT__e[0U] 
                                                      >> 6U)))
                                            ? (IData)(vlSelf->sh4_core__DOT__w_p0)
                                            : (IData)(vlSelf->sh4_core__DOT__w_p1))));
    vlSelf->sh4_core__DOT____VdfgTmp_h35f1abec__0 = 
        ((~ (IData)(vlSelf->sh4_core__DOT__e_kill)) 
         & (vlSelf->sh4_core__DOT__e[0xdU] >> 3U));
    vlSelf->sh4_core__DOT__cr_w_e = ((8U & vlSelf->sh4_core__DOT__e[0xdU])
                                      ? (0xfffU & (
                                                   vlSelf->sh4_core__DOT__e[6U] 
                                                   >> 0x11U))
                                      : 0U);
    vlSelf->sh4_core__DOT__rte_in_flight = (1U & ((
                                                   (vlSelf->sh4_core__DOT__e[0xdU] 
                                                    >> 3U) 
                                                   & (vlSelf->sh4_core__DOT__e[5U] 
                                                      >> 7U)) 
                                                  | ((vlSelf->sh4_core__DOT__m[5U] 
                                                      >> 0x10U) 
                                                     & (vlSelf->sh4_core__DOT__m[0U] 
                                                        >> 6U))));
    vlSelf->sh4_core__DOT__mulk_in_e = ((vlSelf->sh4_core__DOT__e[5U] 
                                         >> 8U) & (
                                                   vlSelf->sh4_core__DOT__e[0xdU] 
                                                   >> 3U));
    vlSelf->sh4_core__DOT__e_fcmp = ((vlSelf->sh4_core__DOT__e[5U] 
                                      >> 0xdU) & (vlSelf->sh4_core__DOT__e[0xdU] 
                                                  >> 3U));
    vlSelf->sh4_core__DOT__e_ld = ((vlSelf->sh4_core__DOT__e[5U] 
                                    >> 9U) & (vlSelf->sh4_core__DOT__e[0xdU] 
                                              >> 3U));
    vlSelf->sh4_core__DOT__srw_e = ((vlSelf->sh4_core__DOT__e[5U] 
                                     >> 6U) & (vlSelf->sh4_core__DOT__e[0xdU] 
                                               >> 3U));
    vlSelf->sh4_core__DOT__opr = ((0U == (3U & vlSelf->sh4_core__DOT__e[0U]))
                                   ? ((vlSelf->sh4_core__DOT__e[1U] 
                                       << 6U) | (vlSelf->sh4_core__DOT__e[0U] 
                                                 >> 0x1aU))
                                   : ((1U == (3U & 
                                              vlSelf->sh4_core__DOT__e[0U]))
                                       ? (IData)(vlSelf->sh4_core__DOT__m_p0)
                                       : ((2U == (3U 
                                                  & vlSelf->sh4_core__DOT__e[0U]))
                                           ? (IData)(vlSelf->sh4_core__DOT__w_p0)
                                           : (IData)(vlSelf->sh4_core__DOT__w_p1))));
    vlSelf->sh4_core__DOT__opa2 = ((0U == (3U & (vlSelf->sh4_core__DOT__e[0U] 
                                                 >> 8U)))
                                    ? ((vlSelf->sh4_core__DOT__e[3U] 
                                        << 6U) | (vlSelf->sh4_core__DOT__e[2U] 
                                                  >> 0x1aU))
                                    : ((1U == (3U & 
                                               (vlSelf->sh4_core__DOT__e[0U] 
                                                >> 8U)))
                                        ? (IData)(vlSelf->sh4_core__DOT__m_p0)
                                        : ((2U == (3U 
                                                   & (vlSelf->sh4_core__DOT__e[0U] 
                                                      >> 8U)))
                                            ? (IData)(vlSelf->sh4_core__DOT__w_p0)
                                            : (IData)(vlSelf->sh4_core__DOT__w_p1))));
    vlSelf->sh4_core__DOT__opb = ((0xffffff00U & vlSelf->sh4_core__DOT__opb) 
                                  | (0xffU & ((0U == 
                                               (3U 
                                                & (vlSelf->sh4_core__DOT__e[0U] 
                                                   >> 0xaU)))
                                               ? ((
                                                   vlSelf->sh4_core__DOT__e[4U] 
                                                   << 6U) 
                                                  | (vlSelf->sh4_core__DOT__e[3U] 
                                                     >> 0x1aU))
                                               : ((1U 
                                                   == 
                                                   (3U 
                                                    & (vlSelf->sh4_core__DOT__e[0U] 
                                                       >> 0xaU)))
                                                   ? (IData)(vlSelf->sh4_core__DOT__m_p0)
                                                   : 
                                                  ((2U 
                                                    == 
                                                    (3U 
                                                     & (vlSelf->sh4_core__DOT__e[0U] 
                                                        >> 0xaU)))
                                                    ? (IData)(vlSelf->sh4_core__DOT__w_p0)
                                                    : (IData)(vlSelf->sh4_core__DOT__w_p1))))));
    vlSelf->sh4_core__DOT__opb = ((0xffff00ffU & vlSelf->sh4_core__DOT__opb) 
                                  | (0xff00U & (((0U 
                                                  == 
                                                  (3U 
                                                   & (vlSelf->sh4_core__DOT__e[0U] 
                                                      >> 0xcU)))
                                                  ? 
                                                 ((vlSelf->sh4_core__DOT__e[4U] 
                                                   << 0x1eU) 
                                                  | (vlSelf->sh4_core__DOT__e[4U] 
                                                     >> 2U))
                                                  : 
                                                 ((1U 
                                                   == 
                                                   (3U 
                                                    & (vlSelf->sh4_core__DOT__e[0U] 
                                                       >> 0xcU)))
                                                   ? (IData)(
                                                             (vlSelf->sh4_core__DOT__m_p0 
                                                              >> 8U))
                                                   : 
                                                  ((2U 
                                                    == 
                                                    (3U 
                                                     & (vlSelf->sh4_core__DOT__e[0U] 
                                                        >> 0xcU)))
                                                    ? (IData)(
                                                              (vlSelf->sh4_core__DOT__w_p0 
                                                               >> 8U))
                                                    : (IData)(
                                                              (vlSelf->sh4_core__DOT__w_p1 
                                                               >> 8U))))) 
                                                << 8U)));
    vlSelf->sh4_core__DOT__opb = ((0xff00ffffU & vlSelf->sh4_core__DOT__opb) 
                                  | (0xff0000U & ((
                                                   (0U 
                                                    == 
                                                    (3U 
                                                     & (vlSelf->sh4_core__DOT__e[0U] 
                                                        >> 0xeU)))
                                                    ? 
                                                   ((vlSelf->sh4_core__DOT__e[4U] 
                                                     << 0x16U) 
                                                    | (vlSelf->sh4_core__DOT__e[4U] 
                                                       >> 0xaU))
                                                    : 
                                                   ((1U 
                                                     == 
                                                     (3U 
                                                      & (vlSelf->sh4_core__DOT__e[0U] 
                                                         >> 0xeU)))
                                                     ? (IData)(
                                                               (vlSelf->sh4_core__DOT__m_p0 
                                                                >> 0x10U))
                                                     : 
                                                    ((2U 
                                                      == 
                                                      (3U 
                                                       & (vlSelf->sh4_core__DOT__e[0U] 
                                                          >> 0xeU)))
                                                      ? (IData)(
                                                                (vlSelf->sh4_core__DOT__w_p0 
                                                                 >> 0x10U))
                                                      : (IData)(
                                                                (vlSelf->sh4_core__DOT__w_p1 
                                                                 >> 0x10U))))) 
                                                  << 0x10U)));
    vlSelf->sh4_core__DOT__opb = ((0xffffffU & vlSelf->sh4_core__DOT__opb) 
                                  | (((0U == (3U & 
                                              (vlSelf->sh4_core__DOT__e[0U] 
                                               >> 0x10U)))
                                       ? ((vlSelf->sh4_core__DOT__e[4U] 
                                           << 0xeU) 
                                          | (vlSelf->sh4_core__DOT__e[4U] 
                                             >> 0x12U))
                                       : ((1U == (3U 
                                                  & (vlSelf->sh4_core__DOT__e[0U] 
                                                     >> 0x10U)))
                                           ? (IData)(
                                                     (vlSelf->sh4_core__DOT__m_p0 
                                                      >> 0x18U))
                                           : ((2U == 
                                               (3U 
                                                & (vlSelf->sh4_core__DOT__e[0U] 
                                                   >> 0x10U)))
                                               ? (IData)(
                                                         (vlSelf->sh4_core__DOT__w_p0 
                                                          >> 0x18U))
                                               : (IData)(
                                                         (vlSelf->sh4_core__DOT__w_p1 
                                                          >> 0x18U))))) 
                                     << 0x18U));
    vlSelf->sh4_core__DOT__opa = ((0xffffff00U & vlSelf->sh4_core__DOT__opa) 
                                  | (0xffU & ((0U == 
                                               (3U 
                                                & (vlSelf->sh4_core__DOT__e[0U] 
                                                   >> 0x12U)))
                                               ? ((
                                                   vlSelf->sh4_core__DOT__e[3U] 
                                                   << 6U) 
                                                  | (vlSelf->sh4_core__DOT__e[2U] 
                                                     >> 0x1aU))
                                               : ((1U 
                                                   == 
                                                   (3U 
                                                    & (vlSelf->sh4_core__DOT__e[0U] 
                                                       >> 0x12U)))
                                                   ? (IData)(vlSelf->sh4_core__DOT__m_p0)
                                                   : 
                                                  ((2U 
                                                    == 
                                                    (3U 
                                                     & (vlSelf->sh4_core__DOT__e[0U] 
                                                        >> 0x12U)))
                                                    ? (IData)(vlSelf->sh4_core__DOT__w_p0)
                                                    : (IData)(vlSelf->sh4_core__DOT__w_p1))))));
    vlSelf->sh4_core__DOT__opa = ((0xffff00ffU & vlSelf->sh4_core__DOT__opa) 
                                  | (0xff00U & (((0U 
                                                  == 
                                                  (3U 
                                                   & (vlSelf->sh4_core__DOT__e[0U] 
                                                      >> 0x14U)))
                                                  ? 
                                                 ((vlSelf->sh4_core__DOT__e[3U] 
                                                   << 0x1eU) 
                                                  | (vlSelf->sh4_core__DOT__e[3U] 
                                                     >> 2U))
                                                  : 
                                                 ((1U 
                                                   == 
                                                   (3U 
                                                    & (vlSelf->sh4_core__DOT__e[0U] 
                                                       >> 0x14U)))
                                                   ? (IData)(
                                                             (vlSelf->sh4_core__DOT__m_p0 
                                                              >> 8U))
                                                   : 
                                                  ((2U 
                                                    == 
                                                    (3U 
                                                     & (vlSelf->sh4_core__DOT__e[0U] 
                                                        >> 0x14U)))
                                                    ? (IData)(
                                                              (vlSelf->sh4_core__DOT__w_p0 
                                                               >> 8U))
                                                    : (IData)(
                                                              (vlSelf->sh4_core__DOT__w_p1 
                                                               >> 8U))))) 
                                                << 8U)));
    vlSelf->sh4_core__DOT__opa = ((0xff00ffffU & vlSelf->sh4_core__DOT__opa) 
                                  | (0xff0000U & ((
                                                   (0U 
                                                    == 
                                                    (3U 
                                                     & (vlSelf->sh4_core__DOT__e[0U] 
                                                        >> 0x16U)))
                                                    ? 
                                                   ((vlSelf->sh4_core__DOT__e[3U] 
                                                     << 0x16U) 
                                                    | (vlSelf->sh4_core__DOT__e[3U] 
                                                       >> 0xaU))
                                                    : 
                                                   ((1U 
                                                     == 
                                                     (3U 
                                                      & (vlSelf->sh4_core__DOT__e[0U] 
                                                         >> 0x16U)))
                                                     ? (IData)(
                                                               (vlSelf->sh4_core__DOT__m_p0 
                                                                >> 0x10U))
                                                     : 
                                                    ((2U 
                                                      == 
                                                      (3U 
                                                       & (vlSelf->sh4_core__DOT__e[0U] 
                                                          >> 0x16U)))
                                                      ? (IData)(
                                                                (vlSelf->sh4_core__DOT__w_p0 
                                                                 >> 0x10U))
                                                      : (IData)(
                                                                (vlSelf->sh4_core__DOT__w_p1 
                                                                 >> 0x10U))))) 
                                                  << 0x10U)));
    vlSelf->sh4_core__DOT__opa = ((0xffffffU & vlSelf->sh4_core__DOT__opa) 
                                  | (((0U == (3U & 
                                              (vlSelf->sh4_core__DOT__e[0U] 
                                               >> 0x18U)))
                                       ? ((vlSelf->sh4_core__DOT__e[3U] 
                                           << 0xeU) 
                                          | (vlSelf->sh4_core__DOT__e[3U] 
                                             >> 0x12U))
                                       : ((1U == (3U 
                                                  & (vlSelf->sh4_core__DOT__e[0U] 
                                                     >> 0x18U)))
                                           ? (IData)(
                                                     (vlSelf->sh4_core__DOT__m_p0 
                                                      >> 0x18U))
                                           : ((2U == 
                                               (3U 
                                                & (vlSelf->sh4_core__DOT__e[0U] 
                                                   >> 0x18U)))
                                               ? (IData)(
                                                         (vlSelf->sh4_core__DOT__w_p0 
                                                          >> 0x18U))
                                               : (IData)(
                                                         (vlSelf->sh4_core__DOT__w_p1 
                                                          >> 0x18U))))) 
                                     << 0x18U));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__ld_v 
        = vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__ld_v;
    vlSelf->sh4_core__DOT__ret_n = vlSelf->ret_n;
    vlSelf->sh4_core__DOT__mul_busy = vlSelf->sh4_core__DOT__mulu__DOT__busy;
    vlSelf->sh4_core__DOT__dr_st = vlSelf->dr_st;
    vlSelf->sh4_core__DOT__dr_size = vlSelf->dr_size;
    vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__g_pc 
        = ((0x40000U & vlSelf->sh4_core__DOT__e[7U])
            ? vlSelf->sh4_core__DOT__e_pcd : ((vlSelf->sh4_core__DOT__e[8U] 
                                               << 0xdU) 
                                              | (vlSelf->sh4_core__DOT__e[7U] 
                                                 >> 0x13U)));
    vlSelf->sh4_core__DOT__br_fall = vlSelf->sh4_core__DOT__e_pcd;
    vlSelf->sh4_core__DOT__br_jump = ((IData)(vlSelf->sh4_core__DOT____VdfgTmp_h5e93aa4d__0) 
                                      | ((7U == (0xfU 
                                                 & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                    >> 0x11U))) 
                                         | ((8U == 
                                             (0xfU 
                                              & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                 >> 0x11U))) 
                                            | ((9U 
                                                == 
                                                (0xfU 
                                                 & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                    >> 0x11U))) 
                                               | (0xaU 
                                                  == 
                                                  (0xfU 
                                                   & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                      >> 0x11U)))))));
    vlSelf->sh4_core__DOT__mt__DOT__sgn = sh4_core__DOT____Vcellinp__mt__sgn;
    vlSelf->sh4_core__DOT__mt__DOT__strict = sh4_core__DOT____Vcellinp__mt__strict;
    vlSelf->sh4_core__DOT__tgt_fault = (1U & ((~ (IData)(vlSelf->sh4_core__DOT__x_fire_q)) 
                                              & (vlSelf->sh4_core__DOT__tgt_f 
                                                 | ((~ (IData)(vlSelf->sh4_core__DOT__sr_md)) 
                                                    & (vlSelf->sh4_core__DOT__tgt_f 
                                                       >> 0x1fU)))));
    vlSelf->sh4_core__DOT__mulu__DOT__b = vlSelf->sh4_core__DOT__opb2;
    vlSelf->sh4_core__DOT__ev = ((~ (vlSelf->sh4_core__DOT__e[7U] 
                                     >> 0x10U)) & (IData)(vlSelf->sh4_core__DOT____VdfgTmp_h35f1abec__0));
    vlSelf->sh4_core__DOT__hz_mac = (1U & (((vlSelf->sh4_core__DOT__ib0[6U] 
                                             >> 0xaU) 
                                            & ((IData)(vlSelf->sh4_core__DOT__mulu__DOT__busy) 
                                               | (IData)(vlSelf->sh4_core__DOT__mulk_in_e))) 
                                           | ((vlSelf->sh4_core__DOT__ib0[6U] 
                                               >> 9U) 
                                              & (IData)(
                                                        ((0U 
                                                          != 
                                                          (0x180U 
                                                           & (IData)(vlSelf->sh4_core__DOT__cr_w_e))) 
                                                         | (0U 
                                                            != 
                                                            (0x180U 
                                                             & (IData)(vlSelf->sh4_core__DOT__cr_w_m))))))));
    vlSelf->sh4_core__DOT__hz_misc = (1U & (((((vlSelf->sh4_core__DOT__ib0[6U] 
                                                >> 8U) 
                                               & (IData)(vlSelf->sh4_core__DOT__e_ld)) 
                                              | ((vlSelf->sh4_core__DOT__ib0[6U] 
                                                  >> 7U) 
                                                 & (IData)(vlSelf->dw_full))) 
                                             | ((vlSelf->sh4_core__DOT__ib0[6U] 
                                                 >> 0xbU) 
                                                & (((vlSelf->sh4_core__DOT__e[0xdU] 
                                                     >> 3U) 
                                                    & (IData)(
                                                              (0U 
                                                               != 
                                                               (0x180U 
                                                                & vlSelf->sh4_core__DOT__e[0xaU])))) 
                                                   | ((vlSelf->sh4_core__DOT__m[5U] 
                                                       >> 0x10U) 
                                                      & (IData)(
                                                                (0U 
                                                                 != 
                                                                 (0x28000U 
                                                                  & vlSelf->sh4_core__DOT__m[0U]))))))) 
                                            | ((vlSelf->sh4_core__DOT__ib0[6U] 
                                                >> 0xcU) 
                                               & (((IData)(
                                                           (vlSelf->sh4_core__DOT__m_p1 
                                                            >> 0x26U)) 
                                                   & (IData)(vlSelf->sh4_core__DOT__shd_a_q)) 
                                                  | (IData)(vlSelf->sh4_core__DOT__shd_b_q)))));
    vlSelf->sh4_core__DOT__srw_pend = ((IData)(vlSelf->sh4_core__DOT__ib0_srw) 
                                       | ((IData)(vlSelf->sh4_core__DOT__srw_e) 
                                          | (IData)(vlSelf->sh4_core__DOT__srw_m)));
    vlSelf->sh4_core__DOT__blk = ((IData)(vlSelf->sh4_core__DOT__srw_e) 
                                  | ((IData)(vlSelf->sh4_core__DOT__srw_m) 
                                     | ((vlSelf->sh4_core__DOT__ib0[5U] 
                                         >> 0xfU) & (IData)(vlSelf->sh4_core__DOT__rte_in_flight))));
    vlSelf->sh4_core__DOT__mulu__DOT__a = vlSelf->sh4_core__DOT__opa2;
    vlSelf->sh4_core__DOT__ls_lo16 = (0x1ffffU & ((0xffffU 
                                                   & vlSelf->sh4_core__DOT__opa2) 
                                                  + 
                                                  (0xffffU 
                                                   & vlSelf->sh4_core__DOT__opr)));
    vlSelf->sh4_core__DOT__ls_lo8 = (0x1ffU & ((0xffU 
                                                & vlSelf->sh4_core__DOT__opa2) 
                                               + (0xffU 
                                                  & vlSelf->sh4_core__DOT__opr)));
    vlSelf->dr_addr = (vlSelf->sh4_core__DOT__opa2 
                       + vlSelf->sh4_core__DOT__opr);
    vlSelf->sh4_core__DOT__alu_b = vlSelf->sh4_core__DOT__opb;
    vlSelf->sh4_core__DOT__alu__DOT__a = vlSelf->sh4_core__DOT__opa;
    vlSelf->sh4_core__DOT__mt__DOT__a = vlSelf->sh4_core__DOT__opa;
    vlSelf->sh4_core__DOT__alu__DOT__t_dt = (1U == vlSelf->sh4_core__DOT__opa);
    vlSelf->sh4_core__DOT__mt__DOT__c_pz = (1U & (~ 
                                                  (vlSelf->sh4_core__DOT__opa 
                                                   >> 0x1fU)));
    vlSelf->sh4_core__DOT__mt__DOT__c_pl = ((~ (vlSelf->sh4_core__DOT__opa 
                                                >> 0x1fU)) 
                                            & (0U != vlSelf->sh4_core__DOT__opa));
    vlSelf->sh4_core__DOT__alu__DOT__neg = (1U & (vlSelf->sh4_core__DOT__e[6U] 
                                                  >> 0xaU));
    vlSelf->sh4_core__DOT__alu__DOT__amtx = (0x1fU 
                                             & (vlSelf->sh4_core__DOT__e[6U] 
                                                >> 4U));
    vlSelf->sh4_core__DOT__alu__DOT__fill = ((vlSelf->sh4_core__DOT__e[6U] 
                                              >> 9U) 
                                             & (vlSelf->sh4_core__DOT__opa 
                                                >> 0x1fU));
    vlSelf->sh4_core__DOT__alu__DOT__rin = vlSelf->sh4_core__DOT__opa;
    vlSelf->sh4_core__DOT__alu__DOT__sx1 = (0x1ffffffffULL 
                                            & VL_SHIFTRS_QQI(33,33,5, 
                                                             (((QData)((IData)(vlSelf->sh4_core__DOT__alu__DOT__fill)) 
                                                               << 0x20U) 
                                                              | (QData)((IData)(vlSelf->sh4_core__DOT__alu__DOT__rin))), (IData)(vlSelf->sh4_core__DOT__alu__DOT__amtx)));
    vlSelf->sh4_core__DOT__alu__DOT__sx = (0x1ffffffffULL 
                                           & ((IData)(vlSelf->sh4_core__DOT__alu__DOT__neg)
                                               ? VL_SHIFTRS_QQI(33,33,32, vlSelf->sh4_core__DOT__alu__DOT__sx1, 1U)
                                               : vlSelf->sh4_core__DOT__alu__DOT__sx1));
    vlSelf->sh4_core__DOT__alu__DOT__rout = (IData)(vlSelf->sh4_core__DOT__alu__DOT__sx);
    vlSelf->sh4_core__DOT__alu__DOT__sh_res = ((IData)(vlSelf->sh4_core__DOT__alu__DOT__neg)
                                                ? vlSelf->sh4_core__DOT__alu__DOT__rout
                                                : ([&]() {
                vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                    = vlSelf->sh4_core__DOT__alu__DOT__rout;
                vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout 
                    = ((0xfffffff8U & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout) 
                       | ((4U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                 >> 0x1bU)) | ((2U 
                                                & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                                   >> 0x1dU)) 
                                               | (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                                  >> 0x1fU))));
                vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout 
                    = ((0xffffffc7U & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout) 
                       | ((0x20U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                    >> 0x15U)) | ((0x10U 
                                                   & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                                      >> 0x17U)) 
                                                  | (8U 
                                                     & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                                        >> 0x19U)))));
                vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout 
                    = ((0xfffffe3fU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout) 
                       | ((0x100U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                     >> 0xfU)) | ((0x80U 
                                                   & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                                      >> 0x11U)) 
                                                  | (0x40U 
                                                     & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                                        >> 0x13U)))));
                vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout 
                    = ((0xfffff1ffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout) 
                       | ((0x800U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                     >> 9U)) | ((0x400U 
                                                 & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                                    >> 0xbU)) 
                                                | (0x200U 
                                                   & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                                      >> 0xdU)))));
                vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout 
                    = ((0xffff8fffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout) 
                       | ((0x4000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                      >> 3U)) | ((0x2000U 
                                                  & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                                     >> 5U)) 
                                                 | (0x1000U 
                                                    & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                                       >> 7U)))));
                vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout 
                    = ((0xfffc7fffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout) 
                       | ((0x20000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                       << 3U)) | ((0x10000U 
                                                   & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                                      << 1U)) 
                                                  | (0x8000U 
                                                     & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                                        >> 1U)))));
                vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout 
                    = ((0xffe3ffffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout) 
                       | ((0x100000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                        << 9U)) | (
                                                   (0x80000U 
                                                    & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                                       << 7U)) 
                                                   | (0x40000U 
                                                      & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                                         << 5U)))));
                vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout 
                    = ((0xff1fffffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout) 
                       | ((0x800000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                        << 0xfU)) | 
                          ((0x400000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                         << 0xdU)) 
                           | (0x200000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                           << 0xbU)))));
                vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout 
                    = ((0xf8ffffffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout) 
                       | ((0x4000000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                         << 0x15U)) 
                          | ((0x2000000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                            << 0x13U)) 
                             | (0x1000000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                              << 0x11U)))));
                vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout 
                    = ((0xc7ffffffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout) 
                       | ((0x20000000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                          << 0x1bU)) 
                          | ((0x10000000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                             << 0x19U)) 
                             | (0x8000000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                              << 0x17U)))));
                vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout 
                    = ((0x3fffffffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout) 
                       | ((vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                           << 0x1fU) | (0x40000000U 
                                        & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__x 
                                           << 0x1dU))));
            }(), vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__253__Vfuncout));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_pc 
        = vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__g_pc;
    vlSelf->sh4_core__DOT__fe_fast_a = (((IData)(vlSelf->sh4_core__DOT____VdfgTmp_h4e955a78__0) 
                                         | (IData)(sh4_core__DOT____VdfgTmp_h0bb2c032__0)) 
                                        & ((~ (IData)(vlSelf->sh4_core__DOT__x_fire_q)) 
                                           & ((~ (IData)(vlSelf->sh4_core__DOT__rp_v)) 
                                              & ((~ (IData)(vlSelf->sh4_core__DOT__x_busy_q)) 
                                                 & (~ (IData)(vlSelf->sh4_core__DOT__tgt_fault))))));
    vlSelf->sh4_core__DOT__mp1_n = (0x2000000000ULL 
                                    | (((QData)((IData)(
                                                        ((IData)(vlSelf->sh4_core__DOT__ev) 
                                                         & (vlSelf->sh4_core__DOT__e[0xbU] 
                                                            >> 0x13U)))) 
                                        << 0x26U) | 
                                       ((QData)((IData)(
                                                        (0x1fU 
                                                         & vlSelf->sh4_core__DOT__e[7U]))) 
                                        << 0x20U)));
    vlSelf->sh4_core__DOT__dr_req = ((IData)(vlSelf->sh4_core__DOT__ev) 
                                     & ([&]() {
                vlSelf->__Vfunc_sh4_core__DOT__is_memop__49__u[0U] 
                    = ((vlSelf->sh4_core__DOT__e[9U] 
                        << 0xdU) | (vlSelf->sh4_core__DOT__e[8U] 
                                    >> 0x13U));
                vlSelf->__Vfunc_sh4_core__DOT__is_memop__49__u[1U] 
                    = ((vlSelf->sh4_core__DOT__e[0xaU] 
                        << 0xdU) | (vlSelf->sh4_core__DOT__e[9U] 
                                    >> 0x13U));
                vlSelf->__Vfunc_sh4_core__DOT__is_memop__49__u[2U] 
                    = ((vlSelf->sh4_core__DOT__e[0xbU] 
                        << 0xdU) | (vlSelf->sh4_core__DOT__e[0xaU] 
                                    >> 0x13U));
                vlSelf->__Vfunc_sh4_core__DOT__is_memop__49__u[3U] 
                    = ((vlSelf->sh4_core__DOT__e[0xcU] 
                        << 0xdU) | (vlSelf->sh4_core__DOT__e[0xbU] 
                                    >> 0x13U));
                vlSelf->__Vfunc_sh4_core__DOT__is_memop__49__u[4U] 
                    = (0xffffU & ((vlSelf->sh4_core__DOT__e[0xdU] 
                                   << 0xdU) | (vlSelf->sh4_core__DOT__e[0xcU] 
                                               >> 0x13U)));
                vlSelf->__Vfunc_sh4_core__DOT__is_memop__49__Vfuncout 
                    = (IData)((0U != (0xc0e00U & vlSelf->__Vfunc_sh4_core__DOT__is_memop__49__u[1U])));
            }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__is_memop__49__Vfuncout)));
    vlSelf->sh4_core__DOT__br_v = ((IData)(vlSelf->sh4_core__DOT__ev) 
                                   & ((vlSelf->sh4_core__DOT__e[0xcU] 
                                       >> 0x16U) & 
                                      (0xbU != (0xfU 
                                                & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                   >> 0x11U)))));
    vlSelf->sh4_core__DOT__fp_go = ((IData)(vlSelf->sh4_core__DOT__ev) 
                                    & (vlSelf->sh4_core__DOT__e[9U] 
                                       >> 0xaU));
    vlSelf->sh4_core__DOT__dtb = ((IData)(vlSelf->sh4_core__DOT__dq_v) 
                                  & ((~ (IData)(vlSelf->sh4_core__DOT__srw_pend)) 
                                     & ((IData)(vlSelf->sh4_core__DOT__sz_ok) 
                                        & ((~ (IData)(vlSelf->sh4_core__DOT__x_busy_q)) 
                                           & ((~ (IData)(vlSelf->sh4_core__DOT__rp_fe)) 
                                              & (~ (IData)(vlSelf->sh4_core__DOT__rp_v)))))));
    __Vfunc_sh4_core__DOT__sum_eq16__45__c = (1U & 
                                              (vlSelf->sh4_core__DOT__ls_lo16 
                                               >> 0x10U));
    __Vfunc_sh4_core__DOT__sum_eq16__45__y = (vlSelf->sh4_core__DOT__opr 
                                              >> 0x10U);
    __Vfunc_sh4_core__DOT__sum_eq16__45__x = (vlSelf->sh4_core__DOT__opa2 
                                              >> 0x10U);
    __Vfunc_sh4_core__DOT__sum_eq16__45__d = (0xff00U 
                                              ^ ((IData)(__Vfunc_sh4_core__DOT__sum_eq16__45__x) 
                                                 ^ (IData)(__Vfunc_sh4_core__DOT__sum_eq16__45__y)));
    __Vfunc_sh4_core__DOT__sum_eq16__45__g = (((IData)(__Vfunc_sh4_core__DOT__sum_eq16__45__x) 
                                               & (IData)(__Vfunc_sh4_core__DOT__sum_eq16__45__y)) 
                                              | (0xffU 
                                                 & ((IData)(__Vfunc_sh4_core__DOT__sum_eq16__45__x) 
                                                    ^ (IData)(__Vfunc_sh4_core__DOT__sum_eq16__45__y))));
    __Vfunc_sh4_core__DOT__sum_eq16__45__Vfuncout = 
        ((IData)(__Vfunc_sh4_core__DOT__sum_eq16__45__d) 
         == ((0xfffeU & ((IData)(__Vfunc_sh4_core__DOT__sum_eq16__45__g) 
                         << 1U)) | (IData)(__Vfunc_sh4_core__DOT__sum_eq16__45__c)));
    vlSelf->sh4_core__DOT__ls_pg16 = __Vfunc_sh4_core__DOT__sum_eq16__45__Vfuncout;
    __Vfunc_sh4_core__DOT__sum_eq24__44__c = (1U & 
                                              ((IData)(vlSelf->sh4_core__DOT__ls_lo8) 
                                               >> 8U));
    __Vfunc_sh4_core__DOT__sum_eq24__44__y = (vlSelf->sh4_core__DOT__opr 
                                              >> 8U);
    __Vfunc_sh4_core__DOT__sum_eq24__44__x = (vlSelf->sh4_core__DOT__opa2 
                                              >> 8U);
    __Vfunc_sh4_core__DOT__sum_eq24__44__d = (0xff0000U 
                                              ^ (__Vfunc_sh4_core__DOT__sum_eq24__44__x 
                                                 ^ __Vfunc_sh4_core__DOT__sum_eq24__44__y));
    __Vfunc_sh4_core__DOT__sum_eq24__44__g = ((__Vfunc_sh4_core__DOT__sum_eq24__44__x 
                                               & __Vfunc_sh4_core__DOT__sum_eq24__44__y) 
                                              | (0xffffU 
                                                 & (__Vfunc_sh4_core__DOT__sum_eq24__44__x 
                                                    ^ __Vfunc_sh4_core__DOT__sum_eq24__44__y)));
    __Vfunc_sh4_core__DOT__sum_eq24__44__Vfuncout = 
        (__Vfunc_sh4_core__DOT__sum_eq24__44__d == 
         ((0xfffffeU & (__Vfunc_sh4_core__DOT__sum_eq24__44__g 
                        << 1U)) | (IData)(__Vfunc_sh4_core__DOT__sum_eq24__44__c)));
    vlSelf->sh4_core__DOT__ls_pg24 = __Vfunc_sh4_core__DOT__sum_eq24__44__Vfuncout;
    vlSelf->sh4_core__DOT__dr_addr = vlSelf->dr_addr;
    vlSelf->sh4_core__DOT__ls_ea = vlSelf->dr_addr;
    vlSelf->sh4_core__DOT__br_tgt_act = vlSelf->dr_addr;
    vlSelf->sh4_core__DOT__ls_user_viol = ((~ (IData)(vlSelf->sh4_core__DOT__sr_md)) 
                                           & ((vlSelf->dr_addr 
                                               >> 0x1fU) 
                                              & (0x38U 
                                                 != 
                                                 (vlSelf->dr_addr 
                                                  >> 0x1aU))));
    vlSelf->sh4_core__DOT__alu__DOT__b = vlSelf->sh4_core__DOT__alu_b;
    vlSelf->sh4_core__DOT__mt__DOT__b = vlSelf->sh4_core__DOT__alu_b;
    vlSelf->sh4_core__DOT__mt__DOT__c_eq = (vlSelf->sh4_core__DOT__opa 
                                            == vlSelf->sh4_core__DOT__alu_b);
    vlSelf->sh4_core__DOT__mt__DOT__c_tst = (0U == 
                                             (vlSelf->sh4_core__DOT__opa 
                                              & vlSelf->sh4_core__DOT__alu_b));
    vlSelf->sh4_core__DOT__mt__DOT__byt = ((((vlSelf->sh4_core__DOT__opa 
                                              >> 0x18U) 
                                             == (vlSelf->sh4_core__DOT__alu_b 
                                                 >> 0x18U)) 
                                            << 3U) 
                                           | ((((0xffU 
                                                 & (vlSelf->sh4_core__DOT__opa 
                                                    >> 0x10U)) 
                                                == 
                                                (0xffU 
                                                 & (vlSelf->sh4_core__DOT__alu_b 
                                                    >> 0x10U))) 
                                               << 2U) 
                                              | ((((0xffU 
                                                    & (vlSelf->sh4_core__DOT__opa 
                                                       >> 8U)) 
                                                   == 
                                                   (0xffU 
                                                    & (vlSelf->sh4_core__DOT__alu_b 
                                                       >> 8U))) 
                                                  << 1U) 
                                                 | ((0xffU 
                                                     & vlSelf->sh4_core__DOT__opa) 
                                                    == 
                                                    (0xffU 
                                                     & vlSelf->sh4_core__DOT__alu_b)))));
    vlSelf->sh4_core__DOT__mt__DOT__c_str = (0U != (IData)(vlSelf->sh4_core__DOT__mt__DOT__byt));
    vlSelf->sh4_core__DOT__mt__DOT__ax = (((0x80000000U 
                                            & vlSelf->sh4_core__DOT__opa) 
                                           ^ ((IData)(sh4_core__DOT____Vcellinp__mt__sgn) 
                                              << 0x1fU)) 
                                          | (0x7fffffffU 
                                             & vlSelf->sh4_core__DOT__opa));
    vlSelf->sh4_core__DOT__mt__DOT__bx = (((0x80000000U 
                                            & vlSelf->sh4_core__DOT__alu_b) 
                                           ^ ((IData)(sh4_core__DOT____Vcellinp__mt__sgn) 
                                              << 0x1fU)) 
                                          | (0x7fffffffU 
                                             & vlSelf->sh4_core__DOT__alu_b));
    vlSelf->sh4_core__DOT__mt__DOT__cs = (0x1ffffffffULL 
                                          & (((QData)((IData)(vlSelf->sh4_core__DOT__mt__DOT__ax)) 
                                              + (QData)((IData)(
                                                                (~ vlSelf->sh4_core__DOT__mt__DOT__bx)))) 
                                             + (QData)((IData)(
                                                               (1U 
                                                                & (~ (IData)(sh4_core__DOT____Vcellinp__mt__strict)))))));
    vlSelf->sh4_core__DOT__mt__DOT__c_ge = (1U & (IData)(
                                                         (vlSelf->sh4_core__DOT__mt__DOT__cs 
                                                          >> 0x20U)));
    vlSelf->sh4_core__DOT__alu__DOT__div_sub = ((IData)(vlSelf->sh4_core__DOT__q_f) 
                                                == (IData)(vlSelf->sh4_core__DOT__m_f));
    vlSelf->sh4_core__DOT__alu__DOT__bx = ((0x4000U 
                                            & vlSelf->sh4_core__DOT__e[6U])
                                            ? 0xffffffffU
                                            : ((1U 
                                                & ((vlSelf->sh4_core__DOT__e[6U] 
                                                    >> 0x10U) 
                                                   | ((vlSelf->sh4_core__DOT__e[6U] 
                                                       >> 0xdU) 
                                                      & (IData)(vlSelf->sh4_core__DOT__alu__DOT__div_sub))))
                                                ? (~ vlSelf->sh4_core__DOT__alu_b)
                                                : vlSelf->sh4_core__DOT__alu_b));
    vlSelf->sh4_core__DOT__alu__DOT__cin = ((0U != 
                                             (3U & 
                                              (vlSelf->sh4_core__DOT__e[6U] 
                                               >> 0xbU))) 
                                            && ((1U 
                                                 == 
                                                 (3U 
                                                  & (vlSelf->sh4_core__DOT__e[6U] 
                                                     >> 0xbU))) 
                                                || (1U 
                                                    & ((2U 
                                                        == 
                                                        (3U 
                                                         & (vlSelf->sh4_core__DOT__e[6U] 
                                                            >> 0xbU)))
                                                        ? (IData)(vlSelf->sh4_core__DOT__t_f)
                                                        : 
                                                       (~ (IData)(vlSelf->sh4_core__DOT__t_f))))));
    if ((0x2000U & vlSelf->sh4_core__DOT__e[6U])) {
        vlSelf->sh4_core__DOT__alu__DOT__ax = ((vlSelf->sh4_core__DOT__opa 
                                                << 1U) 
                                               | (IData)(vlSelf->sh4_core__DOT__t_f));
        vlSelf->sh4_core__DOT__alu__DOT__cin = vlSelf->sh4_core__DOT__alu__DOT__div_sub;
    } else {
        vlSelf->sh4_core__DOT__alu__DOT__ax = ((0x8000U 
                                                & vlSelf->sh4_core__DOT__e[6U])
                                                ? 0U
                                                : vlSelf->sh4_core__DOT__opa);
    }
    vlSelf->sh4_core__DOT__alu__DOT__sum = (0x1ffffffffULL 
                                            & (((QData)((IData)(vlSelf->sh4_core__DOT__alu__DOT__ax)) 
                                                + (QData)((IData)(vlSelf->sh4_core__DOT__alu__DOT__bx))) 
                                               + (QData)((IData)(vlSelf->sh4_core__DOT__alu__DOT__cin))));
    vlSelf->sh4_core__DOT__alu__DOT__ovf = (((vlSelf->sh4_core__DOT__alu__DOT__ax 
                                              >> 0x1fU) 
                                             == (vlSelf->sh4_core__DOT__alu__DOT__bx 
                                                 >> 0x1fU)) 
                                            & ((1U 
                                                & (IData)(
                                                          (vlSelf->sh4_core__DOT__alu__DOT__sum 
                                                           >> 0x1fU))) 
                                               != (vlSelf->sh4_core__DOT__alu__DOT__ax 
                                                   >> 0x1fU)));
    vlSelf->sh4_core__DOT__a_tdt = vlSelf->sh4_core__DOT__alu__DOT__t_dt;
    vlSelf->sh4_core__DOT__c_pz = vlSelf->sh4_core__DOT__mt__DOT__c_pz;
    vlSelf->sh4_core__DOT__c_pl = vlSelf->sh4_core__DOT__mt__DOT__c_pl;
    vlSelf->sh4_core__DOT__alu__DOT__res_shd = ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[5U] 
                                                            >> 0x1fU))) 
                                                & vlSelf->sh4_core__DOT__alu__DOT__sh_res);
    if (vlSelf->sh4_core__DOT__fe_fast_a) {
        vlSelf->if_addr = (0xfffffff8U & vlSelf->sh4_core__DOT__tgt_f);
        vlSelf->if_tag = (3U & (vlSelf->sh4_core__DOT__tgt_f 
                                >> 1U));
    } else {
        vlSelf->if_addr = (vlSelf->sh4_core__DOT__fa 
                           << 3U);
        vlSelf->if_tag = vlSelf->sh4_core__DOT__f_off;
    }
    vlSelf->sh4_core__DOT__if_hx = ((IData)(vlSelf->sh4_core__DOT__fe_fast_a)
                                     ? (IData)(vlSelf->sh4_core__DOT__tgt_hx)
                                     : ([&]() {
                vlSelf->__Vfunc_sh4_core__DOT__hx__66__a 
                    = (vlSelf->sh4_core__DOT__fa << 3U);
                vlSelf->__Vfunc_sh4_core__DOT__hx__66__Vfuncout 
                    = (0x1fU & ((vlSelf->__Vfunc_sh4_core__DOT__hx__66__a 
                                 >> 0xaU) ^ (vlSelf->__Vfunc_sh4_core__DOT__hx__66__a 
                                             >> 0xfU)));
            }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__hx__66__Vfuncout)));
    vlSelf->dr_req = vlSelf->sh4_core__DOT__dr_req;
    vlSelf->sh4_core__DOT__br_redir = ((IData)(vlSelf->sh4_core__DOT__br_v) 
                                       & (((~ (vlSelf->sh4_core__DOT__e[7U] 
                                               >> 0xaU)) 
                                           & (IData)(vlSelf->sh4_core__DOT__br_jump)) 
                                          | ((IData)(vlSelf->sh4_core__DOT__br_cond) 
                                             & ((IData)(vlSelf->sh4_core__DOT__br_taken) 
                                                != 
                                                (1U 
                                                 & (vlSelf->sh4_core__DOT__e[7U] 
                                                    >> 0xaU))))));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__go_lv 
        = vlSelf->sh4_core__DOT__fp_go;
    vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__go 
        = ((IData)(vlSelf->sh4_core__DOT__fp_go) & (IData)(vlSelf->sh4_core__DOT__ftg));
    vlSelf->sh4_core__DOT__dt_base = vlSelf->sh4_core__DOT__dtb;
    vlSelf->sh4_core__DOT__dc_q1 = ((IData)(vlSelf->sh4_core__DOT__dc_q0) 
                                    | (IData)(vlSelf->sh4_core__DOT__dtb));
    vlSelf->sh4_core__DOT__dtn1 = ((IData)(vlSelf->sh4_core__DOT__dtb) 
                                   & (IData)(vlSelf->sh4_core__DOT__iss_b));
    vlSelf->sh4_core__DOT__dtn0 = ((~ (IData)(vlSelf->sh4_core__DOT__dbg_ib0_v)) 
                                   & (IData)(vlSelf->sh4_core__DOT__dtb));
    vlSelf->dr_regpg = vlSelf->sh4_core__DOT__ls_pg24;
    vlSelf->sh4_core__DOT__ls_core_sel = ((IData)(vlSelf->sh4_core__DOT__ls_pg24) 
                                          & ((3U == 
                                              (0x3fU 
                                               & (vlSelf->dr_addr 
                                                  >> 2U))) 
                                             | ((8U 
                                                 == 
                                                 (0x3fU 
                                                  & (vlSelf->dr_addr 
                                                     >> 2U))) 
                                                | ((9U 
                                                    == 
                                                    (0x3fU 
                                                     & (vlSelf->dr_addr 
                                                        >> 2U))) 
                                                   | (0xaU 
                                                      == 
                                                      (0x3fU 
                                                       & (vlSelf->dr_addr 
                                                          >> 2U)))))));
    vlSelf->sh4_core__DOT__re_tgt = ((IData)(vlSelf->sh4_core__DOT__br_taken)
                                      ? vlSelf->sh4_core__DOT__br_tgt_act
                                      : vlSelf->sh4_core__DOT__br_fall);
    vlSelf->sh4_core__DOT__ls_aerr = (((IData)(vlSelf->sh4_core__DOT__ev) 
                                       & ([&]() {
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__46__u[0U] 
                        = ((vlSelf->sh4_core__DOT__e[9U] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[8U] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__46__u[1U] 
                        = ((vlSelf->sh4_core__DOT__e[0xaU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[9U] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__46__u[2U] 
                        = ((vlSelf->sh4_core__DOT__e[0xbU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[0xaU] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__46__u[3U] 
                        = ((vlSelf->sh4_core__DOT__e[0xcU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[0xbU] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__46__u[4U] 
                        = (0xffffU & ((vlSelf->sh4_core__DOT__e[0xdU] 
                                       << 0xdU) | (
                                                   vlSelf->sh4_core__DOT__e[0xcU] 
                                                   >> 0x13U)));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__46__Vfuncout 
                        = (IData)((0U != (0xc0e00U 
                                          & vlSelf->__Vfunc_sh4_core__DOT__is_memop__46__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__is_memop__46__Vfuncout))) 
                                      & (((IData)((0U 
                                                   != 
                                                   (0x60U 
                                                    & vlSelf->sh4_core__DOT__e[0xaU]))) 
                                          & ((IData)(
                                                     ((8U 
                                                       == 
                                                       (0x18U 
                                                        & vlSelf->sh4_core__DOT__e[0xaU])) 
                                                      & vlSelf->dr_addr)) 
                                             | (IData)(
                                                       ((0x10U 
                                                         == 
                                                         (0x18U 
                                                          & vlSelf->sh4_core__DOT__e[0xaU])) 
                                                        & (0U 
                                                           != 
                                                           (3U 
                                                            & vlSelf->dr_addr)))))) 
                                         | (((((IData)(
                                                       (0U 
                                                        != 
                                                        (0x60U 
                                                         & vlSelf->sh4_core__DOT__e[0xaU]))) 
                                               | (1U 
                                                  == 
                                                  (7U 
                                                   & (vlSelf->sh4_core__DOT__e[9U] 
                                                      >> 0x1cU)))) 
                                              | (3U 
                                                 == 
                                                 (7U 
                                                  & (vlSelf->sh4_core__DOT__e[9U] 
                                                     >> 0x1cU)))) 
                                             | (2U 
                                                == 
                                                (7U 
                                                 & (vlSelf->sh4_core__DOT__e[9U] 
                                                    >> 0x1cU)))) 
                                            & (IData)(vlSelf->sh4_core__DOT__ls_user_viol))));
    vlSelf->sh4_core__DOT__c_eq = vlSelf->sh4_core__DOT__mt__DOT__c_eq;
    vlSelf->sh4_core__DOT__c_tst = vlSelf->sh4_core__DOT__mt__DOT__c_tst;
    vlSelf->sh4_core__DOT__c_str = vlSelf->sh4_core__DOT__mt__DOT__c_str;
    vlSelf->sh4_core__DOT__c_ge = vlSelf->sh4_core__DOT__mt__DOT__c_ge;
    vlSelf->sh4_core__DOT__alu__DOT__t_v = vlSelf->sh4_core__DOT__alu__DOT__ovf;
    vlSelf->sh4_core__DOT__alu__DOT__res_sum = (IData)(vlSelf->sh4_core__DOT__alu__DOT__sum);
    vlSelf->sh4_core__DOT__alu__DOT__t_c = (1U & (IData)(
                                                         (vlSelf->sh4_core__DOT__alu__DOT__sum 
                                                          >> 0x20U)));
    vlSelf->sh4_core__DOT__alu__DOT__t_d1 = ((1U & 
                                              (((vlSelf->sh4_core__DOT__opa 
                                                 >> 0x1fU) 
                                                == (IData)(vlSelf->sh4_core__DOT__m_f))
                                                ? ((IData)(vlSelf->sh4_core__DOT__alu__DOT__div_sub)
                                                    ? 
                                                   (~ (IData)(
                                                              (vlSelf->sh4_core__DOT__alu__DOT__sum 
                                                               >> 0x20U)))
                                                    : (IData)(
                                                              (vlSelf->sh4_core__DOT__alu__DOT__sum 
                                                               >> 0x20U)))
                                                : ((IData)(vlSelf->sh4_core__DOT__alu__DOT__div_sub)
                                                    ? (IData)(
                                                              (vlSelf->sh4_core__DOT__alu__DOT__sum 
                                                               >> 0x20U))
                                                    : 
                                                   (~ (IData)(
                                                              (vlSelf->sh4_core__DOT__alu__DOT__sum 
                                                               >> 0x20U)))))) 
                                             == (IData)(vlSelf->sh4_core__DOT__m_f));
    vlSelf->sh4_core__DOT__alu__DOT__sel_sum = ((((
                                                   ((((((1U 
                                                         == 
                                                         (0x3fU 
                                                          & (vlSelf->sh4_core__DOT__e[0xbU] 
                                                             >> 0xbU))) 
                                                        | (2U 
                                                           == 
                                                           (0x3fU 
                                                            & (vlSelf->sh4_core__DOT__e[0xbU] 
                                                               >> 0xbU)))) 
                                                       | (3U 
                                                          == 
                                                          (0x3fU 
                                                           & (vlSelf->sh4_core__DOT__e[0xbU] 
                                                              >> 0xbU)))) 
                                                      | (4U 
                                                         == 
                                                         (0x3fU 
                                                          & (vlSelf->sh4_core__DOT__e[0xbU] 
                                                             >> 0xbU)))) 
                                                     | (5U 
                                                        == 
                                                        (0x3fU 
                                                         & (vlSelf->sh4_core__DOT__e[0xbU] 
                                                            >> 0xbU)))) 
                                                    | (6U 
                                                       == 
                                                       (0x3fU 
                                                        & (vlSelf->sh4_core__DOT__e[0xbU] 
                                                           >> 0xbU)))) 
                                                   | (7U 
                                                      == 
                                                      (0x3fU 
                                                       & (vlSelf->sh4_core__DOT__e[0xbU] 
                                                          >> 0xbU)))) 
                                                  | (8U 
                                                     == 
                                                     (0x3fU 
                                                      & (vlSelf->sh4_core__DOT__e[0xbU] 
                                                         >> 0xbU)))) 
                                                 | (0x18U 
                                                    == 
                                                    (0x3fU 
                                                     & (vlSelf->sh4_core__DOT__e[0xbU] 
                                                        >> 0xbU)))) 
                                                | (0x17U 
                                                   == 
                                                   (0x3fU 
                                                    & (vlSelf->sh4_core__DOT__e[0xbU] 
                                                       >> 0xbU))));
    vlSelf->sh4_core__DOT__alu__DOT__sel_shd = ((0x27U 
                                                 == 
                                                 (0x3fU 
                                                  & (vlSelf->sh4_core__DOT__e[0xbU] 
                                                     >> 0xbU))) 
                                                | (0x28U 
                                                   == 
                                                   (0x3fU 
                                                    & (vlSelf->sh4_core__DOT__e[0xbU] 
                                                       >> 0xbU))));
    vlSelf->sh4_core__DOT__alu__DOT__st_ = vlSelf->sh4_core__DOT__t_f;
    vlSelf->sh4_core__DOT__alu__DOT__sm_ = vlSelf->sh4_core__DOT__m_f;
    vlSelf->sh4_core__DOT__alu__DOT__sq_ = vlSelf->sh4_core__DOT__q_f;
    if ((1U & (~ (vlSelf->sh4_core__DOT__e[0xbU] >> 0x10U)))) {
        if ((0x8000U & vlSelf->sh4_core__DOT__e[0xbU])) {
            if ((0x4000U & vlSelf->sh4_core__DOT__e[0xbU])) {
                if ((1U & (~ (vlSelf->sh4_core__DOT__e[0xbU] 
                              >> 0xdU)))) {
                    if ((1U & (~ (vlSelf->sh4_core__DOT__e[0xbU] 
                                  >> 0xcU)))) {
                        if ((1U & (~ (vlSelf->sh4_core__DOT__e[0xbU] 
                                      >> 0xbU)))) {
                            vlSelf->sh4_core__DOT__alu__DOT__st_ 
                                = (1U == vlSelf->sh4_core__DOT__opa);
                        }
                    }
                }
            } else if ((0x2000U & vlSelf->sh4_core__DOT__e[0xbU])) {
                if ((0x1000U & vlSelf->sh4_core__DOT__e[0xbU])) {
                    if ((0x800U & vlSelf->sh4_core__DOT__e[0xbU])) {
                        vlSelf->sh4_core__DOT__alu__DOT__sq_ 
                            = (1U & (((vlSelf->sh4_core__DOT__opa 
                                       >> 0x1fU) == (IData)(vlSelf->sh4_core__DOT__m_f))
                                      ? ((IData)(vlSelf->sh4_core__DOT__alu__DOT__div_sub)
                                          ? (~ (IData)(
                                                       (vlSelf->sh4_core__DOT__alu__DOT__sum 
                                                        >> 0x20U)))
                                          : (IData)(
                                                    (vlSelf->sh4_core__DOT__alu__DOT__sum 
                                                     >> 0x20U)))
                                      : ((IData)(vlSelf->sh4_core__DOT__alu__DOT__div_sub)
                                          ? (IData)(
                                                    (vlSelf->sh4_core__DOT__alu__DOT__sum 
                                                     >> 0x20U))
                                          : (~ (IData)(
                                                       (vlSelf->sh4_core__DOT__alu__DOT__sum 
                                                        >> 0x20U))))));
                        vlSelf->sh4_core__DOT__alu__DOT__st_ 
                            = ((IData)(vlSelf->sh4_core__DOT__alu__DOT__sq_) 
                               == (IData)(vlSelf->sh4_core__DOT__m_f));
                    }
                }
            }
        } else if ((0x4000U & vlSelf->sh4_core__DOT__e[0xbU])) {
            if ((1U & (~ (vlSelf->sh4_core__DOT__e[0xbU] 
                          >> 0xdU)))) {
                if ((1U & (~ (vlSelf->sh4_core__DOT__e[0xbU] 
                              >> 0xcU)))) {
                    if ((1U & (~ (vlSelf->sh4_core__DOT__e[0xbU] 
                                  >> 0xbU)))) {
                        vlSelf->sh4_core__DOT__alu__DOT__st_ 
                            = (1U & (~ (IData)((vlSelf->sh4_core__DOT__alu__DOT__sum 
                                                >> 0x20U))));
                    }
                }
            }
        } else if ((0x2000U & vlSelf->sh4_core__DOT__e[0xbU])) {
            if ((0x1000U & vlSelf->sh4_core__DOT__e[0xbU])) {
                if ((1U & (~ (vlSelf->sh4_core__DOT__e[0xbU] 
                              >> 0xbU)))) {
                    vlSelf->sh4_core__DOT__alu__DOT__st_ 
                        = vlSelf->sh4_core__DOT__alu__DOT__ovf;
                }
            } else if ((0x800U & vlSelf->sh4_core__DOT__e[0xbU])) {
                vlSelf->sh4_core__DOT__alu__DOT__st_ 
                    = (1U & (~ (IData)((vlSelf->sh4_core__DOT__alu__DOT__sum 
                                        >> 0x20U))));
            }
        } else if ((0x1000U & vlSelf->sh4_core__DOT__e[0xbU])) {
            vlSelf->sh4_core__DOT__alu__DOT__st_ = 
                (1U & ((0x800U & vlSelf->sh4_core__DOT__e[0xbU])
                        ? (IData)(vlSelf->sh4_core__DOT__alu__DOT__ovf)
                        : (IData)((vlSelf->sh4_core__DOT__alu__DOT__sum 
                                   >> 0x20U))));
        }
    }
    vlSelf->sh4_core__DOT__alu__DOT__ft = vlSelf->sh4_core__DOT__t_f;
    vlSelf->sh4_core__DOT__alu__DOT__fm = vlSelf->sh4_core__DOT__m_f;
    vlSelf->sh4_core__DOT__alu__DOT__fq = vlSelf->sh4_core__DOT__q_f;
    if ((0x10000U & vlSelf->sh4_core__DOT__e[0xbU])) {
        if ((1U & (~ (vlSelf->sh4_core__DOT__e[0xbU] 
                      >> 0xfU)))) {
            if ((1U & (~ (vlSelf->sh4_core__DOT__e[0xbU] 
                          >> 0xeU)))) {
                if ((1U & (~ (vlSelf->sh4_core__DOT__e[0xbU] 
                              >> 0xdU)))) {
                    if ((1U & (~ (vlSelf->sh4_core__DOT__e[0xbU] 
                                  >> 0xcU)))) {
                        if ((1U & (~ (vlSelf->sh4_core__DOT__e[0xbU] 
                                      >> 0xbU)))) {
                            vlSelf->sh4_core__DOT__alu__DOT__ft 
                                = (1U & vlSelf->sh4_core__DOT__opa);
                        }
                    }
                }
            }
        }
    } else if ((0x8000U & vlSelf->sh4_core__DOT__e[0xbU])) {
        if ((0x4000U & vlSelf->sh4_core__DOT__e[0xbU])) {
            if ((0x2000U & vlSelf->sh4_core__DOT__e[0xbU])) {
                vlSelf->sh4_core__DOT__alu__DOT__ft 
                    = (1U & ((0x1000U & vlSelf->sh4_core__DOT__e[0xbU])
                              ? ((0x800U & vlSelf->sh4_core__DOT__e[0xbU])
                                  ? (vlSelf->sh4_core__DOT__opa 
                                     >> 0x1fU) : vlSelf->sh4_core__DOT__opa)
                              : ((0x800U & vlSelf->sh4_core__DOT__e[0xbU])
                                  ? (vlSelf->sh4_core__DOT__opa 
                                     >> 0x1fU) : vlSelf->sh4_core__DOT__opa)));
            } else if ((0x1000U & vlSelf->sh4_core__DOT__e[0xbU])) {
                vlSelf->sh4_core__DOT__alu__DOT__ft 
                    = (1U & ((0x800U & vlSelf->sh4_core__DOT__e[0xbU])
                              ? vlSelf->sh4_core__DOT__opa
                              : (vlSelf->sh4_core__DOT__opa 
                                 >> 0x1fU)));
            }
        } else if ((0x2000U & vlSelf->sh4_core__DOT__e[0xbU])) {
            if ((0x1000U & vlSelf->sh4_core__DOT__e[0xbU])) {
                if ((1U & (~ (vlSelf->sh4_core__DOT__e[0xbU] 
                              >> 0xbU)))) {
                    vlSelf->sh4_core__DOT__alu__DOT__fq = 0U;
                    vlSelf->sh4_core__DOT__alu__DOT__fm = 0U;
                    vlSelf->sh4_core__DOT__alu__DOT__ft = 0U;
                }
            } else if ((0x800U & vlSelf->sh4_core__DOT__e[0xbU])) {
                vlSelf->sh4_core__DOT__alu__DOT__fq 
                    = (vlSelf->sh4_core__DOT__opa >> 0x1fU);
                vlSelf->sh4_core__DOT__alu__DOT__fm 
                    = (vlSelf->sh4_core__DOT__alu_b 
                       >> 0x1fU);
                vlSelf->sh4_core__DOT__alu__DOT__ft 
                    = ((vlSelf->sh4_core__DOT__opa 
                        ^ vlSelf->sh4_core__DOT__alu_b) 
                       >> 0x1fU);
            }
        }
    }
    vlSelf->sh4_core__DOT__alu__DOT__fres = 0U;
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x4800U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (vlSelf->sh4_core__DOT__opa 
                                                   & vlSelf->sh4_core__DOT__alu_b)));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x5000U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (vlSelf->sh4_core__DOT__opa 
                                                   | vlSelf->sh4_core__DOT__alu_b)));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x5800U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (vlSelf->sh4_core__DOT__opa 
                                                   ^ vlSelf->sh4_core__DOT__alu_b)));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x6000U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (~ vlSelf->sh4_core__DOT__alu_b)));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x6800U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & vlSelf->sh4_core__DOT__alu_b));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x7000U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (((- (IData)(
                                                               (1U 
                                                                & (vlSelf->sh4_core__DOT__alu_b 
                                                                   >> 7U)))) 
                                                    << 8U) 
                                                   | (0xffU 
                                                      & vlSelf->sh4_core__DOT__alu_b))));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x7800U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (((- (IData)(
                                                               (1U 
                                                                & (vlSelf->sh4_core__DOT__alu_b 
                                                                   >> 0xfU)))) 
                                                    << 0x10U) 
                                                   | (0xffffU 
                                                      & vlSelf->sh4_core__DOT__alu_b))));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | (0xffU 
                                                & ((- (IData)(
                                                              (vlSelf->sh4_core__DOT__e[6U] 
                                                               & (0x8000U 
                                                                  == 
                                                                  (0x1f800U 
                                                                   & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                   & vlSelf->sh4_core__DOT__alu_b)));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | (0xffffU 
                                                & ((- (IData)(
                                                              (vlSelf->sh4_core__DOT__e[6U] 
                                                               & (0x8800U 
                                                                  == 
                                                                  (0x1f800U 
                                                                   & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                   & vlSelf->sh4_core__DOT__alu_b)));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x9000U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & ((0xffff0000U 
                                                    & vlSelf->sh4_core__DOT__alu_b) 
                                                   | ((0xff00U 
                                                       & (vlSelf->sh4_core__DOT__alu_b 
                                                          << 8U)) 
                                                      | (0xffU 
                                                         & (vlSelf->sh4_core__DOT__alu_b 
                                                            >> 8U))))));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x9800U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & ((vlSelf->sh4_core__DOT__alu_b 
                                                    << 0x10U) 
                                                   | (vlSelf->sh4_core__DOT__alu_b 
                                                      >> 0x10U))));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0xa000U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & ((vlSelf->sh4_core__DOT__alu_b 
                                                    << 0x10U) 
                                                   | (vlSelf->sh4_core__DOT__opa 
                                                      >> 0x10U))));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0xc800U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (IData)(vlSelf->sh4_core__DOT__t_f)));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0xd000U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (vlSelf->sh4_core__DOT__opa 
                                                   << 1U)));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0xd800U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (vlSelf->sh4_core__DOT__opa 
                                                   >> 1U)));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0xe000U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & ((0x80000000U 
                                                    & vlSelf->sh4_core__DOT__opa) 
                                                   | (vlSelf->sh4_core__DOT__opa 
                                                      >> 1U))));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0xe800U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & ((vlSelf->sh4_core__DOT__opa 
                                                    << 1U) 
                                                   | (vlSelf->sh4_core__DOT__opa 
                                                      >> 0x1fU))));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0xf000U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & ((vlSelf->sh4_core__DOT__opa 
                                                    << 0x1fU) 
                                                   | (vlSelf->sh4_core__DOT__opa 
                                                      >> 1U))));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0xf800U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & ((vlSelf->sh4_core__DOT__opa 
                                                    << 1U) 
                                                   | (IData)(vlSelf->sh4_core__DOT__t_f))));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x10000U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (((IData)(vlSelf->sh4_core__DOT__t_f) 
                                                    << 0x1fU) 
                                                   | (vlSelf->sh4_core__DOT__opa 
                                                      >> 1U))));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x10800U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (vlSelf->sh4_core__DOT__opa 
                                                   << 2U)));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x11000U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (vlSelf->sh4_core__DOT__opa 
                                                   >> 2U)));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x11800U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (vlSelf->sh4_core__DOT__opa 
                                                   << 8U)));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x12000U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (vlSelf->sh4_core__DOT__opa 
                                                   >> 8U)));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x12800U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (vlSelf->sh4_core__DOT__opa 
                                                   << 0x10U)));
    vlSelf->sh4_core__DOT__alu__DOT__fres = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                                             | ((- (IData)(
                                                           (vlSelf->sh4_core__DOT__e[6U] 
                                                            & (0x13000U 
                                                               == 
                                                               (0x1f800U 
                                                                & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                                                & (vlSelf->sh4_core__DOT__opa 
                                                   >> 0x10U)));
    __Vtemp_33 = (vlSelf->sh4_core__DOT__alu__DOT__fres 
                  | ((- (IData)((vlSelf->sh4_core__DOT__e[6U] 
                                 & (0x14800U == (0x1f800U 
                                                 & vlSelf->sh4_core__DOT__e[0xbU]))))) 
                     & ((vlSelf->sh4_core__DOT__alu_b 
                         >> 0x1fU) ? vlSelf->sh4_core__DOT__opa
                         : ([&]() {
                        vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                            = vlSelf->sh4_core__DOT__opa;
                        vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout 
                            = ((0xfffffff8U & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout) 
                               | ((4U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                         >> 0x1bU)) 
                                  | ((2U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                            >> 0x1dU)) 
                                     | (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                        >> 0x1fU))));
                        vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout 
                            = ((0xffffffc7U & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout) 
                               | ((0x20U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                            >> 0x15U)) 
                                  | ((0x10U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                               >> 0x17U)) 
                                     | (8U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                              >> 0x19U)))));
                        vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout 
                            = ((0xfffffe3fU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout) 
                               | ((0x100U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                             >> 0xfU)) 
                                  | ((0x80U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                               >> 0x11U)) 
                                     | (0x40U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                                 >> 0x13U)))));
                        vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout 
                            = ((0xfffff1ffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout) 
                               | ((0x800U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                             >> 9U)) 
                                  | ((0x400U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                                >> 0xbU)) 
                                     | (0x200U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                                  >> 0xdU)))));
                        vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout 
                            = ((0xffff8fffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout) 
                               | ((0x4000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                              >> 3U)) 
                                  | ((0x2000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                                 >> 5U)) 
                                     | (0x1000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                                   >> 7U)))));
                        vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout 
                            = ((0xfffc7fffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout) 
                               | ((0x20000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                               << 3U)) 
                                  | ((0x10000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                                  << 1U)) 
                                     | (0x8000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                                   >> 1U)))));
                        vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout 
                            = ((0xffe3ffffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout) 
                               | ((0x100000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                                << 9U)) 
                                  | ((0x80000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                                  << 7U)) 
                                     | (0x40000U & 
                                        (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                         << 5U)))));
                        vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout 
                            = ((0xff1fffffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout) 
                               | ((0x800000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                                << 0xfU)) 
                                  | ((0x400000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                                   << 0xdU)) 
                                     | (0x200000U & 
                                        (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                         << 0xbU)))));
                        vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout 
                            = ((0xf8ffffffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout) 
                               | ((0x4000000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                                 << 0x15U)) 
                                  | ((0x2000000U & 
                                      (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                       << 0x13U)) | 
                                     (0x1000000U & 
                                      (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                       << 0x11U)))));
                        vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout 
                            = ((0xc7ffffffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout) 
                               | ((0x20000000U & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                                  << 0x1bU)) 
                                  | ((0x10000000U & 
                                      (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                       << 0x19U)) | 
                                     (0x8000000U & 
                                      (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                       << 0x17U)))));
                        vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout 
                            = ((0x3fffffffU & vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout) 
                               | ((vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                   << 0x1fU) | (0x40000000U 
                                                & (vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__x 
                                                   << 0x1dU))));
                    }(), vlSelf->__Vfunc_sh4_core__DOT__alu__DOT__rev__254__Vfuncout))));
    vlSelf->sh4_core__DOT__alu__DOT__fres = __Vtemp_33;
    if (vlSelf->sh4_core__DOT__alu__DOT__sel_sum) {
        vlSelf->sh4_core__DOT__alu__DOT__res = (IData)(vlSelf->sh4_core__DOT__alu__DOT__sum);
        vlSelf->sh4_core__DOT__alu__DOT__t_out = vlSelf->sh4_core__DOT__alu__DOT__st_;
        vlSelf->sh4_core__DOT__alu__DOT__m_out = vlSelf->sh4_core__DOT__alu__DOT__sm_;
        vlSelf->sh4_core__DOT__alu__DOT__q_out = vlSelf->sh4_core__DOT__alu__DOT__sq_;
    } else {
        vlSelf->sh4_core__DOT__alu__DOT__res = ((IData)(vlSelf->sh4_core__DOT__alu__DOT__sel_shd)
                                                 ? vlSelf->sh4_core__DOT__alu__DOT__sh_res
                                                 : vlSelf->sh4_core__DOT__alu__DOT__fres);
        vlSelf->sh4_core__DOT__alu__DOT__t_out = vlSelf->sh4_core__DOT__alu__DOT__ft;
        vlSelf->sh4_core__DOT__alu__DOT__m_out = vlSelf->sh4_core__DOT__alu__DOT__fm;
        vlSelf->sh4_core__DOT__alu__DOT__q_out = vlSelf->sh4_core__DOT__alu__DOT__fq;
    }
    vlSelf->sh4_core__DOT__alu__DOT__res_oth = vlSelf->sh4_core__DOT__alu__DOT__fres;
    vlSelf->sh4_core__DOT__alu__DOT__t_sum = vlSelf->sh4_core__DOT__alu__DOT__st_;
    vlSelf->sh4_core__DOT__alu__DOT__t_oth = vlSelf->sh4_core__DOT__alu__DOT__ft;
    vlSelf->sh4_core__DOT__alu_shd = vlSelf->sh4_core__DOT__alu__DOT__res_shd;
    vlSelf->sh4_core__DOT__if_addr = vlSelf->if_addr;
    vlSelf->sh4_core__DOT__if_tag = vlSelf->if_tag;
    vlSelf->if_hx = vlSelf->sh4_core__DOT__if_hx;
    vlSelf->sh4_core__DOT__dbg_br = ((((IData)(vlSelf->sh4_core__DOT__br_v) 
                                       & (0xe0000U 
                                          == (0x1e0000U 
                                              & vlSelf->sh4_core__DOT__e[0xcU]))) 
                                      << 0xbU) | ((
                                                   ((IData)(vlSelf->sh4_core__DOT__br_v) 
                                                    & (IData)(vlSelf->sh4_core__DOT____VdfgTmp_h5e93aa4d__0)) 
                                                   << 0xaU) 
                                                  | ((((IData)(vlSelf->sh4_core__DOT__br_v) 
                                                       & ((8U 
                                                           == 
                                                           (0xfU 
                                                            & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                               >> 0x11U))) 
                                                          | ((9U 
                                                              == 
                                                              (0xfU 
                                                               & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                                  >> 0x11U))) 
                                                             | ((2U 
                                                                 == 
                                                                 (0xfU 
                                                                  & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                                     >> 0x11U))) 
                                                                | (1U 
                                                                   == 
                                                                   (0xfU 
                                                                    & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                                       >> 0x11U))))))) 
                                                      << 9U) 
                                                     | ((((IData)(vlSelf->sh4_core__DOT__br_v) 
                                                          & (IData)(vlSelf->sh4_core__DOT__br_cond)) 
                                                         << 8U) 
                                                        | ((0x80U 
                                                            & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                               >> 0xeU)) 
                                                           | (((IData)(vlSelf->sh4_core__DOT__br_taken) 
                                                               << 6U) 
                                                              | ((0x20U 
                                                                  & (vlSelf->sh4_core__DOT__e[7U] 
                                                                     >> 5U)) 
                                                                 | (((((vlSelf->sh4_core__DOT__e[3U] 
                                                                        << 6U) 
                                                                       | (vlSelf->sh4_core__DOT__e[2U] 
                                                                          >> 0x1aU)) 
                                                                      < 
                                                                      ((vlSelf->sh4_core__DOT__e[8U] 
                                                                        << 0xdU) 
                                                                       | (vlSelf->sh4_core__DOT__e[7U] 
                                                                          >> 0x13U))) 
                                                                     << 4U) 
                                                                    | ((IData)(vlSelf->sh4_core__DOT__br_redir) 
                                                                       << 3U)))))))));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__go 
        = vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__go;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__go_pm 
        = ((vlSelf->sh4_core__DOT__e[4U] >> 0x1cU) 
           & (IData)(vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__go));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__go_pf 
        = ((vlSelf->sh4_core__DOT__e[4U] >> 0x1dU) 
           & (IData)(vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__go));
    vlSelf->sh4_core__DOT__dc_q2 = ((IData)(vlSelf->sh4_core__DOT__dc_q0) 
                                    | (IData)(vlSelf->sh4_core__DOT__dtn0));
    vlSelf->sh4_core__DOT__dr_regpg = vlSelf->dr_regpg;
    vlSelf->sh4_core__DOT__ls_creg_sel = ((~ (IData)(vlSelf->sh4_core__DOT__ls_core_sel)) 
                                          & (IData)(vlSelf->sh4_core__DOT__ls_pg16));
    vlSelf->sh4_core__DOT__a_tv = vlSelf->sh4_core__DOT__alu__DOT__t_v;
    vlSelf->sh4_core__DOT__alu_sum = vlSelf->sh4_core__DOT__alu__DOT__res_sum;
    vlSelf->sh4_core__DOT__a_tc = vlSelf->sh4_core__DOT__alu__DOT__t_c;
    vlSelf->sh4_core__DOT__a_td1 = vlSelf->sh4_core__DOT__alu__DOT__t_d1;
    vlSelf->sh4_core__DOT__alu_res = vlSelf->sh4_core__DOT__alu__DOT__res;
    vlSelf->sh4_core__DOT__alu_tsum = vlSelf->sh4_core__DOT__alu__DOT__t_sum;
    vlSelf->sh4_core__DOT__alu_t = vlSelf->sh4_core__DOT__alu__DOT__t_out;
    vlSelf->sh4_core__DOT__alu_oth = vlSelf->sh4_core__DOT__alu__DOT__res_oth;
    vlSelf->sh4_core__DOT__alu_toth = vlSelf->sh4_core__DOT__alu__DOT__t_oth;
    vlSelf->sh4_core__DOT__alu_m = vlSelf->sh4_core__DOT__alu__DOT__m_out;
    vlSelf->sh4_core__DOT__alu_q = vlSelf->sh4_core__DOT__alu__DOT__q_out;
    vlSelf->sh4_core__DOT__unnamedblk5__DOT__w0d = 
        ((((- (IData)((1U & (vlSelf->sh4_core__DOT__e[5U] 
                             >> 0x1eU)))) & vlSelf->sh4_core__DOT__alu_sum) 
          | vlSelf->sh4_core__DOT__alu_shd) | vlSelf->sh4_core__DOT__alu_oth);
    vlSelf->sh4_core__DOT__mp0_n = (((QData)((IData)(
                                                     ((IData)(vlSelf->sh4_core__DOT__ev) 
                                                      & (vlSelf->sh4_core__DOT__e[0xbU] 
                                                         >> 0x1aU)))) 
                                     << 0x26U) | (((QData)((IData)(
                                                                   (0x1fU 
                                                                    & (vlSelf->sh4_core__DOT__e[7U] 
                                                                       >> 5U)))) 
                                                   << 0x20U) 
                                                  | (QData)((IData)(vlSelf->sh4_core__DOT__unnamedblk5__DOT__w0d))));
}

VL_INLINE_OPT void Vsh4_core___024root___nba_sequent__TOP__3(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___nba_sequent__TOP__3\n"); );
    // Body
    vlSelf->sh4_core__DOT__fp_sz = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__sz;
    vlSelf->sh4_core__DOT__fpu_t_we = ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__t_we) 
                                       | (IData)(vlSelf->sh4_core__DOT__tw_s));
    vlSelf->sh4_core__DOT__fpu_t_val = ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__t_we)
                                         ? (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__t_val)
                                         : (IData)(vlSelf->sh4_core__DOT__tv_s));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__exc_pc 
        = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c_pc;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__ser_needed 
        = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__ser_q;
    vlSelf->sh4_core__DOT__fp_sz_d = vlSelf->sh4_core__DOT__fp_sz;
    vlSelf->sh4_core__DOT__fpu_exc_pc = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__exc_pc;
    vlSelf->sh4_core__DOT__fpu_ser = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__ser_needed;
}

extern const VlUnpacked<CData/*3:0*/, 256> Vsh4_core__ConstPool__TABLE_h33e6a93a_0;
extern const VlUnpacked<CData/*3:0*/, 256> Vsh4_core__ConstPool__TABLE_h9ec8c87a_0;
extern const VlUnpacked<CData/*3:0*/, 256> Vsh4_core__ConstPool__TABLE_h55ef861a_0;
extern const VlUnpacked<CData/*3:0*/, 256> Vsh4_core__ConstPool__TABLE_h105c4950_0;

VL_INLINE_OPT void Vsh4_core___024root___nba_sequent__TOP__4(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___nba_sequent__TOP__4\n"); );
    // Init
    CData/*7:0*/ __Vtableidx1;
    __Vtableidx1 = 0;
    // Body
    vlSelf->sh4_core__DOT__ld_ir = ((IData)(vlSelf->sh4_core__DOT__byp)
                                     ? vlSelf->sh4_core__DOT__hw
                                    [(3U & (IData)(vlSelf->if_rtag))]
                                     : (IData)(vlSelf->sh4_core__DOT____VdfgTmp_h1218ab09__0));
    __Vtableidx1 = (((IData)(vlSelf->sh4_core__DOT__off_r) 
                     << 5U) | (((IData)(vlSelf->sh4_core__DOT__qc) 
                                << 1U) | (IData)(vlSelf->sh4_core__DOT__pzw)));
    vlSelf->sh4_core__DOT__qk_n = Vsh4_core__ConstPool__TABLE_h33e6a93a_0
        [__Vtableidx1];
    vlSelf->sh4_core__DOT__qd_n = Vsh4_core__ConstPool__TABLE_h9ec8c87a_0
        [__Vtableidx1];
    vlSelf->sh4_core__DOT__qk_r = Vsh4_core__ConstPool__TABLE_h55ef861a_0
        [__Vtableidx1];
    vlSelf->sh4_core__DOT__qd_r = Vsh4_core__ConstPool__TABLE_h105c4950_0
        [__Vtableidx1];
    vlSelf->sh4_core__DOT__qt_enq = (7U & ((0U == (3U 
                                                   & (IData)(vlSelf->sh4_core__DOT__off_r)))
                                            ? ((IData)(4U) 
                                               + (IData)(vlSelf->sh4_core__DOT__qt_pz))
                                            : ((1U 
                                                == 
                                                (3U 
                                                 & (IData)(vlSelf->sh4_core__DOT__off_r)))
                                                ? ((IData)(3U) 
                                                   + (IData)(vlSelf->sh4_core__DOT__qt_pz))
                                                : (
                                                   (2U 
                                                    == 
                                                    (3U 
                                                     & (IData)(vlSelf->sh4_core__DOT__off_r)))
                                                    ? 
                                                   ((IData)(2U) 
                                                    + (IData)(vlSelf->sh4_core__DOT__qt_pz))
                                                    : 
                                                   ((IData)(1U) 
                                                    + (IData)(vlSelf->sh4_core__DOT__qt_pz))))));
    if (vlSelf->sh4_core__DOT__qc_resp) {
        vlSelf->sh4_core__DOT__qc_nx_k = vlSelf->sh4_core__DOT__qk_r;
        vlSelf->sh4_core__DOT__qc_nx_d = vlSelf->sh4_core__DOT__qd_r;
    } else {
        vlSelf->sh4_core__DOT__qc_nx_k = vlSelf->sh4_core__DOT__qk_n;
        vlSelf->sh4_core__DOT__qc_nx_d = vlSelf->sh4_core__DOT__qd_n;
    }
    vlSelf->sh4_core__DOT__qc_nx_l0 = ((IData)(vlSelf->sh4_core__DOT__lv_l0)
                                        ? (IData)(vlSelf->sh4_core__DOT__qc_nx_d)
                                        : (IData)(vlSelf->sh4_core__DOT__qc_nx_k));
}

VL_INLINE_OPT void Vsh4_core___024root___nba_comb__TOP__2(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___nba_comb__TOP__2\n"); );
    // Body
    vlSelf->sh4_core__DOT__qc_nx_l1 = ((IData)(vlSelf->sh4_core__DOT__lv_l1)
                                        ? (IData)(vlSelf->sh4_core__DOT__qc_nx_d)
                                        : (IData)(vlSelf->sh4_core__DOT__qc_nx_k));
    vlSelf->sh4_core__DOT__qc_nx = ((IData)(vlSelf->sh4_core__DOT__d_last)
                                     ? (IData)(vlSelf->sh4_core__DOT__qc_nx_l1)
                                     : (IData)(vlSelf->sh4_core__DOT__qc_nx_l0));
}

void Vsh4_core___024root___nba_sequent__TOP__0(Vsh4_core___024root* vlSelf);
void Vsh4_core___024root___nba_sequent__TOP__1(Vsh4_core___024root* vlSelf);
void Vsh4_core___024root___nba_comb__TOP__0(Vsh4_core___024root* vlSelf);

void Vsh4_core___024root___eval_nba(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___eval_nba\n"); );
    // Body
    if ((4ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vsh4_core___024root___nba_sequent__TOP__0(vlSelf);
    }
    if ((2ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vsh4_core___024root___nba_sequent__TOP__1(vlSelf);
        Vsh4_core___024root___nba_sequent__TOP__2(vlSelf);
    }
    if ((4ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vsh4_core___024root___nba_sequent__TOP__3(vlSelf);
    }
    if ((6ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vsh4_core___024root___nba_comb__TOP__0(vlSelf);
    }
    if ((2ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vsh4_core___024root___nba_sequent__TOP__4(vlSelf);
    }
    if ((7ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vsh4_core___024root___ico_comb__TOP__0(vlSelf);
    }
    if ((6ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vsh4_core___024root___nba_comb__TOP__2(vlSelf);
    }
}

void Vsh4_core___024root___eval_triggers__act(Vsh4_core___024root* vlSelf);

bool Vsh4_core___024root___eval_phase__act(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___eval_phase__act\n"); );
    // Init
    VlTriggerVec<3> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vsh4_core___024root___eval_triggers__act(vlSelf);
    __VactExecute = vlSelf->__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelf->__VactTriggered, vlSelf->__VnbaTriggered);
        vlSelf->__VnbaTriggered.thisOr(vlSelf->__VactTriggered);
        Vsh4_core___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vsh4_core___024root___eval_phase__nba(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___eval_phase__nba\n"); );
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelf->__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vsh4_core___024root___eval_nba(vlSelf);
        vlSelf->__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsh4_core___024root___dump_triggers__ico(Vsh4_core___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vsh4_core___024root___dump_triggers__nba(Vsh4_core___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vsh4_core___024root___dump_triggers__act(Vsh4_core___024root* vlSelf);
#endif  // VL_DEBUG

void Vsh4_core___024root___eval(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___eval\n"); );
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
            Vsh4_core___024root___dump_triggers__ico(vlSelf);
#endif
            VL_FATAL_MT("../rtl/sh4_core.sv", 27, "", "Input combinational region did not converge.");
        }
        __VicoIterCount = ((IData)(1U) + __VicoIterCount);
        __VicoContinue = 0U;
        if (Vsh4_core___024root___eval_phase__ico(vlSelf)) {
            __VicoContinue = 1U;
        }
        vlSelf->__VicoFirstIteration = 0U;
    }
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vsh4_core___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("../rtl/sh4_core.sv", 27, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelf->__VactIterCount = 0U;
        vlSelf->__VactContinue = 1U;
        while (vlSelf->__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelf->__VactIterCount))) {
#ifdef VL_DEBUG
                Vsh4_core___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("../rtl/sh4_core.sv", 27, "", "Active region did not converge.");
            }
            vlSelf->__VactIterCount = ((IData)(1U) 
                                       + vlSelf->__VactIterCount);
            vlSelf->__VactContinue = 0U;
            if (Vsh4_core___024root___eval_phase__act(vlSelf)) {
                vlSelf->__VactContinue = 1U;
            }
        }
        if (Vsh4_core___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vsh4_core___024root___eval_debug_assertions(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___eval_debug_assertions\n"); );
    // Body
    if (VL_UNLIKELY((vlSelf->clk & 0xfeU))) {
        Verilated::overWidthError("clk");}
    if (VL_UNLIKELY((vlSelf->rst_n & 0xfeU))) {
        Verilated::overWidthError("rst_n");}
    if (VL_UNLIKELY((vlSelf->man_rst_n & 0xfeU))) {
        Verilated::overWidthError("man_rst_n");}
    if (VL_UNLIKELY((vlSelf->big_endian & 0xfeU))) {
        Verilated::overWidthError("big_endian");}
    if (VL_UNLIKELY((vlSelf->if_ready & 0xfeU))) {
        Verilated::overWidthError("if_ready");}
    if (VL_UNLIKELY((vlSelf->if_rvalid & 0xfeU))) {
        Verilated::overWidthError("if_rvalid");}
    if (VL_UNLIKELY((vlSelf->if_rtag & 0xf8U))) {
        Verilated::overWidthError("if_rtag");}
    if (VL_UNLIKELY((vlSelf->dr_miss & 0xfeU))) {
        Verilated::overWidthError("dr_miss");}
    if (VL_UNLIKELY((vlSelf->replay_hold & 0xfeU))) {
        Verilated::overWidthError("replay_hold");}
    if (VL_UNLIKELY((vlSelf->dw_full & 0xfeU))) {
        Verilated::overWidthError("dw_full");}
    if (VL_UNLIKELY((vlSelf->dw_sqbusy & 0xfeU))) {
        Verilated::overWidthError("dw_sqbusy");}
    if (VL_UNLIKELY((vlSelf->dw_sqsel & 0xfeU))) {
        Verilated::overWidthError("dw_sqsel");}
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
}
#endif  // VL_DEBUG
