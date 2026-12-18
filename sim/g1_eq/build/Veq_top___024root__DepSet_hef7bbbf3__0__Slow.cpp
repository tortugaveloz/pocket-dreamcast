// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Veq_top.h for the primary calling header

#include "Veq_top__pch.h"
#include "Veq_top___024root.h"

VL_ATTR_COLD void Veq_top___024root___eval_static(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___eval_static\n"); );
}

VL_ATTR_COLD void Veq_top___024root___eval_initial(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___eval_initial\n"); );
    // Body
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = vlSelf->clk;
}

VL_ATTR_COLD void Veq_top___024root___eval_final(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___eval_final\n"); );
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Veq_top___024root___dump_triggers__stl(Veq_top___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Veq_top___024root___eval_phase__stl(Veq_top___024root* vlSelf);

VL_ATTR_COLD void Veq_top___024root___eval_settle(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___eval_settle\n"); );
    // Init
    IData/*31:0*/ __VstlIterCount;
    CData/*0:0*/ __VstlContinue;
    // Body
    __VstlIterCount = 0U;
    vlSelf->__VstlFirstIteration = 1U;
    __VstlContinue = 1U;
    while (__VstlContinue) {
        if (VL_UNLIKELY((0x64U < __VstlIterCount))) {
#ifdef VL_DEBUG
            Veq_top___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("eq_top.sv", 2, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Veq_top___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelf->__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Veq_top___024root___dump_triggers__stl(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VstlTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Veq_top___024root___stl_sequent__TOP__0(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___stl_sequent__TOP__0\n"); );
    // Init
    CData/*7:0*/ eq_top__DOT__a__DOT__cb0;
    eq_top__DOT__a__DOT__cb0 = 0;
    CData/*7:0*/ eq_top__DOT__a__DOT__cb1;
    eq_top__DOT__a__DOT__cb1 = 0;
    CData/*7:0*/ eq_top__DOT__b__DOT__cb0;
    eq_top__DOT__b__DOT__cb0 = 0;
    CData/*7:0*/ eq_top__DOT__b__DOT__cb1;
    eq_top__DOT__b__DOT__cb1 = 0;
    // Body
    vlSelf->eq_top__DOT__a__DOT__ff_we = 0U;
    vlSelf->eq_top__DOT__b__DOT__ff_we = 0U;
    vlSelf->eq_top__DOT__b__DOT__pfad = ((0xff0000U 
                                          & vlSelf->eq_top__DOT__b__DOT__pkt[0U]) 
                                         | ((0xff00U 
                                             & (vlSelf->eq_top__DOT__b__DOT__pkt[0U] 
                                                >> 0x10U)) 
                                            | (0xffU 
                                               & vlSelf->eq_top__DOT__b__DOT__pkt[1U])));
    vlSelf->eq_top__DOT__b__DOT__pcnt = ((0xff00U & 
                                          vlSelf->eq_top__DOT__b__DOT__pkt[2U]) 
                                         | (0xffU & 
                                            (vlSelf->eq_top__DOT__b__DOT__pkt[2U] 
                                             >> 0x10U)));
    vlSelf->eq_top__DOT__a__DOT__pfad = ((0xff0000U 
                                          & vlSelf->eq_top__DOT__a__DOT__pkt[0U]) 
                                         | ((0xff00U 
                                             & (vlSelf->eq_top__DOT__a__DOT__pkt[0U] 
                                                >> 0x10U)) 
                                            | (0xffU 
                                               & vlSelf->eq_top__DOT__a__DOT__pkt[1U])));
    vlSelf->eq_top__DOT__a__DOT__pcnt = ((0xff00U & 
                                          vlSelf->eq_top__DOT__a__DOT__pkt[2U]) 
                                         | (0xffU & 
                                            (vlSelf->eq_top__DOT__a__DOT__pkt[2U] 
                                             >> 0x10U)));
    vlSelf->b_raddr = vlSelf->eq_top__DOT__b__DOT__br_a;
    vlSelf->b_icmd = ((~ (IData)(vlSelf->eq_top__DOT__b__DOT__nien)) 
                      & (IData)(vlSelf->eq_top__DOT__b__DOT__intrq));
    vlSelf->a_icmd = ((~ (IData)(vlSelf->eq_top__DOT__a__DOT__nien)) 
                      & (IData)(vlSelf->eq_top__DOT__a__DOT__intrq));
    vlSelf->eq_top__DOT__a__DOT__sect_b = (0x1fffffU 
                                           & ((IData)(0x100000U) 
                                              + (vlSelf->eq_top__DOT__a__DOT__rbase 
                                                 + 
                                                 ((IData)(vlSelf->eq_top__DOT__a__DOT__soffb) 
                                                  + (IData)(vlSelf->eq_top__DOT__a__DOT__sbeat)))));
    vlSelf->eq_top__DOT__b__DOT__sect_b = (0x1fffffU 
                                           & ((IData)(0x100000U) 
                                              + (vlSelf->eq_top__DOT__b__DOT__rbase 
                                                 + 
                                                 ((IData)(vlSelf->eq_top__DOT__b__DOT__soffb) 
                                                  + (IData)(vlSelf->eq_top__DOT__b__DOT__sbeat)))));
    vlSelf->a_hit = ((6U == (IData)(vlSelf->p_raddr)) 
                     | ((0x20U == (IData)(vlSelf->p_raddr)) 
                        | ((0x21U == (IData)(vlSelf->p_raddr)) 
                           | ((0x22U == (IData)(vlSelf->p_raddr)) 
                              | ((0x23U == (IData)(vlSelf->p_raddr)) 
                                 | ((0x24U == (IData)(vlSelf->p_raddr)) 
                                    | ((0x25U == (IData)(vlSelf->p_raddr)) 
                                       | ((0x26U == (IData)(vlSelf->p_raddr)) 
                                          | ((0x27U 
                                              == (IData)(vlSelf->p_raddr)) 
                                             | ((0x101U 
                                                 == (IData)(vlSelf->p_raddr)) 
                                                | ((0x102U 
                                                    == (IData)(vlSelf->p_raddr)) 
                                                   | ((0x103U 
                                                       == (IData)(vlSelf->p_raddr)) 
                                                      | ((0x105U 
                                                          == (IData)(vlSelf->p_raddr)) 
                                                         | ((0x106U 
                                                             == (IData)(vlSelf->p_raddr)) 
                                                            | ((0x13bU 
                                                                == (IData)(vlSelf->p_raddr)) 
                                                               | ((0x13dU 
                                                                   == (IData)(vlSelf->p_raddr)) 
                                                                  | (0x13eU 
                                                                     == (IData)(vlSelf->p_raddr))))))))))))))))));
    vlSelf->eq_top__DOT__b__DOT__pb[0U] = (0xffU & 
                                           vlSelf->eq_top__DOT__b__DOT__pkt[0U]);
    vlSelf->eq_top__DOT__b__DOT__pb[1U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__b__DOT__pkt[0U] 
                                            >> 8U));
    vlSelf->eq_top__DOT__b__DOT__pb[2U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__b__DOT__pkt[0U] 
                                            >> 0x10U));
    vlSelf->eq_top__DOT__b__DOT__pb[3U] = (vlSelf->eq_top__DOT__b__DOT__pkt[0U] 
                                           >> 0x18U);
    vlSelf->eq_top__DOT__b__DOT__pb[4U] = (0xffU & 
                                           vlSelf->eq_top__DOT__b__DOT__pkt[1U]);
    vlSelf->eq_top__DOT__b__DOT__pb[5U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__b__DOT__pkt[1U] 
                                            >> 8U));
    vlSelf->eq_top__DOT__b__DOT__pb[6U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__b__DOT__pkt[1U] 
                                            >> 0x10U));
    vlSelf->eq_top__DOT__b__DOT__pb[7U] = (vlSelf->eq_top__DOT__b__DOT__pkt[1U] 
                                           >> 0x18U);
    vlSelf->eq_top__DOT__b__DOT__pb[8U] = (0xffU & 
                                           vlSelf->eq_top__DOT__b__DOT__pkt[2U]);
    vlSelf->eq_top__DOT__b__DOT__pb[9U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__b__DOT__pkt[2U] 
                                            >> 8U));
    vlSelf->eq_top__DOT__b__DOT__pb[0xaU] = (0xffU 
                                             & (vlSelf->eq_top__DOT__b__DOT__pkt[2U] 
                                                >> 0x10U));
    vlSelf->eq_top__DOT__b__DOT__pb[0xbU] = (vlSelf->eq_top__DOT__b__DOT__pkt[2U] 
                                             >> 0x18U);
    vlSelf->eq_top__DOT__a__DOT__pb[0U] = (0xffU & 
                                           vlSelf->eq_top__DOT__a__DOT__pkt[0U]);
    vlSelf->eq_top__DOT__a__DOT__pb[1U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__a__DOT__pkt[0U] 
                                            >> 8U));
    vlSelf->eq_top__DOT__a__DOT__pb[2U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__a__DOT__pkt[0U] 
                                            >> 0x10U));
    vlSelf->eq_top__DOT__a__DOT__pb[3U] = (vlSelf->eq_top__DOT__a__DOT__pkt[0U] 
                                           >> 0x18U);
    vlSelf->eq_top__DOT__a__DOT__pb[4U] = (0xffU & 
                                           vlSelf->eq_top__DOT__a__DOT__pkt[1U]);
    vlSelf->eq_top__DOT__a__DOT__pb[5U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__a__DOT__pkt[1U] 
                                            >> 8U));
    vlSelf->eq_top__DOT__a__DOT__pb[6U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__a__DOT__pkt[1U] 
                                            >> 0x10U));
    vlSelf->eq_top__DOT__a__DOT__pb[7U] = (vlSelf->eq_top__DOT__a__DOT__pkt[1U] 
                                           >> 0x18U);
    vlSelf->eq_top__DOT__a__DOT__pb[8U] = (0xffU & 
                                           vlSelf->eq_top__DOT__a__DOT__pkt[2U]);
    vlSelf->eq_top__DOT__a__DOT__pb[9U] = (0xffU & 
                                           (vlSelf->eq_top__DOT__a__DOT__pkt[2U] 
                                            >> 8U));
    vlSelf->eq_top__DOT__a__DOT__pb[0xaU] = (0xffU 
                                             & (vlSelf->eq_top__DOT__a__DOT__pkt[2U] 
                                                >> 0x10U));
    vlSelf->eq_top__DOT__a__DOT__pb[0xbU] = (vlSelf->eq_top__DOT__a__DOT__pkt[2U] 
                                             >> 0x18U);
    vlSelf->eq_top__DOT__b__DOT__gd_shown = (0x1ffffe0U 
                                             & (((IData)(vlSelf->eq_top__DOT__b__DOT__dma_busy)
                                                  ? 
                                                 ((0x100000U 
                                                   & ((0xfffffU 
                                                       & (vlSelf->eq_top__DOT__b__DOT__gd_lend 
                                                          >> 2U)) 
                                                      - (IData)(0x40U)))
                                                   ? 0U
                                                   : 
                                                  ((vlSelf->eq_top__DOT__b__DOT__gd_lend 
                                                    >> 2U) 
                                                   - (IData)(0x40U)))
                                                  : 
                                                 (vlSelf->eq_top__DOT__b__DOT__gd_lend 
                                                  >> 2U)) 
                                                << 5U));
    vlSelf->eq_top__DOT__a__DOT__gd_shown = (0x1ffffe0U 
                                             & (((IData)(vlSelf->eq_top__DOT__a__DOT__dma_busy)
                                                  ? 
                                                 ((0x100U 
                                                   < vlSelf->eq_top__DOT__a__DOT__gd_lend)
                                                   ? 
                                                  (0xfffffU 
                                                   & ((vlSelf->eq_top__DOT__a__DOT__gd_lend 
                                                       - (IData)(0x100U)) 
                                                      >> 2U))
                                                   : 0U)
                                                  : 
                                                 (vlSelf->eq_top__DOT__a__DOT__gd_lend 
                                                  >> 2U)) 
                                                << 5U));
    if ((3U == (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
        vlSelf->eq_top__DOT__a__DOT__ff_we = 1U;
    } else if ((6U == (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
        vlSelf->eq_top__DOT__a__DOT__ff_we = 1U;
    } else if (((1U == (IData)(vlSelf->eq_top__DOT__a__DOT__g)) 
                | (8U == (IData)(vlSelf->eq_top__DOT__a__DOT__g)))) {
        vlSelf->eq_top__DOT__a__DOT__ff_we = 0U;
    }
    if ((3U == (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
        vlSelf->eq_top__DOT__b__DOT__ff_we = 1U;
    } else if ((6U == (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
        vlSelf->eq_top__DOT__b__DOT__ff_we = 1U;
    } else if (((1U == (IData)(vlSelf->eq_top__DOT__b__DOT__g)) 
                | (8U == (IData)(vlSelf->eq_top__DOT__b__DOT__g)))) {
        vlSelf->eq_top__DOT__b__DOT__ff_we = 0U;
    }
    eq_top__DOT__a__DOT__cb0 = ((5U == (IData)(vlSelf->eq_top__DOT__a__DOT__kconst))
                                 ? ((0U == (IData)(vlSelf->eq_top__DOT__a__DOT__wp))
                                     ? 0xf0U : 0U) : 
                                ((4U == (IData)(vlSelf->eq_top__DOT__a__DOT__kconst))
                                  ? ([&]() {
                    vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__f0 
                        = vlSelf->eq_top__DOT__a__DOT__scd_f0;
                    vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__n 
                        = (0x1feU & ((IData)(vlSelf->eq_top__DOT__a__DOT__wp) 
                                     << 1U));
                    {
                        if ((3U == (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__n))) {
                            vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__Vfuncout 
                                = ((IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__f0)
                                    ? 0x64U : 0xeU);
                            goto __Vlabel1;
                        }
                        if ((1U & ((4U > (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__n)) 
                                   | (~ (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__f0))))) {
                            vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__Vfuncout = 0U;
                            goto __Vlabel1;
                        }
                        vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__Vfuncout 
                            = ((0x54U > (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__n))
                                ? 0x3fU : 0x7fU);
                        __Vlabel1: ;
                    }
                }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__Vfuncout))
                                  : ((IData)((8U == 
                                              (0xfU 
                                               & (IData)(vlSelf->eq_top__DOT__a__DOT__wp))))
                                      ? 0U : ([&]() {
                        vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i 
                            = (6U & ((IData)(vlSelf->eq_top__DOT__a__DOT__wp) 
                                     << 1U));
                        vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__k 
                            = vlSelf->eq_top__DOT__a__DOT__kconst;
                        vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__Vfuncout 
                            = ((1U == (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__k))
                                ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                    ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                        ? 0x1fU : (
                                                   (1U 
                                                    & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                                    ? 0x1fU
                                                    : 0x6aU))
                                    : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                        ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                            ? 0xcaU
                                            : 0xdU)
                                        : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                            ? 6U : 0xbaU)))
                                : ((2U == (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__k))
                                    ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                        ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                            ? ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                                ? 0x37U
                                                : 0x30U)
                                            : ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                                ? 0x2eU
                                                : 0x35U))
                                        : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                            ? ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                                ? 0x20U
                                                : 0x76U)
                                            : ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i))
                                                ? 0x65U
                                                : 0x52U)))
                                    : 0U));
                    }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__Vfuncout)))));
    eq_top__DOT__a__DOT__cb1 = ((4U == (IData)(vlSelf->eq_top__DOT__a__DOT__kconst))
                                 ? ([&]() {
                vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__f0 
                    = vlSelf->eq_top__DOT__a__DOT__scd_f0;
                vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__n 
                    = (1U | (0x1feU & ((IData)(vlSelf->eq_top__DOT__a__DOT__wp) 
                                       << 1U)));
                {
                    if ((3U == (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__n))) {
                        vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__f0)
                                ? 0x64U : 0xeU);
                        goto __Vlabel2;
                    }
                    if ((1U & ((4U > (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__n)) 
                               | (~ (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__f0))))) {
                        vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__Vfuncout = 0U;
                        goto __Vlabel2;
                    }
                    vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__Vfuncout 
                        = ((0x54U > (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__n))
                            ? 0x3fU : 0x7fU);
                    __Vlabel2: ;
                }
            }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__Vfuncout))
                                 : ([&]() {
                vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i 
                    = (1U | (6U & ((IData)(vlSelf->eq_top__DOT__a__DOT__wp) 
                                   << 1U)));
                vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__k 
                    = vlSelf->eq_top__DOT__a__DOT__kconst;
                vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__Vfuncout 
                    = ((1U == (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__k))
                        ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                            ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                ? 0x1fU : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                            ? 0x1fU
                                            : 0x6aU))
                            : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                    ? 0xcaU : 0xdU)
                                : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                    ? 6U : 0xbaU)))
                        : ((2U == (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__k))
                            ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                    ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                        ? 0x37U : 0x30U)
                                    : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                        ? 0x2eU : 0x35U))
                                : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                    ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                        ? 0x20U : 0x76U)
                                    : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i))
                                        ? 0x65U : 0x52U)))
                            : 0U));
            }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__Vfuncout)));
    eq_top__DOT__b__DOT__cb0 = ((5U == (IData)(vlSelf->eq_top__DOT__b__DOT__kconst))
                                 ? ((0U == (IData)(vlSelf->eq_top__DOT__b__DOT__wp))
                                     ? 0xf0U : 0U) : 
                                ((4U == (IData)(vlSelf->eq_top__DOT__b__DOT__kconst))
                                  ? ([&]() {
                    vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__f0 
                        = vlSelf->eq_top__DOT__b__DOT__scd_f0;
                    vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__n 
                        = (0x1feU & ((IData)(vlSelf->eq_top__DOT__b__DOT__wp) 
                                     << 1U));
                    {
                        if ((3U == (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__n))) {
                            vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__Vfuncout 
                                = ((IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__f0)
                                    ? 0x64U : 0xeU);
                            goto __Vlabel3;
                        }
                        if ((1U & ((4U > (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__n)) 
                                   | (~ (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__f0))))) {
                            vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__Vfuncout = 0U;
                            goto __Vlabel3;
                        }
                        vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__Vfuncout 
                            = ((0x54U > (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__n))
                                ? 0x3fU : 0x7fU);
                        __Vlabel3: ;
                    }
                }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__Vfuncout))
                                  : ((IData)((8U == 
                                              (0xfU 
                                               & (IData)(vlSelf->eq_top__DOT__b__DOT__wp))))
                                      ? 0U : ([&]() {
                        vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i 
                            = (6U & ((IData)(vlSelf->eq_top__DOT__b__DOT__wp) 
                                     << 1U));
                        vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__k 
                            = vlSelf->eq_top__DOT__b__DOT__kconst;
                        vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__Vfuncout 
                            = ((1U == (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__k))
                                ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                    ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                        ? 0x1fU : (
                                                   (1U 
                                                    & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                                    ? 0x1fU
                                                    : 0x6aU))
                                    : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                        ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                            ? 0xcaU
                                            : 0xdU)
                                        : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                            ? 6U : 0xbaU)))
                                : ((2U == (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__k))
                                    ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                        ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                            ? ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                                ? 0x37U
                                                : 0x30U)
                                            : ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                                ? 0x2eU
                                                : 0x35U))
                                        : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                            ? ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                                ? 0x20U
                                                : 0x76U)
                                            : ((1U 
                                                & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i))
                                                ? 0x65U
                                                : 0x52U)))
                                    : 0U));
                    }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__Vfuncout)))));
    eq_top__DOT__b__DOT__cb1 = ((4U == (IData)(vlSelf->eq_top__DOT__b__DOT__kconst))
                                 ? ([&]() {
                vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__f0 
                    = vlSelf->eq_top__DOT__b__DOT__scd_f0;
                vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__n 
                    = (1U | (0x1feU & ((IData)(vlSelf->eq_top__DOT__b__DOT__wp) 
                                       << 1U)));
                {
                    if ((3U == (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__n))) {
                        vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__f0)
                                ? 0x64U : 0xeU);
                        goto __Vlabel4;
                    }
                    if ((1U & ((4U > (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__n)) 
                               | (~ (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__f0))))) {
                        vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__Vfuncout = 0U;
                        goto __Vlabel4;
                    }
                    vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__Vfuncout 
                        = ((0x54U > (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__n))
                            ? 0x3fU : 0x7fU);
                    __Vlabel4: ;
                }
            }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__Vfuncout))
                                 : ([&]() {
                vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i 
                    = (1U | (6U & ((IData)(vlSelf->eq_top__DOT__b__DOT__wp) 
                                   << 1U)));
                vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__k 
                    = vlSelf->eq_top__DOT__b__DOT__kconst;
                vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__Vfuncout 
                    = ((1U == (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__k))
                        ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                            ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                ? 0x1fU : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                            ? 0x1fU
                                            : 0x6aU))
                            : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                    ? 0xcaU : 0xdU)
                                : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                    ? 6U : 0xbaU)))
                        : ((2U == (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__k))
                            ? ((4U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                ? ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                    ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                        ? 0x37U : 0x30U)
                                    : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                        ? 0x2eU : 0x35U))
                                : ((2U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                    ? ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                        ? 0x20U : 0x76U)
                                    : ((1U & (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i))
                                        ? 0x65U : 0x52U)))
                            : 0U));
            }(), (IData)(vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__Vfuncout)));
    vlSelf->eq_top__DOT__a__DOT____VdfgExtracted_h594646f7__0 
        = ((6U == (IData)(vlSelf->p_raddr)) | (0x27U 
                                               == (IData)(vlSelf->p_raddr)));
    vlSelf->b_hit = vlSelf->a_hit;
    vlSelf->eq_top__DOT__a__DOT__ff_wd = 0U;
    if ((3U == (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
        vlSelf->eq_top__DOT__a__DOT__ff_wd = (((IData)(eq_top__DOT__a__DOT__cb1) 
                                               << 8U) 
                                              | (IData)(eq_top__DOT__a__DOT__cb0));
    } else if ((6U == (IData)(vlSelf->eq_top__DOT__a__DOT__g))) {
        vlSelf->eq_top__DOT__a__DOT__ff_wd = (0xffffU 
                                              & ((IData)(vlSelf->eq_top__DOT__a__DOT__ses_st)
                                                  ? 
                                                 (0xfU 
                                                  & (IData)(vlSelf->eq_top__DOT__a__DOT__secnum))
                                                  : (IData)(
                                                            (vlSelf->eq_top__DOT__a__DOT__br_q 
                                                             >> 
                                                             (0x3fU 
                                                              & VL_SHIFTL_III(6,32,32, (IData)(vlSelf->eq_top__DOT__a__DOT__bw), 4U))))));
    }
    vlSelf->eq_top__DOT__b__DOT__ff_wd = 0U;
    if ((3U == (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
        vlSelf->eq_top__DOT__b__DOT__ff_wd = (((IData)(eq_top__DOT__b__DOT__cb1) 
                                               << 8U) 
                                              | (IData)(eq_top__DOT__b__DOT__cb0));
    } else if ((6U == (IData)(vlSelf->eq_top__DOT__b__DOT__g))) {
        vlSelf->eq_top__DOT__b__DOT__ff_wd = (0xffffU 
                                              & ((IData)(vlSelf->eq_top__DOT__b__DOT__ses_st)
                                                  ? 
                                                 (0xfU 
                                                  & (IData)(vlSelf->eq_top__DOT__b__DOT__secnum))
                                                  : (IData)(
                                                            (vlSelf->eq_top__DOT__b__DOT__br_q 
                                                             >> 
                                                             (0x3fU 
                                                              & VL_SHIFTL_III(6,32,32, (IData)(vlSelf->eq_top__DOT__b__DOT__bw), 4U))))));
    }
    vlSelf->a_rdata = 0U;
    if (vlSelf->eq_top__DOT__a__DOT____VdfgExtracted_h594646f7__0) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__status;
    } else if ((0x20U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__fq;
    } else if ((0x21U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__error;
    } else if ((0x22U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__ireason;
    } else if ((0x23U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__secnum;
    } else if ((0x24U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = (0xffU & (IData)(vlSelf->eq_top__DOT__a__DOT__cyl));
    } else if ((0x25U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = (0xffU & ((IData)(vlSelf->eq_top__DOT__a__DOT__cyl) 
                                    >> 8U));
    } else if ((0x26U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__drvsel;
    } else if ((0x101U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = (vlSelf->eq_top__DOT__a__DOT__dma_a 
                           << 5U);
    } else if ((0x102U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__dma_len;
    } else if ((0x103U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__dma_dir;
    } else if ((0x105U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__dma_en;
    } else if ((0x106U == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__dma_busy;
    } else if ((0x13bU == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = 3U;
    } else if ((0x13dU == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = ((vlSelf->eq_top__DOT__a__DOT__dma_a 
                            << 5U) + vlSelf->eq_top__DOT__a__DOT__gd_shown);
    } else if ((0x13eU == (IData)(vlSelf->p_raddr))) {
        vlSelf->a_rdata = vlSelf->eq_top__DOT__a__DOT__gd_shown;
    }
    vlSelf->b_rdata = (((- (IData)((IData)(vlSelf->eq_top__DOT__a__DOT____VdfgExtracted_h594646f7__0))) 
                        & (IData)(vlSelf->eq_top__DOT__b__DOT__status)) 
                       | (((- (IData)((0x20U == (IData)(vlSelf->p_raddr)))) 
                           & (IData)(vlSelf->eq_top__DOT__b__DOT__fq)) 
                          | (((- (IData)((0x21U == (IData)(vlSelf->p_raddr)))) 
                              & (IData)(vlSelf->eq_top__DOT__b__DOT__error)) 
                             | (((- (IData)((0x22U 
                                             == (IData)(vlSelf->p_raddr)))) 
                                 & (IData)(vlSelf->eq_top__DOT__b__DOT__ireason)) 
                                | (((- (IData)((0x23U 
                                                == (IData)(vlSelf->p_raddr)))) 
                                    & (IData)(vlSelf->eq_top__DOT__b__DOT__secnum)) 
                                   | ((0xffU & ((- (IData)(
                                                           (0x24U 
                                                            == (IData)(vlSelf->p_raddr)))) 
                                                & (IData)(vlSelf->eq_top__DOT__b__DOT__cyl))) 
                                      | ((0xffU & (
                                                   (- (IData)(
                                                              (0x25U 
                                                               == (IData)(vlSelf->p_raddr)))) 
                                                   & ((IData)(vlSelf->eq_top__DOT__b__DOT__cyl) 
                                                      >> 8U))) 
                                         | (((- (IData)(
                                                        (0x26U 
                                                         == (IData)(vlSelf->p_raddr)))) 
                                             & (IData)(vlSelf->eq_top__DOT__b__DOT__drvsel)) 
                                            | (((- (IData)(
                                                           (0x101U 
                                                            == (IData)(vlSelf->p_raddr)))) 
                                                & (vlSelf->eq_top__DOT__b__DOT__dma_a 
                                                   << 5U)) 
                                               | (((- (IData)(
                                                              (0x102U 
                                                               == (IData)(vlSelf->p_raddr)))) 
                                                   & vlSelf->eq_top__DOT__b__DOT__dma_len) 
                                                  | (((- (IData)(
                                                                 (0x103U 
                                                                  == (IData)(vlSelf->p_raddr)))) 
                                                      & (IData)(vlSelf->eq_top__DOT__b__DOT__dma_dir)) 
                                                     | (((- (IData)(
                                                                    (0x105U 
                                                                     == (IData)(vlSelf->p_raddr)))) 
                                                         & (IData)(vlSelf->eq_top__DOT__b__DOT__dma_en)) 
                                                        | (((- (IData)(
                                                                       (0x106U 
                                                                        == (IData)(vlSelf->p_raddr)))) 
                                                            & (IData)(vlSelf->eq_top__DOT__b__DOT__dma_busy)) 
                                                           | ((3U 
                                                               & (- (IData)(
                                                                            (0x13bU 
                                                                             == (IData)(vlSelf->p_raddr))))) 
                                                              | (((- (IData)(
                                                                             (0x13dU 
                                                                              == (IData)(vlSelf->p_raddr)))) 
                                                                  & ((vlSelf->eq_top__DOT__b__DOT__dma_a 
                                                                      << 5U) 
                                                                     + vlSelf->eq_top__DOT__b__DOT__gd_shown)) 
                                                                 | ((- (IData)(
                                                                               (0x13eU 
                                                                                == (IData)(vlSelf->p_raddr)))) 
                                                                    & vlSelf->eq_top__DOT__b__DOT__gd_shown))))))))))))))));
}

VL_ATTR_COLD void Veq_top___024root___eval_stl(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___eval_stl\n"); );
    // Body
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        Veq_top___024root___stl_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Veq_top___024root___eval_triggers__stl(Veq_top___024root* vlSelf);

VL_ATTR_COLD bool Veq_top___024root___eval_phase__stl(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___eval_phase__stl\n"); );
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Veq_top___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelf->__VstlTriggered.any();
    if (__VstlExecute) {
        Veq_top___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Veq_top___024root___dump_triggers__ico(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VicoTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Veq_top___024root___dump_triggers__act(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VactTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge clk)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Veq_top___024root___dump_triggers__nba(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___dump_triggers__nba\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VnbaTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge clk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Veq_top___024root___ctor_var_reset(Veq_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Veq_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Veq_top___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->clk = VL_RAND_RESET_I(1);
    vlSelf->rst = VL_RAND_RESET_I(1);
    vlSelf->p_sel = VL_RAND_RESET_I(1);
    vlSelf->p_we = VL_RAND_RESET_I(1);
    vlSelf->p_rdone = VL_RAND_RESET_I(1);
    vlSelf->p_addr = VL_RAND_RESET_I(10);
    vlSelf->p_raddr = VL_RAND_RESET_I(10);
    vlSelf->p_be = VL_RAND_RESET_I(4);
    vlSelf->p_wdata = VL_RAND_RESET_I(32);
    vlSelf->m_rd_ready = VL_RAND_RESET_I(1);
    vlSelf->m_rd_valid = VL_RAND_RESET_I(1);
    vlSelf->m_rd_data = VL_RAND_RESET_Q(64);
    vlSelf->m_wr_ready = VL_RAND_RESET_I(1);
    vlSelf->disc_present = VL_RAND_RESET_I(1);
    vlSelf->disc_done = VL_RAND_RESET_I(1);
    vlSelf->a_rdata = VL_RAND_RESET_I(32);
    vlSelf->b_rdata = VL_RAND_RESET_I(32);
    vlSelf->a_hit = VL_RAND_RESET_I(1);
    vlSelf->b_hit = VL_RAND_RESET_I(1);
    vlSelf->a_icmd = VL_RAND_RESET_I(1);
    vlSelf->b_icmd = VL_RAND_RESET_I(1);
    vlSelf->a_idma = VL_RAND_RESET_I(1);
    vlSelf->b_idma = VL_RAND_RESET_I(1);
    vlSelf->a_rreq = VL_RAND_RESET_I(1);
    vlSelf->b_rreq = VL_RAND_RESET_I(1);
    vlSelf->a_raddr = VL_RAND_RESET_I(21);
    vlSelf->b_raddr = VL_RAND_RESET_I(21);
    vlSelf->a_wreq = VL_RAND_RESET_I(1);
    vlSelf->b_wreq = VL_RAND_RESET_I(1);
    vlSelf->a_waddr = VL_RAND_RESET_I(21);
    vlSelf->b_waddr = VL_RAND_RESET_I(21);
    vlSelf->a_wdata = VL_RAND_RESET_Q(64);
    vlSelf->b_wdata = VL_RAND_RESET_Q(64);
    vlSelf->a_dreq = VL_RAND_RESET_I(1);
    vlSelf->b_dreq = VL_RAND_RESET_I(1);
    vlSelf->a_dfad = VL_RAND_RESET_I(24);
    vlSelf->b_dfad = VL_RAND_RESET_I(24);
    vlSelf->a_dcnt = VL_RAND_RESET_I(7);
    vlSelf->b_dcnt = VL_RAND_RESET_I(7);
    vlSelf->eq_top__DOT__a__DOT__status = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__a__DOT__error = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__a__DOT__ireason = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__a__DOT__secnum = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__a__DOT__feat = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__a__DOT__drvsel = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__a__DOT__cyl = VL_RAND_RESET_I(16);
    vlSelf->eq_top__DOT__a__DOT__nien = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__intrq = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__dma_a = VL_RAND_RESET_I(24);
    vlSelf->eq_top__DOT__a__DOT__dma_len = VL_RAND_RESET_I(32);
    vlSelf->eq_top__DOT__a__DOT__gd_lend = VL_RAND_RESET_I(22);
    vlSelf->eq_top__DOT__a__DOT__dma_dir = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__dma_en = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__dma_go = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__dma_busy = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__gd_shown = VL_RAND_RESET_I(32);
    vlSelf->eq_top__DOT__a__DOT__dfin = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__dwt = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__dtype = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__a__DOT__ntoc = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__a__DOT__nsess = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__a__DOT__pres_q = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__w_v = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__w_a = VL_RAND_RESET_I(10);
    vlSelf->eq_top__DOT__a__DOT__w_be = VL_RAND_RESET_I(4);
    vlSelf->eq_top__DOT__a__DOT__w_data = VL_RAND_RESET_I(32);
    for (int __Vi0 = 0; __Vi0 < 256; ++__Vi0) {
        vlSelf->eq_top__DOT__a__DOT__ff[__Vi0] = VL_RAND_RESET_I(16);
    }
    vlSelf->eq_top__DOT__a__DOT__wp = VL_RAND_RESET_I(9);
    vlSelf->eq_top__DOT__a__DOT__rp = VL_RAND_RESET_I(9);
    vlSelf->eq_top__DOT__a__DOT__fl = VL_RAND_RESET_I(9);
    vlSelf->eq_top__DOT__a__DOT__fq = VL_RAND_RESET_I(16);
    vlSelf->eq_top__DOT__a__DOT__ff_we = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__ff_wd = VL_RAND_RESET_I(16);
    vlSelf->eq_top__DOT__a__DOT__br_go = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__br_busy = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__br_v = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__br_a = VL_RAND_RESET_I(21);
    vlSelf->eq_top__DOT__a__DOT__br_q = VL_RAND_RESET_Q(64);
    vlSelf->eq_top__DOT__a__DOT__g = VL_RAND_RESET_I(5);
    VL_RAND_RESET_W(96, vlSelf->eq_top__DOT__a__DOT__pkt);
    vlSelf->eq_top__DOT__a__DOT__pw = VL_RAND_RESET_I(3);
    vlSelf->eq_top__DOT__a__DOT__dflag = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__op = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__a__DOT__k_sect = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__kconst = VL_RAND_RESET_I(3);
    vlSelf->eq_top__DOT__a__DOT__o_fin0 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__o_71 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__o_11 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__o_12 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__o_13 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__o_14 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__o_15 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__o_20 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__o_30 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__o_40 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__f_11a = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__f_11b = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__f_toc = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__f_ses = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__f_scd = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__scd_f0 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__nbytes = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__a__DOT__fa = VL_RAND_RESET_I(21);
    vlSelf->eq_top__DOT__a__DOT__fleft = VL_RAND_RESET_I(7);
    vlSelf->eq_top__DOT__a__DOT__fw = VL_RAND_RESET_I(3);
    vlSelf->eq_top__DOT__a__DOT__bw = VL_RAND_RESET_I(2);
    vlSelf->eq_top__DOT__a__DOT__ses_st = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__ses_beat = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__fad = VL_RAND_RESET_I(24);
    vlSelf->eq_top__DOT__a__DOT__scnt = VL_RAND_RESET_I(16);
    vlSelf->eq_top__DOT__a__DOT__sbeat = VL_RAND_RESET_I(9);
    vlSelf->eq_top__DOT__a__DOT__beats_s = VL_RAND_RESET_I(9);
    vlSelf->eq_top__DOT__a__DOT__soffb = VL_RAND_RESET_I(2);
    vlSelf->eq_top__DOT__a__DOT__win_lo = VL_RAND_RESET_I(24);
    vlSelf->eq_top__DOT__a__DOT__win_n = VL_RAND_RESET_I(7);
    vlSelf->eq_top__DOT__a__DOT__nw = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__inw_q = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__a__DOT__dma_wa = VL_RAND_RESET_I(21);
    for (int __Vi0 = 0; __Vi0 < 12; ++__Vi0) {
        vlSelf->eq_top__DOT__a__DOT__pb[__Vi0] = VL_RAND_RESET_I(8);
    }
    vlSelf->eq_top__DOT__a__DOT__pfad = VL_RAND_RESET_I(24);
    vlSelf->eq_top__DOT__a__DOT__pcnt = VL_RAND_RESET_I(16);
    vlSelf->eq_top__DOT__a__DOT__rbase = VL_RAND_RESET_I(19);
    vlSelf->eq_top__DOT__a__DOT__sect_b = VL_RAND_RESET_I(21);
    vlSelf->eq_top__DOT__a__DOT____Vlvbound_h6dc1c0af__0 = VL_RAND_RESET_I(16);
    vlSelf->eq_top__DOT__a__DOT____VdfgExtracted_h594646f7__0 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__status = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__b__DOT__error = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__b__DOT__ireason = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__b__DOT__secnum = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__b__DOT__feat = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__b__DOT__drvsel = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__b__DOT__cyl = VL_RAND_RESET_I(16);
    vlSelf->eq_top__DOT__b__DOT__nien = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__intrq = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__dma_a = VL_RAND_RESET_I(24);
    vlSelf->eq_top__DOT__b__DOT__dma_len = VL_RAND_RESET_I(32);
    vlSelf->eq_top__DOT__b__DOT__gd_lend = VL_RAND_RESET_I(22);
    vlSelf->eq_top__DOT__b__DOT__dma_dir = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__dma_en = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__dma_go = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__dma_busy = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__gd_shown = VL_RAND_RESET_I(32);
    vlSelf->eq_top__DOT__b__DOT__dfin = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__dwt = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__dtype = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__b__DOT__ntoc = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__b__DOT__nsess = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__b__DOT__pres_q = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 256; ++__Vi0) {
        vlSelf->eq_top__DOT__b__DOT__ff[__Vi0] = VL_RAND_RESET_I(16);
    }
    vlSelf->eq_top__DOT__b__DOT__wp = VL_RAND_RESET_I(9);
    vlSelf->eq_top__DOT__b__DOT__rp = VL_RAND_RESET_I(9);
    vlSelf->eq_top__DOT__b__DOT__fl = VL_RAND_RESET_I(9);
    vlSelf->eq_top__DOT__b__DOT__fq = VL_RAND_RESET_I(16);
    vlSelf->eq_top__DOT__b__DOT__ff_we = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__ff_wd = VL_RAND_RESET_I(16);
    vlSelf->eq_top__DOT__b__DOT__br_go = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__br_busy = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__br_v = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__br_a = VL_RAND_RESET_I(21);
    vlSelf->eq_top__DOT__b__DOT__br_q = VL_RAND_RESET_Q(64);
    vlSelf->eq_top__DOT__b__DOT__g = VL_RAND_RESET_I(5);
    VL_RAND_RESET_W(96, vlSelf->eq_top__DOT__b__DOT__pkt);
    vlSelf->eq_top__DOT__b__DOT__pw = VL_RAND_RESET_I(3);
    vlSelf->eq_top__DOT__b__DOT__dflag = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__op = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__b__DOT__k_sect = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__kconst = VL_RAND_RESET_I(3);
    vlSelf->eq_top__DOT__b__DOT__o_fin0 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__o_71 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__o_11 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__o_12 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__o_13 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__o_14 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__o_15 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__o_20 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__o_30 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__o_40 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__f_11a = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__f_11b = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__f_toc = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__f_ses = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__f_scd = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__scd_f0 = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__nbytes = VL_RAND_RESET_I(8);
    vlSelf->eq_top__DOT__b__DOT__fa = VL_RAND_RESET_I(21);
    vlSelf->eq_top__DOT__b__DOT__fleft = VL_RAND_RESET_I(7);
    vlSelf->eq_top__DOT__b__DOT__fw = VL_RAND_RESET_I(3);
    vlSelf->eq_top__DOT__b__DOT__bw = VL_RAND_RESET_I(2);
    vlSelf->eq_top__DOT__b__DOT__ses_st = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__ses_beat = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__fad = VL_RAND_RESET_I(24);
    vlSelf->eq_top__DOT__b__DOT__scnt = VL_RAND_RESET_I(16);
    vlSelf->eq_top__DOT__b__DOT__sbeat = VL_RAND_RESET_I(9);
    vlSelf->eq_top__DOT__b__DOT__beats_s = VL_RAND_RESET_I(9);
    vlSelf->eq_top__DOT__b__DOT__soffb = VL_RAND_RESET_I(2);
    vlSelf->eq_top__DOT__b__DOT__win_lo = VL_RAND_RESET_I(24);
    vlSelf->eq_top__DOT__b__DOT__win_n = VL_RAND_RESET_I(7);
    vlSelf->eq_top__DOT__b__DOT__nw = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__inw_q = VL_RAND_RESET_I(1);
    vlSelf->eq_top__DOT__b__DOT__dma_wa = VL_RAND_RESET_I(21);
    for (int __Vi0 = 0; __Vi0 < 12; ++__Vi0) {
        vlSelf->eq_top__DOT__b__DOT__pb[__Vi0] = VL_RAND_RESET_I(8);
    }
    vlSelf->eq_top__DOT__b__DOT__pfad = VL_RAND_RESET_I(24);
    vlSelf->eq_top__DOT__b__DOT__pcnt = VL_RAND_RESET_I(16);
    vlSelf->eq_top__DOT__b__DOT__rbase = VL_RAND_RESET_I(19);
    vlSelf->eq_top__DOT__b__DOT__sect_b = VL_RAND_RESET_I(21);
    vlSelf->eq_top__DOT__b__DOT____Vlvbound_h6dc1c0af__0 = VL_RAND_RESET_I(16);
    vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__Vfuncout = VL_RAND_RESET_I(8);
    vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__n = VL_RAND_RESET_I(9);
    vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__0__f0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__Vfuncout = VL_RAND_RESET_I(8);
    vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__k = VL_RAND_RESET_I(3);
    vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__1__i = VL_RAND_RESET_I(3);
    vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__Vfuncout = VL_RAND_RESET_I(8);
    vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__n = VL_RAND_RESET_I(9);
    vlSelf->__Vfunc_eq_top__DOT__a__DOT__scdb__2__f0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__Vfuncout = VL_RAND_RESET_I(8);
    vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__k = VL_RAND_RESET_I(3);
    vlSelf->__Vfunc_eq_top__DOT__a__DOT__cbyte__3__i = VL_RAND_RESET_I(3);
    vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__Vfuncout = VL_RAND_RESET_I(8);
    vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__n = VL_RAND_RESET_I(9);
    vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__21__f0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__Vfuncout = VL_RAND_RESET_I(8);
    vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__k = VL_RAND_RESET_I(3);
    vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__22__i = VL_RAND_RESET_I(3);
    vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__Vfuncout = VL_RAND_RESET_I(8);
    vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__n = VL_RAND_RESET_I(9);
    vlSelf->__Vfunc_eq_top__DOT__b__DOT__scdb__23__f0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__Vfuncout = VL_RAND_RESET_I(8);
    vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__k = VL_RAND_RESET_I(3);
    vlSelf->__Vfunc_eq_top__DOT__b__DOT__cbyte__24__i = VL_RAND_RESET_I(3);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = VL_RAND_RESET_I(1);
}
