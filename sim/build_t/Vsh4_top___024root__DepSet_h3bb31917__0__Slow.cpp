// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_top.h for the primary calling header

#include "Vsh4_top__pch.h"
#include "Vsh4_top___024root.h"

VL_ATTR_COLD void Vsh4_top___024root___eval_static(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_static\n"); );
}

VL_ATTR_COLD void Vsh4_top___024root___eval_initial(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_initial\n"); );
    // Body
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = vlSelf->clk;
}

VL_ATTR_COLD void Vsh4_top___024root___eval_final(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_final\n"); );
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsh4_top___024root___dump_triggers__stl(Vsh4_top___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vsh4_top___024root___eval_phase__stl(Vsh4_top___024root* vlSelf);

VL_ATTR_COLD void Vsh4_top___024root___eval_settle(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_settle\n"); );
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
            Vsh4_top___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("../rtl/sh4_top.sv", 3, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vsh4_top___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelf->__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsh4_top___024root___dump_triggers__stl(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VstlTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

extern const VlWide<11>/*351:0*/ Vsh4_top__ConstPool__CONST_h9cb4abb4_0;

VL_ATTR_COLD void Vsh4_top___024root___stl_sequent__TOP__0(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___stl_sequent__TOP__0\n"); );
    // Init
    CData/*0:0*/ sh4_top__DOT__dr_mv;
    sh4_top__DOT__dr_mv = 0;
    CData/*0:0*/ sh4_top__DOT__dr_miss;
    sh4_top__DOT__dr_miss = 0;
    CData/*0:0*/ sh4_top__DOT____VdfgTmp_h54e68e0f__0;
    sh4_top__DOT____VdfgTmp_h54e68e0f__0 = 0;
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
    CData/*0:0*/ sh4_top__DOT__core__DOT____VdfgTmp_h66f2ac44__0;
    sh4_top__DOT__core__DOT____VdfgTmp_h66f2ac44__0 = 0;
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
    QData/*63:0*/ sh4_top__DOT__core__DOT__mulu__DOT__p64;
    sh4_top__DOT__core__DOT__mulu__DOT__p64 = 0;
    QData/*63:0*/ sh4_top__DOT__core__DOT__mulu__DOT__sum;
    sh4_top__DOT__core__DOT__mulu__DOT__sum = 0;
    VlWide<3>/*64:0*/ sh4_top__DOT__core__DOT__mulu__DOT__sum48;
    VL_ZERO_W(65, sh4_top__DOT__core__DOT__mulu__DOT__sum48);
    IData/*31:0*/ sh4_top__DOT__core__DOT__mulu__DOT__w_sum;
    sh4_top__DOT__core__DOT__mulu__DOT__w_sum = 0;
    QData/*32:0*/ sh4_top__DOT__core__DOT__mulu__DOT__w_ext;
    sh4_top__DOT__core__DOT__mulu__DOT__w_ext = 0;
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
    SData/*9:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_a;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_a = 0;
    SData/*9:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_b;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_b = 0;
    VlWide<4>/*99:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100;
    VL_ZERO_W(100, sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100);
    VlWide<4>/*99:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask;
    VL_ZERO_W(100, sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask);
    IData/*23:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24 = 0;
    IData/*23:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mr;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mr = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__guard;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__guard = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sticky;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sticky = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__up;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__up = 0;
    CData/*0:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__carry;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__carry = 0;
    SData/*9:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6 = 0;
    IData/*31:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i = 0;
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
    SData/*9:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c0;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c0 = 0;
    SData/*9:0*/ sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c1;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c1 = 0;
    CData/*0:0*/ sh4_top__DOT__dc__DOT__serve;
    sh4_top__DOT__dc__DOT__serve = 0;
    CData/*1:0*/ sh4_top__DOT__dc__DOT__sq_k;
    sh4_top__DOT__dc__DOT__sq_k = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__is_memop__34__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__34__Vfuncout = 0;
    VlWide<5>/*151:0*/ __Vfunc_sh4_top__DOT__core__DOT__is_memop__34__u;
    VL_ZERO_W(152, __Vfunc_sh4_top__DOT__core__DOT__is_memop__34__u);
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__srw_of__39__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__39__Vfuncout = 0;
    VlWide<5>/*151:0*/ __Vfunc_sh4_top__DOT__core__DOT__srw_of__39__u;
    VL_ZERO_W(152, __Vfunc_sh4_top__DOT__core__DOT__srw_of__39__u);
    IData/*19:0*/ __Vfunc_fp_ri__44__Vfuncout;
    __Vfunc_fp_ri__44__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_fp_ri__44__is_st;
    __Vfunc_fp_ri__44__is_st = 0;
    CData/*0:0*/ __Vfunc_fp_ri__44__is_dbl;
    __Vfunc_fp_ri__44__is_dbl = 0;
    CData/*0:0*/ __Vfunc_fp_ri__44__is_vec;
    __Vfunc_fp_ri__44__is_vec = 0;
    CData/*4:0*/ __Vfunc_fp_ri__44__fn;
    __Vfunc_fp_ri__44__fn = 0;
    CData/*4:0*/ __Vfunc_fp_ri__44__fm;
    __Vfunc_fp_ri__44__fm = 0;
    CData/*1:0*/ __Vfunc_fp_ri__44__fvn;
    __Vfunc_fp_ri__44__fvn = 0;
    CData/*4:0*/ __Vfunc_fp_ri__44__r0;
    __Vfunc_fp_ri__44__r0 = 0;
    CData/*4:0*/ __Vfunc_fp_ri__44__r1;
    __Vfunc_fp_ri__44__r1 = 0;
    CData/*4:0*/ __Vfunc_fp_ri__44__r2;
    __Vfunc_fp_ri__44__r2 = 0;
    CData/*4:0*/ __Vfunc_fp_ri__44__r3;
    __Vfunc_fp_ri__44__r3 = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__45__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__phys__45__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__45__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__45__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__phys__45__b;
    __Vfunc_sh4_top__DOT__core__DOT__phys__45__b = 0;
    CData/*5:0*/ __Vfunc_adder_ctl__46__Vfuncout;
    __Vfunc_adder_ctl__46__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_adder_ctl__46__op;
    __Vfunc_adder_ctl__46__op = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__p;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__p = 0;
    CData/*4:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__op;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__op = 0;
    QData/*37:0*/ __Vfunc_d2s__55__Vfuncout;
    __Vfunc_d2s__55__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_d2s__55__d;
    __Vfunc_d2s__55__d = 0;
    CData/*0:0*/ __Vfunc_d2s__55__rm;
    __Vfunc_d2s__55__rm = 0;
    CData/*0:0*/ __Vfunc_d2s__55__dn;
    __Vfunc_d2s__55__dn = 0;
    CData/*0:0*/ __Vfunc_d2s__55__s;
    __Vfunc_d2s__55__s = 0;
    SData/*10:0*/ __Vfunc_d2s__55__e;
    __Vfunc_d2s__55__e = 0;
    QData/*51:0*/ __Vfunc_d2s__55__f;
    __Vfunc_d2s__55__f = 0;
    IData/*31:0*/ __Vfunc_d2s__55__r;
    __Vfunc_d2s__55__r = 0;
    CData/*5:0*/ __Vfunc_d2s__55__fl;
    __Vfunc_d2s__55__fl = 0;
    QData/*37:0*/ __Vfunc_d2s__57__Vfuncout;
    __Vfunc_d2s__57__Vfuncout = 0;
    QData/*63:0*/ __Vfunc_d2s__57__d;
    __Vfunc_d2s__57__d = 0;
    CData/*0:0*/ __Vfunc_d2s__57__rm;
    __Vfunc_d2s__57__rm = 0;
    CData/*0:0*/ __Vfunc_d2s__57__dn;
    __Vfunc_d2s__57__dn = 0;
    CData/*0:0*/ __Vfunc_d2s__57__s;
    __Vfunc_d2s__57__s = 0;
    SData/*10:0*/ __Vfunc_d2s__57__e;
    __Vfunc_d2s__57__e = 0;
    QData/*51:0*/ __Vfunc_d2s__57__f;
    __Vfunc_d2s__57__f = 0;
    IData/*31:0*/ __Vfunc_d2s__57__r;
    __Vfunc_d2s__57__r = 0;
    CData/*5:0*/ __Vfunc_d2s__57__fl;
    __Vfunc_d2s__57__fl = 0;
    IData/*31:0*/ __Vfunc_s2d__59__x;
    __Vfunc_s2d__59__x = 0;
    CData/*7:0*/ __Vfunc_s2d__59__e;
    __Vfunc_s2d__59__e = 0;
    IData/*22:0*/ __Vfunc_s2d__59__f;
    __Vfunc_s2d__59__f = 0;
    CData/*2:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__x;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__x = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__dn;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__dn = 0;
    CData/*7:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__e;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__e = 0;
    IData/*22:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__f = 0;
    CData/*2:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__x;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__x = 0;
    CData/*0:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__dn;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__dn = 0;
    CData/*7:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__e;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__e = 0;
    IData/*22:0*/ __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__f;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__f = 0;
    CData/*2:0*/ __Vfunc_kind__115__Vfuncout;
    __Vfunc_kind__115__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_kind__115__x;
    __Vfunc_kind__115__x = 0;
    CData/*0:0*/ __Vfunc_kind__115__dn;
    __Vfunc_kind__115__dn = 0;
    CData/*7:0*/ __Vfunc_kind__115__e;
    __Vfunc_kind__115__e = 0;
    IData/*22:0*/ __Vfunc_kind__115__f;
    __Vfunc_kind__115__f = 0;
    CData/*2:0*/ __Vfunc_kind__116__Vfuncout;
    __Vfunc_kind__116__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_kind__116__x;
    __Vfunc_kind__116__x = 0;
    CData/*0:0*/ __Vfunc_kind__116__dn;
    __Vfunc_kind__116__dn = 0;
    CData/*7:0*/ __Vfunc_kind__116__e;
    __Vfunc_kind__116__e = 0;
    IData/*22:0*/ __Vfunc_kind__116__f;
    __Vfunc_kind__116__f = 0;
    QData/*37:0*/ __Vfunc_rnd_pack__117__Vfuncout;
    __Vfunc_rnd_pack__117__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__117__s;
    __Vfunc_rnd_pack__117__s = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__117__ex;
    __Vfunc_rnd_pack__117__ex = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__117__m24;
    __Vfunc_rnd_pack__117__m24 = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__117__guard;
    __Vfunc_rnd_pack__117__guard = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__117__sticky;
    __Vfunc_rnd_pack__117__sticky = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__117__rm;
    __Vfunc_rnd_pack__117__rm = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__117__up;
    __Vfunc_rnd_pack__117__up = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__117__carry;
    __Vfunc_rnd_pack__117__carry = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__117__mr;
    __Vfunc_rnd_pack__117__mr = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__117__e6;
    __Vfunc_rnd_pack__117__e6 = 0;
    CData/*5:0*/ __Vfunc_rnd_pack__117__fl;
    __Vfunc_rnd_pack__117__fl = 0;
    IData/*31:0*/ __Vfunc_rnd_pack__117__res;
    __Vfunc_rnd_pack__117__res = 0;
    QData/*37:0*/ __Vfunc_rnd_pack__118__Vfuncout;
    __Vfunc_rnd_pack__118__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__118__s;
    __Vfunc_rnd_pack__118__s = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__118__ex;
    __Vfunc_rnd_pack__118__ex = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__118__m24;
    __Vfunc_rnd_pack__118__m24 = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__118__guard;
    __Vfunc_rnd_pack__118__guard = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__118__sticky;
    __Vfunc_rnd_pack__118__sticky = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__118__rm;
    __Vfunc_rnd_pack__118__rm = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__118__up;
    __Vfunc_rnd_pack__118__up = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__118__carry;
    __Vfunc_rnd_pack__118__carry = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__118__mr;
    __Vfunc_rnd_pack__118__mr = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__118__e6;
    __Vfunc_rnd_pack__118__e6 = 0;
    CData/*5:0*/ __Vfunc_rnd_pack__118__fl;
    __Vfunc_rnd_pack__118__fl = 0;
    IData/*31:0*/ __Vfunc_rnd_pack__118__res;
    __Vfunc_rnd_pack__118__res = 0;
    CData/*2:0*/ __Vfunc_kind__119__Vfuncout;
    __Vfunc_kind__119__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_kind__119__x;
    __Vfunc_kind__119__x = 0;
    CData/*0:0*/ __Vfunc_kind__119__dn;
    __Vfunc_kind__119__dn = 0;
    CData/*7:0*/ __Vfunc_kind__119__e;
    __Vfunc_kind__119__e = 0;
    IData/*22:0*/ __Vfunc_kind__119__f;
    __Vfunc_kind__119__f = 0;
    IData/*31:0*/ __Vfunc_kind__120__x;
    __Vfunc_kind__120__x = 0;
    CData/*0:0*/ __Vfunc_kind__120__dn;
    __Vfunc_kind__120__dn = 0;
    CData/*7:0*/ __Vfunc_kind__120__e;
    __Vfunc_kind__120__e = 0;
    IData/*22:0*/ __Vfunc_kind__120__f;
    __Vfunc_kind__120__f = 0;
    QData/*37:0*/ __Vfunc_rnd_pack__121__Vfuncout;
    __Vfunc_rnd_pack__121__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__121__s;
    __Vfunc_rnd_pack__121__s = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__121__ex;
    __Vfunc_rnd_pack__121__ex = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__121__m24;
    __Vfunc_rnd_pack__121__m24 = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__121__guard;
    __Vfunc_rnd_pack__121__guard = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__121__sticky;
    __Vfunc_rnd_pack__121__sticky = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__121__rm;
    __Vfunc_rnd_pack__121__rm = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__121__up;
    __Vfunc_rnd_pack__121__up = 0;
    CData/*0:0*/ __Vfunc_rnd_pack__121__carry;
    __Vfunc_rnd_pack__121__carry = 0;
    IData/*23:0*/ __Vfunc_rnd_pack__121__mr;
    __Vfunc_rnd_pack__121__mr = 0;
    SData/*9:0*/ __Vfunc_rnd_pack__121__e6;
    __Vfunc_rnd_pack__121__e6 = 0;
    CData/*5:0*/ __Vfunc_rnd_pack__121__fl;
    __Vfunc_rnd_pack__121__fl = 0;
    IData/*31:0*/ __Vfunc_rnd_pack__121__res;
    __Vfunc_rnd_pack__121__res = 0;
    VlWide<4>/*127:0*/ __Vtemp_3;
    VlWide<4>/*127:0*/ __Vtemp_5;
    VlWide<4>/*127:0*/ __Vtemp_6;
    VlWide<3>/*95:0*/ __Vtemp_9;
    VlWide<3>/*95:0*/ __Vtemp_10;
    // Body
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x20U;
    if ((1U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x1fU;
    }
    if ((2U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x1eU;
    }
    if ((4U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x1dU;
    }
    if ((8U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x1cU;
    }
    if ((0x10U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x1bU;
    }
    if ((0x20U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x1aU;
    }
    if ((0x40U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x19U;
    }
    if ((0x80U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x18U;
    }
    if ((0x100U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x17U;
    }
    if ((0x200U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x16U;
    }
    if ((0x400U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x15U;
    }
    if ((0x800U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x14U;
    }
    if ((0x1000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x13U;
    }
    if ((0x2000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x12U;
    }
    if ((0x4000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x11U;
    }
    if ((0x8000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0x10U;
    }
    if ((0x10000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0xfU;
    }
    if ((0x20000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0xeU;
    }
    if ((0x40000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0xdU;
    }
    if ((0x80000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0xcU;
    }
    if ((0x100000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0xbU;
    }
    if ((0x200000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0xaU;
    }
    if ((0x400000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 9U;
    }
    if ((0x800000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 8U;
    }
    if ((0x1000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 7U;
    }
    if ((0x2000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 6U;
    }
    if ((0x4000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 5U;
    }
    if ((0x8000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 4U;
    }
    if ((0x10000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 3U;
    }
    if ((0x20000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 2U;
    }
    if ((0x40000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 1U;
    }
    if ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1 
         >> 0x1fU)) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = 0U;
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_fl = 0U;
    if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2) 
                  >> 2U)))) {
        if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2))) {
            if ((1U & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2)))) {
                vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_fl 
                    = (0x10U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_fl));
            }
        } else {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_fl 
                = (0x10U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_fl));
        }
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x36U;
    if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x35U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 1U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x34U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 2U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x33U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 3U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x32U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 4U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x31U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 5U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x30U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 6U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x2fU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 7U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x2eU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 8U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x2dU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 9U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x2cU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0xaU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x2bU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0xbU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x2aU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0xcU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x29U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0xdU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x28U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0xeU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x27U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0xfU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x26U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x10U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x25U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x11U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x24U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x12U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x23U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x13U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x22U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x14U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x21U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x15U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x20U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x16U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x1fU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x17U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x1eU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x18U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x1dU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x19U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x1cU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x1aU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x1bU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x1bU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x1aU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x1cU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x19U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x1dU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x18U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x1eU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x17U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x1fU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x16U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x20U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x15U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x21U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x14U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x22U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x13U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x23U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x12U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x24U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x11U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x25U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0x10U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x26U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0xfU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x27U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0xeU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x28U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0xdU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x29U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0xcU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x2aU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0xbU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x2bU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0xaU;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x2cU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 9U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x2dU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 8U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x2eU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 7U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x2fU)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 6U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x30U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 5U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x31U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 4U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x32U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 3U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x33U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 2U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x34U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 1U;
    }
    if ((1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 
                       >> 0x35U)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = 0U;
    }
    vlSelf->sleeping = vlSelf->sh4_top__DOT__core__DOT__sleep_q;
    vlSelf->trc_pc = ((vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                       << 0x15U) | (vlSelf->sh4_top__DOT__core__DOT__m[4U] 
                                    >> 0xbU));
    vlSelf->sh4_top__DOT__core__DOT__x_busy = (0U != (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt));
    vlSelf->wr_req = vlSelf->sh4_top__DOT__dc__DOT__o_v;
    vlSelf->wr_addr = vlSelf->sh4_top__DOT__dc__DOT__o_addr;
    vlSelf->wr_data = vlSelf->sh4_top__DOT__dc__DOT__o_data;
    vlSelf->wr_be = vlSelf->sh4_top__DOT__dc__DOT__o_be;
    vlSelf->wr_burst = vlSelf->sh4_top__DOT__dc__DOT__o_burst;
    vlSelf->wr_last = vlSelf->sh4_top__DOT__dc__DOT__o_last;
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
    vlSelf->sh4_top__DOT__ic__DOT__tag_wd = (0x10000U 
                                             | (0xffffU 
                                                & (vlSelf->sh4_top__DOT__ic__DOT__a_addr 
                                                   >> 0xdU)));
    vlSelf->sh4_top__DOT__ic__DOT__d_wa = ((0x3fcU 
                                            & (vlSelf->sh4_top__DOT__ic__DOT__a_addr 
                                               >> 3U)) 
                                           | (IData)(vlSelf->sh4_top__DOT__ic__DOT__beat));
    vlSelf->sh4_top__DOT__core__DOT__rst_any = (1U 
                                                & (~ 
                                                   ((IData)(vlSelf->man_rst_n) 
                                                    & (IData)(vlSelf->rst_n))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__facc_n 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_fl) 
           | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__facc));
    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ph) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lcf 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__opcf_r;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ln 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__opn_r;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lm 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__opm_r;
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lcf = 0U;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ln 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
            [0U];
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lm 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs
            [1U];
    }
    vlSelf->sh4_top__DOT__dc__DOT__wf_head = vlSelf->sh4_top__DOT__dc__DOT__wf
        [vlSelf->sh4_top__DOT__dc__DOT__wf_r];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_t = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lz = 0x65U;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i = 0U;
    while (VL_GTES_III(32, 0x64U, sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i)) {
        if (((0x64U >= (0x7fU & sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i)) 
             && (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d4b[
                       (3U & (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i 
                              >> 5U))] >> (0x1fU & sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i))))) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lz 
                = (0x7fU & ((IData)(0x64U) - sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i));
        }
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i 
            = ((IData)(1U) + sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__unnamedblk1__DOT__i);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_res 
        = ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2))
            ? ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fs2)
                ? ((IData)(1U) + (~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mi2))
                : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mi2)
            : ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2))
                ? ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2))
                    ? 0U : 0x80000000U) : ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2))
                                            ? 0x7fffffffU
                                            : 0x80000000U)));
    vlSelf->sh4_top__DOT__dc__DOT__dw_be_ev = (0xfU 
                                               & (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                  >> 0xeU));
    vlSelf->sh4_top__DOT__dc__DOT__dw_be_od = (0xfU 
                                               & (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                  >> 0xeU));
    vlSelf->sh4_top__DOT__ic__DOT__tag_wa = (0xffU 
                                             & (vlSelf->sh4_top__DOT__ic__DOT__a_addr 
                                                >> 5U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_v = 0U;
    vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                << 0xdU) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                  >> 0x13U));
    vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od = ((vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                << 0xdU) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__m[1U] 
                                                  >> 0x13U));
    vlSelf->dbg_pc = ((2U & vlSelf->sh4_top__DOT__core__DOT__ib0[8U])
                       ? ((vlSelf->sh4_top__DOT__core__DOT__ib0[8U] 
                           << 0x1fU) | (vlSelf->sh4_top__DOT__core__DOT__ib0[7U] 
                                        >> 1U)) : ((IData)(vlSelf->sh4_top__DOT__core__DOT__dq_v)
                                                    ? vlSelf->sh4_top__DOT__core__DOT__dq_pc
                                                    : vlSelf->sh4_top__DOT__core__DOT__fpc));
    vlSelf->sh4_top__DOT__dc__DOT__dw_wa = (0x7ffU 
                                            & ((vlSelf->sh4_top__DOT__core__DOT__m[3U] 
                                                << 0xaU) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__m[2U] 
                                                  >> 0x16U)));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c0 
        = (((~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
             [0U]) & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
                      [1U] | VL_GTES_III(10, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
                                         [0U], vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
                                         [1U]))) ? 
           (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
            [0U] ? 0x200U : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
            [0U]) : (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
                     [1U] ? 0x200U : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
                     [1U]));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c1 
        = (((~ vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
             [2U]) & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
                      [3U] | VL_GTES_III(10, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
                                         [2U], vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
                                         [3U]))) ? 
           (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
            [2U] ? 0x200U : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
            [2U]) : (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3
                     [3U] ? 0x200U : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3
                     [3U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emx 
        = (VL_GTES_III(10, (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c0), (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c1))
            ? (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c0)
            : (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__c1));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh[0U] 
        = (0x3ffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax4) 
                     - vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4
                     [0U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al_c[0U] 
        = (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4
           [0U] ? 0ULL : (VL_LTS_III(10, 0x32U, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                     [0U]) ? 0ULL : 
                          (0xfffffffffffffULL & ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4
                                                  [0U] 
                                                  << 2U) 
                                                 >> 
                                                 (0x3fU 
                                                  & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                                  [0U])))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh[1U] 
        = (0x3ffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax4) 
                     - vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4
                     [1U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al_c[1U] 
        = (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4
           [1U] ? 0ULL : (VL_LTS_III(10, 0x32U, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                     [1U]) ? 0ULL : 
                          (0xfffffffffffffULL & ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4
                                                  [1U] 
                                                  << 2U) 
                                                 >> 
                                                 (0x3fU 
                                                  & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                                  [1U])))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh[2U] 
        = (0x3ffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax4) 
                     - vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4
                     [2U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al_c[2U] 
        = (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4
           [2U] ? 0ULL : (VL_LTS_III(10, 0x32U, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                     [2U]) ? 0ULL : 
                          (0xfffffffffffffULL & ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4
                                                  [2U] 
                                                  << 2U) 
                                                 >> 
                                                 (0x3fU 
                                                  & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                                  [2U])))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh[3U] 
        = (0x3ffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax4) 
                     - vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4
                     [3U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al_c[3U] 
        = (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4
           [3U] ? 0ULL : (VL_LTS_III(10, 0x32U, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                     [3U]) ? 0ULL : 
                          (0xfffffffffffffULL & ((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4
                                                  [3U] 
                                                  << 2U) 
                                                 >> 
                                                 (0x3fU 
                                                  & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh
                                                  [3U])))));
    vlSelf->sh4_top__DOT__grant_i = ((~ (IData)(vlSelf->sh4_top__DOT__rd_busy)) 
                                     & ((2U != (IData)(vlSelf->sh4_top__DOT__dc__DOT__st)) 
                                        & (1U == (IData)(vlSelf->sh4_top__DOT__ic__DOT__st))));
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__op 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__p 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__Vfuncout 
        = ((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__p) 
           & (((((((((1U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__op)) 
                     | (2U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__op))) 
                    | (3U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__op))) 
                   | (4U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__op))) 
                  | (9U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__op))) 
                 | (5U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__op))) 
                | (6U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__op))) 
               | (8U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__op))) 
              | (0x15U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__op))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_dbl 
        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__is_dbl__54__Vfuncout;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[0U] = 0U;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[1U] 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s3b) 
           << 0x14U);
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[2U] 
        = (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s3b) 
            >> 0xcU) | ((IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s3b 
                                 >> 0x20U)) << 0x14U));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[3U] 
        = ((IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s3b 
                    >> 0x20U)) >> 0xcU);
    VL_SHIFTR_WWI(100,100,7, __Vtemp_3, sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100, (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d3b));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[0U] 
        = __Vtemp_3[0U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[1U] 
        = __Vtemp_3[1U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[2U] 
        = __Vtemp_3[2U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh[3U] 
        = (0xfU & __Vtemp_3[3U]);
    __Vtemp_5[0U] = 0xffffffffU;
    __Vtemp_5[1U] = 0xffffffffU;
    __Vtemp_5[2U] = 0xffffffffU;
    __Vtemp_5[3U] = 0xfU;
    VL_SHIFTL_WWI(100,100,7, __Vtemp_6, __Vtemp_5, (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d3b));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[0U] 
        = (~ __Vtemp_6[0U]);
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[1U] 
        = (~ __Vtemp_6[1U]);
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[2U] 
        = (~ __Vtemp_6[2U]);
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[3U] 
        = (0xfU & (~ __Vtemp_6[3U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__stk 
        = (0U != ((((sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[0U] 
                     & sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[0U]) 
                    | (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[1U] 
                       & sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[1U])) 
                   | (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[2U] 
                      & sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[2U])) 
                  | (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s100[3U] 
                     & sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lost_mask[3U])));
    sh4_top__DOT__dc__DOT__sq_k = ((2U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st))
                                    ? 0U : ((3U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st))
                                             ? 1U : 
                                            ((4U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st))
                                              ? 2U : 3U)));
    vlSelf->sh4_top__DOT__dc__DOT__sq_beat_addr = (0x1fffffffU 
                                                   & (vlSelf->sh4_top__DOT__dc__DOT__sq_dest 
                                                      + 
                                                      ((IData)(sh4_top__DOT__dc__DOT__sq_k) 
                                                       << 3U)));
    vlSelf->sh4_top__DOT__dc__DOT__sq_beat_data = (
                                                   ((QData)((IData)(
                                                                    vlSelf->sh4_top__DOT__dc__DOT__sq
                                                                    [
                                                                    (1U 
                                                                     | (((IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_sel) 
                                                                         << 3U) 
                                                                        | ((IData)(sh4_top__DOT__dc__DOT__sq_k) 
                                                                           << 1U)))])) 
                                                    << 0x20U) 
                                                   | (QData)((IData)(
                                                                     vlSelf->sh4_top__DOT__dc__DOT__sq
                                                                     [
                                                                     (((IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_sel) 
                                                                       << 3U) 
                                                                      | ((IData)(sh4_top__DOT__dc__DOT__sq_k) 
                                                                         << 1U))])));
    vlSelf->sh4_top__DOT__if_ready = ((~ (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_v)) 
                                      & (0U == (IData)(vlSelf->sh4_top__DOT__ic__DOT__st)));
    vlSelf->sh4_top__DOT__dc__DOT__c_v = ((2U <= (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st)) 
                                          || ((0U != (IData)(vlSelf->sh4_top__DOT__dc__DOT__wf_n)) 
                                              & ((0U 
                                                  == (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st)) 
                                                 | (1U 
                                                    == (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st)))));
    vlSelf->sh4_top__DOT__dc__DOT__load_o = (1U & (
                                                   (~ (IData)(vlSelf->sh4_top__DOT__dc__DOT__o_v)) 
                                                   | (IData)(vlSelf->wr_ready)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__swap 
        = ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cz3a)) 
           & (VL_GTS_III(10, (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec3a), (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep3a)) 
              | (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec3a) 
                  == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep3a)) 
                 & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cn3a 
                    > vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pn3a))));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_a 
        = (0x3ffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec3a) 
                     - (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep3a)));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_b 
        = (0x3ffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep3a) 
                     - (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec3a)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__swap)
            ? (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_a)
            : (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd_b));
    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sq) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__trial 
            = (1U | (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root 
                     << 2U));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ge 
            = (((0xffffffcU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem 
                               << 2U)) | (3U & (IData)(
                                                       (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rad 
                                                        >> 0x32U)))) 
               >= vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__trial);
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q_n 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem_n 
            = (0xfffffffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ge)
                              ? (((0xffffffcU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem 
                                                 << 2U)) 
                                  | (3U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rad 
                                                   >> 0x32U)))) 
                                 - vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__trial)
                              : ((0xffffffcU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem 
                                                << 2U)) 
                                 | (3U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rad 
                                                  >> 0x32U))))));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root_n 
            = ((0x3fffffeU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root 
                              << 1U)) | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ge));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__m24 
            = (0xffffffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root 
                            >> 2U));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__guard 
            = (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root 
                     >> 1U));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sticky 
            = (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root 
                     | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem_nz)));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_f 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_r;
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ge 
            = (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem 
               >= vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__dv);
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem_n 
            = (0xfffffffU & VL_SHIFTL_III(28,28,32, 
                                          ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ge)
                                            ? (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem 
                                               - vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__dv)
                                            : vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem), 1U));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root_n 
            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__trial = 0U;
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q_n 
            = ((0x7fffffeU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q 
                              << 1U)) | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ge));
        if ((0x4000000U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q)) {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__m24 
                = (0xffffffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q 
                                >> 3U));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__guard 
                = (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q 
                         >> 2U));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sticky 
                = ((0U != (3U & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q)) 
                   | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem_nz));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_f 
                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_r;
        } else {
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__m24 
                = (0xffffffU & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q 
                                >> 2U));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__guard 
                = (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q 
                         >> 1U));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sticky 
                = (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q 
                         | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem_nz)));
            vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_f 
                = (0x3ffU & ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_r) 
                             - (IData)(1U)));
        }
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x[0U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[0U];
    __Vfunc_kind__119__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__119__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
        [0U];
    __Vfunc_kind__119__e = (0xffU & (__Vfunc_kind__119__x 
                                     >> 0x17U));
    __Vfunc_kind__119__f = (0x7fffffU & __Vfunc_kind__119__x);
    __Vfunc_kind__119__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__119__e))
                                    ? ((0U == __Vfunc_kind__119__f)
                                        ? 2U : ((0x400000U 
                                                 & __Vfunc_kind__119__f)
                                                 ? 4U
                                                 : 3U))
                                    : ((0U == (IData)(__Vfunc_kind__119__e))
                                        ? ((0U == __Vfunc_kind__119__f)
                                            ? 0U : 
                                           ((IData)(__Vfunc_kind__119__dn)
                                             ? 0U : 5U))
                                        : 1U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx[0U] 
        = __Vfunc_kind__119__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x[1U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[1U];
    __Vfunc_kind__119__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__119__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
        [1U];
    __Vfunc_kind__119__e = (0xffU & (__Vfunc_kind__119__x 
                                     >> 0x17U));
    __Vfunc_kind__119__f = (0x7fffffU & __Vfunc_kind__119__x);
    __Vfunc_kind__119__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__119__e))
                                    ? ((0U == __Vfunc_kind__119__f)
                                        ? 2U : ((0x400000U 
                                                 & __Vfunc_kind__119__f)
                                                 ? 4U
                                                 : 3U))
                                    : ((0U == (IData)(__Vfunc_kind__119__e))
                                        ? ((0U == __Vfunc_kind__119__f)
                                            ? 0U : 
                                           ((IData)(__Vfunc_kind__119__dn)
                                             ? 0U : 5U))
                                        : 1U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx[1U] 
        = __Vfunc_kind__119__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x[2U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[2U];
    __Vfunc_kind__119__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__119__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
        [2U];
    __Vfunc_kind__119__e = (0xffU & (__Vfunc_kind__119__x 
                                     >> 0x17U));
    __Vfunc_kind__119__f = (0x7fffffU & __Vfunc_kind__119__x);
    __Vfunc_kind__119__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__119__e))
                                    ? ((0U == __Vfunc_kind__119__f)
                                        ? 2U : ((0x400000U 
                                                 & __Vfunc_kind__119__f)
                                                 ? 4U
                                                 : 3U))
                                    : ((0U == (IData)(__Vfunc_kind__119__e))
                                        ? ((0U == __Vfunc_kind__119__f)
                                            ? 0U : 
                                           ((IData)(__Vfunc_kind__119__dn)
                                             ? 0U : 5U))
                                        : 1U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx[2U] 
        = __Vfunc_kind__119__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x[3U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x[3U];
    __Vfunc_kind__119__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__119__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x
        [3U];
    __Vfunc_kind__119__e = (0xffU & (__Vfunc_kind__119__x 
                                     >> 0x17U));
    __Vfunc_kind__119__f = (0x7fffffU & __Vfunc_kind__119__x);
    __Vfunc_kind__119__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__119__e))
                                    ? ((0U == __Vfunc_kind__119__f)
                                        ? 2U : ((0x400000U 
                                                 & __Vfunc_kind__119__f)
                                                 ? 4U
                                                 : 3U))
                                    : ((0U == (IData)(__Vfunc_kind__119__e))
                                        ? ((0U == __Vfunc_kind__119__f)
                                            ? 0U : 
                                           ((IData)(__Vfunc_kind__119__dn)
                                             ? 0U : 5U))
                                        : 1U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx[3U] 
        = __Vfunc_kind__119__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y[0U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y[0U];
    __Vfunc_kind__120__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__120__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
        [0U];
    __Vfunc_kind__120__e = (0xffU & (__Vfunc_kind__120__x 
                                     >> 0x17U));
    __Vfunc_kind__120__f = (0x7fffffU & __Vfunc_kind__120__x);
    vlSelf->__Vfunc_kind__120__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__120__e))
                                            ? ((0U 
                                                == __Vfunc_kind__120__f)
                                                ? 2U
                                                : (
                                                   (0x400000U 
                                                    & __Vfunc_kind__120__f)
                                                    ? 4U
                                                    : 3U))
                                            : ((0U 
                                                == (IData)(__Vfunc_kind__120__e))
                                                ? (
                                                   (0U 
                                                    == __Vfunc_kind__120__f)
                                                    ? 0U
                                                    : 
                                                   ((IData)(__Vfunc_kind__120__dn)
                                                     ? 0U
                                                     : 5U))
                                                : 1U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky[0U] 
        = vlSelf->__Vfunc_kind__120__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y[1U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y[1U];
    __Vfunc_kind__120__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__120__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
        [1U];
    __Vfunc_kind__120__e = (0xffU & (__Vfunc_kind__120__x 
                                     >> 0x17U));
    __Vfunc_kind__120__f = (0x7fffffU & __Vfunc_kind__120__x);
    vlSelf->__Vfunc_kind__120__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__120__e))
                                            ? ((0U 
                                                == __Vfunc_kind__120__f)
                                                ? 2U
                                                : (
                                                   (0x400000U 
                                                    & __Vfunc_kind__120__f)
                                                    ? 4U
                                                    : 3U))
                                            : ((0U 
                                                == (IData)(__Vfunc_kind__120__e))
                                                ? (
                                                   (0U 
                                                    == __Vfunc_kind__120__f)
                                                    ? 0U
                                                    : 
                                                   ((IData)(__Vfunc_kind__120__dn)
                                                     ? 0U
                                                     : 5U))
                                                : 1U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky[1U] 
        = vlSelf->__Vfunc_kind__120__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y[2U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y[2U];
    __Vfunc_kind__120__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__120__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
        [2U];
    __Vfunc_kind__120__e = (0xffU & (__Vfunc_kind__120__x 
                                     >> 0x17U));
    __Vfunc_kind__120__f = (0x7fffffU & __Vfunc_kind__120__x);
    vlSelf->__Vfunc_kind__120__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__120__e))
                                            ? ((0U 
                                                == __Vfunc_kind__120__f)
                                                ? 2U
                                                : (
                                                   (0x400000U 
                                                    & __Vfunc_kind__120__f)
                                                    ? 4U
                                                    : 3U))
                                            : ((0U 
                                                == (IData)(__Vfunc_kind__120__e))
                                                ? (
                                                   (0U 
                                                    == __Vfunc_kind__120__f)
                                                    ? 0U
                                                    : 
                                                   ((IData)(__Vfunc_kind__120__dn)
                                                     ? 0U
                                                     : 5U))
                                                : 1U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky[2U] 
        = vlSelf->__Vfunc_kind__120__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y[3U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y[3U];
    __Vfunc_kind__120__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__120__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y
        [3U];
    __Vfunc_kind__120__e = (0xffU & (__Vfunc_kind__120__x 
                                     >> 0x17U));
    __Vfunc_kind__120__f = (0x7fffffU & __Vfunc_kind__120__x);
    vlSelf->__Vfunc_kind__120__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__120__e))
                                            ? ((0U 
                                                == __Vfunc_kind__120__f)
                                                ? 2U
                                                : (
                                                   (0x400000U 
                                                    & __Vfunc_kind__120__f)
                                                    ? 4U
                                                    : 3U))
                                            : ((0U 
                                                == (IData)(__Vfunc_kind__120__e))
                                                ? (
                                                   (0U 
                                                    == __Vfunc_kind__120__f)
                                                    ? 0U
                                                    : 
                                                   ((IData)(__Vfunc_kind__120__dn)
                                                     ? 0U
                                                     : 5U))
                                                : 1U));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky[3U] 
        = vlSelf->__Vfunc_kind__120__Vfuncout;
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
    vlSelf->sh4_top__DOT__core__DOT__k0 = (((vlSelf->sh4_top__DOT__core__DOT__ib0[8U] 
                                             >> 1U) 
                                            & (vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                               >> 0x17U)) 
                                           & ((1U != (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt)) 
                                              & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v))));
    sh4_top__DOT__core__DOT__mulu__DOT__p64 = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__p64_r;
    sh4_top__DOT__core__DOT__mulu__DOT__sum = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sum_r;
    sh4_top__DOT__core__DOT__mulu__DOT__sum48[0U] = 
        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sum48_r[0U];
    sh4_top__DOT__core__DOT__mulu__DOT__sum48[1U] = 
        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sum48_r[1U];
    sh4_top__DOT__core__DOT__mulu__DOT__sum48[2U] = 
        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sum48_r[2U];
    sh4_top__DOT__core__DOT__mulu__DOT__w_ext = vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__w_ext_r;
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
        = vlSelf->sh4_top__DOT__core__DOT__mach;
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
        = vlSelf->sh4_top__DOT__core__DOT__macl;
    sh4_top__DOT__core__DOT__mulu__DOT__w_sum = (IData)(sh4_top__DOT__core__DOT__mulu__DOT__w_ext);
    if ((1U & (~ ((IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3) 
                  >> 3U)))) {
        if ((4U & (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3))) {
            if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3))) {
                if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3))) {
                    if (vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__s3) {
                        __Vtemp_9[0U] = 0xffffffffU;
                        __Vtemp_9[1U] = 0x7fffU;
                        __Vtemp_9[2U] = 0U;
                        if (VL_LTS_IWW(65, __Vtemp_9, sh4_top__DOT__core__DOT__mulu__DOT__sum48)) {
                            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
                                = (0x7fffU | (0xffff0000U 
                                              & vlSelf->sh4_top__DOT__core__DOT__mach));
                            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l = 0xffffffffU;
                        } else {
                            __Vtemp_10[0U] = 0U;
                            __Vtemp_10[1U] = 0xffff8000U;
                            __Vtemp_10[2U] = 1U;
                            if (VL_GTS_IWW(65, __Vtemp_10, sh4_top__DOT__core__DOT__mulu__DOT__sum48)) {
                                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
                                    = (0x8000U | (0xffff0000U 
                                                  & vlSelf->sh4_top__DOT__core__DOT__mach));
                                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l = 0U;
                            } else {
                                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
                                    = ((0xffff0000U 
                                        & vlSelf->sh4_top__DOT__core__DOT__mach) 
                                       | (0xffffU & 
                                          sh4_top__DOT__core__DOT__mulu__DOT__sum48[1U]));
                                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                                    = sh4_top__DOT__core__DOT__mulu__DOT__sum48[0U];
                            }
                        }
                    } else {
                        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
                            = (IData)((sh4_top__DOT__core__DOT__mulu__DOT__sum 
                                       >> 0x20U));
                        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                            = (IData)(sh4_top__DOT__core__DOT__mulu__DOT__sum);
                    }
                } else if (vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__s3) {
                    if (((1U & (IData)((sh4_top__DOT__core__DOT__mulu__DOT__w_ext 
                                        >> 0x20U))) 
                         != (1U & (IData)((sh4_top__DOT__core__DOT__mulu__DOT__w_ext 
                                           >> 0x1fU))))) {
                        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                            = ((1U & (IData)((sh4_top__DOT__core__DOT__mulu__DOT__w_ext 
                                              >> 0x20U)))
                                ? 0x80000000U : 0x7fffffffU);
                        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
                            = (1U | (0xfffffffeU & vlSelf->sh4_top__DOT__core__DOT__mach));
                    } else {
                        vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                            = sh4_top__DOT__core__DOT__mulu__DOT__w_sum;
                    }
                } else {
                    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
                        = (IData)((sh4_top__DOT__core__DOT__mulu__DOT__sum 
                                   >> 0x20U));
                    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                        = (IData)(sh4_top__DOT__core__DOT__mulu__DOT__sum);
                }
            } else {
                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h 
                    = (IData)((sh4_top__DOT__core__DOT__mulu__DOT__p64 
                               >> 0x20U));
                vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                    = (IData)(sh4_top__DOT__core__DOT__mulu__DOT__p64);
            }
        } else if ((2U & (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3))) {
            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                = (IData)(sh4_top__DOT__core__DOT__mulu__DOT__p64);
        } else if ((1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3))) {
            vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l 
                = (IData)(sh4_top__DOT__core__DOT__mulu__DOT__p64);
        }
    }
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
    vlSelf->sh4_top__DOT__grant_d = ((~ (IData)(vlSelf->sh4_top__DOT__rd_busy)) 
                                     & (2U == (IData)(vlSelf->sh4_top__DOT__dc__DOT__st)));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24_6a;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__guard 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__guard6a;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sticky 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sticky6a;
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__up 
        = (((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm6a)) 
            & (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__guard)) 
           & ((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sticky) 
              | sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__carry 
        = (1U & ((sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24 
                  + (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__up)) 
                 >> 0x18U));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mr 
        = (0xffffffU & (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24 
                        + (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__up)));
    if (sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__carry) {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6 
            = (0x3ffU & ((IData)(1U) + (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6a)));
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mr = 0x800000U;
    } else {
        sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6 
            = (0x3ffU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6a));
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6 = 0U;
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__res6 = 0U;
    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__zero6a) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__res6 = 0U;
    } else if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__res6 
            = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl6a) 
               << 0x1fU);
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6 
            = (3U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6));
    } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6)))) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__res6 
            = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm6a)
                ? (0x7f7fffffU | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl6a) 
                                  << 0x1fU)) : (0x7f800000U 
                                                | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl6a) 
                                                   << 0x1fU)));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6 
            = (4U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6 
            = (1U | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6));
    } else {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__res6 
            = (((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl6a) 
                << 0x1fU) | ((0x7f800000U & ((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6) 
                                             << 0x17U)) 
                             | (0x7fffffU & sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mr)));
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6 
            = ((0x3eU & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6)) 
               | ((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__guard) 
                  | (IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sticky)));
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1[0U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1
        [0U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1[1U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1
        [1U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1[2U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1
        [2U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1[3U] 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1
        [3U];
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1[0U] 
        = ((0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
            [0U]) | (0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                     [0U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1[1U] 
        = ((0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
            [1U]) | (0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                     [1U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1[2U] 
        = ((0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
            [2U]) | (0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                     [2U]));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1[3U] 
        = ((0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1
            [3U]) | (0U == vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1
                     [3U]));
    __Vfunc_rnd_pack__121__rm = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm10;
    __Vfunc_rnd_pack__121__sticky = (0U != (0x1fffffffU 
                                            & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mag10)));
    __Vfunc_rnd_pack__121__guard = (1U & (IData)((vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mag10 
                                                  >> 0x1dU)));
    __Vfunc_rnd_pack__121__m24 = (0xffffffU & (IData)(
                                                      (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mag10 
                                                       >> 0x1eU)));
    __Vfunc_rnd_pack__121__ex = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ex10;
    __Vfunc_rnd_pack__121__s = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s10;
    __Vfunc_rnd_pack__121__up = (((~ (IData)(__Vfunc_rnd_pack__121__rm)) 
                                  & (IData)(__Vfunc_rnd_pack__121__guard)) 
                                 & ((IData)(__Vfunc_rnd_pack__121__sticky) 
                                    | __Vfunc_rnd_pack__121__m24));
    __Vfunc_rnd_pack__121__carry = (1U & ((__Vfunc_rnd_pack__121__m24 
                                           + (IData)(__Vfunc_rnd_pack__121__up)) 
                                          >> 0x18U));
    __Vfunc_rnd_pack__121__mr = (0xffffffU & (__Vfunc_rnd_pack__121__m24 
                                              + (IData)(__Vfunc_rnd_pack__121__up)));
    if (__Vfunc_rnd_pack__121__carry) {
        __Vfunc_rnd_pack__121__e6 = (0x3ffU & ((IData)(1U) 
                                               + (IData)(__Vfunc_rnd_pack__121__ex)));
        __Vfunc_rnd_pack__121__mr = 0x800000U;
    } else {
        __Vfunc_rnd_pack__121__e6 = (0x3ffU & (IData)(__Vfunc_rnd_pack__121__ex));
    }
    __Vfunc_rnd_pack__121__fl = 0U;
    __Vfunc_rnd_pack__121__res = 0U;
    if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__121__e6)))) {
        __Vfunc_rnd_pack__121__res = ((IData)(__Vfunc_rnd_pack__121__s) 
                                      << 0x1fU);
        __Vfunc_rnd_pack__121__fl = (3U | (IData)(__Vfunc_rnd_pack__121__fl));
    } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__121__e6)))) {
        __Vfunc_rnd_pack__121__res = ((IData)(__Vfunc_rnd_pack__121__rm)
                                       ? (0x7f7fffffU 
                                          | ((IData)(__Vfunc_rnd_pack__121__s) 
                                             << 0x1fU))
                                       : (0x7f800000U 
                                          | ((IData)(__Vfunc_rnd_pack__121__s) 
                                             << 0x1fU)));
        __Vfunc_rnd_pack__121__fl = (4U | (IData)(__Vfunc_rnd_pack__121__fl));
        __Vfunc_rnd_pack__121__fl = (1U | (IData)(__Vfunc_rnd_pack__121__fl));
    } else {
        __Vfunc_rnd_pack__121__res = (((IData)(__Vfunc_rnd_pack__121__s) 
                                       << 0x1fU) | 
                                      ((0x7f800000U 
                                        & ((IData)(__Vfunc_rnd_pack__121__e6) 
                                           << 0x17U)) 
                                       | (0x7fffffU 
                                          & __Vfunc_rnd_pack__121__mr)));
        __Vfunc_rnd_pack__121__fl = ((0x3eU & (IData)(__Vfunc_rnd_pack__121__fl)) 
                                     | ((IData)(__Vfunc_rnd_pack__121__guard) 
                                        | (IData)(__Vfunc_rnd_pack__121__sticky)));
    }
    __Vfunc_rnd_pack__121__Vfuncout = (((QData)((IData)(__Vfunc_rnd_pack__121__fl)) 
                                        << 0x20U) | (QData)((IData)(__Vfunc_rnd_pack__121__res)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rp 
        = __Vfunc_rnd_pack__121__Vfuncout;
    __Vfunc_rnd_pack__118__rm = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rm3;
    __Vfunc_rnd_pack__118__sticky = (0U != (0x7fU & vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__sh3));
    __Vfunc_rnd_pack__118__guard = (1U & (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__sh3 
                                          >> 7U));
    __Vfunc_rnd_pack__118__m24 = (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__sh3 
                                  >> 8U);
    __Vfunc_rnd_pack__118__ex = (0x3ffU & ((IData)(0x9eU) 
                                           - (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lz3)));
    __Vfunc_rnd_pack__118__s = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fs3;
    __Vfunc_rnd_pack__118__up = (((~ (IData)(__Vfunc_rnd_pack__118__rm)) 
                                  & (IData)(__Vfunc_rnd_pack__118__guard)) 
                                 & ((IData)(__Vfunc_rnd_pack__118__sticky) 
                                    | __Vfunc_rnd_pack__118__m24));
    __Vfunc_rnd_pack__118__carry = (1U & ((__Vfunc_rnd_pack__118__m24 
                                           + (IData)(__Vfunc_rnd_pack__118__up)) 
                                          >> 0x18U));
    __Vfunc_rnd_pack__118__mr = (0xffffffU & (__Vfunc_rnd_pack__118__m24 
                                              + (IData)(__Vfunc_rnd_pack__118__up)));
    if (__Vfunc_rnd_pack__118__carry) {
        __Vfunc_rnd_pack__118__e6 = (0x3ffU & ((IData)(1U) 
                                               + (IData)(__Vfunc_rnd_pack__118__ex)));
        __Vfunc_rnd_pack__118__mr = 0x800000U;
    } else {
        __Vfunc_rnd_pack__118__e6 = (0x3ffU & (IData)(__Vfunc_rnd_pack__118__ex));
    }
    __Vfunc_rnd_pack__118__fl = 0U;
    __Vfunc_rnd_pack__118__res = 0U;
    if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__118__e6)))) {
        __Vfunc_rnd_pack__118__res = ((IData)(__Vfunc_rnd_pack__118__s) 
                                      << 0x1fU);
        __Vfunc_rnd_pack__118__fl = (3U | (IData)(__Vfunc_rnd_pack__118__fl));
    } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__118__e6)))) {
        __Vfunc_rnd_pack__118__res = ((IData)(__Vfunc_rnd_pack__118__rm)
                                       ? (0x7f7fffffU 
                                          | ((IData)(__Vfunc_rnd_pack__118__s) 
                                             << 0x1fU))
                                       : (0x7f800000U 
                                          | ((IData)(__Vfunc_rnd_pack__118__s) 
                                             << 0x1fU)));
        __Vfunc_rnd_pack__118__fl = (4U | (IData)(__Vfunc_rnd_pack__118__fl));
        __Vfunc_rnd_pack__118__fl = (1U | (IData)(__Vfunc_rnd_pack__118__fl));
    } else {
        __Vfunc_rnd_pack__118__res = (((IData)(__Vfunc_rnd_pack__118__s) 
                                       << 0x1fU) | 
                                      ((0x7f800000U 
                                        & ((IData)(__Vfunc_rnd_pack__118__e6) 
                                           << 0x17U)) 
                                       | (0x7fffffU 
                                          & __Vfunc_rnd_pack__118__mr)));
        __Vfunc_rnd_pack__118__fl = ((0x3eU & (IData)(__Vfunc_rnd_pack__118__fl)) 
                                     | ((IData)(__Vfunc_rnd_pack__118__guard) 
                                        | (IData)(__Vfunc_rnd_pack__118__sticky)));
    }
    __Vfunc_rnd_pack__118__Vfuncout = (((QData)((IData)(__Vfunc_rnd_pack__118__fl)) 
                                        << 0x20U) | (QData)((IData)(__Vfunc_rnd_pack__118__res)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rp_f 
        = __Vfunc_rnd_pack__118__Vfuncout;
    if (vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_zero3) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rp_f = 0ULL;
    }
    __Vfunc_kind__115__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__115__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a;
    __Vfunc_kind__115__e = (0xffU & (__Vfunc_kind__115__x 
                                     >> 0x17U));
    __Vfunc_kind__115__f = (0x7fffffU & __Vfunc_kind__115__x);
    __Vfunc_kind__115__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__115__e))
                                    ? ((0U == __Vfunc_kind__115__f)
                                        ? 2U : ((0x400000U 
                                                 & __Vfunc_kind__115__f)
                                                 ? 4U
                                                 : 3U))
                                    : ((0U == (IData)(__Vfunc_kind__115__e))
                                        ? ((0U == __Vfunc_kind__115__f)
                                            ? 0U : 
                                           ((IData)(__Vfunc_kind__115__dn)
                                             ? 0U : 5U))
                                        : 1U));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ka 
        = __Vfunc_kind__115__Vfuncout;
    __Vfunc_kind__116__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_kind__116__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_b;
    __Vfunc_kind__116__e = (0xffU & (__Vfunc_kind__116__x 
                                     >> 0x17U));
    __Vfunc_kind__116__f = (0x7fffffU & __Vfunc_kind__116__x);
    __Vfunc_kind__116__Vfuncout = ((0xffU == (IData)(__Vfunc_kind__116__e))
                                    ? ((0U == __Vfunc_kind__116__f)
                                        ? 2U : ((0x400000U 
                                                 & __Vfunc_kind__116__f)
                                                 ? 4U
                                                 : 3U))
                                    : ((0U == (IData)(__Vfunc_kind__116__e))
                                        ? ((0U == __Vfunc_kind__116__f)
                                            ? 0U : 
                                           ((IData)(__Vfunc_kind__116__dn)
                                             ? 0U : 5U))
                                        : 1U));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__kb 
        = __Vfunc_kind__116__Vfuncout;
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
    vlSelf->sh4_top__DOT__core__DOT__iaerr_seq = ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_md)) 
                                                  & (vlSelf->sh4_top__DOT__core__DOT__fa 
                                                     >> 0x1cU));
    vlSelf->sh4_top__DOT__ic__DOT__hit = ((vlSelf->sh4_top__DOT__ic__DOT__tag_q 
                                           >> 0x10U) 
                                          & ((0xffffU 
                                              & vlSelf->sh4_top__DOT__ic__DOT__tag_q) 
                                             == (0xffffU 
                                                 & (vlSelf->sh4_top__DOT__ic__DOT__a_addr 
                                                    >> 0xdU))));
    vlSelf->sh4_top__DOT__core__DOT____VdfgTmp_h9987c21c__0 
        = ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__f_halt)) 
           & (0x10U >= (0x3fU & ((IData)(4U) + ((IData)(vlSelf->sh4_top__DOT__core__DOT__qc) 
                                                + ((IData)(vlSelf->sh4_top__DOT__core__DOT__f_infl) 
                                                   << 2U))))));
    vlSelf->sh4_top__DOT__core__DOT__sr_val = (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_md) 
                                                << 0x1eU) 
                                               | (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_rb) 
                                                   << 0x1dU) 
                                                  | (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_bl) 
                                                      << 0x1cU) 
                                                     | (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_fd) 
                                                         << 0xfU) 
                                                        | (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_m) 
                                                            << 9U) 
                                                           | (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_q) 
                                                               << 8U) 
                                                              | (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_imask) 
                                                                  << 4U) 
                                                                 | (((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_s) 
                                                                     << 1U) 
                                                                    | (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_t)))))))));
    __Vfunc_rnd_pack__117__rm = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rm_r;
    __Vfunc_rnd_pack__117__sticky = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sticky;
    __Vfunc_rnd_pack__117__guard = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__guard;
    __Vfunc_rnd_pack__117__m24 = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__m24;
    __Vfunc_rnd_pack__117__ex = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_f;
    __Vfunc_rnd_pack__117__s = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__s_q;
    __Vfunc_rnd_pack__117__up = (((~ (IData)(__Vfunc_rnd_pack__117__rm)) 
                                  & (IData)(__Vfunc_rnd_pack__117__guard)) 
                                 & ((IData)(__Vfunc_rnd_pack__117__sticky) 
                                    | __Vfunc_rnd_pack__117__m24));
    __Vfunc_rnd_pack__117__carry = (1U & ((__Vfunc_rnd_pack__117__m24 
                                           + (IData)(__Vfunc_rnd_pack__117__up)) 
                                          >> 0x18U));
    __Vfunc_rnd_pack__117__mr = (0xffffffU & (__Vfunc_rnd_pack__117__m24 
                                              + (IData)(__Vfunc_rnd_pack__117__up)));
    if (__Vfunc_rnd_pack__117__carry) {
        __Vfunc_rnd_pack__117__e6 = (0x3ffU & ((IData)(1U) 
                                               + (IData)(__Vfunc_rnd_pack__117__ex)));
        __Vfunc_rnd_pack__117__mr = 0x800000U;
    } else {
        __Vfunc_rnd_pack__117__e6 = (0x3ffU & (IData)(__Vfunc_rnd_pack__117__ex));
    }
    __Vfunc_rnd_pack__117__fl = 0U;
    __Vfunc_rnd_pack__117__res = 0U;
    if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__117__e6)))) {
        __Vfunc_rnd_pack__117__res = ((IData)(__Vfunc_rnd_pack__117__s) 
                                      << 0x1fU);
        __Vfunc_rnd_pack__117__fl = (3U | (IData)(__Vfunc_rnd_pack__117__fl));
    } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(__Vfunc_rnd_pack__117__e6)))) {
        __Vfunc_rnd_pack__117__res = ((IData)(__Vfunc_rnd_pack__117__rm)
                                       ? (0x7f7fffffU 
                                          | ((IData)(__Vfunc_rnd_pack__117__s) 
                                             << 0x1fU))
                                       : (0x7f800000U 
                                          | ((IData)(__Vfunc_rnd_pack__117__s) 
                                             << 0x1fU)));
        __Vfunc_rnd_pack__117__fl = (4U | (IData)(__Vfunc_rnd_pack__117__fl));
        __Vfunc_rnd_pack__117__fl = (1U | (IData)(__Vfunc_rnd_pack__117__fl));
    } else {
        __Vfunc_rnd_pack__117__res = (((IData)(__Vfunc_rnd_pack__117__s) 
                                       << 0x1fU) | 
                                      ((0x7f800000U 
                                        & ((IData)(__Vfunc_rnd_pack__117__e6) 
                                           << 0x17U)) 
                                       | (0x7fffffU 
                                          & __Vfunc_rnd_pack__117__mr)));
        __Vfunc_rnd_pack__117__fl = ((0x3eU & (IData)(__Vfunc_rnd_pack__117__fl)) 
                                     | ((IData)(__Vfunc_rnd_pack__117__guard) 
                                        | (IData)(__Vfunc_rnd_pack__117__sticky)));
    }
    __Vfunc_rnd_pack__117__Vfuncout = (((QData)((IData)(__Vfunc_rnd_pack__117__fl)) 
                                        << 0x20U) | (QData)((IData)(__Vfunc_rnd_pack__117__res)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rp 
        = __Vfunc_rnd_pack__117__Vfuncout;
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
    vlSelf->sh4_top__DOT__ic__DOT__a_cacheable = ((vlSelf->sh4_top__DOT__dc__DOT__ccr 
                                                   >> 8U) 
                                                  & ((5U 
                                                      != 
                                                      (vlSelf->sh4_top__DOT__ic__DOT__a_addr 
                                                       >> 0x1dU)) 
                                                     & (7U 
                                                        != 
                                                        (vlSelf->sh4_top__DOT__ic__DOT__a_addr 
                                                         >> 0x1dU))));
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
    __Vfunc_fp_ri__44__fvn = (3U & (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                    >> 4U));
    __Vfunc_fp_ri__44__fm = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                      >> 6U));
    __Vfunc_fp_ri__44__fn = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                      >> 0xbU));
    __Vfunc_fp_ri__44__is_vec = (1U & (vlSelf->sh4_top__DOT__core__DOT__ib0[6U] 
                                       >> 0xcU));
    __Vfunc_fp_ri__44__is_dbl = (1U & (vlSelf->sh4_top__DOT__core__DOT__ib0[6U] 
                                       >> 0xbU));
    __Vfunc_fp_ri__44__is_st = (1U & (vlSelf->sh4_top__DOT__core__DOT__ib0[6U] 
                                      >> 0xaU));
    __Vfunc_fp_ri__44__r0 = __Vfunc_fp_ri__44__fn;
    __Vfunc_fp_ri__44__r1 = __Vfunc_fp_ri__44__fm;
    __Vfunc_fp_ri__44__r2 = 0U;
    __Vfunc_fp_ri__44__r3 = 0U;
    if (__Vfunc_fp_ri__44__is_st) {
        __Vfunc_fp_ri__44__r0 = __Vfunc_fp_ri__44__fm;
    }
    if (__Vfunc_fp_ri__44__is_dbl) {
        __Vfunc_fp_ri__44__r0 = (0x1eU & (IData)(__Vfunc_fp_ri__44__fn));
        __Vfunc_fp_ri__44__r2 = (0x1eU & (IData)(__Vfunc_fp_ri__44__fm));
        __Vfunc_fp_ri__44__r1 = (1U | (0x1eU & (IData)(__Vfunc_fp_ri__44__fn)));
        __Vfunc_fp_ri__44__r3 = (1U | (0x1eU & (IData)(__Vfunc_fp_ri__44__fm)));
    }
    if (__Vfunc_fp_ri__44__is_vec) {
        __Vfunc_fp_ri__44__r0 = ((IData)(__Vfunc_fp_ri__44__fvn) 
                                 << 2U);
        __Vfunc_fp_ri__44__r1 = (1U | ((IData)(__Vfunc_fp_ri__44__fvn) 
                                       << 2U));
        __Vfunc_fp_ri__44__r2 = (2U | ((IData)(__Vfunc_fp_ri__44__fvn) 
                                       << 2U));
        __Vfunc_fp_ri__44__r3 = (3U | ((IData)(__Vfunc_fp_ri__44__fvn) 
                                       << 2U));
    }
    __Vfunc_fp_ri__44__Vfuncout = (((IData)(__Vfunc_fp_ri__44__r3) 
                                    << 0xfU) | (((IData)(__Vfunc_fp_ri__44__r2) 
                                                 << 0xaU) 
                                                | (((IData)(__Vfunc_fp_ri__44__r1) 
                                                    << 5U) 
                                                   | (IData)(__Vfunc_fp_ri__44__r0))));
    vlSelf->sh4_top__DOT__core__DOT____Vcellinp__g_fpu__DOT__fpu__i_ri 
        = __Vfunc_fp_ri__44__Vfuncout;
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
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__dn 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__x 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pa;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__e 
        = (0xffU & (__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__x 
                    >> 0x17U));
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__f 
        = (0x7fffffU & __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__x);
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__Vfuncout 
        = ((0xffU == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__e))
            ? ((0U == __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__f)
                ? 2U : ((0x400000U & __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__f)
                         ? 4U : 3U)) : ((0U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__e))
                                         ? ((0U == __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__f)
                                             ? 0U : 
                                            ((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__dn)
                                              ? 0U : 5U))
                                         : 1U));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ka 
        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__112__Vfuncout;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__dn 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__x 
        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pb;
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__e 
        = (0xffU & (__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__x 
                    >> 0x17U));
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__f 
        = (0x7fffffU & __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__x);
    __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__Vfuncout 
        = ((0xffU == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__e))
            ? ((0U == __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__f)
                ? 2U : ((0x400000U & __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__f)
                         ? 4U : 3U)) : ((0U == (IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__e))
                                         ? ((0U == __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__f)
                                             ? 0U : 
                                            ((IData)(__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__dn)
                                              ? 0U : 5U))
                                         : 1U));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kb 
        = __Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__113__Vfuncout;
    if ((5U == (IData)(vlSelf->sh4_top__DOT__ic__DOT__st))) {
        vlSelf->sh4_top__DOT__ic__DOT__tag_wd = 0U;
        vlSelf->sh4_top__DOT__ic__DOT__tag_wa = vlSelf->sh4_top__DOT__ic__DOT__inv_cnt;
    }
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
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kc 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__has_c)
            ? ([&]() {
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__dn 
                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__x 
                    = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cc;
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__e 
                    = (0xffU & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__x 
                                >> 0x17U));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__f 
                    = (0x7fffffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__x);
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__Vfuncout 
                    = ((0xffU == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__e))
                        ? ((0U == vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__f)
                            ? 2U : ((0x400000U & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__f)
                                     ? 4U : 3U)) : 
                       ((0U == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__e))
                         ? ((0U == vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__f)
                             ? 0U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__dn)
                                      ? 0U : 5U)) : 1U));
            }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__Vfuncout))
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
    sh4_top__DOT____VdfgTmp_h54e68e0f__0 = ((IData)(vlSelf->rd_valid) 
                                            & (IData)(vlSelf->sh4_top__DOT__rd_busy));
    vlSelf->sh4_top__DOT__dc__DOT__conflict = ((IData)(vlSelf->sh4_top__DOT__dc__DOT__lst_v) 
                                               & ((IData)(vlSelf->sh4_top__DOT__dc__DOT__lst_line)
                                                   ? 
                                                  ((0xffffffU 
                                                    & (vlSelf->sh4_top__DOT__dc__DOT__lst_a 
                                                       >> 5U)) 
                                                   == 
                                                   (0xffffffU 
                                                    & (vlSelf->sh4_top__DOT__dc__DOT__ea_q 
                                                       >> 5U)))
                                                   : 
                                                  ((0x7ffffffU 
                                                    & (vlSelf->sh4_top__DOT__dc__DOT__lst_a 
                                                       >> 2U)) 
                                                   == 
                                                   (0x7ffffffU 
                                                    & (vlSelf->sh4_top__DOT__dc__DOT__ea_q 
                                                       >> 2U)))));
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
    sh4_top__DOT__core__DOT__ex_w0 = (((~ (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                           >> 0x1bU)) 
                                       & (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                          >> 0xdU)) 
                                      & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         >> 0x16U));
    __Vfunc_adder_ctl__46__op = (0x3fU & ((vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                           << 1U) | 
                                          (vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                           >> 0x1fU)));
    __Vfunc_adder_ctl__46__Vfuncout = ((0x20U & (IData)(__Vfunc_adder_ctl__46__op))
                                        ? 0U : ((0x10U 
                                                 & (IData)(__Vfunc_adder_ctl__46__op))
                                                 ? 
                                                ((8U 
                                                  & (IData)(__Vfunc_adder_ctl__46__op))
                                                  ? 
                                                 ((4U 
                                                   & (IData)(__Vfunc_adder_ctl__46__op))
                                                   ? 0U
                                                   : 
                                                  ((2U 
                                                    & (IData)(__Vfunc_adder_ctl__46__op))
                                                    ? 0U
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_adder_ctl__46__op))
                                                     ? 0U
                                                     : 8U)))
                                                  : 
                                                 ((4U 
                                                   & (IData)(__Vfunc_adder_ctl__46__op))
                                                   ? 
                                                  ((2U 
                                                    & (IData)(__Vfunc_adder_ctl__46__op))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_adder_ctl__46__op))
                                                     ? 4U
                                                     : 0U)
                                                    : 0U)
                                                   : 0U))
                                                 : 
                                                ((8U 
                                                  & (IData)(__Vfunc_adder_ctl__46__op))
                                                  ? 
                                                 ((4U 
                                                   & (IData)(__Vfunc_adder_ctl__46__op))
                                                   ? 0U
                                                   : 
                                                  ((2U 
                                                    & (IData)(__Vfunc_adder_ctl__46__op))
                                                    ? 0U
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_adder_ctl__46__op))
                                                     ? 0U
                                                     : 0x33U)))
                                                  : 
                                                 ((4U 
                                                   & (IData)(__Vfunc_adder_ctl__46__op))
                                                   ? 
                                                  ((2U 
                                                    & (IData)(__Vfunc_adder_ctl__46__op))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_adder_ctl__46__op))
                                                     ? 0x31U
                                                     : 0x21U)
                                                    : 
                                                   ((1U 
                                                     & (IData)(__Vfunc_adder_ctl__46__op))
                                                     ? 0x23U
                                                     : 0x21U))
                                                   : 
                                                  ((2U 
                                                    & (IData)(__Vfunc_adder_ctl__46__op))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_adder_ctl__46__op))
                                                     ? 0U
                                                     : 2U)
                                                    : 0U)))));
    vlSelf->sh4_top__DOT__core__DOT____VdfgExtracted_h778379f7__0 
        = __Vfunc_adder_ctl__46__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT____VdfgExtracted_h7b9ce107__0 
        = ((((5U == (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                              >> 0x10U))) | (6U == 
                                             (0x1fU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                                 >> 0x10U)))) 
            << 7U) | ((0x40U & (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                >> 0x10U)) | (((IData)(
                                                       (0U 
                                                        != 
                                                        (0x200002U 
                                                         & vlSelf->sh4_top__DOT__core__DOT__ib0[1U]))) 
                                               << 5U) 
                                              | ((0x10U 
                                                  & (vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                                     >> 3U)) 
                                                 | ((8U 
                                                     & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                        >> 0x17U)) 
                                                    | (((0U 
                                                         != 
                                                         (0xfU 
                                                          & (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                             >> 5U))) 
                                                        << 2U) 
                                                       | (((IData)(
                                                                   (0x540U 
                                                                    == 
                                                                    (0x5e0U 
                                                                     & vlSelf->sh4_top__DOT__core__DOT__ib0[5U]))) 
                                                           << 1U) 
                                                          | ([&]() {
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[0U] 
                                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                                << 1U) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                  >> 0x1fU));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[1U] 
                                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                << 1U) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                                  >> 0x1fU));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[2U] 
                                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                                << 1U) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                                  >> 0x1fU));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[3U] 
                                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                                << 1U) 
                                               | (vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                                  >> 0x1fU));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[4U] 
                                            = (0xffffffU 
                                               & ((vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                                   << 1U) 
                                                  | (vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                                     >> 0x1fU)));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__Vfuncout 
                                            = (1U & 
                                               (((IData)(
                                                         ((0U 
                                                           != 
                                                           (0x16U 
                                                            & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[1U])) 
                                                          | ((0x800U 
                                                              == 
                                                              (0xf800U 
                                                               & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[1U])) 
                                                             | (0xa80U 
                                                                == 
                                                                (0xbc0U 
                                                                 & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[4U]))))) 
                                                 | (IData)(
                                                           (0xb800U 
                                                            == 
                                                            (0xf800U 
                                                             & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[1U])))) 
                                                | ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[0U] 
                                                    >> 0x17U) 
                                                   & ((0x16U 
                                                       == 
                                                       (0x1fU 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[0U] 
                                                           >> 0x11U))) 
                                                      | (0x17U 
                                                         == 
                                                         (0x1fU 
                                                          & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u[0U] 
                                                             >> 0x11U)))))));
                                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__Vfuncout)))))))));
    vlSelf->sh4_top__DOT__core__DOT__bva = ((1U & (vlSelf->sh4_top__DOT__core__DOT__rf__DOT__lvt 
                                                   >> 
                                                   (0x1fU 
                                                    & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 0x1aU))))
                                             ? vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1
                                            [(0x1fU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                 >> 0x1aU))]
                                             : vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0
                                            [(0x1fU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                 >> 0x1aU))]);
    if (((IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                  >> 0x26U)) & ((0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                                                  >> 0x20U))) 
                                == (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                             >> 0x1aU))))) {
        vlSelf->sh4_top__DOT__core__DOT__bva = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p0);
    }
    if (((IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                  >> 0x26U)) & ((0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                                                  >> 0x20U))) 
                                == (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                             >> 0x1aU))))) {
        vlSelf->sh4_top__DOT__core__DOT__bva = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p1);
    }
    vlSelf->sh4_top__DOT__core__DOT__bvb = ((1U & (vlSelf->sh4_top__DOT__core__DOT__rf__DOT__lvt 
                                                   >> 
                                                   (0x1fU 
                                                    & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 0x15U))))
                                             ? vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1
                                            [(0x1fU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                 >> 0x15U))]
                                             : vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0
                                            [(0x1fU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                 >> 0x15U))]);
    if (((IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                  >> 0x26U)) & ((0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                                                  >> 0x20U))) 
                                == (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                             >> 0x15U))))) {
        vlSelf->sh4_top__DOT__core__DOT__bvb = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p0);
    }
    if (((IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                  >> 0x26U)) & ((0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                                                  >> 0x20U))) 
                                == (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                             >> 0x15U))))) {
        vlSelf->sh4_top__DOT__core__DOT__bvb = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p1);
    }
    vlSelf->sh4_top__DOT__core__DOT__bvr = ((1U & (vlSelf->sh4_top__DOT__core__DOT__rf__DOT__lvt 
                                                   >> 
                                                   (0x1fU 
                                                    & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                       >> 0x10U))))
                                             ? vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1
                                            [(0x1fU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                 >> 0x10U))]
                                             : vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0
                                            [(0x1fU 
                                              & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                 >> 0x10U))]);
    if (((IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                  >> 0x26U)) & ((0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p0 
                                                  >> 0x20U))) 
                                == (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                             >> 0x10U))))) {
        vlSelf->sh4_top__DOT__core__DOT__bvr = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p0);
    }
    if (((IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                  >> 0x26U)) & ((0x1fU & (IData)((vlSelf->sh4_top__DOT__core__DOT__w_p1 
                                                  >> 0x20U))) 
                                == (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                             >> 0x10U))))) {
        vlSelf->sh4_top__DOT__core__DOT__bvr = (IData)(vlSelf->sh4_top__DOT__core__DOT__w_p1);
    }
    sh4_top__DOT__core__DOT__ev = (((~ (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                        >> 0x1bU)) 
                                    & (vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                       >> 0x16U)) & 
                                   (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__e_kill)));
    vlSelf->sh4_top__DOT__dc__DOT____VdfgTmp_h3a196246__0 
        = ((IData)(vlSelf->sh4_top__DOT__dc__DOT__ub_v) 
           & (vlSelf->sh4_top__DOT__dc__DOT__ub_a[0U] 
              == (0x7ffffffU & (vlSelf->sh4_top__DOT__dc__DOT__ea_q 
                                >> 2U))));
    vlSelf->sh4_top__DOT__dc__DOT__tag_hit = (((IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_q) 
                                               >> 0xfU) 
                                              & ((0x7fffU 
                                                  & (IData)(vlSelf->sh4_top__DOT__dc__DOT__tag_q)) 
                                                 == 
                                                 (0x7fffU 
                                                  & (vlSelf->sh4_top__DOT__dc__DOT__ea_q 
                                                     >> 0xeU))));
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
    vlSelf->sh4_top__DOT__core__DOT__fpu_ser = (1U 
                                                & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn)) 
                                                   | (0U 
                                                      != (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__enable))));
    vlSelf->sh4_top__DOT__core__DOT__fpu_busy = ((0U 
                                                  != (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st)) 
                                                 | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ldpend) 
                                                    | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0) 
                                                       | ((IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__go_r) 
                                                          | (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1)))));
    sh4_top__DOT__core__DOT__srw_e = ((vlSelf->sh4_top__DOT__core__DOT__e[3U] 
                                       >> 0xaU) & (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                                   >> 0x16U));
    sh4_top__DOT__core__DOT__srw_m = (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                      & (vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                                         >> 0xbU));
    sh4_top__DOT__core__DOT____VdfgTmp_hceb10569__0 
        = (1U & ((~ (vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                     >> 0x1eU)) & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v))));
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
    vlSelf->sh4_top__DOT__core__DOT__bk = ((IData)(vlSelf->sh4_top__DOT__core__DOT__sr_md) 
                                           & (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_rb));
    vlSelf->sh4_top__DOT__core__DOT____VdfgTmp_h5e00f49d__0 
        = (1U & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_md)) 
                 & (vlSelf->sh4_top__DOT__core__DOT__ib0[6U] 
                    >> 0xeU)));
    vlSelf->sh4_top__DOT__core__DOT__take = ((vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                              >> 0x1eU) 
                                             & (vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                                                >> 0xbU));
    sh4_top__DOT__core__DOT____VdfgTmp_h4e955a78__0 
        = ((IData)(vlSelf->sh4_top__DOT__core__DOT__rr_e_v) 
           | (IData)(vlSelf->sh4_top__DOT__core__DOT__rr_i_v));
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
    vlSelf->irq_ack = ((1U == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt)) 
                       & (1U == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_kind)));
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
    vlSelf->sh4_top__DOT__dc__DOT__take = ((IData)(vlSelf->sh4_top__DOT__dc__DOT__c_v) 
                                           & (IData)(vlSelf->sh4_top__DOT__dc__DOT__load_o));
    sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__eff_fl 
        = ((9U == (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st))
            ? (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__facc)
            : (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_fl));
    __Vfunc_s2d__59__x = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res;
    __Vfunc_s2d__59__e = (0xffU & (__Vfunc_s2d__59__x 
                                   >> 0x17U));
    __Vfunc_s2d__59__f = (0x7fffffU & __Vfunc_s2d__59__x);
    if ((0xffU == (IData)(__Vfunc_s2d__59__e))) {
        vlSelf->__Vfunc_s2d__59__Vfuncout = (0x7ff0000000000000ULL 
                                             | (((QData)((IData)(
                                                                 (__Vfunc_s2d__59__x 
                                                                  >> 0x1fU))) 
                                                 << 0x3fU) 
                                                | ((QData)((IData)(__Vfunc_s2d__59__f)) 
                                                   << 0x1dU)));
    } else if ((0U == (IData)(__Vfunc_s2d__59__e))) {
        vlSelf->__Vfunc_s2d__59__Vfuncout = ((QData)((IData)(
                                                             (__Vfunc_s2d__59__x 
                                                              >> 0x1fU))) 
                                             << 0x3fU);
    } else {
        vlSelf->__Vfunc_s2d__59__ed = (0x7ffU & ((IData)(0x380U) 
                                                 + (IData)(__Vfunc_s2d__59__e)));
        vlSelf->__Vfunc_s2d__59__Vfuncout = (((QData)((IData)(
                                                              (__Vfunc_s2d__59__x 
                                                               >> 0x1fU))) 
                                              << 0x3fU) 
                                             | (((QData)((IData)(vlSelf->__Vfunc_s2d__59__ed)) 
                                                 << 0x34U) 
                                                | ((QData)((IData)(__Vfunc_s2d__59__f)) 
                                                   << 0x1dU)));
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide 
        = vlSelf->__Vfunc_s2d__59__Vfuncout;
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
    vlSelf->sh4_top__DOT__core__DOT__pz_seq = ((IData)(vlSelf->sh4_top__DOT__core__DOT____VdfgTmp_h9987c21c__0) 
                                               & ((IData)(vlSelf->sh4_top__DOT__core__DOT__iaerr_seq) 
                                                  & (0U 
                                                     == (IData)(vlSelf->sh4_top__DOT__core__DOT__f_infl))));
    vlSelf->sh4_top__DOT__if_rdata = vlSelf->sh4_top__DOT__ic__DOT__data_q;
    vlSelf->sh4_top__DOT__if_rvalid = 0U;
    if (((((0U == (IData)(vlSelf->sh4_top__DOT__ic__DOT__st)) 
           & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_v)) 
          & (IData)(vlSelf->sh4_top__DOT__ic__DOT__a_cacheable)) 
         & (IData)(vlSelf->sh4_top__DOT__ic__DOT__hit))) {
        vlSelf->sh4_top__DOT__if_rvalid = 1U;
    }
    if ((4U == (IData)(vlSelf->sh4_top__DOT__ic__DOT__st))) {
        vlSelf->sh4_top__DOT__if_rdata = ((IData)(vlSelf->sh4_top__DOT__ic__DOT__a_cacheable)
                                           ? vlSelf->sh4_top__DOT__ic__DOT__data_q
                                           : vlSelf->sh4_top__DOT__ic__DOT__ubuf);
        vlSelf->sh4_top__DOT__if_rvalid = 1U;
    }
    vlSelf->sh4_top__DOT__core__DOT__tgt_fault = ((1U 
                                                   != (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt)) 
                                                  & (vlSelf->sh4_top__DOT__core__DOT__tgt_f 
                                                     | ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_md)) 
                                                        & (vlSelf->sh4_top__DOT__core__DOT__tgt_f 
                                                           >> 0x1fU))));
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
    vlSelf->sh4_top__DOT__i_rd_valid = ((IData)(sh4_top__DOT____VdfgTmp_h54e68e0f__0) 
                                        & (IData)(vlSelf->sh4_top__DOT__rd_own_i));
    vlSelf->sh4_top__DOT__d_rd_valid = ((~ (IData)(vlSelf->sh4_top__DOT__rd_own_i)) 
                                        & (IData)(sh4_top__DOT____VdfgTmp_h54e68e0f__0));
    __Vfunc_d2s__55__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_d2s__55__rm = (1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rm));
    __Vfunc_d2s__55__d = sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn_v;
    __Vfunc_d2s__55__s = (1U & (IData)((__Vfunc_d2s__55__d 
                                        >> 0x3fU)));
    __Vfunc_d2s__55__e = (0x7ffU & (IData)((__Vfunc_d2s__55__d 
                                            >> 0x34U)));
    __Vfunc_d2s__55__f = (0xfffffffffffffULL & __Vfunc_d2s__55__d);
    __Vfunc_d2s__55__fl = 0U;
    __Vfunc_d2s__55__r = 0U;
    if ((0x7ffU == (IData)(__Vfunc_d2s__55__e))) {
        if ((0ULL == __Vfunc_d2s__55__f)) {
            __Vfunc_d2s__55__r = (0x7f800000U | ((IData)(__Vfunc_d2s__55__s) 
                                                 << 0x1fU));
        } else {
            __Vfunc_d2s__55__r = (0x7f800000U | (((IData)(__Vfunc_d2s__55__s) 
                                                  << 0x1fU) 
                                                 | (0x7fffffU 
                                                    & (IData)(
                                                              (__Vfunc_d2s__55__f 
                                                               >> 0x1dU)))));
            if ((0U == (0x7fffffU & (IData)((__Vfunc_d2s__55__f 
                                             >> 0x1dU))))) {
                __Vfunc_d2s__55__r = (1U | __Vfunc_d2s__55__r);
            }
        }
    } else if ((0U == (IData)(__Vfunc_d2s__55__e))) {
        __Vfunc_d2s__55__r = ((IData)(__Vfunc_d2s__55__s) 
                              << 0x1fU);
        if (((0ULL != __Vfunc_d2s__55__f) & (~ (IData)(__Vfunc_d2s__55__dn)))) {
            __Vfunc_d2s__55__fl = (0x20U | (IData)(__Vfunc_d2s__55__fl));
        }
    } else {
        vlSelf->__Vfunc_d2s__55__ex = (0x1fffU & ((IData)(__Vfunc_d2s__55__e) 
                                                  - (IData)(0x380U)));
        if (VL_LTES_III(13, 0xffU, (IData)(vlSelf->__Vfunc_d2s__55__ex))) {
            __Vfunc_d2s__55__r = ((IData)(__Vfunc_d2s__55__rm)
                                   ? (0x7f7fffffU | 
                                      ((IData)(__Vfunc_d2s__55__s) 
                                       << 0x1fU)) : 
                                  (0x7f800000U | ((IData)(__Vfunc_d2s__55__s) 
                                                  << 0x1fU)));
            __Vfunc_d2s__55__fl = (4U | (IData)(__Vfunc_d2s__55__fl));
            __Vfunc_d2s__55__fl = (1U | (IData)(__Vfunc_d2s__55__fl));
        } else if (VL_GTES_III(13, 0U, (IData)(vlSelf->__Vfunc_d2s__55__ex))) {
            __Vfunc_d2s__55__r = ((IData)(__Vfunc_d2s__55__s) 
                                  << 0x1fU);
            __Vfunc_d2s__55__fl = (3U | (IData)(__Vfunc_d2s__55__fl));
        } else {
            vlSelf->__Vfunc_rnd_pack__56__rm = __Vfunc_d2s__55__rm;
            vlSelf->__Vfunc_rnd_pack__56__sticky = 
                (0U != (0xfffffffU & (IData)(__Vfunc_d2s__55__f)));
            vlSelf->__Vfunc_rnd_pack__56__guard = (1U 
                                                   & (IData)(
                                                             (__Vfunc_d2s__55__f 
                                                              >> 0x1cU)));
            vlSelf->__Vfunc_rnd_pack__56__m24 = (0x800000U 
                                                 | (0x7fffffU 
                                                    & (IData)(
                                                              (__Vfunc_d2s__55__f 
                                                               >> 0x1dU))));
            vlSelf->__Vfunc_rnd_pack__56__ex = (0x3ffU 
                                                & (IData)(vlSelf->__Vfunc_d2s__55__ex));
            vlSelf->__Vfunc_rnd_pack__56__s = __Vfunc_d2s__55__s;
            vlSelf->__Vfunc_rnd_pack__56__up = (((~ (IData)(vlSelf->__Vfunc_rnd_pack__56__rm)) 
                                                 & (IData)(vlSelf->__Vfunc_rnd_pack__56__guard)) 
                                                & ((IData)(vlSelf->__Vfunc_rnd_pack__56__sticky) 
                                                   | vlSelf->__Vfunc_rnd_pack__56__m24));
            vlSelf->__Vfunc_rnd_pack__56__carry = (1U 
                                                   & ((vlSelf->__Vfunc_rnd_pack__56__m24 
                                                       + (IData)(vlSelf->__Vfunc_rnd_pack__56__up)) 
                                                      >> 0x18U));
            vlSelf->__Vfunc_rnd_pack__56__mr = (0xffffffU 
                                                & (vlSelf->__Vfunc_rnd_pack__56__m24 
                                                   + (IData)(vlSelf->__Vfunc_rnd_pack__56__up)));
            if (vlSelf->__Vfunc_rnd_pack__56__carry) {
                vlSelf->__Vfunc_rnd_pack__56__e6 = 
                    (0x3ffU & ((IData)(1U) + (IData)(vlSelf->__Vfunc_rnd_pack__56__ex)));
                vlSelf->__Vfunc_rnd_pack__56__mr = 0x800000U;
            } else {
                vlSelf->__Vfunc_rnd_pack__56__e6 = 
                    (0x3ffU & (IData)(vlSelf->__Vfunc_rnd_pack__56__ex));
            }
            vlSelf->__Vfunc_rnd_pack__56__fl = 0U;
            vlSelf->__Vfunc_rnd_pack__56__res = 0U;
            if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(vlSelf->__Vfunc_rnd_pack__56__e6)))) {
                vlSelf->__Vfunc_rnd_pack__56__res = 
                    ((IData)(vlSelf->__Vfunc_rnd_pack__56__s) 
                     << 0x1fU);
                vlSelf->__Vfunc_rnd_pack__56__fl = 
                    (3U | (IData)(vlSelf->__Vfunc_rnd_pack__56__fl));
            } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(vlSelf->__Vfunc_rnd_pack__56__e6)))) {
                vlSelf->__Vfunc_rnd_pack__56__res = 
                    ((IData)(vlSelf->__Vfunc_rnd_pack__56__rm)
                      ? (0x7f7fffffU | ((IData)(vlSelf->__Vfunc_rnd_pack__56__s) 
                                        << 0x1fU)) : 
                     (0x7f800000U | ((IData)(vlSelf->__Vfunc_rnd_pack__56__s) 
                                     << 0x1fU)));
                vlSelf->__Vfunc_rnd_pack__56__fl = 
                    (4U | (IData)(vlSelf->__Vfunc_rnd_pack__56__fl));
                vlSelf->__Vfunc_rnd_pack__56__fl = 
                    (1U | (IData)(vlSelf->__Vfunc_rnd_pack__56__fl));
            } else {
                vlSelf->__Vfunc_rnd_pack__56__res = 
                    (((IData)(vlSelf->__Vfunc_rnd_pack__56__s) 
                      << 0x1fU) | ((0x7f800000U & ((IData)(vlSelf->__Vfunc_rnd_pack__56__e6) 
                                                   << 0x17U)) 
                                   | (0x7fffffU & vlSelf->__Vfunc_rnd_pack__56__mr)));
                vlSelf->__Vfunc_rnd_pack__56__fl = 
                    ((0x3eU & (IData)(vlSelf->__Vfunc_rnd_pack__56__fl)) 
                     | ((IData)(vlSelf->__Vfunc_rnd_pack__56__guard) 
                        | (IData)(vlSelf->__Vfunc_rnd_pack__56__sticky)));
            }
            vlSelf->__Vfunc_rnd_pack__56__Vfuncout 
                = (((QData)((IData)(vlSelf->__Vfunc_rnd_pack__56__fl)) 
                    << 0x20U) | (QData)((IData)(vlSelf->__Vfunc_rnd_pack__56__res)));
            vlSelf->__Vfunc_d2s__55__rp = vlSelf->__Vfunc_rnd_pack__56__Vfuncout;
            __Vfunc_d2s__55__r = (IData)(vlSelf->__Vfunc_d2s__55__rp);
            __Vfunc_d2s__55__fl = (0x3fU & (IData)(
                                                   (vlSelf->__Vfunc_d2s__55__rp 
                                                    >> 0x20U)));
        }
    }
    __Vfunc_d2s__55__Vfuncout = (((QData)((IData)(__Vfunc_d2s__55__fl)) 
                                  << 0x20U) | (QData)((IData)(__Vfunc_d2s__55__r)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvn 
        = __Vfunc_d2s__55__Vfuncout;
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
    __Vfunc_d2s__57__dn = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn;
    __Vfunc_d2s__57__rm = (1U & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rm));
    __Vfunc_d2s__57__d = sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dm_v;
    __Vfunc_d2s__57__s = (1U & (IData)((__Vfunc_d2s__57__d 
                                        >> 0x3fU)));
    __Vfunc_d2s__57__e = (0x7ffU & (IData)((__Vfunc_d2s__57__d 
                                            >> 0x34U)));
    __Vfunc_d2s__57__f = (0xfffffffffffffULL & __Vfunc_d2s__57__d);
    __Vfunc_d2s__57__fl = 0U;
    __Vfunc_d2s__57__r = 0U;
    if ((0x7ffU == (IData)(__Vfunc_d2s__57__e))) {
        if ((0ULL == __Vfunc_d2s__57__f)) {
            __Vfunc_d2s__57__r = (0x7f800000U | ((IData)(__Vfunc_d2s__57__s) 
                                                 << 0x1fU));
        } else {
            __Vfunc_d2s__57__r = (0x7f800000U | (((IData)(__Vfunc_d2s__57__s) 
                                                  << 0x1fU) 
                                                 | (0x7fffffU 
                                                    & (IData)(
                                                              (__Vfunc_d2s__57__f 
                                                               >> 0x1dU)))));
            if ((0U == (0x7fffffU & (IData)((__Vfunc_d2s__57__f 
                                             >> 0x1dU))))) {
                __Vfunc_d2s__57__r = (1U | __Vfunc_d2s__57__r);
            }
        }
    } else if ((0U == (IData)(__Vfunc_d2s__57__e))) {
        __Vfunc_d2s__57__r = ((IData)(__Vfunc_d2s__57__s) 
                              << 0x1fU);
        if (((0ULL != __Vfunc_d2s__57__f) & (~ (IData)(__Vfunc_d2s__57__dn)))) {
            __Vfunc_d2s__57__fl = (0x20U | (IData)(__Vfunc_d2s__57__fl));
        }
    } else {
        vlSelf->__Vfunc_d2s__57__ex = (0x1fffU & ((IData)(__Vfunc_d2s__57__e) 
                                                  - (IData)(0x380U)));
        if (VL_LTES_III(13, 0xffU, (IData)(vlSelf->__Vfunc_d2s__57__ex))) {
            __Vfunc_d2s__57__r = ((IData)(__Vfunc_d2s__57__rm)
                                   ? (0x7f7fffffU | 
                                      ((IData)(__Vfunc_d2s__57__s) 
                                       << 0x1fU)) : 
                                  (0x7f800000U | ((IData)(__Vfunc_d2s__57__s) 
                                                  << 0x1fU)));
            __Vfunc_d2s__57__fl = (4U | (IData)(__Vfunc_d2s__57__fl));
            __Vfunc_d2s__57__fl = (1U | (IData)(__Vfunc_d2s__57__fl));
        } else if (VL_GTES_III(13, 0U, (IData)(vlSelf->__Vfunc_d2s__57__ex))) {
            __Vfunc_d2s__57__r = ((IData)(__Vfunc_d2s__57__s) 
                                  << 0x1fU);
            __Vfunc_d2s__57__fl = (3U | (IData)(__Vfunc_d2s__57__fl));
        } else {
            vlSelf->__Vfunc_rnd_pack__58__rm = __Vfunc_d2s__57__rm;
            vlSelf->__Vfunc_rnd_pack__58__sticky = 
                (0U != (0xfffffffU & (IData)(__Vfunc_d2s__57__f)));
            vlSelf->__Vfunc_rnd_pack__58__guard = (1U 
                                                   & (IData)(
                                                             (__Vfunc_d2s__57__f 
                                                              >> 0x1cU)));
            vlSelf->__Vfunc_rnd_pack__58__m24 = (0x800000U 
                                                 | (0x7fffffU 
                                                    & (IData)(
                                                              (__Vfunc_d2s__57__f 
                                                               >> 0x1dU))));
            vlSelf->__Vfunc_rnd_pack__58__ex = (0x3ffU 
                                                & (IData)(vlSelf->__Vfunc_d2s__57__ex));
            vlSelf->__Vfunc_rnd_pack__58__s = __Vfunc_d2s__57__s;
            vlSelf->__Vfunc_rnd_pack__58__up = (((~ (IData)(vlSelf->__Vfunc_rnd_pack__58__rm)) 
                                                 & (IData)(vlSelf->__Vfunc_rnd_pack__58__guard)) 
                                                & ((IData)(vlSelf->__Vfunc_rnd_pack__58__sticky) 
                                                   | vlSelf->__Vfunc_rnd_pack__58__m24));
            vlSelf->__Vfunc_rnd_pack__58__carry = (1U 
                                                   & ((vlSelf->__Vfunc_rnd_pack__58__m24 
                                                       + (IData)(vlSelf->__Vfunc_rnd_pack__58__up)) 
                                                      >> 0x18U));
            vlSelf->__Vfunc_rnd_pack__58__mr = (0xffffffU 
                                                & (vlSelf->__Vfunc_rnd_pack__58__m24 
                                                   + (IData)(vlSelf->__Vfunc_rnd_pack__58__up)));
            if (vlSelf->__Vfunc_rnd_pack__58__carry) {
                vlSelf->__Vfunc_rnd_pack__58__e6 = 
                    (0x3ffU & ((IData)(1U) + (IData)(vlSelf->__Vfunc_rnd_pack__58__ex)));
                vlSelf->__Vfunc_rnd_pack__58__mr = 0x800000U;
            } else {
                vlSelf->__Vfunc_rnd_pack__58__e6 = 
                    (0x3ffU & (IData)(vlSelf->__Vfunc_rnd_pack__58__ex));
            }
            vlSelf->__Vfunc_rnd_pack__58__fl = 0U;
            vlSelf->__Vfunc_rnd_pack__58__res = 0U;
            if (VL_GTES_III(32, 0U, VL_EXTENDS_II(32,10, (IData)(vlSelf->__Vfunc_rnd_pack__58__e6)))) {
                vlSelf->__Vfunc_rnd_pack__58__res = 
                    ((IData)(vlSelf->__Vfunc_rnd_pack__58__s) 
                     << 0x1fU);
                vlSelf->__Vfunc_rnd_pack__58__fl = 
                    (3U | (IData)(vlSelf->__Vfunc_rnd_pack__58__fl));
            } else if (VL_LTES_III(32, 0xffU, VL_EXTENDS_II(32,10, (IData)(vlSelf->__Vfunc_rnd_pack__58__e6)))) {
                vlSelf->__Vfunc_rnd_pack__58__res = 
                    ((IData)(vlSelf->__Vfunc_rnd_pack__58__rm)
                      ? (0x7f7fffffU | ((IData)(vlSelf->__Vfunc_rnd_pack__58__s) 
                                        << 0x1fU)) : 
                     (0x7f800000U | ((IData)(vlSelf->__Vfunc_rnd_pack__58__s) 
                                     << 0x1fU)));
                vlSelf->__Vfunc_rnd_pack__58__fl = 
                    (4U | (IData)(vlSelf->__Vfunc_rnd_pack__58__fl));
                vlSelf->__Vfunc_rnd_pack__58__fl = 
                    (1U | (IData)(vlSelf->__Vfunc_rnd_pack__58__fl));
            } else {
                vlSelf->__Vfunc_rnd_pack__58__res = 
                    (((IData)(vlSelf->__Vfunc_rnd_pack__58__s) 
                      << 0x1fU) | ((0x7f800000U & ((IData)(vlSelf->__Vfunc_rnd_pack__58__e6) 
                                                   << 0x17U)) 
                                   | (0x7fffffU & vlSelf->__Vfunc_rnd_pack__58__mr)));
                vlSelf->__Vfunc_rnd_pack__58__fl = 
                    ((0x3eU & (IData)(vlSelf->__Vfunc_rnd_pack__58__fl)) 
                     | ((IData)(vlSelf->__Vfunc_rnd_pack__58__guard) 
                        | (IData)(vlSelf->__Vfunc_rnd_pack__58__sticky)));
            }
            vlSelf->__Vfunc_rnd_pack__58__Vfuncout 
                = (((QData)((IData)(vlSelf->__Vfunc_rnd_pack__58__fl)) 
                    << 0x20U) | (QData)((IData)(vlSelf->__Vfunc_rnd_pack__58__res)));
            vlSelf->__Vfunc_d2s__57__rp = vlSelf->__Vfunc_rnd_pack__58__Vfuncout;
            __Vfunc_d2s__57__r = (IData)(vlSelf->__Vfunc_d2s__57__rp);
            __Vfunc_d2s__57__fl = (0x3fU & (IData)(
                                                   (vlSelf->__Vfunc_d2s__57__rp 
                                                    >> 0x20U)));
        }
    }
    __Vfunc_d2s__57__Vfuncout = (((QData)((IData)(__Vfunc_d2s__57__fl)) 
                                  << 0x20U) | (QData)((IData)(__Vfunc_d2s__57__r)));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvm 
        = __Vfunc_d2s__57__Vfuncout;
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
            vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__40__x 
                = vlSelf->sh4_top__DOT__core__DOT__unnamedblk4__DOT__h;
            vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__40__Vfuncout 
                = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__40__x) 
                               << 8U)) | (0xffU & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__40__x) 
                                                   >> 8U)));
            vlSelf->sh4_top__DOT__core__DOT__unnamedblk4__DOT__h 
                = vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__40__Vfuncout;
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
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__41__x 
                        = sh4_top__DOT__core__DOT__raw_ld;
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__41__Vfuncout 
                        = ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__41__x 
                            << 0x18U) | ((0xff0000U 
                                          & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__41__x 
                                             << 8U)) 
                                         | ((0xff00U 
                                             & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__41__x 
                                                >> 8U)) 
                                            | (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__41__x 
                                               >> 0x18U))));
                }(), vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__41__Vfuncout)
                                                    : sh4_top__DOT__core__DOT__raw_ld);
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
    vlSelf->sh4_top__DOT__core__DOT__ls_sd = ((vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                               >> 0x1fU)
                                               ? vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr
                                              [0U] : vlSelf->sh4_top__DOT__core__DOT__opb2);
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
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__22__u[0U] 
                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                          >> 0x1fU));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__22__u[1U] 
                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                          >> 0x1fU));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__22__u[2U] 
                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                          >> 0x1fU));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__22__u[3U] 
                            = ((vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                          >> 0x1fU));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__22__u[4U] 
                            = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                             << 1U) 
                                            | (vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                               >> 0x1fU)));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__22__Vfuncout 
                            = (IData)(((0U != (0x70000000U 
                                               & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__22__u[1U])) 
                                       | ((0x400U == 
                                           (0xf400U 
                                            & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__22__u[1U])) 
                                          | (0x800U 
                                             == (0xf800U 
                                                 & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__22__u[1U])))));
                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__22__Vfuncout)) 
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
    sh4_top__DOT__dr_mv = ((vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                            >> 0xbU) & ((vlSelf->sh4_top__DOT__core__DOT__m[0U] 
                                         >> 0x1aU) 
                                        & (IData)(sh4_top__DOT__core__DOT____VdfgTmp_hceb10569__0)));
    vlSelf->sh4_top__DOT__core__DOT__ok = ((vlSelf->sh4_top__DOT__core__DOT__m[5U] 
                                            >> 0xbU) 
                                           & (IData)(sh4_top__DOT__core__DOT____VdfgTmp_hceb10569__0));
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
    __Vfunc_sh4_top__DOT__core__DOT__phys__45__bank 
        = vlSelf->sh4_top__DOT__core__DOT__bk;
    __Vfunc_sh4_top__DOT__core__DOT__phys__45__b = __Vfunc_sh4_top__DOT__core__DOT__phys__45__bank;
    __Vfunc_sh4_top__DOT__core__DOT__phys__45__Vfuncout 
        = ((IData)(__Vfunc_sh4_top__DOT__core__DOT__phys__45__b) 
           << 3U);
    vlSelf->sh4_top__DOT__core__DOT____VdfgExtracted_h693cfd9c__0 
        = __Vfunc_sh4_top__DOT__core__DOT__phys__45__Vfuncout;
    vlSelf->sh4_top__DOT__core__DOT__ib0_ex = (1U & 
                                               (((0U 
                                                  != 
                                                  (0x18000U 
                                                   & vlSelf->sh4_top__DOT__core__DOT__ib0[6U])) 
                                                 | (IData)(vlSelf->sh4_top__DOT__core__DOT____VdfgTmp_h5e00f49d__0)) 
                                                | ((vlSelf->sh4_top__DOT__core__DOT__ib0[6U] 
                                                    >> 0xdU) 
                                                   & (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_fd))));
    vlSelf->sh4_top__DOT__core__DOT__fpx_go = ((IData)(vlSelf->sh4_top__DOT__core__DOT__fpu_exc_v) 
                                               & ((0U 
                                                   == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt)) 
                                                  & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__take)) 
                                                     & (IData)(vlSelf->sh4_top__DOT__core__DOT__pe_r))));
    sh4_top__DOT__core__DOT__rr_any = ((IData)(sh4_top__DOT__core__DOT____VdfgTmp_h4e955a78__0) 
                                       | (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v));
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
    vlSelf->irq_ack_nmi = ((IData)(vlSelf->irq_ack) 
                           & (IData)(vlSelf->sh4_top__DOT__core__DOT__x_is_nmi));
    sh4_top__DOT__core__DOT____VdfgTmp_h66f2ac44__0 
        = (1U & ((~ (IData)(vlSelf->irq_ack)) & (~ 
                                                 ((IData)(vlSelf->sh4_top__DOT__core__DOT__ack_d1) 
                                                  | (IData)(vlSelf->sh4_top__DOT__core__DOT__ack_d2)))));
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
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                    = sh4_top__DOT__core__DOT__alu__DOT__rout;
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout 
                    = ((0xfffffff8U & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout) 
                       | ((4U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                 >> 0x1bU)) | ((2U 
                                                & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                                   >> 0x1dU)) 
                                               | (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                                  >> 0x1fU))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout 
                    = ((0xffffffc7U & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout) 
                       | ((0x20U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                    >> 0x15U)) | ((0x10U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                                      >> 0x17U)) 
                                                  | (8U 
                                                     & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                                        >> 0x19U)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout 
                    = ((0xfffffe3fU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout) 
                       | ((0x100U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                     >> 0xfU)) | ((0x80U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                                      >> 0x11U)) 
                                                  | (0x40U 
                                                     & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                                        >> 0x13U)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout 
                    = ((0xfffff1ffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout) 
                       | ((0x800U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                     >> 9U)) | ((0x400U 
                                                 & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                                    >> 0xbU)) 
                                                | (0x200U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                                      >> 0xdU)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout 
                    = ((0xffff8fffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout) 
                       | ((0x4000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                      >> 3U)) | ((0x2000U 
                                                  & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                                     >> 5U)) 
                                                 | (0x1000U 
                                                    & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                                       >> 7U)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout 
                    = ((0xfffc7fffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout) 
                       | ((0x20000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                       << 3U)) | ((0x10000U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                                      << 1U)) 
                                                  | (0x8000U 
                                                     & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                                        >> 1U)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout 
                    = ((0xffe3ffffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout) 
                       | ((0x100000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                        << 9U)) | (
                                                   (0x80000U 
                                                    & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                                       << 7U)) 
                                                   | (0x40000U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                                         << 5U)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout 
                    = ((0xff1fffffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout) 
                       | ((0x800000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                        << 0xfU)) | 
                          ((0x400000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                         << 0xdU)) 
                           | (0x200000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                           << 0xbU)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout 
                    = ((0xf8ffffffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout) 
                       | ((0x4000000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                         << 0x15U)) 
                          | ((0x2000000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                            << 0x13U)) 
                             | (0x1000000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                              << 0x11U)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout 
                    = ((0xc7ffffffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout) 
                       | ((0x20000000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                          << 0x1bU)) 
                          | ((0x10000000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                             << 0x19U)) 
                             | (0x8000000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                              << 0x17U)))));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout 
                    = ((0x3fffffffU & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout) 
                       | ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                           << 0x1fU) | (0x40000000U 
                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x 
                                           << 0x1dU))));
            }(), vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout));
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
    vlSelf->sh4_top__DOT__dc__DOT__pop = ((2U > (IData)(vlSelf->sh4_top__DOT__dc__DOT__sq_st)) 
                                          & (IData)(vlSelf->sh4_top__DOT__dc__DOT__take));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cur_ex 
        = (IData)((((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__eff_fl) 
                    >> 5U) | (0U != ((IData)(sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__eff_fl) 
                                     & (IData)(vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__enable)))));
    vlSelf->sh4_top__DOT__core__DOT__pzw = ((IData)(vlSelf->sh4_top__DOT__core__DOT__pz_pend) 
                                            | (IData)(vlSelf->sh4_top__DOT__core__DOT__pz_seq));
    vlSelf->sh4_top__DOT__core__DOT__hw[0U] = (0xffffU 
                                               & ((IData)(vlSelf->big_endian)
                                                   ? 
                                                  ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x 
                        = (0xffffU & (IData)(vlSelf->sh4_top__DOT__if_rdata));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout 
                        = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                       << 8U)) | (0xffU 
                                                  & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                                     >> 8U)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout))
                                                   : (IData)(vlSelf->sh4_top__DOT__if_rdata)));
    vlSelf->sh4_top__DOT__core__DOT__hw[1U] = (0xffffU 
                                               & ((IData)(vlSelf->big_endian)
                                                   ? 
                                                  ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x 
                        = (0xffffU & (IData)((vlSelf->sh4_top__DOT__if_rdata 
                                              >> 0x10U)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout 
                        = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                       << 8U)) | (0xffU 
                                                  & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                                     >> 8U)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout))
                                                   : (IData)(
                                                             (vlSelf->sh4_top__DOT__if_rdata 
                                                              >> 0x10U))));
    vlSelf->sh4_top__DOT__core__DOT__hw[2U] = (0xffffU 
                                               & ((IData)(vlSelf->big_endian)
                                                   ? 
                                                  ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x 
                        = (0xffffU & (IData)((vlSelf->sh4_top__DOT__if_rdata 
                                              >> 0x20U)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout 
                        = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                       << 8U)) | (0xffU 
                                                  & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                                     >> 8U)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout))
                                                   : (IData)(
                                                             (vlSelf->sh4_top__DOT__if_rdata 
                                                              >> 0x20U))));
    vlSelf->sh4_top__DOT__core__DOT__hw[3U] = (0xffffU 
                                               & ((IData)(vlSelf->big_endian)
                                                   ? 
                                                  ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x 
                        = (0xffffU & (IData)((vlSelf->sh4_top__DOT__if_rdata 
                                              >> 0x30U)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout 
                        = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                       << 8U)) | (0xffU 
                                                  & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x) 
                                                     >> 8U)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout))
                                                   : (IData)(
                                                             (vlSelf->sh4_top__DOT__if_rdata 
                                                              >> 0x30U))));
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rd_idx 
        = ((([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__50__frb 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__50__f 
                        = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri
                        [3U];
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__50__Vfuncout 
                        = (((IData)((((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__50__f) 
                                      >> 4U) ^ (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__50__frb))) 
                            << 4U) | (0xfU & (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__50__f)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__50__Vfuncout)) 
            << 0xfU) | ((([&]() {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__51__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__51__f 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri
                            [2U];
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__51__Vfuncout 
                            = (((IData)((((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__51__f) 
                                          >> 4U) ^ (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__51__frb))) 
                                << 4U) | (0xfU & (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__51__f)));
                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__51__Vfuncout)) 
                         << 0xaU) | ((([&]() {
                            vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__52__frb 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                            vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__52__f 
                                = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri
                                [1U];
                            vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__52__Vfuncout 
                                = (((IData)((((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__52__f) 
                                              >> 4U) 
                                             ^ (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__52__frb))) 
                                    << 4U) | (0xfU 
                                              & (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__52__f)));
                        }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__52__Vfuncout)) 
                                      << 5U) | ([&]() {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__53__frb 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__53__f 
                            = vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri
                            [0U];
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__53__Vfuncout 
                            = (((IData)((((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__53__f) 
                                          >> 4U) ^ (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__53__frb))) 
                                << 4U) | (0xfU & (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__53__f)));
                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__53__Vfuncout)))));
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
    vlSelf->sh4_top__DOT__core__DOT__ld_w = ((IData)(vlSelf->big_endian)
                                              ? ([&]() {
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__42__x 
                    = sh4_top__DOT__core__DOT__raw_ld;
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__42__Vfuncout 
                    = ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__42__x 
                        << 0x18U) | ((0xff0000U & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__42__x 
                                                   << 8U)) 
                                     | ((0xff00U & 
                                         (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__42__x 
                                          >> 8U)) | 
                                        (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__42__x 
                                         >> 0x18U))));
            }(), vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__42__Vfuncout)
                                              : sh4_top__DOT__core__DOT__raw_ld);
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
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__Vfuncout))) 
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
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__29__x 
                            = (0xffffU & vlSelf->sh4_top__DOT__core__DOT__ls_sd);
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__29__Vfuncout 
                            = ((0xff00U & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__29__x) 
                                           << 8U)) 
                               | (0xffU & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__29__x) 
                                           >> 8U)));
                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__29__Vfuncout)), 2U)
                : ((vlSelf->sh4_top__DOT__core__DOT__ls_sd 
                    << 0x10U) | (0xffffU & vlSelf->sh4_top__DOT__core__DOT__ls_sd)));
        vlSelf->sh4_top__DOT__core__DOT__st_be_l = 
            ((2U & vlSelf->sh4_top__DOT__dr_addr) ? 0xcU
              : 3U);
    } else {
        vlSelf->sh4_top__DOT__core__DOT__st_data_l 
            = ((IData)(vlSelf->big_endian) ? ([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__30__x 
                        = vlSelf->sh4_top__DOT__core__DOT__ls_sd;
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__30__Vfuncout 
                        = ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__30__x 
                            << 0x18U) | ((0xff0000U 
                                          & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__30__x 
                                             << 8U)) 
                                         | ((0xff00U 
                                             & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__30__x 
                                                >> 8U)) 
                                            | (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__30__x 
                                               >> 0x18U))));
                }(), vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__30__Vfuncout)
                : vlSelf->sh4_top__DOT__core__DOT__ls_sd);
        vlSelf->sh4_top__DOT__core__DOT__st_be_l = 0xfU;
    }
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
    vlSelf->sh4_top__DOT__core__DOT__nmi_in = ((IData)(vlSelf->sh4_top__DOT__core__DOT__nmi_req_r) 
                                               & (IData)(sh4_top__DOT__core__DOT____VdfgTmp_h66f2ac44__0));
    vlSelf->sh4_top__DOT__core__DOT__lvl_ok = ((IData)(vlSelf->sh4_top__DOT__core__DOT__irq_req_r) 
                                               & ((IData)(sh4_top__DOT__core__DOT____VdfgTmp_h66f2ac44__0) 
                                                  & ((IData)(vlSelf->sh4_top__DOT__core__DOT__irq_lvl_r) 
                                                     > (IData)(vlSelf->sh4_top__DOT__core__DOT__sr_imask))));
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
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                            = sh4_top__DOT__core__DOT__opa;
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout 
                                            = ((0xfffffff8U 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout) 
                                               | ((4U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                      >> 0x1bU)) 
                                                  | ((2U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                         >> 0x1dU)) 
                                                     | (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                        >> 0x1fU))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout 
                                            = ((0xffffffc7U 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout) 
                                               | ((0x20U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                      >> 0x15U)) 
                                                  | ((0x10U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                         >> 0x17U)) 
                                                     | (8U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                           >> 0x19U)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout 
                                            = ((0xfffffe3fU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout) 
                                               | ((0x100U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                      >> 0xfU)) 
                                                  | ((0x80U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                         >> 0x11U)) 
                                                     | (0x40U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                           >> 0x13U)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout 
                                            = ((0xfffff1ffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout) 
                                               | ((0x800U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                      >> 9U)) 
                                                  | ((0x400U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                         >> 0xbU)) 
                                                     | (0x200U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                           >> 0xdU)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout 
                                            = ((0xffff8fffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout) 
                                               | ((0x4000U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                      >> 3U)) 
                                                  | ((0x2000U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                         >> 5U)) 
                                                     | (0x1000U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                           >> 7U)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout 
                                            = ((0xfffc7fffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout) 
                                               | ((0x20000U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                      << 3U)) 
                                                  | ((0x10000U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                         << 1U)) 
                                                     | (0x8000U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                           >> 1U)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout 
                                            = ((0xffe3ffffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout) 
                                               | ((0x100000U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                      << 9U)) 
                                                  | ((0x80000U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                         << 7U)) 
                                                     | (0x40000U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                           << 5U)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout 
                                            = ((0xff1fffffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout) 
                                               | ((0x800000U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                      << 0xfU)) 
                                                  | ((0x400000U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                         << 0xdU)) 
                                                     | (0x200000U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                           << 0xbU)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout 
                                            = ((0xf8ffffffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout) 
                                               | ((0x4000000U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                      << 0x15U)) 
                                                  | ((0x2000000U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                         << 0x13U)) 
                                                     | (0x1000000U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                           << 0x11U)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout 
                                            = ((0xc7ffffffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout) 
                                               | ((0x20000000U 
                                                   & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                      << 0x1bU)) 
                                                  | ((0x10000000U 
                                                      & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                         << 0x19U)) 
                                                     | (0x8000000U 
                                                        & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                           << 0x17U)))));
                                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout 
                                            = ((0x3fffffffU 
                                                & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout) 
                                               | ((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                   << 0x1fU) 
                                                  | (0x40000000U 
                                                     & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x 
                                                        << 0x1dU))));
                                    }(), vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout));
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
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__32__u[0U] 
                    = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                        << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                  >> 0x1eU));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__32__u[1U] 
                    = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                        << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                  >> 0x1eU));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__32__u[2U] 
                    = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                        << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                  >> 0x1eU));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__32__u[3U] 
                    = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                        << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                  >> 0x1eU));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__32__u[4U] 
                    = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                     << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                               >> 0x1eU)));
                vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__32__Vfuncout 
                    = (IData)((0U != (0xc0e0000U & 
                                      vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__32__u[1U])));
            }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__32__Vfuncout))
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
    vlSelf->sh4_top__DOT__core__DOT__x_start = ((0U 
                                                 == (IData)(vlSelf->sh4_top__DOT__core__DOT__x_cnt)) 
                                                & ((IData)(vlSelf->sh4_top__DOT__core__DOT__take) 
                                                   | ((IData)(vlSelf->sh4_top__DOT__core__DOT__fpx_go) 
                                                      | ((IData)(sh4_top__DOT__core__DOT__irq_hold) 
                                                         & (IData)(vlSelf->sh4_top__DOT__core__DOT__pe_r)))));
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
    vlSelf->sh4_top__DOT__core__DOT__mul_start = ((IData)(sh4_top__DOT__core__DOT__ev) 
                                                  & ((0U 
                                                      != 
                                                      (0xfU 
                                                       & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                          >> 4U))) 
                                                     & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start)) 
                                                        & ((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__rp_v)) 
                                                           & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__miss))))));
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
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__33__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__33__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__33__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__33__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__33__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__33__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__33__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__33__Vfuncout)) 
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
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__34__u[0U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__34__u[1U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__34__u[2U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__34__u[3U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__34__u[4U] 
        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                         << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                   >> 0x1eU)));
    __Vfunc_sh4_top__DOT__core__DOT__is_memop__34__Vfuncout 
        = (IData)((0U != (0xc0e0000U & __Vfunc_sh4_top__DOT__core__DOT__is_memop__34__u[1U])));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xdfffffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | ((IData)(__Vfunc_sh4_top__DOT__core__DOT__is_memop__34__Vfuncout) 
                                                   << 0x1dU));
    VL_ASSIGNBIT_WI(0x1cU, vlSelf->sh4_top__DOT__core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__35__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__35__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__35__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__35__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__35__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__35__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__35__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__35__Vfuncout)) 
                     & (IData)(vlSelf->sh4_top__DOT__core__DOT__ls_core_sel)));
    VL_ASSIGNBIT_WI(0x1bU, vlSelf->sh4_top__DOT__core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__36__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__36__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__36__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__36__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__36__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__36__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__36__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__36__Vfuncout)) 
                     & (((~ (IData)(vlSelf->sh4_top__DOT__core__DOT__ls_core_sel)) 
                         & (0xff00U == (vlSelf->sh4_top__DOT__dr_addr 
                                        >> 0x10U))) 
                        | (0x1eU == (vlSelf->sh4_top__DOT__dr_addr 
                                     >> 0x1bU)))));
    VL_ASSIGNBIT_WI(0x1aU, vlSelf->sh4_top__DOT__core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__37__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__37__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__37__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__37__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__37__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__37__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__37__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__37__Vfuncout)) 
                     & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                        >> 0x19U)));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xfc7fffffU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (0x3800000U 
                                                   & (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                                      << 2U)));
    VL_ASSIGNBIT_WI(0x16U, vlSelf->sh4_top__DOT__core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__38__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__38__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__38__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__38__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                                      >> 0x1eU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__38__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                                         << 2U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                                   >> 0x1eU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__38__Vfuncout 
                        = (IData)((0U != (0xc0e0000U 
                                          & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__38__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__38__Vfuncout)) 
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
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__39__u[0U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[6U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[5U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__39__u[1U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[7U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[6U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__39__u[2U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[8U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[7U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__39__u[3U] 
        = ((vlSelf->sh4_top__DOT__core__DOT__e[9U] 
            << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[8U] 
                      >> 0x1eU));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__39__u[4U] 
        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__e[0xaU] 
                         << 2U) | (vlSelf->sh4_top__DOT__core__DOT__e[9U] 
                                   >> 0x1eU)));
    __Vfunc_sh4_top__DOT__core__DOT__srw_of__39__Vfuncout 
        = (1U & (((IData)(((0U != (0x16U & __Vfunc_sh4_top__DOT__core__DOT__srw_of__39__u[1U])) 
                           | ((0x800U == (0xf800U & 
                                          __Vfunc_sh4_top__DOT__core__DOT__srw_of__39__u[1U])) 
                              | (0xa80U == (0xbc0U 
                                            & __Vfunc_sh4_top__DOT__core__DOT__srw_of__39__u[4U]))))) 
                  | (IData)((0xb800U == (0xf800U & 
                                         __Vfunc_sh4_top__DOT__core__DOT__srw_of__39__u[1U])))) 
                 | ((__Vfunc_sh4_top__DOT__core__DOT__srw_of__39__u[0U] 
                     >> 0x17U) & ((0x16U == (0x1fU 
                                             & (__Vfunc_sh4_top__DOT__core__DOT__srw_of__39__u[0U] 
                                                >> 0x11U))) 
                                  | (0x17U == (0x1fU 
                                               & (__Vfunc_sh4_top__DOT__core__DOT__srw_of__39__u[0U] 
                                                  >> 0x11U)))))));
    vlSelf->sh4_top__DOT__core__DOT__m_n[0U] = ((0xfffffffeU 
                                                 & vlSelf->sh4_top__DOT__core__DOT__m_n[0U]) 
                                                | (IData)(__Vfunc_sh4_top__DOT__core__DOT__srw_of__39__Vfuncout));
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
                                            & ((vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                                | (IData)(vlSelf->sh4_top__DOT__core__DOT__nx_ok)) 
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
                                                                    & (~ (IData)(vlSelf->sh4_top__DOT__core__DOT__x_start)))))))))));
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
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__u[0U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                            << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                      >> 0x1fU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__u[1U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                            << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[1U] 
                                      >> 0x1fU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__u[2U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                            << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[2U] 
                                      >> 0x1fU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__u[3U] 
                        = ((vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                            << 1U) | (vlSelf->sh4_top__DOT__core__DOT__ib0[3U] 
                                      >> 0x1fU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__u[4U] 
                        = (0xffffffU & ((vlSelf->sh4_top__DOT__core__DOT__ib0[5U] 
                                         << 1U) | (
                                                   vlSelf->sh4_top__DOT__core__DOT__ib0[4U] 
                                                   >> 0x1fU)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__mk = 0U;
                    if ((0x800U & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__u[1U])) {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__mk 
                            = (0xfffU & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__mk) 
                                         | ((IData)(1U) 
                                            << (0xfU 
                                                & (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__u[1U] 
                                                   >> 0xcU)))));
                    }
                    if ((0x20U & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__u[4U])) {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__mk 
                            = (0x200U | (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__mk));
                    }
                    if ((IData)((0xa80U == (0xbc0U 
                                            & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__u[4U])))) {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__mk 
                            = (1U | (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__mk));
                    }
                    if ((IData)((0U != (6U & vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__u[1U])))) {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__mk 
                            = (1U | (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__mk));
                    }
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__Vfuncout 
                        = vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__mk;
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__Vfuncout))));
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
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__mp1 
                        = vlSelf->sh4_top__DOT__core__DOT__m_p1;
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__mp0 
                        = vlSelf->sh4_top__DOT__core__DOT__m_p0;
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__ex_i0 
                        = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                    >> 9U));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__ex_w0 
                        = sh4_top__DOT__core__DOT__ex_w0;
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__idx 
                        = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                    >> 0x1aU));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__s_m0 
                        = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__ex_w0) 
                           & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__ex_i0) 
                              == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__idx)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__s_w1 
                        = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__mp1 
                                    >> 0x26U)) & ((0x1fU 
                                                   & (IData)(
                                                             (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__mp1 
                                                              >> 0x20U))) 
                                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__idx)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__s_w0 
                        = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__mp0 
                                    >> 0x26U)) & ((0x1fU 
                                                   & (IData)(
                                                             (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__mp0 
                                                              >> 0x20U))) 
                                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__idx)));
                    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__Vfuncout 
                        = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__s_m0)
                            ? 1U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__s_w1)
                                     ? 3U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__s_w0)
                                              ? 2U : 0U)));
                }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__Vfuncout))));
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
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__mp1 
                            = vlSelf->sh4_top__DOT__core__DOT__m_p1;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__mp0 
                            = vlSelf->sh4_top__DOT__core__DOT__m_p0;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__ex_i0 
                            = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                        >> 9U));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__ex_w0 
                            = sh4_top__DOT__core__DOT__ex_w0;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__idx 
                            = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                        >> 0x10U));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__s_m0 
                            = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__ex_w0) 
                               & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__ex_i0) 
                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__idx)));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__s_w1 
                            = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__mp1 
                                        >> 0x26U)) 
                               & ((0x1fU & (IData)(
                                                   (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__mp1 
                                                    >> 0x20U))) 
                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__idx)));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__s_w0 
                            = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__mp0 
                                        >> 0x26U)) 
                               & ((0x1fU & (IData)(
                                                   (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__mp0 
                                                    >> 0x20U))) 
                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__idx)));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__s_m0)
                                ? 1U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__s_w1)
                                         ? 3U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__s_w0)
                                                  ? 2U
                                                  : 0U)));
                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__Vfuncout))
                               : ([&]() {
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__mp1 
                            = vlSelf->sh4_top__DOT__core__DOT__m_p1;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__mp0 
                            = vlSelf->sh4_top__DOT__core__DOT__m_p0;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__ex_i0 
                            = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                                        >> 9U));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__ex_w0 
                            = sh4_top__DOT__core__DOT__ex_w0;
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__idx 
                            = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                                        >> 0x15U));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__s_m0 
                            = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__ex_w0) 
                               & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__ex_i0) 
                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__idx)));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__s_w1 
                            = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__mp1 
                                        >> 0x26U)) 
                               & ((0x1fU & (IData)(
                                                   (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__mp1 
                                                    >> 0x20U))) 
                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__idx)));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__s_w0 
                            = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__mp0 
                                        >> 0x26U)) 
                               & ((0x1fU & (IData)(
                                                   (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__mp0 
                                                    >> 0x20U))) 
                                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__idx)));
                        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__Vfuncout 
                            = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__s_m0)
                                ? 1U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__s_w1)
                                         ? 3U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__s_w0)
                                                  ? 2U
                                                  : 0U)));
                    }(), (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__Vfuncout)))));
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
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__mp1 
            = vlSelf->sh4_top__DOT__core__DOT__m_p1;
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__mp0 
            = vlSelf->sh4_top__DOT__core__DOT__m_p0;
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__ex_i0 
            = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__e[4U] 
                        >> 9U));
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__ex_w0 
            = sh4_top__DOT__core__DOT__ex_w0;
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__idx 
            = (0x1fU & (vlSelf->sh4_top__DOT__core__DOT__ib0[0U] 
                        >> 0x10U));
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__s_m0 
            = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__ex_w0) 
               & ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__ex_i0) 
                  == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__idx)));
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__s_w1 
            = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__mp1 
                        >> 0x26U)) & ((0x1fU & (IData)(
                                                       (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__mp1 
                                                        >> 0x20U))) 
                                      == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__idx)));
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__s_w0 
            = ((IData)((vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__mp0 
                        >> 0x26U)) & ((0x1fU & (IData)(
                                                       (vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__mp0 
                                                        >> 0x20U))) 
                                      == (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__idx)));
        vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__Vfuncout 
            = ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__s_m0)
                ? 1U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__s_w1)
                         ? 3U : ((IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__s_w0)
                                  ? 2U : 0U)));
        vlSelf->sh4_top__DOT__core__DOT__e_n[0U] = 
            ((0xfffffffcU & vlSelf->sh4_top__DOT__core__DOT__e_n[0U]) 
             | (IData)(vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__Vfuncout));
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
}

VL_ATTR_COLD void Vsh4_top___024root___eval_triggers__stl(Vsh4_top___024root* vlSelf);
VL_ATTR_COLD void Vsh4_top___024root___eval_stl(Vsh4_top___024root* vlSelf);

VL_ATTR_COLD bool Vsh4_top___024root___eval_phase__stl(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___eval_phase__stl\n"); );
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vsh4_top___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelf->__VstlTriggered.any();
    if (__VstlExecute) {
        Vsh4_top___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsh4_top___024root___dump_triggers__ico(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___dump_triggers__ico\n"); );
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
VL_ATTR_COLD void Vsh4_top___024root___dump_triggers__act(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___dump_triggers__act\n"); );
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
VL_ATTR_COLD void Vsh4_top___024root___dump_triggers__nba(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___dump_triggers__nba\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VnbaTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge clk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vsh4_top___024root___ctor_var_reset(Vsh4_top___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_top___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->clk = VL_RAND_RESET_I(1);
    vlSelf->rst_n = VL_RAND_RESET_I(1);
    vlSelf->man_rst_n = VL_RAND_RESET_I(1);
    vlSelf->big_endian = VL_RAND_RESET_I(1);
    vlSelf->irq_req = VL_RAND_RESET_I(1);
    vlSelf->irq_lvl = VL_RAND_RESET_I(4);
    vlSelf->irq_code = VL_RAND_RESET_I(12);
    vlSelf->nmi_req = VL_RAND_RESET_I(1);
    vlSelf->nmi_bl_en = VL_RAND_RESET_I(1);
    vlSelf->irq_ack = VL_RAND_RESET_I(1);
    vlSelf->irq_ack_nmi = VL_RAND_RESET_I(1);
    vlSelf->sleeping = VL_RAND_RESET_I(1);
    vlSelf->rd_req = VL_RAND_RESET_I(1);
    vlSelf->rd_addr = VL_RAND_RESET_I(29);
    vlSelf->rd_burst = VL_RAND_RESET_I(1);
    vlSelf->rd_ready = VL_RAND_RESET_I(1);
    vlSelf->rd_valid = VL_RAND_RESET_I(1);
    vlSelf->rd_data = VL_RAND_RESET_Q(64);
    vlSelf->rd_last = VL_RAND_RESET_I(1);
    vlSelf->wr_req = VL_RAND_RESET_I(1);
    vlSelf->wr_addr = VL_RAND_RESET_I(29);
    vlSelf->wr_data = VL_RAND_RESET_Q(64);
    vlSelf->wr_be = VL_RAND_RESET_I(8);
    vlSelf->wr_burst = VL_RAND_RESET_I(1);
    vlSelf->wr_last = VL_RAND_RESET_I(1);
    vlSelf->wr_ready = VL_RAND_RESET_I(1);
    vlSelf->ret_n = VL_RAND_RESET_I(2);
    vlSelf->dbg_pc = VL_RAND_RESET_I(32);
    vlSelf->trc_v = VL_RAND_RESET_I(1);
    vlSelf->trc_pc = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__if_req = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__if_ready = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__if_rvalid = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__if_addr = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__if_rdata = VL_RAND_RESET_Q(64);
    vlSelf->sh4_top__DOT__dr_addr = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__dw_req = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__creg_we = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__creg_rdata = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__ici_pulse = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__d_rd_valid = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__i_rd_valid = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT____Vcellinp__dc__m_last = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__rd_busy = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__rd_own_i = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__grant_d = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__grant_i = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__rst_any = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__sr_md = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__sr_rb = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__sr_bl = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__sr_fd = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__sr_m = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__sr_q = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__sr_s = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__sr_t = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__sr_imask = VL_RAND_RESET_I(4);
    vlSelf->sh4_top__DOT__core__DOT__gbr = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__vbr = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__ssr = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__spc = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__sgr = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__dbr = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__pr_r = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__reg_tra = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__reg_expevt = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__reg_intevt = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__reg_tea = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__bk = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__mach = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__macl = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__sr_val = VL_RAND_RESET_I(32);
    VL_RAND_RESET_W(258, vlSelf->sh4_top__DOT__core__DOT__ib0);
    VL_RAND_RESET_W(258, vlSelf->sh4_top__DOT__core__DOT__ib1);
    VL_RAND_RESET_W(343, vlSelf->sh4_top__DOT__core__DOT__e);
    VL_RAND_RESET_W(172, vlSelf->sh4_top__DOT__core__DOT__m);
    vlSelf->sh4_top__DOT__core__DOT__m_p0 = VL_RAND_RESET_Q(39);
    vlSelf->sh4_top__DOT__core__DOT__m_p1 = VL_RAND_RESET_Q(39);
    vlSelf->sh4_top__DOT__core__DOT__w_p0 = VL_RAND_RESET_Q(39);
    vlSelf->sh4_top__DOT__core__DOT__w_p1 = VL_RAND_RESET_Q(39);
    vlSelf->sh4_top__DOT__core__DOT__e_kill = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__fa = VL_RAND_RESET_I(29);
    vlSelf->sh4_top__DOT__core__DOT__f_off = VL_RAND_RESET_I(2);
    vlSelf->sh4_top__DOT__core__DOT__f_halt = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__pz_pend = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__f_infl = VL_RAND_RESET_I(3);
    vlSelf->sh4_top__DOT__core__DOT__f_stale = VL_RAND_RESET_I(3);
    vlSelf->sh4_top__DOT__core__DOT__f_infl_n = VL_RAND_RESET_I(3);
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__q_h[__Vi0] = VL_RAND_RESET_I(16);
    }
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__q_pz[__Vi0] = VL_RAND_RESET_I(1);
    }
    vlSelf->sh4_top__DOT__core__DOT__qh = VL_RAND_RESET_I(4);
    vlSelf->sh4_top__DOT__core__DOT__qt = VL_RAND_RESET_I(4);
    vlSelf->sh4_top__DOT__core__DOT__qc = VL_RAND_RESET_I(5);
    vlSelf->sh4_top__DOT__core__DOT__fpc = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__dq_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__dq_pz = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__dq_ir = VL_RAND_RESET_I(16);
    vlSelf->sh4_top__DOT__core__DOT__dq_pc = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__dec_ds = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__x_start = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__x_busy = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__x_cnt = VL_RAND_RESET_I(2);
    vlSelf->sh4_top__DOT__core__DOT__sleep_q = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__rr_e_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__rr_i_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__rp_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__rp_wait = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__miss = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__rr_e_tgt = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__rr_i_tgt = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__rp_pc = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__fpu_busy = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__fpu_ser = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__fp_ser_act = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__fpscr_o = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__d_seq = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(258, vlSelf->sh4_top__DOT__core__DOT__sx_ent);
    VL_RAND_RESET_W(258, vlSelf->sh4_top__DOT__core__DOT__sx2_ent);
    VL_RAND_RESET_W(258, vlSelf->sh4_top__DOT__core__DOT__nx);
    vlSelf->sh4_top__DOT__core__DOT__nx_ok = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__ib0_ex = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__m_fplong = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__iss = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__bva = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__bvb = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__bvr = VL_RAND_RESET_I(32);
    VL_RAND_RESET_W(343, vlSelf->sh4_top__DOT__core__DOT__e_n);
    vlSelf->sh4_top__DOT__core__DOT__opa2 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__opb2 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__alu_t = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__alu_m = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__alu_q = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__mt_t = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__ls_sd = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__ls_aerr = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__ls_core_sel = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__st_data_l = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__st_be_l = VL_RAND_RESET_I(4);
    vlSelf->sh4_top__DOT__core__DOT__br_taken = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__br_redir = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__mul_start = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__fp_go = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__fpu_ld_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__fpscr_wr = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__fpu_t_we = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__fpu_t_val = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__fpu_exc_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__ld_val = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__fp_isds = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__mp0_n = VL_RAND_RESET_Q(39);
    vlSelf->sh4_top__DOT__core__DOT__mp1_n = VL_RAND_RESET_Q(39);
    VL_RAND_RESET_W(172, vlSelf->sh4_top__DOT__core__DOT__m_n);
    vlSelf->sh4_top__DOT__core__DOT__ok = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__take = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__ld_w = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__wn0 = VL_RAND_RESET_Q(39);
    vlSelf->sh4_top__DOT__core__DOT__wn1 = VL_RAND_RESET_Q(39);
    vlSelf->sh4_top__DOT__core__DOT__x_kind = VL_RAND_RESET_I(2);
    vlSelf->sh4_top__DOT__core__DOT__x_code = VL_RAND_RESET_I(12);
    vlSelf->sh4_top__DOT__core__DOT__x_spcv = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__x_teav = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__x_offv = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__x_has_tea = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__x_is_trapa = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__x_is_nmi = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__x_tra = VL_RAND_RESET_I(8);
    vlSelf->sh4_top__DOT__core__DOT__lvl_ok = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__fpx_go = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__pe_r = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__irq_req_r = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__nmi_req_r = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__nmi_bl_en_r = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__ack_d1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__ack_d2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__irq_lvl_r = VL_RAND_RESET_I(4);
    vlSelf->sh4_top__DOT__core__DOT__irq_code_r = VL_RAND_RESET_I(12);
    vlSelf->sh4_top__DOT__core__DOT__nmi_in = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__rh_r = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__fe_redir = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__tgt_fault = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__iaerr_seq = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__pz_seq = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__resp_ok = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__pzw = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__dec_take = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__tgt_f = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__enq_n = VL_RAND_RESET_I(3);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__hw[__Vi0] = VL_RAND_RESET_I(16);
    }
    vlSelf->sh4_top__DOT__core__DOT__fe_fast = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__dq_load = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__byp = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(258, vlSelf->sh4_top__DOT__core__DOT__ib0_n);
    VL_RAND_RESET_W(258, vlSelf->sh4_top__DOT__core__DOT__ib1_n);
    vlSelf->sh4_top__DOT__core__DOT__k0 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT____Vcellinp__g_fpu__DOT__fpu__i_ri = VL_RAND_RESET_I(20);
    vlSelf->sh4_top__DOT__core__DOT__unnamedblk3__DOT__b = VL_RAND_RESET_I(8);
    vlSelf->sh4_top__DOT__core__DOT__unnamedblk4__DOT__h = VL_RAND_RESET_I(16);
    vlSelf->sh4_top__DOT__core__DOT____VdfgExtracted_h693cfd9c__0 = VL_RAND_RESET_I(5);
    vlSelf->sh4_top__DOT__core__DOT____VdfgExtracted_h778379f7__0 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT____VdfgExtracted_h7b9ce107__0 = VL_RAND_RESET_I(8);
    vlSelf->sh4_top__DOT__core__DOT____VdfgTmp_h9987c21c__0 = 0;
    vlSelf->sh4_top__DOT__core__DOT____VdfgTmp_h5e00f49d__0 = 0;
    vlSelf->sh4_top__DOT__core__DOT__rf__DOT__lvt = VL_RAND_RESET_I(32);
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__rf__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__v1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__v2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__vq = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__v3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k1 = VL_RAND_RESET_I(4);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k2 = VL_RAND_RESET_I(4);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__kq = VL_RAND_RESET_I(4);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__k3 = VL_RAND_RESET_I(4);
    VL_RAND_RESET_W(66, vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod_q);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__a1 = VL_RAND_RESET_Q(33);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__b1 = VL_RAND_RESET_Q(33);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__s1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__s2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sq = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__s3 = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(66, vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__prod);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sum_r = VL_RAND_RESET_Q(64);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__p64_r = VL_RAND_RESET_Q(64);
    VL_RAND_RESET_W(65, vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__sum48_r);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__w_ext_r = VL_RAND_RESET_Q(33);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_h = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__mulu__DOT__n_l = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fr = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__sz = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__pr = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dn = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cause = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__enable = VL_RAND_RESET_I(5);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__flagr = VL_RAND_RESET_I(5);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rm = VL_RAND_RESET_I(2);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul = VL_RAND_RESET_I(32);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ri[__Vi0] = VL_RAND_RESET_I(5);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__rd_idx = VL_RAND_RESET_I(20);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we0 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__we1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi0 = VL_RAND_RESET_I(5);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wi1 = VL_RAND_RESET_I(5);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd0 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wd1 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_op = VL_RAND_RESET_I(2);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_a = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_b = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_c = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_ov = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_res = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma_fl = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_sqrt = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_ov = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_a = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ds_b = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_op = VL_RAND_RESET_I(2);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_a = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_b = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_ov = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_t = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_res = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ms_fl = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_ov = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(128, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_x);
    VL_RAND_RESET_W(128, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_y);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_res = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_fl = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st = VL_RAND_RESET_I(4);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop = VL_RAND_RESET_I(5);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fn = VL_RAND_RESET_I(5);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pr = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_pc = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_cf = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fvn = VL_RAND_RESET_I(2);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fvm_r = VL_RAND_RESET_I(2);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__row = VL_RAND_RESET_I(3);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__got = VL_RAND_RESET_I(3);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ph = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qr[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__qs[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__opn_r = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__opm_r = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__opcf_r = VL_RAND_RESET_I(6);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ys[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ft[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__facc = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_res = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_fl = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__f_t = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ldpend = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__go_r = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__kill_r = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fop = VL_RAND_RESET_I(5);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fn = VL_RAND_RESET_I(5);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fvn = VL_RAND_RESET_I(2);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_fvm = VL_RAND_RESET_I(2);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_pc = VL_RAND_RESET_I(32);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cm_q[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_dbl = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvn = VL_RAND_RESET_Q(38);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvm = VL_RAND_RESET_Q(38);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__ln = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lm = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__lcf = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cvcf = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_nan = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_snan = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_eq = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dc_gt = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_res = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_fl = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__done_t = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__cur_ex = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__wide = VL_RAND_RESET_Q(64);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__facc_n = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__lvt = VL_RAND_RESET_I(32);
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s0[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__0__KET____DOT__p__DOT__s1[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s0[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__1__KET____DOT__p__DOT__s1[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s0[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__2__KET____DOT__p__DOT__s1[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s0[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpr__DOT__g_rd__BRA__3__KET____DOT__p__DOT__s1[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pa = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pb = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cc = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__has_c = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kc = VL_RAND_RESET_I(3);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_res = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_fl = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp_s = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sc_s = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres1 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl1 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_p1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_c1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cz1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep1 = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec1 = VL_RAND_RESET_I(8);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ma1 = VL_RAND_RESET_I(24);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mb1 = VL_RAND_RESET_I(24);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mc1 = VL_RAND_RESET_I(24);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_p2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_c2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cz2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres2 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl2 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep2 = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec2 = VL_RAND_RESET_I(8);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__mc2 = VL_RAND_RESET_I(24);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pm2 = VL_RAND_RESET_Q(48);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v3a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp3a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm3a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cz3a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_p3a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_c3a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres3a = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl3a = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pn3a = VL_RAND_RESET_Q(48);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cn3a = VL_RAND_RESET_Q(48);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep3a = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec3a = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cz3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sw3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres3 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl3 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__pn3 = VL_RAND_RESET_Q(48);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__cn3 = VL_RAND_RESET_Q(48);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ep3 = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ec3 = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d3 = VL_RAND_RESET_I(7);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_p3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s_c3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__swap = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dd = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v3b = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp3b = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm3b = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__eff3b = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl3b = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres3b = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl3b = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__l3b = VL_RAND_RESET_Q(48);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__s3b = VL_RAND_RESET_Q(48);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__el3b = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d3b = VL_RAND_RESET_I(7);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v4 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp4 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm4 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl4 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__eff4 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres4 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl4 = VL_RAND_RESET_I(6);
    VL_RAND_RESET_W(101, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ll4);
    VL_RAND_RESET_W(101, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ss4);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__el4 = VL_RAND_RESET_I(10);
    VL_RAND_RESET_W(100, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ssh);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__stk = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v4b = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp4b = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm4b = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl4b = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres4b = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl4b = VL_RAND_RESET_I(6);
    VL_RAND_RESET_W(101, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d4b);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__el4b = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v5a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp5a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm5a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl5a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres5a = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl5a = VL_RAND_RESET_I(6);
    VL_RAND_RESET_W(101, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__d5a);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__el5a = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lz5a = VL_RAND_RESET_I(7);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__lz = VL_RAND_RESET_I(7);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v5 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp5 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm5 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl5 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__zero5 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres5 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl5 = VL_RAND_RESET_I(6);
    VL_RAND_RESET_W(101, vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__dn5);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex5 = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__v6a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sp6a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__rm6a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sl6a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__zero6a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spres6a = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__spfl6a = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__m24_6a = VL_RAND_RESET_I(24);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__guard6a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__sticky6a = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__ex6a = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__res6 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__fl6 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_res = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sp_fl = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__s_r = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__st = VL_RAND_RESET_I(3);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sq = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rm_r = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__s_q = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem_nz = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__cnt = VL_RAND_RESET_I(5);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem = VL_RAND_RESET_I(28);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q = VL_RAND_RESET_I(27);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__dv = VL_RAND_RESET_I(24);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rad = VL_RAND_RESET_Q(52);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_r = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root = VL_RAND_RESET_I(26);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__trial = VL_RAND_RESET_I(28);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rem_n = VL_RAND_RESET_I(28);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ge = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__q_n = VL_RAND_RESET_I(27);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__root_n = VL_RAND_RESET_I(26);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__rp = VL_RAND_RESET_Q(38);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__guard = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__sticky = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__m24 = VL_RAND_RESET_I(24);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__ex_f = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__res_r = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__res_o = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__fl_r = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__fl_o = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__spec = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__v1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fs1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rm1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__op1 = VL_RAND_RESET_I(2);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag1 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a1 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls1 = VL_RAND_RESET_I(3);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fl1 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_nan = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__b_nan = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_snan = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__b_snan = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__eq = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__gt = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__v2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fs2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rm2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__op2 = VL_RAND_RESET_I(2);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mag2 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__mi2 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lz2 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__cls2 = VL_RAND_RESET_I(3);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fl2 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_zero2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lzc = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__v3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fs3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rm3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__op3 = VL_RAND_RESET_I(2);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__sh3 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__tr3 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__lz3 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__fl3 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__tfl3 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__a_zero3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_res = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__t_fl = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__msc__DOT__rp_f = VL_RAND_RESET_Q(38);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__x[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__y[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx[__Vi0] = VL_RAND_RESET_I(3);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky[__Vi0] = VL_RAND_RESET_I(3);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v1 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm1 = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__kx1[__Vi0] = VL_RAND_RESET_I(3);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ky1[__Vi0] = VL_RAND_RESET_I(3);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sg1[__Vi0] = VL_RAND_RESET_I(1);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mx1[__Vi0] = VL_RAND_RESET_I(24);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__my1[__Vi0] = VL_RAND_RESET_I(24);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep1[__Vi0] = VL_RAND_RESET_I(10);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps1[__Vi0] = VL_RAND_RESET_I(1);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz1[__Vi0] = VL_RAND_RESET_I(1);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_res = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp_fl = VL_RAND_RESET_I(6);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pinf[__Vi0] = VL_RAND_RESET_I(1);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm2 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres2 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl2 = VL_RAND_RESET_I(6);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pm2[__Vi0] = VL_RAND_RESET_Q(48);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ep2[__Vi0] = VL_RAND_RESET_I(10);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps2[__Vi0] = VL_RAND_RESET_I(1);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz2[__Vi0] = VL_RAND_RESET_I(1);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm3 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres3 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl3 = VL_RAND_RESET_I(6);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn3[__Vi0] = VL_RAND_RESET_Q(48);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en3[__Vi0] = VL_RAND_RESET_I(10);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps3[__Vi0] = VL_RAND_RESET_I(1);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz3[__Vi0] = VL_RAND_RESET_I(1);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v4 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp4 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm4 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres4 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl4 = VL_RAND_RESET_I(6);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pn4[__Vi0] = VL_RAND_RESET_Q(48);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__en4[__Vi0] = VL_RAND_RESET_I(10);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps4[__Vi0] = VL_RAND_RESET_I(1);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__pz4[__Vi0] = VL_RAND_RESET_I(1);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax4 = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emx = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v5 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp5 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm5 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres5 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl5 = VL_RAND_RESET_I(6);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al5[__Vi0] = VL_RAND_RESET_Q(52);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ps5[__Vi0] = VL_RAND_RESET_I(1);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax5 = VL_RAND_RESET_I(10);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__al_c[__Vi0] = VL_RAND_RESET_Q(52);
    }
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sh[__Vi0] = VL_RAND_RESET_I(10);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v6 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp6 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm6 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres6 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl6 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s01 = VL_RAND_RESET_Q(54);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s23 = VL_RAND_RESET_Q(54);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax6 = VL_RAND_RESET_I(10);
    for (int __Vi0 = 0; __Vi0 < 4; ++__Vi0) {
        vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__t[__Vi0] = VL_RAND_RESET_Q(54);
    }
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v7 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp7 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm7 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres7 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl7 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sum7 = VL_RAND_RESET_Q(54);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax7 = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v8 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp8 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm8 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s8 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__z8 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres8 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl8 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg8 = VL_RAND_RESET_Q(54);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax8 = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v9 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp9 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm9 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s9 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__z9 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres9 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl9 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mg9 = VL_RAND_RESET_Q(54);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lz9 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__emax9 = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__lzc = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__v10 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__sp10 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rm10 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__s10 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__z10 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spres10 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__spfl10 = VL_RAND_RESET_I(6);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__mag10 = VL_RAND_RESET_Q(54);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__ex10 = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dot__DOT__rp = VL_RAND_RESET_Q(38);
    vlSelf->sh4_top__DOT__dc__DOT__ccr = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__dc__DOT__qacr0 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__dc__DOT__qacr1 = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__dc__DOT__ea_q = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__dc__DOT__p4 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__cacheable = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__sel_ev = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__sel_od = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__sel_ub = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__st = VL_RAND_RESET_I(3);
    vlSelf->sh4_top__DOT__dc__DOT__kind_fill = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__fill_idx = VL_RAND_RESET_I(9);
    vlSelf->sh4_top__DOT__dc__DOT__fill_tag = VL_RAND_RESET_I(15);
    vlSelf->sh4_top__DOT__dc__DOT__beat = VL_RAND_RESET_I(2);
    vlSelf->sh4_top__DOT__dc__DOT__inv_cnt = VL_RAND_RESET_I(9);
    vlSelf->sh4_top__DOT__dc__DOT__u_addr = VL_RAND_RESET_I(29);
    vlSelf->sh4_top__DOT__dc__DOT__tag_q = VL_RAND_RESET_I(16);
    vlSelf->sh4_top__DOT__dc__DOT__tag_we = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__tag_wa = VL_RAND_RESET_I(9);
    vlSelf->sh4_top__DOT__dc__DOT__tag_wd = VL_RAND_RESET_I(16);
    vlSelf->sh4_top__DOT__dc__DOT__ev_q = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__dc__DOT__od_q = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__dc__DOT__dw_en_ev = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__dw_en_od = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__dw_wa = VL_RAND_RESET_I(11);
    vlSelf->sh4_top__DOT__dc__DOT__dw_wd_ev = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__dc__DOT__dw_wd_od = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__dc__DOT__dw_be_ev = VL_RAND_RESET_I(4);
    vlSelf->sh4_top__DOT__dc__DOT__dw_be_od = VL_RAND_RESET_I(4);
    vlSelf->sh4_top__DOT__dc__DOT__tag_hit = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->sh4_top__DOT__dc__DOT__sq[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->sh4_top__DOT__dc__DOT__sq_st = VL_RAND_RESET_I(3);
    vlSelf->sh4_top__DOT__dc__DOT__sq_sel = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__sq_dest = VL_RAND_RESET_I(29);
    for (int __Vi0 = 0; __Vi0 < 8; ++__Vi0) {
        vlSelf->sh4_top__DOT__dc__DOT__wf[__Vi0] = VL_RAND_RESET_Q(63);
    }
    vlSelf->sh4_top__DOT__dc__DOT__wf_w = VL_RAND_RESET_I(3);
    vlSelf->sh4_top__DOT__dc__DOT__wf_r = VL_RAND_RESET_I(3);
    vlSelf->sh4_top__DOT__dc__DOT__wf_n = VL_RAND_RESET_I(4);
    vlSelf->sh4_top__DOT__dc__DOT__push = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__pop = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__wf_head = VL_RAND_RESET_Q(63);
    vlSelf->sh4_top__DOT__dc__DOT__st_commit = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__ocbi_commit = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__st_hit = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__lst_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__lst_line = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__lst_a = VL_RAND_RESET_I(29);
    vlSelf->sh4_top__DOT__dc__DOT__conflict = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__ub_v = VL_RAND_RESET_I(2);
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->sh4_top__DOT__dc__DOT__ub_a[__Vi0] = VL_RAND_RESET_I(27);
    }
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->sh4_top__DOT__dc__DOT__ub_d[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->sh4_top__DOT__dc__DOT__ub_w = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__sq_beat_addr = VL_RAND_RESET_I(29);
    vlSelf->sh4_top__DOT__dc__DOT__sq_beat_data = VL_RAND_RESET_Q(64);
    vlSelf->sh4_top__DOT__dc__DOT__c_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__o_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__o_burst = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__o_last = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__o_addr = VL_RAND_RESET_I(29);
    vlSelf->sh4_top__DOT__dc__DOT__o_data = VL_RAND_RESET_Q(64);
    vlSelf->sh4_top__DOT__dc__DOT__o_be = VL_RAND_RESET_I(8);
    vlSelf->sh4_top__DOT__dc__DOT__load_o = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT__take = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT____VdfgExtracted_h0bdea7aa__0 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT____VdfgExtracted_h503d5018__0 = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__dc__DOT____VdfgTmp_h3a196246__0 = 0;
    vlSelf->sh4_top__DOT__dc__DOT____VdfgTmp_hf5a78ebd__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 512; ++__Vi0) {
        vlSelf->sh4_top__DOT__dc__DOT__tags__DOT__mem[__Vi0] = VL_RAND_RESET_I(16);
    }
    for (int __Vi0 = 0; __Vi0 < 2048; ++__Vi0) {
        vlSelf->sh4_top__DOT__dc__DOT__data_ev__DOT__mem[__Vi0] = VL_RAND_RESET_I(32);
    }
    for (int __Vi0 = 0; __Vi0 < 2048; ++__Vi0) {
        vlSelf->sh4_top__DOT__dc__DOT__data_od__DOT__mem[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->sh4_top__DOT__ic__DOT__st = VL_RAND_RESET_I(3);
    vlSelf->sh4_top__DOT__ic__DOT__a_v = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__ic__DOT__a_addr = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__ic__DOT__a_tag = VL_RAND_RESET_I(3);
    vlSelf->sh4_top__DOT__ic__DOT__a_cacheable = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__ic__DOT__a_fill = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__ic__DOT__inv_cnt = VL_RAND_RESET_I(8);
    vlSelf->sh4_top__DOT__ic__DOT__beat = VL_RAND_RESET_I(2);
    vlSelf->sh4_top__DOT__ic__DOT__ubuf = VL_RAND_RESET_Q(64);
    vlSelf->sh4_top__DOT__ic__DOT__ici_pend = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__ic__DOT__ra_addr = VL_RAND_RESET_I(32);
    vlSelf->sh4_top__DOT__ic__DOT__tag_q = VL_RAND_RESET_I(17);
    vlSelf->sh4_top__DOT__ic__DOT__data_q = VL_RAND_RESET_Q(64);
    vlSelf->sh4_top__DOT__ic__DOT__tag_we = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__ic__DOT__tag_wa = VL_RAND_RESET_I(8);
    vlSelf->sh4_top__DOT__ic__DOT__tag_wd = VL_RAND_RESET_I(17);
    vlSelf->sh4_top__DOT__ic__DOT__d_we = VL_RAND_RESET_I(1);
    vlSelf->sh4_top__DOT__ic__DOT__d_wa = VL_RAND_RESET_I(10);
    vlSelf->sh4_top__DOT__ic__DOT__hit = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 256; ++__Vi0) {
        vlSelf->sh4_top__DOT__ic__DOT__tags__DOT__mem[__Vi0] = VL_RAND_RESET_I(17);
    }
    vlSelf->sh4_top__DOT__ic__DOT__tags__DOT____Vlvbound_h061519da__0 = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 1024; ++__Vi0) {
        vlSelf->sh4_top__DOT__ic__DOT__data__DOT__mem[__Vi0] = VL_RAND_RESET_Q(64);
    }
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__Vfuncout = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(152, vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__2__u);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__Vfuncout = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(152, vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__3__u);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__22__Vfuncout = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(152, vlSelf->__Vfunc_sh4_top__DOT__core__DOT__touches_t__22__u);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__Vfuncout = VL_RAND_RESET_I(12);
    VL_RAND_RESET_W(152, vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__u);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__cr_wmask__23__mk = VL_RAND_RESET_I(12);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__Vfuncout = VL_RAND_RESET_I(2);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__idx = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__ex_w0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__ex_i0 = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__mp0 = VL_RAND_RESET_Q(39);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__mp1 = VL_RAND_RESET_Q(39);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__s_m0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__s_w1 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__24__s_w0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__Vfuncout = VL_RAND_RESET_I(2);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__idx = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__ex_w0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__ex_i0 = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__mp0 = VL_RAND_RESET_Q(39);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__mp1 = VL_RAND_RESET_Q(39);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__s_m0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__s_w1 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__25__s_w0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__Vfuncout = VL_RAND_RESET_I(2);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__idx = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__ex_w0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__ex_i0 = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__mp0 = VL_RAND_RESET_Q(39);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__mp1 = VL_RAND_RESET_Q(39);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__s_m0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__s_w1 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__26__s_w0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__Vfuncout = VL_RAND_RESET_I(2);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__idx = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__ex_w0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__ex_i0 = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__mp0 = VL_RAND_RESET_Q(39);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__mp1 = VL_RAND_RESET_Q(39);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__s_m0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__s_w1 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__fsel__27__s_w0 = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__Vfuncout = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(152, vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__28__u);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__29__Vfuncout = VL_RAND_RESET_I(16);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__29__x = VL_RAND_RESET_I(16);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__30__Vfuncout = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__30__x = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__32__Vfuncout = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(152, vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__32__u);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__33__Vfuncout = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(152, vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__33__u);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__35__Vfuncout = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(152, vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__35__u);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__36__Vfuncout = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(152, vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__36__u);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__37__Vfuncout = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(152, vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__37__u);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__38__Vfuncout = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(152, vlSelf->__Vfunc_sh4_top__DOT__core__DOT__is_memop__38__u);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__40__Vfuncout = VL_RAND_RESET_I(16);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__40__x = VL_RAND_RESET_I(16);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__41__Vfuncout = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__41__x = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__42__Vfuncout = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap32__42__x = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__Vfuncout = VL_RAND_RESET_I(16);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__bswap16__43__x = VL_RAND_RESET_I(16);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__Vfuncout = VL_RAND_RESET_I(1);
    VL_RAND_RESET_W(152, vlSelf->__Vfunc_sh4_top__DOT__core__DOT__srw_of__47__u);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__Vfuncout = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__48__x = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__Vfuncout = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__alu__DOT__rev__49__x = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__50__Vfuncout = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__50__f = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__50__frb = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__51__Vfuncout = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__51__f = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__51__frb = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__52__Vfuncout = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__52__f = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__52__frb = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__53__Vfuncout = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__53__f = VL_RAND_RESET_I(5);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__phys__53__frb = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_d2s__55__ex = VL_RAND_RESET_I(13);
    vlSelf->__Vfunc_d2s__55__rp = VL_RAND_RESET_Q(38);
    vlSelf->__Vfunc_rnd_pack__56__Vfuncout = VL_RAND_RESET_Q(38);
    vlSelf->__Vfunc_rnd_pack__56__s = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_rnd_pack__56__ex = VL_RAND_RESET_I(10);
    vlSelf->__Vfunc_rnd_pack__56__m24 = VL_RAND_RESET_I(24);
    vlSelf->__Vfunc_rnd_pack__56__guard = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_rnd_pack__56__sticky = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_rnd_pack__56__rm = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_rnd_pack__56__up = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_rnd_pack__56__carry = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_rnd_pack__56__mr = VL_RAND_RESET_I(24);
    vlSelf->__Vfunc_rnd_pack__56__e6 = VL_RAND_RESET_I(10);
    vlSelf->__Vfunc_rnd_pack__56__fl = VL_RAND_RESET_I(6);
    vlSelf->__Vfunc_rnd_pack__56__res = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_d2s__57__ex = VL_RAND_RESET_I(13);
    vlSelf->__Vfunc_d2s__57__rp = VL_RAND_RESET_Q(38);
    vlSelf->__Vfunc_rnd_pack__58__Vfuncout = VL_RAND_RESET_Q(38);
    vlSelf->__Vfunc_rnd_pack__58__s = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_rnd_pack__58__ex = VL_RAND_RESET_I(10);
    vlSelf->__Vfunc_rnd_pack__58__m24 = VL_RAND_RESET_I(24);
    vlSelf->__Vfunc_rnd_pack__58__guard = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_rnd_pack__58__sticky = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_rnd_pack__58__rm = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_rnd_pack__58__up = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_rnd_pack__58__carry = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_rnd_pack__58__mr = VL_RAND_RESET_I(24);
    vlSelf->__Vfunc_rnd_pack__58__e6 = VL_RAND_RESET_I(10);
    vlSelf->__Vfunc_rnd_pack__58__fl = VL_RAND_RESET_I(6);
    vlSelf->__Vfunc_rnd_pack__58__res = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_s2d__59__Vfuncout = VL_RAND_RESET_Q(64);
    vlSelf->__Vfunc_s2d__59__ed = VL_RAND_RESET_I(11);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__Vfuncout = VL_RAND_RESET_I(3);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__x = VL_RAND_RESET_I(32);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__dn = VL_RAND_RESET_I(1);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__e = VL_RAND_RESET_I(8);
    vlSelf->__Vfunc_sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__kind__114__f = VL_RAND_RESET_I(23);
    vlSelf->__Vfunc_kind__120__Vfuncout = VL_RAND_RESET_I(3);
    VL_RAND_RESET_W(343, vlSelf->__Vdly__sh4_top__DOT__core__DOT__e);
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__rp_wait = VL_RAND_RESET_I(1);
    vlSelf->__Vdly__sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__dt_v = VL_RAND_RESET_I(1);
    vlSelf->__Vdly__sh4_top__DOT__dc__DOT__st = VL_RAND_RESET_I(3);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = VL_RAND_RESET_I(1);
}
