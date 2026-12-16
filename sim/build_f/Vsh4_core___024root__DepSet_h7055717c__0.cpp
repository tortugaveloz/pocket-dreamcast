// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsh4_core.h for the primary calling header

#include "Vsh4_core__pch.h"
#include "Vsh4_core__Syms.h"
#include "Vsh4_core___024root.h"

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsh4_core___024root___dump_triggers__ico(Vsh4_core___024root* vlSelf);
#endif  // VL_DEBUG

void Vsh4_core___024root___eval_triggers__ico(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___eval_triggers__ico\n"); );
    // Body
    vlSelf->__VicoTriggered.set(0U, (IData)(vlSelf->__VicoFirstIteration));
    vlSelf->__VicoTriggered.set(1U, ((IData)(vlSelf->sh4_core__DOT__jp_iss) 
                                     != (IData)(vlSelf->__Vtrigprevexpr___TOP__sh4_core__DOT__jp_iss__1)));
    vlSelf->__Vtrigprevexpr___TOP__sh4_core__DOT__jp_iss__1 
        = vlSelf->sh4_core__DOT__jp_iss;
    if (VL_UNLIKELY((1U & (~ (IData)(vlSelf->__VicoDidInit))))) {
        vlSelf->__VicoDidInit = 1U;
        vlSelf->__VicoTriggered.set(1U, 1U);
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vsh4_core___024root___dump_triggers__ico(vlSelf);
    }
#endif
}

extern const VlUnpacked<CData/*3:0*/, 256> Vsh4_core__ConstPool__TABLE_h33e6a93a_0;
extern const VlUnpacked<CData/*3:0*/, 256> Vsh4_core__ConstPool__TABLE_h9ec8c87a_0;
extern const VlUnpacked<CData/*3:0*/, 256> Vsh4_core__ConstPool__TABLE_h55ef861a_0;
extern const VlUnpacked<CData/*3:0*/, 256> Vsh4_core__ConstPool__TABLE_h105c4950_0;
extern const VlWide<9>/*287:0*/ Vsh4_core__ConstPool__CONST_hed984950_0;

VL_INLINE_OPT void Vsh4_core___024root___ico_sequent__TOP__1(Vsh4_core___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsh4_core__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsh4_core___024root___ico_sequent__TOP__1\n"); );
    // Init
    CData/*0:0*/ sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__i_iss;
    sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__i_iss = 0;
    CData/*0:0*/ sh4_core__DOT____VdfgTmp_h147b1e0d__0;
    sh4_core__DOT____VdfgTmp_h147b1e0d__0 = 0;
    CData/*0:0*/ sh4_core__DOT____VdfgTmp_hb000d10b__0;
    sh4_core__DOT____VdfgTmp_hb000d10b__0 = 0;
    CData/*0:0*/ sh4_core__DOT____VdfgTmp_h9e99f2b2__0;
    sh4_core__DOT____VdfgTmp_h9e99f2b2__0 = 0;
    CData/*0:0*/ sh4_core__DOT____VdfgTmp_hf0dd904f__0;
    sh4_core__DOT____VdfgTmp_hf0dd904f__0 = 0;
    CData/*0:0*/ sh4_core__DOT____VdfgTmp_h33a190ff__0;
    sh4_core__DOT____VdfgTmp_h33a190ff__0 = 0;
    CData/*0:0*/ sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_hbd2483f0__0;
    sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_hbd2483f0__0 = 0;
    CData/*0:0*/ sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_h17bef6e3__0;
    sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_h17bef6e3__0 = 0;
    VlWide<9>/*273:0*/ __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout;
    VL_ZERO_W(274, __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout);
    VlWide<5>/*143:0*/ __Vfunc_sh4_core__DOT__mk_ent__2__uu;
    VL_ZERO_W(144, __Vfunc_sh4_core__DOT__mk_ent__2__uu);
    CData/*0:0*/ __Vfunc_sh4_core__DOT__mk_ent__2__bank;
    __Vfunc_sh4_core__DOT__mk_ent__2__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__mk_ent__2__pr;
    __Vfunc_sh4_core__DOT__mk_ent__2__pr = 0;
    VlWide<9>/*273:0*/ __Vfunc_sh4_core__DOT__mk_ent__2__r;
    VL_ZERO_W(274, __Vfunc_sh4_core__DOT__mk_ent__2__r);
    CData/*2:0*/ __Vfunc_sh4_core__DOT__mk_frf__3__Vfuncout;
    __Vfunc_sh4_core__DOT__mk_frf__3__Vfuncout = 0;
    VlWide<5>/*143:0*/ __Vfunc_sh4_core__DOT__mk_frf__3__uu;
    VL_ZERO_W(144, __Vfunc_sh4_core__DOT__mk_frf__3__uu);
    CData/*0:0*/ __Vfunc_sh4_core__DOT__mk_frf__3__pr;
    __Vfunc_sh4_core__DOT__mk_frf__3__pr = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__mk_frf__3__dbl;
    __Vfunc_sh4_core__DOT__mk_frf__3__dbl = 0;
    SData/*11:0*/ __Vfunc_cr_rmask__4__Vfuncout;
    __Vfunc_cr_rmask__4__Vfuncout = 0;
    VlWide<5>/*143:0*/ __Vfunc_cr_rmask__4__u;
    VL_ZERO_W(144, __Vfunc_cr_rmask__4__u);
    SData/*11:0*/ __Vfunc_cr_rmask__4__mk;
    __Vfunc_cr_rmask__4__mk = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__srw_of__5__Vfuncout;
    __Vfunc_sh4_core__DOT__srw_of__5__Vfuncout = 0;
    VlWide<5>/*143:0*/ __Vfunc_sh4_core__DOT__srw_of__5__u;
    VL_ZERO_W(144, __Vfunc_sh4_core__DOT__srw_of__5__u);
    CData/*0:0*/ __Vfunc_sh4_core__DOT__touches_t__6__Vfuncout;
    __Vfunc_sh4_core__DOT__touches_t__6__Vfuncout = 0;
    VlWide<5>/*143:0*/ __Vfunc_sh4_core__DOT__touches_t__6__u;
    VL_ZERO_W(144, __Vfunc_sh4_core__DOT__touches_t__6__u);
    CData/*4:0*/ __Vfunc_sh4_core__DOT__phys__9__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__9__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_core__DOT__phys__9__r;
    __Vfunc_sh4_core__DOT__phys__9__r = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__9__bank;
    __Vfunc_sh4_core__DOT__phys__9__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__9__b;
    __Vfunc_sh4_core__DOT__phys__9__b = 0;
    CData/*4:0*/ __Vfunc_sh4_core__DOT__phys__10__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__10__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_core__DOT__phys__10__r;
    __Vfunc_sh4_core__DOT__phys__10__r = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__10__bank;
    __Vfunc_sh4_core__DOT__phys__10__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__10__b;
    __Vfunc_sh4_core__DOT__phys__10__b = 0;
    CData/*4:0*/ __Vfunc_sh4_core__DOT__phys__11__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__11__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__11__bank;
    __Vfunc_sh4_core__DOT__phys__11__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__11__b;
    __Vfunc_sh4_core__DOT__phys__11__b = 0;
    CData/*4:0*/ __Vfunc_sh4_core__DOT__phys__12__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__12__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_core__DOT__phys__12__r;
    __Vfunc_sh4_core__DOT__phys__12__r = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__12__bank;
    __Vfunc_sh4_core__DOT__phys__12__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__12__b;
    __Vfunc_sh4_core__DOT__phys__12__b = 0;
    CData/*4:0*/ __Vfunc_sh4_core__DOT__phys__13__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__13__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_core__DOT__phys__13__r;
    __Vfunc_sh4_core__DOT__phys__13__r = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__13__bank;
    __Vfunc_sh4_core__DOT__phys__13__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__13__b;
    __Vfunc_sh4_core__DOT__phys__13__b = 0;
    VlWide<9>/*273:0*/ __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout;
    VL_ZERO_W(274, __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout);
    VlWide<5>/*143:0*/ __Vfunc_sh4_core__DOT__mk_ent__14__uu;
    VL_ZERO_W(144, __Vfunc_sh4_core__DOT__mk_ent__14__uu);
    CData/*0:0*/ __Vfunc_sh4_core__DOT__mk_ent__14__bank;
    __Vfunc_sh4_core__DOT__mk_ent__14__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__mk_ent__14__pr;
    __Vfunc_sh4_core__DOT__mk_ent__14__pr = 0;
    VlWide<9>/*273:0*/ __Vfunc_sh4_core__DOT__mk_ent__14__r;
    VL_ZERO_W(274, __Vfunc_sh4_core__DOT__mk_ent__14__r);
    CData/*2:0*/ __Vfunc_sh4_core__DOT__mk_frf__15__Vfuncout;
    __Vfunc_sh4_core__DOT__mk_frf__15__Vfuncout = 0;
    VlWide<5>/*143:0*/ __Vfunc_sh4_core__DOT__mk_frf__15__uu;
    VL_ZERO_W(144, __Vfunc_sh4_core__DOT__mk_frf__15__uu);
    CData/*0:0*/ __Vfunc_sh4_core__DOT__mk_frf__15__pr;
    __Vfunc_sh4_core__DOT__mk_frf__15__pr = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__mk_frf__15__dbl;
    __Vfunc_sh4_core__DOT__mk_frf__15__dbl = 0;
    SData/*11:0*/ __Vfunc_cr_rmask__16__Vfuncout;
    __Vfunc_cr_rmask__16__Vfuncout = 0;
    VlWide<5>/*143:0*/ __Vfunc_cr_rmask__16__u;
    VL_ZERO_W(144, __Vfunc_cr_rmask__16__u);
    SData/*11:0*/ __Vfunc_cr_rmask__16__mk;
    __Vfunc_cr_rmask__16__mk = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__srw_of__17__Vfuncout;
    __Vfunc_sh4_core__DOT__srw_of__17__Vfuncout = 0;
    VlWide<5>/*143:0*/ __Vfunc_sh4_core__DOT__srw_of__17__u;
    VL_ZERO_W(144, __Vfunc_sh4_core__DOT__srw_of__17__u);
    CData/*0:0*/ __Vfunc_sh4_core__DOT__touches_t__18__Vfuncout;
    __Vfunc_sh4_core__DOT__touches_t__18__Vfuncout = 0;
    VlWide<5>/*143:0*/ __Vfunc_sh4_core__DOT__touches_t__18__u;
    VL_ZERO_W(144, __Vfunc_sh4_core__DOT__touches_t__18__u);
    CData/*4:0*/ __Vfunc_sh4_core__DOT__phys__21__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__21__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_core__DOT__phys__21__r;
    __Vfunc_sh4_core__DOT__phys__21__r = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__21__bank;
    __Vfunc_sh4_core__DOT__phys__21__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__21__b;
    __Vfunc_sh4_core__DOT__phys__21__b = 0;
    CData/*4:0*/ __Vfunc_sh4_core__DOT__phys__22__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__22__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_core__DOT__phys__22__r;
    __Vfunc_sh4_core__DOT__phys__22__r = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__22__bank;
    __Vfunc_sh4_core__DOT__phys__22__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__22__b;
    __Vfunc_sh4_core__DOT__phys__22__b = 0;
    CData/*4:0*/ __Vfunc_sh4_core__DOT__phys__23__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__23__Vfuncout = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__23__bank;
    __Vfunc_sh4_core__DOT__phys__23__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__23__b;
    __Vfunc_sh4_core__DOT__phys__23__b = 0;
    CData/*4:0*/ __Vfunc_sh4_core__DOT__phys__24__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__24__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_core__DOT__phys__24__r;
    __Vfunc_sh4_core__DOT__phys__24__r = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__24__bank;
    __Vfunc_sh4_core__DOT__phys__24__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__24__b;
    __Vfunc_sh4_core__DOT__phys__24__b = 0;
    CData/*4:0*/ __Vfunc_sh4_core__DOT__phys__25__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__25__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_core__DOT__phys__25__r;
    __Vfunc_sh4_core__DOT__phys__25__r = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__25__bank;
    __Vfunc_sh4_core__DOT__phys__25__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__25__b;
    __Vfunc_sh4_core__DOT__phys__25__b = 0;
    SData/*11:0*/ __Vfunc_crm_of__26__Vfuncout;
    __Vfunc_crm_of__26__Vfuncout = 0;
    SData/*15:0*/ __Vfunc_crm_of__26__x;
    __Vfunc_crm_of__26__x = 0;
    CData/*2:0*/ __Vfunc_crm_of__26__step;
    __Vfunc_crm_of__26__step = 0;
    SData/*11:0*/ __Vfunc_crm_of__26__mk;
    __Vfunc_crm_of__26__mk = 0;
    CData/*3:0*/ __Vfunc_crm_of__26__cs;
    __Vfunc_crm_of__26__cs = 0;
    CData/*3:0*/ __Vfunc_crm_of__26__cl;
    __Vfunc_crm_of__26__cl = 0;
    CData/*4:0*/ __Vfunc_sh4_core__DOT__phys__27__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__27__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_core__DOT__phys__27__r;
    __Vfunc_sh4_core__DOT__phys__27__r = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__27__bank;
    __Vfunc_sh4_core__DOT__phys__27__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__27__b;
    __Vfunc_sh4_core__DOT__phys__27__b = 0;
    CData/*5:0*/ __Vfunc_ra_of__28__Vfuncout;
    __Vfunc_ra_of__28__Vfuncout = 0;
    SData/*15:0*/ __Vfunc_ra_of__28__x;
    __Vfunc_ra_of__28__x = 0;
    CData/*2:0*/ __Vfunc_ra_of__28__step;
    __Vfunc_ra_of__28__step = 0;
    CData/*0:0*/ __Vfunc_ra_of__28__sz;
    __Vfunc_ra_of__28__sz = 0;
    CData/*5:0*/ __Vfunc_ra_of__28__rn;
    __Vfunc_ra_of__28__rn = 0;
    CData/*5:0*/ __Vfunc_ra_of__28__rm;
    __Vfunc_ra_of__28__rm = 0;
    CData/*5:0*/ __Vfunc_ra_of__28__t1;
    __Vfunc_ra_of__28__t1 = 0;
    CData/*5:0*/ __Vfunc_ra_of__28__r0;
    __Vfunc_ra_of__28__r0 = 0;
    CData/*4:0*/ __Vfunc_sh4_core__DOT__phys__29__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__29__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_core__DOT__phys__29__r;
    __Vfunc_sh4_core__DOT__phys__29__r = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__29__bank;
    __Vfunc_sh4_core__DOT__phys__29__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__29__b;
    __Vfunc_sh4_core__DOT__phys__29__b = 0;
    CData/*5:0*/ __Vfunc_rb_of__30__Vfuncout;
    __Vfunc_rb_of__30__Vfuncout = 0;
    SData/*15:0*/ __Vfunc_rb_of__30__x;
    __Vfunc_rb_of__30__x = 0;
    CData/*2:0*/ __Vfunc_rb_of__30__step;
    __Vfunc_rb_of__30__step = 0;
    CData/*5:0*/ __Vfunc_rb_of__30__rn;
    __Vfunc_rb_of__30__rn = 0;
    CData/*5:0*/ __Vfunc_rb_of__30__rm;
    __Vfunc_rb_of__30__rm = 0;
    CData/*5:0*/ __Vfunc_rb_of__30__t1;
    __Vfunc_rb_of__30__t1 = 0;
    CData/*5:0*/ __Vfunc_rb_of__30__t2;
    __Vfunc_rb_of__30__t2 = 0;
    CData/*5:0*/ __Vfunc_rb_of__30__rbk;
    __Vfunc_rb_of__30__rbk = 0;
    CData/*4:0*/ __Vfunc_sh4_core__DOT__phys__31__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__31__Vfuncout = 0;
    CData/*5:0*/ __Vfunc_sh4_core__DOT__phys__31__r;
    __Vfunc_sh4_core__DOT__phys__31__r = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__31__bank;
    __Vfunc_sh4_core__DOT__phys__31__bank = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__phys__31__b;
    __Vfunc_sh4_core__DOT__phys__31__b = 0;
    CData/*5:0*/ __Vfunc_wd0_of__32__Vfuncout;
    __Vfunc_wd0_of__32__Vfuncout = 0;
    SData/*15:0*/ __Vfunc_wd0_of__32__x;
    __Vfunc_wd0_of__32__x = 0;
    CData/*2:0*/ __Vfunc_wd0_of__32__step;
    __Vfunc_wd0_of__32__step = 0;
    CData/*5:0*/ __Vfunc_wd0_of__32__rn;
    __Vfunc_wd0_of__32__rn = 0;
    CData/*5:0*/ __Vfunc_wd0_of__32__rm;
    __Vfunc_wd0_of__32__rm = 0;
    CData/*5:0*/ __Vfunc_wd0_of__32__t1;
    __Vfunc_wd0_of__32__t1 = 0;
    CData/*5:0*/ __Vfunc_wd0_of__32__r0;
    __Vfunc_wd0_of__32__r0 = 0;
    CData/*5:0*/ __Vfunc_wd0_of__32__rbk;
    __Vfunc_wd0_of__32__rbk = 0;
    CData/*0:0*/ __Vfunc_sh4_core__DOT__is_memop__52__Vfuncout;
    __Vfunc_sh4_core__DOT__is_memop__52__Vfuncout = 0;
    VlWide<5>/*143:0*/ __Vfunc_sh4_core__DOT__is_memop__52__u;
    VL_ZERO_W(144, __Vfunc_sh4_core__DOT__is_memop__52__u);
    CData/*0:0*/ __Vfunc_sh4_core__DOT__srw_of__57__Vfuncout;
    __Vfunc_sh4_core__DOT__srw_of__57__Vfuncout = 0;
    VlWide<5>/*143:0*/ __Vfunc_sh4_core__DOT__srw_of__57__u;
    VL_ZERO_W(144, __Vfunc_sh4_core__DOT__srw_of__57__u);
    CData/*7:0*/ __Vtableidx1;
    __Vtableidx1 = 0;
    IData/*31:0*/ __Vtemp_29;
    // Body
    vlSelf->sh4_core__DOT__mul_wr_h = ((IData)(vlSelf->sh4_core__DOT__ok) 
                                       & (0x1700U == 
                                          (0x1f00U 
                                           & vlSelf->sh4_core__DOT__m[0U])));
    vlSelf->sh4_core__DOT__mul_wr_l = ((IData)(vlSelf->sh4_core__DOT__ok) 
                                       & (0x1800U == 
                                          (0x1f00U 
                                           & vlSelf->sh4_core__DOT__m[0U])));
    vlSelf->creg_re = ((IData)(vlSelf->sh4_core__DOT__ok) 
                       & ((vlSelf->sh4_core__DOT__m[1U] 
                           >> 6U) & (IData)(vlSelf->sh4_core__DOT__m_creg)));
    vlSelf->sh4_core__DOT__fpul_wr = ((IData)(vlSelf->sh4_core__DOT__ok) 
                                      & (0x1a00U == 
                                         (0x1f00U & 
                                          vlSelf->sh4_core__DOT__m[0U])));
    vlSelf->sh4_core__DOT__fpscr_wr = ((IData)(vlSelf->sh4_core__DOT__ok) 
                                       & (0x1b00U == 
                                          (0x1f00U 
                                           & vlSelf->sh4_core__DOT__m[0U])));
    vlSelf->sh4_core__DOT____VdfgTmp_h6f2b929d__0 = 
        ((IData)(vlSelf->sh4_core__DOT__ok) & (vlSelf->sh4_core__DOT__m[2U] 
                                               >> 6U));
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
    sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_hbd2483f0__0 
        = ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_h28b24733__0) 
           | (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__i_isb));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__dbg_hz 
        = ((((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__hz_c) 
             & ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_h28b24733__0) 
                & ((~ (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__hz_r)) 
                   & ((~ (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__hz_u)) 
                      & (~ (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__xb)))))) 
            << 3U) | ((((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_h878235b8__0) 
                        & ((~ (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__xb)) 
                           & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_h28b24733__0))) 
                       << 2U) | ((((~ (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__xb)) 
                                   & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_h603ab3a2__0)) 
                                  << 1U) | ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__xb) 
                                            & (0U != 
                                               (7U 
                                                & (vlSelf->sh4_core__DOT__ib0[6U] 
                                                   >> 2U)))))));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__hz 
        = ((0U != (7U & (vlSelf->sh4_core__DOT__ib0[6U] 
                         >> 2U))) & (((~ (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__ov_pass)) 
                                      & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__xb)) 
                                     | ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__bg_iss_q) 
                                        | ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_h603ab3a2__0) 
                                           | ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_h28b24733__0) 
                                              & ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_h878235b8__0) 
                                                 | (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__hz_c)))))));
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
    __Vtemp_29 = (vlSelf->sh4_core__DOT__alu__DOT__fres 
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
    vlSelf->sh4_core__DOT__alu__DOT__fres = __Vtemp_29;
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
    vlSelf->sh4_core__DOT__dtb = ((IData)(vlSelf->sh4_core__DOT__dq_v) 
                                  & ((~ (IData)(vlSelf->sh4_core__DOT__srw_pend)) 
                                     & ((IData)(vlSelf->sh4_core__DOT__sz_ok) 
                                        & ((~ (IData)(vlSelf->sh4_core__DOT__x_busy_q)) 
                                           & ((~ (IData)(vlSelf->sh4_core__DOT__rp_fe)) 
                                              & (~ (IData)(vlSelf->sh4_core__DOT__rp_v)))))));
    vlSelf->sh4_core__DOT__kd = ((IData)(vlSelf->sh4_core__DOT__dqds) 
                                 & ((IData)(vlSelf->sh4_core__DOT__rr_keep) 
                                    & ((~ (IData)(vlSelf->sh4_core__DOT__x_fire_q)) 
                                       & ((~ (IData)(vlSelf->sh4_core__DOT__rp_v)) 
                                          & ((~ (IData)(vlSelf->sh4_core__DOT__dbg_ib0_v)) 
                                             | (IData)(vlSelf->sh4_core__DOT__k0))))));
    vlSelf->sh4_core__DOT__irq_hold = ((IData)(vlSelf->sh4_core__DOT__irq_ok_r) 
                                       & ((~ (IData)(vlSelf->sh4_core__DOT__x_busy_q)) 
                                          & (IData)(vlSelf->sh4_core__DOT__boundary)));
    vlSelf->sh4_core__DOT__alu_shd = vlSelf->sh4_core__DOT__alu__DOT__res_shd;
    vlSelf->sh4_core__DOT__dec__DOT__seq_last = 0U;
    vlSelf->sh4_core__DOT__dec__DOT__s[0U] = 0U;
    vlSelf->sh4_core__DOT__dec__DOT__s[1U] = 0U;
    vlSelf->sh4_core__DOT__dec__DOT__s[2U] = 0U;
    vlSelf->sh4_core__DOT__dec__DOT__s[3U] = 0U;
    vlSelf->sh4_core__DOT__dec__DOT__s[4U] = 0U;
    vlSelf->sh4_core__DOT__dec__DOT__s[4U] = (0xa00U 
                                              | (0xf1ffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
    if ((0x80U & vlSelf->sh4_core__DOT__dec__DOT__d[4U])) {
        if ((0x40U & vlSelf->sh4_core__DOT__dec__DOT__d[4U])) {
            if ((0x20U & vlSelf->sh4_core__DOT__dec__DOT__d[4U])) {
                if ((0x10U & vlSelf->sh4_core__DOT__dec__DOT__d[4U])) {
                    vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                        = (1U == (IData)(vlSelf->sh4_core__DOT__dec_step));
                    vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                        = (0x200U | (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = ((0xff807fffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                           | (0xffff8000U & (0x8000U 
                                             | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h5e5593d8__3) 
                                                << 0x10U))));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x80U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    if ((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                            = (0x29000000U | (0xc0ffffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                               | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__36) 
                                  << 0x17U));
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = (0x1000U | (0xffffc0ffU 
                                          & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                    } else {
                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                            = ((0xc0ffffffU & vlSelf->sh4_core__DOT__dec__DOT__s[2U]) 
                               | (((1U & (IData)(vlSelf->sh4_core__DOT__d_ir))
                                    ? 0x28U : 0x27U) 
                                  << 0x18U));
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = (0x8000000U | (0xe07fffffU 
                                             & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = ((0xffffc0ffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                               | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__37) 
                                  << 8U));
                    }
                } else if ((1U & vlSelf->sh4_core__DOT__dec__DOT__d[0U])) {
                    vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                        = (1U == (IData)(vlSelf->sh4_core__DOT__dec_step));
                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn 
                        = ((0x10U & ((IData)(vlSelf->sh4_core__DOT__d_ir) 
                                     >> 4U)) | (0xeU 
                                                & ((IData)(vlSelf->sh4_core__DOT__d_ir) 
                                                   >> 8U)));
                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm 
                        = ((0x10U & (IData)(vlSelf->sh4_core__DOT__d_ir)) 
                           | (0xeU & ((IData)(vlSelf->sh4_core__DOT__d_ir) 
                                      >> 4U)));
                    vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                        = (0xa00U | (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                        = (0x800000U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                    if ((8U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                        if ((1U & (~ ((IData)(vlSelf->sh4_core__DOT__d_ir) 
                                      >> 2U)))) {
                            vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                                = ((2U & (IData)(vlSelf->sh4_core__DOT__d_ir))
                                    ? ((7U == (0xfU 
                                               & (IData)(vlSelf->sh4_core__DOT__d_ir)))
                                        ? (2U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                        : (1U == (IData)(vlSelf->sh4_core__DOT__dec_step)))
                                    : (((9U == (0xfU 
                                                & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                                        | (6U == (0xfU 
                                                  & (IData)(vlSelf->sh4_core__DOT__d_ir))))
                                        ? (2U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                        : (1U == (IData)(vlSelf->sh4_core__DOT__dec_step))));
                        }
                        if ((4U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = (0x220000U | (0xffc1ffffU 
                                                & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = ((0xfffe0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                   | (0xfffff000U & 
                                      (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn) 
                                        << 0xcU) | 
                                       (0x1000U & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                   << 0xcU)))));
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = ((0xfffff07fU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                   | (0xffffff80U & 
                                      (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm) 
                                        << 7U) | (0x80U 
                                                  & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                     << 7U)))));
                        } else if ((2U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                            if (vlSelf->sh4_core__DOT__be_m) {
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                    = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm));
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                    = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm;
                            } else {
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                    = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm;
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                    = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm));
                            }
                            if (((7U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                                 & (0U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                                    = (0x200U | (0xf1ffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0x80000000U 
                                       | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0x1000000U | 
                                       (0xc0ffffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = ((0xe07fffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__44) 
                                          << 0x17U));
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0xff81ffffU 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x1080U | (0xffffc07fU 
                                                  & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                            } else {
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = (2U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = (0x320000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = (0x60000U | (0xfff8ffffU 
                                                   & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = ((0xe07fffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__45) 
                                          << 0x17U));
                                if ((0xbU == (0xfU 
                                              & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)
                                                : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)) 
                                              << 7U));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = (0x2000U 
                                           | (0xffff8fffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = ((0xffffc07fU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hab4f17e2__43) 
                                              << 7U));
                                } else if ((0xaU == 
                                            (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = ((0xffff8fffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                           | (((0U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0xcU));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = (0x4000000U 
                                           | (0xffffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                        = (0xff000000U 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                } else {
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = (0x8000000U 
                                           | (0xe07fffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                           | (((1U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = ((0xffff8fffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                           | (((1U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0xcU));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = (0x4000000U 
                                           | (0xffffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                        = (0xff000000U 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                }
                            }
                        } else {
                            if (vlSelf->sh4_core__DOT__be_m) {
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                    = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn));
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                    = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn;
                            } else {
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                    = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn;
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                    = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn));
                            }
                            if (((9U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                                 & (2U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                                    = (0x200U | (0xf1ffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0x80000000U 
                                       | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0x1000000U | 
                                       (0xc0ffffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = ((0xe07fffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__36) 
                                          << 0x17U));
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = (0x8800000U | 
                                       (0x7fffffU & 
                                        vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0xff000000U 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = ((0xffffc07fU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h5e5593d8__4) 
                                          << 7U));
                            } else if (((6U == (0xfU 
                                                & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                                        & (0U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                                    = (0x200U | (0xf1ffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0x80000000U 
                                       | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0x1000000U | 
                                       (0xc0ffffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = ((0xe07fffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__37) 
                                          << 0x17U));
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0xff81ffffU 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x1080U | (0xffffc07fU 
                                                  & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                            } else {
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = (4U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = (0x300000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = (0x80000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = (0x20000U | (0xfffcffffU 
                                                   & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = ((0xe07fffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__38) 
                                          << 0x17U));
                                if ((6U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = (0x8000000U 
                                           | (0xe07fffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                           | (((1U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = ((0xffff8fffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                           | (((1U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0xcU));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = (0x4000000U 
                                           | (0xffffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                        = (0xff000000U 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                } else {
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = ((0xffff8fffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                           | (((0U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0xcU));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = (0x4000000U 
                                           | (0xffffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                        = (0xff000000U 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                }
                            }
                        }
                    } else if ((4U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                        if ((2U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                            if ((1U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                                vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                                    = ((7U == (0xfU 
                                               & (IData)(vlSelf->sh4_core__DOT__d_ir)))
                                        ? (2U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                        : (1U == (IData)(vlSelf->sh4_core__DOT__dec_step)));
                                if (vlSelf->sh4_core__DOT__be_m) {
                                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                        = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm));
                                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                        = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm;
                                } else {
                                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                        = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm;
                                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                        = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm));
                                }
                                if (((7U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                                     & (0U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = (0xff7fffffU 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                                        = (0x200U | 
                                           (0xf1ffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                        = (0x80000000U 
                                           | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                        = (0x1000000U 
                                           | (0xc0ffffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = (0x10000U 
                                           | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = ((0xe07fffffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__44) 
                                              << 0x17U));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = (0x8000U 
                                           | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = (0xff81ffffU 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = (0x1080U 
                                           | (0xffffc07fU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                                } else {
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = (2U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = (0x320000U 
                                           | (0xffc1ffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = (0x60000U 
                                           | (0xfff8ffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = (0x10000U 
                                           | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = ((0xe07fffffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__45) 
                                              << 0x17U));
                                    if ((0xbU == (0xfU 
                                                  & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                            = ((0xfffff07fU 
                                                & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                               | (((0U 
                                                    == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                    ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)
                                                    : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)) 
                                                  << 7U));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                            = (0x2000U 
                                               | (0xffff8fffU 
                                                  & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                            = ((0xffffc07fU 
                                                & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                               | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hab4f17e2__43) 
                                                  << 7U));
                                    } else if ((0xaU 
                                                == 
                                                (0xfU 
                                                 & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                            = ((0xfffff07fU 
                                                & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                               | (((0U 
                                                    == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                    ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                                  << 7U));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                            = ((0xffff8fffU 
                                                & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                               | (((0U 
                                                    == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                    ? 0U
                                                    : 3U) 
                                                  << 0xcU));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                            = (0x4000000U 
                                               | (0xffffffU 
                                                  & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                            = (0xff000000U 
                                               & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                    } else {
                                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                            = (0x8000000U 
                                               | (0xe07fffffU 
                                                  & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                            = ((0xfffff07fU 
                                                & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                               | (((1U 
                                                    == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                    ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                                  << 7U));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                            = ((0xffff8fffU 
                                                & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                               | (((1U 
                                                    == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                    ? 0U
                                                    : 3U) 
                                                  << 0xcU));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                            = (0x4000000U 
                                               | (0xffffffU 
                                                  & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                            = (0xff000000U 
                                               & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                    }
                                }
                            } else {
                                vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                                    = (((9U == (0xfU 
                                                & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                                        | (6U == (0xfU 
                                                  & (IData)(vlSelf->sh4_core__DOT__d_ir))))
                                        ? (2U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                        : (1U == (IData)(vlSelf->sh4_core__DOT__dec_step)));
                                if (vlSelf->sh4_core__DOT__be_m) {
                                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                        = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn));
                                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                        = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn;
                                } else {
                                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                        = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn;
                                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                        = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn));
                                }
                                if (((9U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                                     & (2U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = (0xff7fffffU 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                                        = (0x200U | 
                                           (0xf1ffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                        = (0x80000000U 
                                           | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                        = (0x1000000U 
                                           | (0xc0ffffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = (0x10000U 
                                           | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = ((0xe07fffffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__36) 
                                              << 0x17U));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = (0x8800000U 
                                           | (0x7fffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                        = (0xff000000U 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = ((0xffffc07fU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h5e5593d8__4) 
                                              << 7U));
                                } else if (((6U == 
                                             (0xfU 
                                              & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                                            & (0U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = (0xff7fffffU 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                                        = (0x200U | 
                                           (0xf1ffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                        = (0x80000000U 
                                           | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                        = (0x1000000U 
                                           | (0xc0ffffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = (0x10000U 
                                           | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = ((0xe07fffffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__37) 
                                              << 0x17U));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = (0x8000U 
                                           | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = (0xff81ffffU 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = (0x1080U 
                                           | (0xffffc07fU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                                } else {
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = (4U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = (0x300000U 
                                           | (0xffc1ffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = (0x80000U 
                                           | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = (0x20000U 
                                           | (0xfffcffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = (0x10000U 
                                           | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = ((0xe07fffffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__38) 
                                              << 0x17U));
                                    if ((6U == (0xfU 
                                                & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                            = (0x8000000U 
                                               | (0xe07fffffU 
                                                  & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                            = ((0xfffe0fffU 
                                                & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                               | (((1U 
                                                    == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                    ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                                  << 0xcU));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                            = ((0xffff8fffU 
                                                & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                               | (((1U 
                                                    == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                    ? 0U
                                                    : 3U) 
                                                  << 0xcU));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                            = (0x4000000U 
                                               | (0xffffffU 
                                                  & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                            = (0xff000000U 
                                               & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                    } else {
                                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                            = ((0xfffe0fffU 
                                                & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                               | (((0U 
                                                    == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                    ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                                    : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                                  << 0xcU));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                            = ((0xffff8fffU 
                                                & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                               | (((0U 
                                                    == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                    ? 0U
                                                    : 3U) 
                                                  << 0xcU));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                            = (0x4000000U 
                                               | (0xffffffU 
                                                  & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                            = (0xff000000U 
                                               & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                    }
                                }
                            }
                        } else {
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = (0x220000U | (0xffc1ffffU 
                                                & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = ((0xfffe0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                   | (0xfffff000U & 
                                      (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn) 
                                        << 0xcU) | 
                                       (0x1000U & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                   << 0xcU)))));
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = ((0xfffff07fU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                   | (0xffffff80U & 
                                      (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm) 
                                        << 7U) | (0x80U 
                                                  & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                     << 7U)))));
                        }
                    } else {
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = (0x220000U | (0xffc1ffffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = ((0xfffe0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                               | (0xfffff000U & (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn) 
                                                  << 0xcU) 
                                                 | (0x1000U 
                                                    & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                       << 0xcU)))));
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = ((0xfffff07fU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                               | (0xffffff80U & (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm) 
                                                  << 7U) 
                                                 | (0x80U 
                                                    & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                       << 7U)))));
                    }
                }
            } else if ((1U & vlSelf->sh4_core__DOT__dec__DOT__d[0U])) {
                vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                    = (1U == (IData)(vlSelf->sh4_core__DOT__dec_step));
                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn 
                    = ((0x10U & ((IData)(vlSelf->sh4_core__DOT__d_ir) 
                                 >> 4U)) | (0xeU & 
                                            ((IData)(vlSelf->sh4_core__DOT__d_ir) 
                                             >> 8U)));
                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm 
                    = ((0x10U & (IData)(vlSelf->sh4_core__DOT__d_ir)) 
                       | (0xeU & ((IData)(vlSelf->sh4_core__DOT__d_ir) 
                                  >> 4U)));
                vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                    = (0xa00U | (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                    = (0x800000U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                if ((8U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                    if ((1U & (~ ((IData)(vlSelf->sh4_core__DOT__d_ir) 
                                  >> 2U)))) {
                        vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                            = ((2U & (IData)(vlSelf->sh4_core__DOT__d_ir))
                                ? ((7U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))
                                    ? (2U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                    : (1U == (IData)(vlSelf->sh4_core__DOT__dec_step)))
                                : (((9U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                                    | (6U == (0xfU 
                                              & (IData)(vlSelf->sh4_core__DOT__d_ir))))
                                    ? (2U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                    : (1U == (IData)(vlSelf->sh4_core__DOT__dec_step))));
                    }
                    if ((4U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = (0x220000U | (0xffc1ffffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = ((0xfffe0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                               | (0xfffff000U & (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn) 
                                                  << 0xcU) 
                                                 | (0x1000U 
                                                    & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                       << 0xcU)))));
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = ((0xfffff07fU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                               | (0xffffff80U & (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm) 
                                                  << 7U) 
                                                 | (0x80U 
                                                    & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                       << 7U)))));
                    } else if ((2U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                        if (vlSelf->sh4_core__DOT__be_m) {
                            vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm));
                            vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm;
                        } else {
                            vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm;
                            vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm));
                        }
                        if (((7U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                             & (0U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = (0xff7fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                                = (0x200U | (0xf1ffU 
                                             & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                = (0x1000000U | (0xc0ffffffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                   | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__44) 
                                      << 0x17U));
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = (0xff81ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = (0x1080U | (0xffffc07fU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                        } else {
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = (2U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = (0x320000U | (0xffc1ffffU 
                                                & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                = (0x60000U | (0xfff8ffffU 
                                               & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                   | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__45) 
                                      << 0x17U));
                            if ((0xbU == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = ((0xfffff07fU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                       | (((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                            ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)
                                            : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)) 
                                          << 7U));
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = (0x2000U | (0xffff8fffU 
                                                  & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = ((0xffffc07fU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hab4f17e2__43) 
                                          << 7U));
                            } else if ((0xaU == (0xfU 
                                                 & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = ((0xfffff07fU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                       | (((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                            ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                          << 7U));
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = ((0xffff8fffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                       | (((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                            ? 0U : 3U) 
                                          << 0xcU));
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = (0x4000000U | 
                                       (0xffffffU & 
                                        vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0xff000000U 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                            } else {
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x8000000U | 
                                       (0xe07fffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = ((0xfffff07fU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                       | (((1U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                            ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                          << 7U));
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = ((0xffff8fffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                       | (((1U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                            ? 0U : 3U) 
                                          << 0xcU));
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = (0x4000000U | 
                                       (0xffffffU & 
                                        vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0xff000000U 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                            }
                        }
                    } else {
                        if (vlSelf->sh4_core__DOT__be_m) {
                            vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn));
                            vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn;
                        } else {
                            vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn;
                            vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn));
                        }
                        if (((9U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                             & (2U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = (0xff7fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                                = (0x200U | (0xf1ffU 
                                             & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                = (0x1000000U | (0xc0ffffffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                   | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__36) 
                                      << 0x17U));
                            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                = (0x8800000U | (0x7fffffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                = (0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = ((0xffffc07fU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                   | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h5e5593d8__4) 
                                      << 7U));
                        } else if (((6U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                                    & (0U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = (0xff7fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                                = (0x200U | (0xf1ffU 
                                             & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                = (0x1000000U | (0xc0ffffffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                   | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__37) 
                                      << 0x17U));
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = (0xff81ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = (0x1080U | (0xffffc07fU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                        } else {
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = (4U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = (0x300000U | (0xffc1ffffU 
                                                & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                = (0x80000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                = (0x20000U | (0xfffcffffU 
                                               & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                   | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__38) 
                                      << 0x17U));
                            if ((6U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x8000000U | 
                                       (0xe07fffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = ((0xfffe0fffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                       | (((1U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                            ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                          << 0xcU));
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = ((0xffff8fffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                       | (((1U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                            ? 0U : 3U) 
                                          << 0xcU));
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = (0x4000000U | 
                                       (0xffffffU & 
                                        vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0xff000000U 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                            } else {
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = ((0xfffe0fffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                       | (((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                            ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                            : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                          << 0xcU));
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = ((0xffff8fffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                       | (((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                            ? 0U : 3U) 
                                          << 0xcU));
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = (0x4000000U | 
                                       (0xffffffU & 
                                        vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0xff000000U 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                            }
                        }
                    }
                } else if ((4U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                    if ((2U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                        if ((1U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                            vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                                = ((7U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))
                                    ? (2U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                    : (1U == (IData)(vlSelf->sh4_core__DOT__dec_step)));
                            if (vlSelf->sh4_core__DOT__be_m) {
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                    = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm));
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                    = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm;
                            } else {
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                    = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm;
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                    = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm));
                            }
                            if (((7U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                                 & (0U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                                    = (0x200U | (0xf1ffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0x80000000U 
                                       | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0x1000000U | 
                                       (0xc0ffffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = ((0xe07fffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__44) 
                                          << 0x17U));
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0xff81ffffU 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x1080U | (0xffffc07fU 
                                                  & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                            } else {
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = (2U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = (0x320000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = (0x60000U | (0xfff8ffffU 
                                                   & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = ((0xe07fffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__45) 
                                          << 0x17U));
                                if ((0xbU == (0xfU 
                                              & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)
                                                : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)) 
                                              << 7U));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = (0x2000U 
                                           | (0xffff8fffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = ((0xffffc07fU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hab4f17e2__43) 
                                              << 7U));
                                } else if ((0xaU == 
                                            (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = ((0xffff8fffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                           | (((0U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0xcU));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = (0x4000000U 
                                           | (0xffffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                        = (0xff000000U 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                } else {
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = (0x8000000U 
                                           | (0xe07fffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = ((0xfffff07fU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                           | (((1U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                              << 7U));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = ((0xffff8fffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                           | (((1U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0xcU));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = (0x4000000U 
                                           | (0xffffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                        = (0xff000000U 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                }
                            }
                        } else {
                            vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                                = (((9U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                                    | (6U == (0xfU 
                                              & (IData)(vlSelf->sh4_core__DOT__d_ir))))
                                    ? (2U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                    : (1U == (IData)(vlSelf->sh4_core__DOT__dec_step)));
                            if (vlSelf->sh4_core__DOT__be_m) {
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                    = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn));
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                    = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn;
                            } else {
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                                    = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn;
                                vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                                    = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn));
                            }
                            if (((9U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                                 & (2U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                                    = (0x200U | (0xf1ffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0x80000000U 
                                       | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0x1000000U | 
                                       (0xc0ffffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = ((0xe07fffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__36) 
                                          << 0x17U));
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = (0x8800000U | 
                                       (0x7fffffU & 
                                        vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0xff000000U 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = ((0xffffc07fU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h5e5593d8__4) 
                                          << 7U));
                            } else if (((6U == (0xfU 
                                                & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                                        & (0U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = (0xff7fffffU 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                                    = (0x200U | (0xf1ffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0x80000000U 
                                       | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                    = (0x1000000U | 
                                       (0xc0ffffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = ((0xe07fffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__37) 
                                          << 0x17U));
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0xff81ffffU 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x1080U | (0xffffc07fU 
                                                  & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                            } else {
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = (4U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                    = (0x300000U | 
                                       (0xffc1ffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = (0x80000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                    = (0x20000U | (0xfffcffffU 
                                                   & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                    = ((0xe07fffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__38) 
                                          << 0x17U));
                                if ((6U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                        = (0x8000000U 
                                           | (0xe07fffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                           | (((1U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = ((0xffff8fffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                           | (((1U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0xcU));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = (0x4000000U 
                                           | (0xffffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                        = (0xff000000U 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                } else {
                                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                        = ((0xfffe0fffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                           | (((0U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                                : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                              << 0xcU));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = ((0xffff8fffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                           | (((0U 
                                                == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                                ? 0U
                                                : 3U) 
                                              << 0xcU));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                        = (0x4000000U 
                                           | (0xffffffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                        = (0xff000000U 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                                }
                            }
                        }
                    } else {
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = (0x220000U | (0xffc1ffffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = ((0xfffe0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                               | (0xfffff000U & (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn) 
                                                  << 0xcU) 
                                                 | (0x1000U 
                                                    & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                       << 0xcU)))));
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = ((0xfffff07fU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                               | (0xffffff80U & (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm) 
                                                  << 7U) 
                                                 | (0x80U 
                                                    & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                       << 7U)))));
                    }
                } else {
                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                        = (0x220000U | (0xffc1ffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                        = ((0xfffe0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                           | (0xfffff000U & (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn) 
                                              << 0xcU) 
                                             | (0x1000U 
                                                & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                   << 0xcU)))));
                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                        = ((0xfffff07fU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                           | (0xffffff80U & (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm) 
                                              << 7U) 
                                             | (0x80U 
                                                & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                   << 7U)))));
                }
            }
        } else if ((0x20U & vlSelf->sh4_core__DOT__dec__DOT__d[4U])) {
            if ((0x10U & vlSelf->sh4_core__DOT__dec__DOT__d[4U])) {
                vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                    = (1U == (IData)(vlSelf->sh4_core__DOT__dec_step));
                if ((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                    vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                        = (0x200U | (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = (0xd000000U | (0xc0ffffffU 
                                         & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->__Vfunc_sh4_core__DOT__dec__DOT__RB__102__x 
                        = (7U & ((IData)(vlSelf->sh4_core__DOT__d_ir) 
                                 >> 4U));
                    vlSelf->__Vfunc_sh4_core__DOT__dec__DOT__RB__102__Vfuncout 
                        = (0x20U | (IData)(vlSelf->__Vfunc_sh4_core__DOT__dec__DOT__RB__102__x));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = ((0xff81ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                           | ((IData)(vlSelf->__Vfunc_sh4_core__DOT__dec__DOT__RB__102__Vfuncout) 
                              << 0x11U));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x1080U | (0xffffc07fU & 
                                      vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                } else {
                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                        = (0x60000U | (0xfff8ffffU 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                        = (0x2000U | (0xffff8fffU & 
                                      vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__43) 
                              << 0x17U));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x200000U | (0xff81ffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = ((0xffffc07fU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hab4f17e2__42) 
                              << 7U));
                }
            } else {
                vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                    = (1U == (IData)(vlSelf->sh4_core__DOT__dec_step));
                if ((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                        = (0x80000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                        = (0x20000U | (0xfffcffffU 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                        = (0x1000U | (0xffff8fffU & 
                                      vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__42) 
                              << 0x17U));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x21U | ((0xffffc000U & 
                                     vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                    | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hab4f17e2__41) 
                                       << 7U)));
                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                        = (0x4800000U | (0x7fffffU 
                                         & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = (0x1000000U | (0xc0000000U 
                                         & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                } else {
                    vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                        = (0x200U | (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = (0xd000000U | (0xc0ffffffU 
                                         & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x200000U | (0xff81ffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x80U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->__Vfunc_sh4_core__DOT__dec__DOT__RB__103__x 
                        = (7U & ((IData)(vlSelf->sh4_core__DOT__d_ir) 
                                 >> 4U));
                    vlSelf->__Vfunc_sh4_core__DOT__dec__DOT__RB__103__Vfuncout 
                        = (0x20U | (IData)(vlSelf->__Vfunc_sh4_core__DOT__dec__DOT__RB__103__x));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = ((0xffffc0ffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                           | ((IData)(vlSelf->__Vfunc_sh4_core__DOT__dec__DOT__RB__103__Vfuncout) 
                              << 8U));
                }
            }
        } else if ((0x10U & vlSelf->sh4_core__DOT__dec__DOT__d[4U])) {
            vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                = (1U == (IData)(vlSelf->sh4_core__DOT__dec_step));
            if ((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (4U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = ((0xffffff0fU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                       | (0xf0U & vlSelf->sh4_core__DOT__dec__DOT__d[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x1080U | (0xffffc07fU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                    = ((0xdfffffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                       | (0x20000000U & vlSelf->sh4_core__DOT__dec__DOT__d[0U]));
            } else {
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x60000U | (0xfff8ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x2000U | (0xffff8fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__41) 
                          << 0x17U));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x200000U | (0xff81ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = ((0xffffc07fU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hab4f17e2__40) 
                          << 7U));
            }
        } else {
            vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                = (1U == (IData)(vlSelf->sh4_core__DOT__dec_step));
            if ((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x80000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x20000U | (0xfffcffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x1000U | (0xffff8fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__40) 
                          << 0x17U));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x21U | ((0xffffc000U & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hab4f17e2__39) 
                                   << 7U)));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x4800000U | (0x7fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = (0x1000000U | (0xc0000000U & 
                                     vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
            } else {
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = ((0xffffff07U & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                       | (0xfffffff8U & (8U | (0xf0U 
                                               & vlSelf->sh4_core__DOT__dec__DOT__d[1U]))));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x8000000U | (0xe07fffffU & 
                                     vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                    = ((0xdfffffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                       | (0x20000000U & vlSelf->sh4_core__DOT__dec__DOT__d[0U]));
            }
        }
    } else if ((0x40U & vlSelf->sh4_core__DOT__dec__DOT__d[4U])) {
        if ((0x20U & vlSelf->sh4_core__DOT__dec__DOT__d[4U])) {
            vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                = (2U == (IData)(vlSelf->sh4_core__DOT__dec_step));
            if ((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x80000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0xe000U | (0xfffc0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x4000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x21U | (0xffffff80U & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
            } else if ((1U == (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                    = (0x200U | (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = ((0xc0ffffffU & vlSelf->sh4_core__DOT__dec__DOT__s[2U]) 
                       | (((5U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                           >> 4U)))
                            ? 9U : ((6U == (0xfU & 
                                            (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                             >> 4U)))
                                     ? 0xaU : 0xbU)) 
                          << 0x18U));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x8000000U | (0xe07fffffU & 
                                     vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = ((0x7fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h926d5c33__6) 
                          << 0x17U));
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = ((0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]) 
                       | (((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h926d5c33__6) 
                           >> 9U) | ((IData)((vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h926d5c33__6 
                                              >> 0x20U)) 
                                     << 0x17U)));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x1080U | (0xffffc07fU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
            } else {
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x40000U | (0xfff8ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x6000U | (0xffff8fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0xc000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x200000U | (0xff81ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
            }
        } else if ((0x10U & vlSelf->sh4_core__DOT__dec__DOT__d[4U])) {
            vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                = (2U == (IData)(vlSelf->sh4_core__DOT__dec_step));
            if ((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x80000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0xe000U | (0xfffc0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x4000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x21U | (0xffffff80U & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
            } else if ((1U == (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                    = (0x200U | (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = ((0xc0ffffffU & vlSelf->sh4_core__DOT__dec__DOT__s[2U]) 
                       | (((5U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                           >> 4U)))
                            ? 9U : ((6U == (0xfU & 
                                            (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                             >> 4U)))
                                     ? 0xaU : 0xbU)) 
                          << 0x18U));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x8000000U | (0xe07fffffU & 
                                     vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = ((0x7fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h926d5c33__6) 
                          << 0x17U));
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = ((0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]) 
                       | (((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h926d5c33__6) 
                           >> 9U) | ((IData)((vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h926d5c33__6 
                                              >> 0x20U)) 
                                     << 0x17U)));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x1080U | (0xffffc07fU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
            } else {
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x40000U | (0xfff8ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x6000U | (0xffff8fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0xc000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x200000U | (0xff81ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
            }
        } else {
            vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                = (1U == (IData)(vlSelf->sh4_core__DOT__dec_step));
            if ((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x80000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0xe000U | (0xfffc0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x4000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x21U | (0xffffff80U & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
            } else {
                vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                    = (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = (0x4a000000U | (0x80ffffffU & 
                                      vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x8000000U | (0xe07fffffU & 
                                     vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = ((0x7fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h926d5c33__5) 
                          << 0x17U));
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = ((0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]) 
                       | (((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h926d5c33__5) 
                           >> 9U) | ((IData)((vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h926d5c33__5 
                                              >> 0x20U)) 
                                     << 0x17U)));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x200000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
            }
        }
    } else if ((0x20U & vlSelf->sh4_core__DOT__dec__DOT__d[4U])) {
        if ((0x10U & vlSelf->sh4_core__DOT__dec__DOT__d[4U])) {
            vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                = (3U == (IData)(vlSelf->sh4_core__DOT__dec_step));
            if ((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x80000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x8000U | (0xfffc0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__38) 
                          << 0x17U));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x21U | (0xffffff80U & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
            } else if ((1U == (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                    = (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = (0x4a000000U | (0x80ffffffU & 
                                      vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x8000000U | (0xe07fffffU & 
                                     vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x200000U | (0xff81ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x200000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
            } else if ((2U == (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                    = (0x200U | (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = (0xa000000U | (0xc0ffffffU & 
                                     vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x8000000U | (0xe07fffffU & 
                                     vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x80800000U | (0x7fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = (0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x1080U | (0xffffc07fU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
            } else {
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x40000U | (0xfff8ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0xffff8fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__39) 
                          << 0x17U));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x200000U | (0xff81ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
            }
        } else {
            vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                = (4U == (IData)(vlSelf->sh4_core__DOT__dec_step));
            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                = ((0xfffcffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                   | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                       >> 4U))) ? 1U
                        : 2U) << 0x10U));
            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                = (0x8000U | (0xffff0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
            if ((4U & (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                    = (0x200U | (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = (0x1000000U | (0xc0ffffffU & 
                                     vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__35) 
                          << 0x17U));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x800000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = ((0xffffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                       | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                           >> 4U)))
                            ? 2U : 4U) << 0x18U));
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = ((0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]) 
                       | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                           >> 4U)))
                            ? 2U : 4U) >> 8U));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = ((0xffffc07fU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h5e5593d8__2) 
                          << 7U));
            } else if ((2U & (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                if ((1U & (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                    vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                        = (0x200U | (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = (0x1000000U | (0xc0ffffffU 
                                         & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__35) 
                              << 0x17U));
                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                        = (0x800000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                        = ((0xffffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                           | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                               >> 4U)))
                                ? 2U : 4U) << 0x18U));
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = ((0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]) 
                           | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                               >> 4U)))
                                ? 2U : 4U) >> 8U));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = ((0xffffc07fU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hab4f17e2__38) 
                              << 7U));
                } else {
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x8000000U | (0xe07fffffU 
                                         & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x220000U | (0xff81ffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                        = ((0x3fffffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                           | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                               >> 4U)))
                                ? 6U : 7U) << 0x1eU));
                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                        = ((0xfffffffcU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                           | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                               >> 4U)))
                                ? 6U : 7U) >> 2U));
                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                        = (0x20000000U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                }
            } else if ((1U & (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x80000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__34) 
                          << 0x17U));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x23U | (0xffffff80U & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                if (vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h53a1fd62__0) {
                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                        = (0x3000U | (0xffff8fffU & 
                                      vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                        = ((0xffffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                           | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                               >> 4U)))
                                ? 2U : 4U) << 0x18U));
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = ((0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]) 
                           | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                               >> 4U)))
                                ? 2U : 4U) >> 8U));
                }
            } else {
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x80000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__34) 
                          << 0x17U));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x21U | (0xffffff80U & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
            }
        }
    } else if ((0x10U & vlSelf->sh4_core__DOT__dec__DOT__d[4U])) {
        vlSelf->sh4_core__DOT__dec__DOT__seq_last = 
            (4U == (IData)(vlSelf->sh4_core__DOT__dec_step));
        vlSelf->sh4_core__DOT__dec__DOT__s[1U] = ((0xfffcffffU 
                                                   & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                                  | (((1U 
                                                       == 
                                                       (0xfU 
                                                        & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                                           >> 4U)))
                                                       ? 1U
                                                       : 2U) 
                                                     << 0x10U));
        vlSelf->sh4_core__DOT__dec__DOT__s[1U] = (0x8000U 
                                                  | (0xffff0fffU 
                                                     & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
        if ((4U & (IData)(vlSelf->sh4_core__DOT__dec_step))) {
            vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                = (0x200U | (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
            vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
            vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                = (0x1000000U | (0xc0ffffffU & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                   | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__35) 
                      << 0x17U));
            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                = (0x800000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                = ((0xffffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                   | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                       >> 4U))) ? 2U
                        : 4U) << 0x18U));
            vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                = ((0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]) 
                   | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                       >> 4U))) ? 2U
                        : 4U) >> 8U));
            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                = ((0xffffc07fU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                   | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h5e5593d8__2) 
                      << 7U));
        } else if ((2U & (IData)(vlSelf->sh4_core__DOT__dec_step))) {
            if ((1U & (IData)(vlSelf->sh4_core__DOT__dec_step))) {
                vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                    = (0x200U | (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = (0x1000000U | (0xc0ffffffU & 
                                     vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__35) 
                          << 0x17U));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x800000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = ((0xffffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                       | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                           >> 4U)))
                            ? 2U : 4U) << 0x18U));
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = ((0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]) 
                       | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                           >> 4U)))
                            ? 2U : 4U) >> 8U));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = ((0xffffc07fU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                       | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hab4f17e2__38) 
                          << 7U));
            } else {
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x8000000U | (0xe07fffffU & 
                                     vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                    = (0x220000U | (0xff81ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                    = ((0x3fffffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                       | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                           >> 4U)))
                            ? 6U : 7U) << 0x1eU));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = ((0xfffffffcU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                       | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                           >> 4U)))
                            ? 6U : 7U) >> 2U));
                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                    = (0x20000000U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
            }
        } else if ((1U & (IData)(vlSelf->sh4_core__DOT__dec_step))) {
            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                = (0x80000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                   | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__34) 
                      << 0x17U));
            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                = (0x23U | (0xffffff80U & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
            if (vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h53a1fd62__0) {
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = (0x3000U | (0xffff8fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                    = ((0xffffffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                       | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                           >> 4U)))
                            ? 2U : 4U) << 0x18U));
                vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                    = ((0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]) 
                       | (((1U == (0xfU & (vlSelf->sh4_core__DOT__dec__DOT__d[4U] 
                                           >> 4U)))
                            ? 2U : 4U) >> 8U));
            }
        } else {
            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                = (0x80000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                   | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__34) 
                      << 0x17U));
            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                = (0x21U | (0xffffff80U & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
        }
    } else if ((1U & vlSelf->sh4_core__DOT__dec__DOT__d[0U])) {
        vlSelf->sh4_core__DOT__dec__DOT__seq_last = 
            (1U == (IData)(vlSelf->sh4_core__DOT__dec_step));
        vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn 
            = ((0x10U & ((IData)(vlSelf->sh4_core__DOT__d_ir) 
                         >> 4U)) | (0xeU & ((IData)(vlSelf->sh4_core__DOT__d_ir) 
                                            >> 8U)));
        vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm 
            = ((0x10U & (IData)(vlSelf->sh4_core__DOT__d_ir)) 
               | (0xeU & ((IData)(vlSelf->sh4_core__DOT__d_ir) 
                          >> 4U)));
        vlSelf->sh4_core__DOT__dec__DOT__s[4U] = (0xa00U 
                                                  | (0xf1ffU 
                                                     & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
        vlSelf->sh4_core__DOT__dec__DOT__s[0U] = (0x800000U 
                                                  | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
        if ((8U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
            if ((1U & (~ ((IData)(vlSelf->sh4_core__DOT__d_ir) 
                          >> 2U)))) {
                vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                    = ((2U & (IData)(vlSelf->sh4_core__DOT__d_ir))
                        ? ((7U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))
                            ? (2U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                            : (1U == (IData)(vlSelf->sh4_core__DOT__dec_step)))
                        : (((9U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                            | (6U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))))
                            ? (2U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                            : (1U == (IData)(vlSelf->sh4_core__DOT__dec_step))));
            }
            if ((4U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                    = (0x220000U | (0xffc1ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                    = ((0xfffe0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                       | (0xfffff000U & (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn) 
                                          << 0xcU) 
                                         | (0x1000U 
                                            & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                               << 0xcU)))));
                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                    = ((0xfffff07fU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                       | (0xffffff80U & (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm) 
                                          << 7U) | 
                                         (0x80U & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                   << 7U)))));
            } else if ((2U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                if (vlSelf->sh4_core__DOT__be_m) {
                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                        = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm));
                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                        = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm;
                } else {
                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                        = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm;
                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                        = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm));
                }
                if (((7U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                     & (0U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                        = (0xff7fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                        = (0x200U | (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = (0x1000000U | (0xc0ffffffU 
                                         & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__44) 
                              << 0x17U));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0xff81ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x1080U | (0xffffc07fU & 
                                      vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                } else {
                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                        = (2U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                        = (0x320000U | (0xffc1ffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                        = (0x60000U | (0xfff8ffffU 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__45) 
                              << 0x17U));
                    if ((0xbU == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = ((0xfffff07fU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                               | (((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                    ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)
                                    : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)) 
                                  << 7U));
                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                            = (0x2000U | (0xffff8fffU 
                                          & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = ((0xffffc07fU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                               | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hab4f17e2__43) 
                                  << 7U));
                    } else if ((0xaU == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = ((0xfffff07fU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                               | (((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                    ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                    : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                  << 7U));
                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                            = ((0xffff8fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                               | (((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                    ? 0U : 3U) << 0xcU));
                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                            = (0x4000000U | (0xffffffU 
                                             & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                            = (0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                    } else {
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = (0x8000000U | (0xe07fffffU 
                                             & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = ((0xfffff07fU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                               | (((1U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                    ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                    : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                  << 7U));
                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                            = ((0xffff8fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                               | (((1U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                    ? 0U : 3U) << 0xcU));
                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                            = (0x4000000U | (0xffffffU 
                                             & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                            = (0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                    }
                }
            } else {
                if (vlSelf->sh4_core__DOT__be_m) {
                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                        = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn));
                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                        = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn;
                } else {
                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                        = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn;
                    vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                        = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn));
                }
                if (((9U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                     & (2U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                        = (0xff7fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                        = (0x200U | (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = (0x1000000U | (0xc0ffffffU 
                                         & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__36) 
                              << 0x17U));
                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                        = (0x8800000U | (0x7fffffU 
                                         & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = (0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = ((0xffffc07fU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h5e5593d8__4) 
                              << 7U));
                } else if (((6U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                            & (0U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                        = (0xff7fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                        = (0x200U | (0xf1ffU & vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                        = (0x1000000U | (0xc0ffffffU 
                                         & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__37) 
                              << 0x17U));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0xff81ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x1080U | (0xffffc07fU & 
                                      vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                } else {
                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                        = (4U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                        = (0x300000U | (0xffc1ffffU 
                                        & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                        = (0x80000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                        = (0x20000U | (0xfffcffffU 
                                       & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                    vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                        = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                           | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__38) 
                              << 0x17U));
                    if ((6U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = (0x8000000U | (0xe07fffffU 
                                             & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = ((0xfffe0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                               | (((1U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                    ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                    : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                  << 0xcU));
                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                            = ((0xffff8fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                               | (((1U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                    ? 0U : 3U) << 0xcU));
                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                            = (0x4000000U | (0xffffffU 
                                             & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                            = (0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                    } else {
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = ((0xfffe0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                               | (((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                    ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                    : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                  << 0xcU));
                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                            = ((0xffff8fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                               | (((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                    ? 0U : 3U) << 0xcU));
                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                            = (0x4000000U | (0xffffffU 
                                             & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                            = (0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                    }
                }
            }
        } else if ((4U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
            if ((2U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                if ((1U & (IData)(vlSelf->sh4_core__DOT__d_ir))) {
                    vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                        = ((7U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))
                            ? (2U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                            : (1U == (IData)(vlSelf->sh4_core__DOT__dec_step)));
                    if (vlSelf->sh4_core__DOT__be_m) {
                        vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                            = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm));
                        vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                            = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm;
                    } else {
                        vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                            = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm;
                        vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                            = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm));
                    }
                    if (((7U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                         & (0U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = (0xff7fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                            = (0x200U | (0xf1ffU & 
                                         vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                            = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                            = (0x1000000U | (0xc0ffffffU 
                                             & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                               | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__44) 
                                  << 0x17U));
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = (0xff81ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = (0x1080U | (0xffffc07fU 
                                          & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                    } else {
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = (2U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = (0x320000U | (0xffc1ffffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                            = (0x60000U | (0xfff8ffffU 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                               | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hf058a02d__45) 
                                  << 0x17U));
                        if ((0xbU == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = ((0xfffff07fU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                   | (((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                        ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)
                                        : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)) 
                                      << 7U));
                            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                = (0x2000U | (0xffff8fffU 
                                              & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = ((0xffffc07fU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                                   | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_hab4f17e2__43) 
                                      << 7U));
                        } else if ((0xaU == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = ((0xfffff07fU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                   | (((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                        ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                        : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                      << 7U));
                            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                = ((0xffff8fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                   | (((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                        ? 0U : 3U) 
                                      << 0xcU));
                            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                = (0x4000000U | (0xffffffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                = (0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                        } else {
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = (0x8000000U | (0xe07fffffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = ((0xfffff07fU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                   | (((1U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                        ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                        : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                      << 7U));
                            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                = ((0xffff8fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                   | (((1U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                        ? 0U : 3U) 
                                      << 0xcU));
                            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                = (0x4000000U | (0xffffffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                = (0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                        }
                    }
                } else {
                    vlSelf->sh4_core__DOT__dec__DOT__seq_last 
                        = (((9U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                            | (6U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))))
                            ? (2U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                            : (1U == (IData)(vlSelf->sh4_core__DOT__dec_step)));
                    if (vlSelf->sh4_core__DOT__be_m) {
                        vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                            = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn));
                        vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                            = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn;
                    } else {
                        vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo 
                            = vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn;
                        vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi 
                            = (1U | (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn));
                    }
                    if (((9U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                         & (2U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = (0xff7fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                            = (0x200U | (0xf1ffU & 
                                         vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                            = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                            = (0x1000000U | (0xc0ffffffU 
                                             & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                               | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__36) 
                                  << 0x17U));
                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                            = (0x8800000U | (0x7fffffU 
                                             & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                            = (0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = ((0xffffc07fU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                               | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h5e5593d8__4) 
                                  << 7U));
                    } else if (((6U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir))) 
                                & (0U == (IData)(vlSelf->sh4_core__DOT__dec_step)))) {
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = (0xff7fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[4U] 
                            = (0x200U | (0xf1ffU & 
                                         vlSelf->sh4_core__DOT__dec__DOT__s[4U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                            = (0x80000000U | vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                            = (0x1000000U | (0xc0ffffffU 
                                             & vlSelf->sh4_core__DOT__dec__DOT__s[2U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                               | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__37) 
                                  << 0x17U));
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = (0x8000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = (0xff81ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = (0x1080U | (0xffffc07fU 
                                          & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                    } else {
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = (4U | vlSelf->sh4_core__DOT__dec__DOT__s[0U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                            = (0x300000U | (0xffc1ffffU 
                                            & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                            = (0x80000U | vlSelf->sh4_core__DOT__dec__DOT__s[1U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                            = (0x20000U | (0xfffcffffU 
                                           & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = (0x10000U | vlSelf->sh4_core__DOT__dec__DOT__s[3U]);
                        vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                            = ((0xe07fffffU & vlSelf->sh4_core__DOT__dec__DOT__s[3U]) 
                               | ((IData)(vlSelf->sh4_core__DOT__dec__DOT____VdfgExtracted_h69b8961f__38) 
                                  << 0x17U));
                        if ((6U == (0xfU & (IData)(vlSelf->sh4_core__DOT__d_ir)))) {
                            vlSelf->sh4_core__DOT__dec__DOT__s[3U] 
                                = (0x8000000U | (0xe07fffffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[3U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = ((0xfffe0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                   | (((1U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                        ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                        : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                      << 0xcU));
                            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                = ((0xffff8fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                   | (((1U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                        ? 0U : 3U) 
                                      << 0xcU));
                            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                = (0x4000000U | (0xffffffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                = (0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                        } else {
                            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                                = ((0xfffe0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                                   | (((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                        ? (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_lo)
                                        : (IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__w_hi)) 
                                      << 0xcU));
                            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                = ((0xffff8fffU & vlSelf->sh4_core__DOT__dec__DOT__s[1U]) 
                                   | (((0U == (IData)(vlSelf->sh4_core__DOT__dec_step))
                                        ? 0U : 3U) 
                                      << 0xcU));
                            vlSelf->sh4_core__DOT__dec__DOT__s[1U] 
                                = (0x4000000U | (0xffffffU 
                                                 & vlSelf->sh4_core__DOT__dec__DOT__s[1U]));
                            vlSelf->sh4_core__DOT__dec__DOT__s[2U] 
                                = (0xff000000U & vlSelf->sh4_core__DOT__dec__DOT__s[2U]);
                        }
                    }
                }
            } else {
                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                    = (0x220000U | (0xffc1ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                    = ((0xfffe0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                       | (0xfffff000U & (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn) 
                                          << 0xcU) 
                                         | (0x1000U 
                                            & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                               << 0xcU)))));
                vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                    = ((0xfffff07fU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                       | (0xffffff80U & (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm) 
                                          << 7U) | 
                                         (0x80U & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                   << 7U)))));
            }
        } else {
            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                = (0x220000U | (0xffc1ffffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]));
            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                = ((0xfffe0fffU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                   | (0xfffff000U & (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bn) 
                                      << 0xcU) | (0x1000U 
                                                  & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                     << 0xcU)))));
            vlSelf->sh4_core__DOT__dec__DOT__s[0U] 
                = ((0xfffff07fU & vlSelf->sh4_core__DOT__dec__DOT__s[0U]) 
                   | (0xffffff80U & (((IData)(vlSelf->sh4_core__DOT__dec__DOT__unnamedblk1__DOT__bm) 
                                      << 7U) | (0x80U 
                                                & ((IData)(vlSelf->sh4_core__DOT__dec_step) 
                                                   << 7U)))));
        }
    }
    vlSelf->sh4_core__DOT__dec__DOT__up[0U] = vlSelf->sh4_core__DOT__dec__DOT__d[0U];
    vlSelf->sh4_core__DOT__dec__DOT__up[1U] = vlSelf->sh4_core__DOT__dec__DOT__d[1U];
    vlSelf->sh4_core__DOT__dec__DOT__up[2U] = vlSelf->sh4_core__DOT__dec__DOT__d[2U];
    vlSelf->sh4_core__DOT__dec__DOT__up[3U] = vlSelf->sh4_core__DOT__dec__DOT__d[3U];
    vlSelf->sh4_core__DOT__dec__DOT__up[4U] = vlSelf->sh4_core__DOT__dec__DOT__d[4U];
    vlSelf->sh4_core__DOT__irq_ok = ((IData)(vlSelf->sh4_core__DOT__sleep_q)
                                      ? ((IData)(vlSelf->sh4_core__DOT__nmi_in) 
                                         | (IData)(vlSelf->sh4_core__DOT__lvl_ok))
                                      : (((IData)(vlSelf->sh4_core__DOT__nmi_in) 
                                          & ((~ (IData)(vlSelf->sh4_core__DOT__sr_bl)) 
                                             | (IData)(vlSelf->sh4_core__DOT__nmi_bl_en_r))) 
                                         | ((~ (IData)(vlSelf->sh4_core__DOT__sr_bl)) 
                                            & (IData)(vlSelf->sh4_core__DOT__lvl_ok))));
    if (vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__ldw_v) {
        vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wd 
            = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__ldw_d;
        vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__pw_i 
            = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__ldw_i;
    } else if (vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__qw_v) {
        vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wd 
            = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__qw_d;
        vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__pw_i 
            = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__qw_i;
    } else {
        vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wd 
            = ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgExtracted_h8ea1f466__0)
                ? vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__p_wd
                : ((8U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))
                    ? ((4U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))
                        ? ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__bg_v)
                            ? vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_res
                            : ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c_pr)
                                ? (IData)((vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                           >> 0x20U))
                                : vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_res))
                        : ((2U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))
                            ? ((1U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))
                                ? ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__bg_v)
                                    ? vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_res
                                    : ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c_pr)
                                        ? (IData)((vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                                   >> 0x20U))
                                        : vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_res))
                                : vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__tr_cos)
                            : ((1U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))
                                ? vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__tr_sin
                                : ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__bg_v)
                                    ? vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_res
                                    : ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c_pr)
                                        ? (IData)((vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                                   >> 0x20U))
                                        : vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_res)))))
                    : ((4U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))
                        ? ((2U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))
                            ? ((1U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))
                                ? ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__bg_v)
                                    ? vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_res
                                    : ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c_pr)
                                        ? (IData)((vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                                   >> 0x20U))
                                        : vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_res))
                                : vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__fma_res)
                            : ((1U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))
                                ? ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__lo3) 
                                   << 0x1dU) : ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__bg_v)
                                                 ? vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_res
                                                 : 
                                                ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c_pr)
                                                  ? (IData)(
                                                            (vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                                             >> 0x20U))
                                                  : vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_res))))
                        : ((2U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))
                            ? ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__bg_v)
                                ? vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_res
                                : ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c_pr)
                                    ? (IData)((vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                               >> 0x20U))
                                    : vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_res))
                            : ((1U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))
                                ? ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__bg_v)
                                    ? vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_res
                                    : ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c_pr)
                                        ? (IData)((vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wide 
                                                   >> 0x20U))
                                        : vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_res))
                                : vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__imm_wd)))));
        vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__pw_i 
            = ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__bg_wr)
                ? (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__bg_wi)
                : (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__p_wi));
    }
    vlSelf->sh4_core__DOT__qt_pz = (7U & ((IData)(vlSelf->sh4_core__DOT__qt) 
                                          + (IData)(vlSelf->sh4_core__DOT__pzw)));
    vlSelf->sh4_core__DOT__byp = ((IData)(vlSelf->sh4_core__DOT__qc_resp) 
                                  & ((~ (IData)(vlSelf->sh4_core__DOT__pzw)) 
                                     & (0U == (IData)(vlSelf->sh4_core__DOT__qc))));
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
    vlSelf->sh4_core__DOT__fpu_busy = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__busy;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__go 
        = vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__go;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__go_pm 
        = ((vlSelf->sh4_core__DOT__e[4U] >> 0x1cU) 
           & (IData)(vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__go));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__go_pf 
        = ((vlSelf->sh4_core__DOT__e[4U] >> 0x1dU) 
           & (IData)(vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__go));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__dsq__DOT__in_v 
        = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT____Vcellinp__dsq__in_v;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__pw_v 
        = ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_h3389b83e__0) 
           | (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__bg_wr));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__dv 
        = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_v;
    if (((1U == (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st)) 
         & (0x15U == (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c_fop)))) {
        vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__dv = 1U;
    }
    if ((((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__start) 
          & (0x15U == (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) 
         & (~ (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__dbl)))) {
        vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__dv = 1U;
    }
    if ((((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__start) 
          | (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__start_c)) 
         & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__op_cmp))) {
        vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__dv = 1U;
    }
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n 
        = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st;
    if ((8U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))) {
        if ((4U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))) {
            vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n = 0U;
        } else if ((2U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))) {
            vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n = 0U;
        } else if ((1U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))) {
            vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n = 0xaU;
        } else if (vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__tr_done) {
            vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n = 9U;
        }
    } else if ((4U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))) {
        if ((2U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))) {
            if ((1U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))) {
                vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n = 1U;
            } else if (((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__vlast) 
                        & (((~ (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__v_trv)) 
                            | (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wr_on)) 
                           | (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__vex)))) {
                vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n = 0U;
            }
        } else if ((1U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))) {
            vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n = 0U;
        } else if (vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_v) {
            vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n 
                = ((((~ (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_ex)) 
                     & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c_pr)) 
                    & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__res_fpr))
                    ? 5U : 0U);
        }
    } else if ((2U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))) {
        if (vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_v) {
            vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n 
                = ((((~ (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_ex)) 
                     & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c_pr)) 
                    & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__res_fpr))
                    ? 5U : 0U);
        }
    } else if ((1U & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))) {
        vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n 
            = ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__op_fmu)
                ? 2U : ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__op_ds)
                         ? 3U : ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__op_ms)
                                  ? 4U : 0U)));
    } else if (vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__start) {
        if ((0x14U == (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
            vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n = 5U;
        } else if (vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__dbl) {
            vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n = 7U;
        } else if (vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__op_fmu) {
            vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n = 2U;
        } else if (vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__op_ds) {
            vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n = 3U;
        } else if (vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__op_ms) {
            vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n = 4U;
        } else if (vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__op_vec) {
            vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n = 6U;
        } else if ((0x1bU == (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c_fop))) {
            vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n = 8U;
        }
    }
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__we 
        = (((((((((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__ldw_v) 
                  | (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__qw_v)) 
                 | (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__p_wr)) 
                | ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__start) 
                   & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c_imm))) 
               | (((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_v) 
                   & (~ (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__du_ex))) 
                  & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__res_fpr))) 
              | (5U == (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))) 
             | (9U == (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))) 
            | (0xaU == (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st))) 
           | ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__vres_v) 
              & ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__v_trv)
                  ? (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wr_on)
                  : (~ (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__vex)))));
    if (vlSelf->sh4_core__DOT__fe_fast_a) {
        vlSelf->if_addr = (0xfffffff8U & vlSelf->sh4_core__DOT__tgt_f);
        vlSelf->if_tag = (3U & (vlSelf->sh4_core__DOT__tgt_f 
                                >> 1U));
    } else {
        vlSelf->if_addr = (vlSelf->sh4_core__DOT__fa 
                           << 3U);
        vlSelf->if_tag = vlSelf->sh4_core__DOT__f_off;
    }
    vlSelf->sh4_core__DOT__qc_ok = (1U & ((IData)(vlSelf->sh4_core__DOT__qc_resp)
                                           ? ((~ (IData)(vlSelf->sh4_core__DOT__pzw)) 
                                              | (IData)(vlSelf->sh4_core__DOT__qc_nz))
                                           : (IData)(vlSelf->sh4_core__DOT__qc_nz)));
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
    vlSelf->sh4_core__DOT__dr_regpg = vlSelf->dr_regpg;
    vlSelf->sh4_core__DOT__ls_creg_sel = ((~ (IData)(vlSelf->sh4_core__DOT__ls_core_sel)) 
                                          & (IData)(vlSelf->sh4_core__DOT__ls_pg16));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__p_set 
        = (((IData)(sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_hbd2483f0__0) 
            & (vlSelf->sh4_core__DOT__ib0[5U] >> 0x1eU))
            ? ((IData)(1U) << (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__i_phn))
            : 0U);
    vlSelf->sh4_core__DOT__fpu_dbg_hz = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__dbg_hz;
    vlSelf->sh4_core__DOT__fpu_hz = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__hz;
    vlSelf->sh4_core__DOT__hz_fp = (((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__hz) 
                                     | (((IData)((0xc00000U 
                                                  == 
                                                  (0xc00000U 
                                                   & vlSelf->sh4_core__DOT__u[0U]))) 
                                         & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__ser_needed)) 
                                        & (~ (IData)(vlSelf->sh4_core__DOT__pipe_empty)))) 
                                    | ((vlSelf->sh4_core__DOT__ib0[6U] 
                                        >> 0xdU) & 
                                       ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__tpend) 
                                        | (IData)(vlSelf->sh4_core__DOT__e_fcmp))));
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
    vlSelf->sh4_core__DOT__dt_base = vlSelf->sh4_core__DOT__dtb;
    vlSelf->sh4_core__DOT__dc_q1 = ((IData)(vlSelf->sh4_core__DOT__dc_q0) 
                                    | (IData)(vlSelf->sh4_core__DOT__dtb));
    vlSelf->sh4_core__DOT__dtn1 = ((IData)(vlSelf->sh4_core__DOT__dtb) 
                                   & (IData)(vlSelf->sh4_core__DOT__iss_b));
    vlSelf->sh4_core__DOT__dtn0 = ((~ (IData)(vlSelf->sh4_core__DOT__dbg_ib0_v)) 
                                   & (IData)(vlSelf->sh4_core__DOT__dtb));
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
    __Vfunc_sh4_core__DOT__mk_ent__2__pr = (1U & (vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__fpscr_o 
                                                  >> 0x13U));
    __Vfunc_sh4_core__DOT__mk_ent__2__bank = vlSelf->sh4_core__DOT__bk;
    __Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] = vlSelf->sh4_core__DOT__dec__DOT__up[0U];
    __Vfunc_sh4_core__DOT__mk_ent__2__uu[1U] = vlSelf->sh4_core__DOT__dec__DOT__up[1U];
    __Vfunc_sh4_core__DOT__mk_ent__2__uu[2U] = vlSelf->sh4_core__DOT__dec__DOT__up[2U];
    __Vfunc_sh4_core__DOT__mk_ent__2__uu[3U] = vlSelf->sh4_core__DOT__dec__DOT__up[3U];
    __Vfunc_sh4_core__DOT__mk_ent__2__uu[4U] = vlSelf->sh4_core__DOT__dec__DOT__up[4U];
    __Vfunc_sh4_core__DOT__mk_ent__2__r[0U] = Vsh4_core__ConstPool__CONST_hed984950_0[0U];
    __Vfunc_sh4_core__DOT__mk_ent__2__r[1U] = Vsh4_core__ConstPool__CONST_hed984950_0[1U];
    __Vfunc_sh4_core__DOT__mk_ent__2__r[2U] = Vsh4_core__ConstPool__CONST_hed984950_0[2U];
    __Vfunc_sh4_core__DOT__mk_ent__2__r[3U] = Vsh4_core__ConstPool__CONST_hed984950_0[3U];
    __Vfunc_sh4_core__DOT__mk_ent__2__r[4U] = Vsh4_core__ConstPool__CONST_hed984950_0[4U];
    __Vfunc_sh4_core__DOT__mk_ent__2__r[5U] = Vsh4_core__ConstPool__CONST_hed984950_0[5U];
    __Vfunc_sh4_core__DOT__mk_ent__2__r[6U] = Vsh4_core__ConstPool__CONST_hed984950_0[6U];
    __Vfunc_sh4_core__DOT__mk_ent__2__r[7U] = Vsh4_core__ConstPool__CONST_hed984950_0[7U];
    __Vfunc_sh4_core__DOT__mk_ent__2__r[8U] = Vsh4_core__ConstPool__CONST_hed984950_0[8U];
    __Vfunc_sh4_core__DOT__mk_frf__3__pr = __Vfunc_sh4_core__DOT__mk_ent__2__pr;
    __Vfunc_sh4_core__DOT__mk_frf__3__uu[0U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[0U];
    __Vfunc_sh4_core__DOT__mk_frf__3__uu[1U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[1U];
    __Vfunc_sh4_core__DOT__mk_frf__3__uu[2U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[2U];
    __Vfunc_sh4_core__DOT__mk_frf__3__uu[3U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[3U];
    __Vfunc_sh4_core__DOT__mk_frf__3__uu[4U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[4U];
    __Vfunc_sh4_core__DOT__mk_frf__3__dbl = ((IData)(__Vfunc_sh4_core__DOT__mk_frf__3__pr) 
                                             & (((((((((1U 
                                                        == 
                                                        (0x1fU 
                                                         & (__Vfunc_sh4_core__DOT__mk_frf__3__uu[0U] 
                                                            >> 0x11U))) 
                                                       | (2U 
                                                          == 
                                                          (0x1fU 
                                                           & (__Vfunc_sh4_core__DOT__mk_frf__3__uu[0U] 
                                                              >> 0x11U)))) 
                                                      | (3U 
                                                         == 
                                                         (0x1fU 
                                                          & (__Vfunc_sh4_core__DOT__mk_frf__3__uu[0U] 
                                                             >> 0x11U)))) 
                                                     | (4U 
                                                        == 
                                                        (0x1fU 
                                                         & (__Vfunc_sh4_core__DOT__mk_frf__3__uu[0U] 
                                                            >> 0x11U)))) 
                                                    | (9U 
                                                       == 
                                                       (0x1fU 
                                                        & (__Vfunc_sh4_core__DOT__mk_frf__3__uu[0U] 
                                                           >> 0x11U)))) 
                                                   | (5U 
                                                      == 
                                                      (0x1fU 
                                                       & (__Vfunc_sh4_core__DOT__mk_frf__3__uu[0U] 
                                                          >> 0x11U)))) 
                                                  | (6U 
                                                     == 
                                                     (0x1fU 
                                                      & (__Vfunc_sh4_core__DOT__mk_frf__3__uu[0U] 
                                                         >> 0x11U)))) 
                                                 | (8U 
                                                    == 
                                                    (0x1fU 
                                                     & (__Vfunc_sh4_core__DOT__mk_frf__3__uu[0U] 
                                                        >> 0x11U)))) 
                                                | (0x15U 
                                                   == 
                                                   (0x1fU 
                                                    & (__Vfunc_sh4_core__DOT__mk_frf__3__uu[0U] 
                                                       >> 0x11U)))));
    __Vfunc_sh4_core__DOT__mk_frf__3__Vfuncout = ((
                                                   ((0xbU 
                                                     == 
                                                     (0x1fU 
                                                      & (__Vfunc_sh4_core__DOT__mk_frf__3__uu[0U] 
                                                         >> 0x11U))) 
                                                    | (0xcU 
                                                       == 
                                                       (0x1fU 
                                                        & (__Vfunc_sh4_core__DOT__mk_frf__3__uu[0U] 
                                                           >> 0x11U)))) 
                                                   << 2U) 
                                                  | (((IData)(__Vfunc_sh4_core__DOT__mk_frf__3__dbl) 
                                                      << 1U) 
                                                     | (0x19U 
                                                        == 
                                                        (0x1fU 
                                                         & (__Vfunc_sh4_core__DOT__mk_frf__3__uu[0U] 
                                                            >> 0x11U)))));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[6U] = ((0xe3ffffffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[6U]) 
                                               | ((IData)(__Vfunc_sh4_core__DOT__mk_frf__3__Vfuncout) 
                                                  << 0x1aU));
    __Vfunc_cr_rmask__4__u[0U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[0U];
    __Vfunc_cr_rmask__4__u[1U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[1U];
    __Vfunc_cr_rmask__4__u[2U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[2U];
    __Vfunc_cr_rmask__4__u[3U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[3U];
    __Vfunc_cr_rmask__4__u[4U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[4U];
    __Vfunc_cr_rmask__4__mk = 0U;
    if ((4U & __Vfunc_cr_rmask__4__u[1U])) {
        __Vfunc_cr_rmask__4__mk = (0xfffU & ((IData)(__Vfunc_cr_rmask__4__mk) 
                                             | ((IData)(1U) 
                                                << 
                                                (0xfU 
                                                 & (__Vfunc_cr_rmask__4__u[1U] 
                                                    >> 4U)))));
    }
    if (((IData)((0U != (0xc0000U & __Vfunc_cr_rmask__4__u[1U]))) 
         & ((5U == (7U & (__Vfunc_cr_rmask__4__u[1U] 
                          >> 0xcU))) | (6U == (7U & 
                                               (__Vfunc_cr_rmask__4__u[1U] 
                                                >> 0xcU)))))) {
        __Vfunc_cr_rmask__4__mk = (2U | (IData)(__Vfunc_cr_rmask__4__mk));
    }
    if (((__Vfunc_cr_rmask__4__u[4U] >> 3U) & (7U == 
                                               (0xfU 
                                                & ((__Vfunc_cr_rmask__4__u[4U] 
                                                    << 2U) 
                                                   | (__Vfunc_cr_rmask__4__u[3U] 
                                                      >> 0x1eU)))))) {
        __Vfunc_cr_rmask__4__mk = (0x200U | (IData)(__Vfunc_cr_rmask__4__mk));
    }
    if (((__Vfunc_cr_rmask__4__u[4U] >> 3U) & (0xaU 
                                               == (0xfU 
                                                   & ((__Vfunc_cr_rmask__4__u[4U] 
                                                       << 2U) 
                                                      | (__Vfunc_cr_rmask__4__u[3U] 
                                                         >> 0x1eU)))))) {
        __Vfunc_cr_rmask__4__mk = (0x18U | (IData)(__Vfunc_cr_rmask__4__mk));
    }
    if (((__Vfunc_cr_rmask__4__u[0U] >> 0x17U) & ((
                                                   (7U 
                                                    == 
                                                    (0x1fU 
                                                     & (__Vfunc_cr_rmask__4__u[0U] 
                                                        >> 0x11U))) 
                                                   | (0x14U 
                                                      == 
                                                      (0x1fU 
                                                       & (__Vfunc_cr_rmask__4__u[0U] 
                                                          >> 0x11U)))) 
                                                  | (0x13U 
                                                     == 
                                                     (0x1fU 
                                                      & (__Vfunc_cr_rmask__4__u[0U] 
                                                         >> 0x11U)))))) {
        __Vfunc_cr_rmask__4__mk = (0x400U | (IData)(__Vfunc_cr_rmask__4__mk));
    }
    __Vfunc_cr_rmask__4__Vfuncout = __Vfunc_cr_rmask__4__mk;
    __Vfunc_sh4_core__DOT__mk_ent__2__r[6U] = ((0xfc003fffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[6U]) 
                                               | ((IData)(__Vfunc_cr_rmask__4__Vfuncout) 
                                                  << 0xeU));
    __Vfunc_sh4_core__DOT__srw_of__5__u[0U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[0U];
    __Vfunc_sh4_core__DOT__srw_of__5__u[1U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[1U];
    __Vfunc_sh4_core__DOT__srw_of__5__u[2U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[2U];
    __Vfunc_sh4_core__DOT__srw_of__5__u[3U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[3U];
    __Vfunc_sh4_core__DOT__srw_of__5__u[4U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[4U];
    __Vfunc_sh4_core__DOT__srw_of__5__Vfuncout = (1U 
                                                  & ((0U 
                                                      != 
                                                      (0x16000000U 
                                                       & __Vfunc_sh4_core__DOT__srw_of__5__u[0U])) 
                                                     | ((((8U 
                                                           == 
                                                           (0xf8U 
                                                            & __Vfunc_sh4_core__DOT__srw_of__5__u[1U])) 
                                                          | ((__Vfunc_sh4_core__DOT__srw_of__5__u[4U] 
                                                              >> 3U) 
                                                             & (0xaU 
                                                                == 
                                                                (0xfU 
                                                                 & ((__Vfunc_sh4_core__DOT__srw_of__5__u[4U] 
                                                                     << 2U) 
                                                                    | (__Vfunc_sh4_core__DOT__srw_of__5__u[3U] 
                                                                       >> 0x1eU)))))) 
                                                         | (0xb8U 
                                                            == 
                                                            (0xf8U 
                                                             & __Vfunc_sh4_core__DOT__srw_of__5__u[1U]))) 
                                                        | ((__Vfunc_sh4_core__DOT__srw_of__5__u[0U] 
                                                            >> 0x17U) 
                                                           & ((0x16U 
                                                               == 
                                                               (0x1fU 
                                                                & (__Vfunc_sh4_core__DOT__srw_of__5__u[0U] 
                                                                   >> 0x11U))) 
                                                              | (0x17U 
                                                                 == 
                                                                 (0x1fU 
                                                                  & (__Vfunc_sh4_core__DOT__srw_of__5__u[0U] 
                                                                     >> 0x11U))))))));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[6U] = ((0xffffffbfU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[6U]) 
                                               | ((IData)(__Vfunc_sh4_core__DOT__srw_of__5__Vfuncout) 
                                                  << 6U));
    __Vfunc_sh4_core__DOT__touches_t__6__u[0U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[0U];
    __Vfunc_sh4_core__DOT__touches_t__6__u[1U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[1U];
    __Vfunc_sh4_core__DOT__touches_t__6__u[2U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[2U];
    __Vfunc_sh4_core__DOT__touches_t__6__u[3U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[3U];
    __Vfunc_sh4_core__DOT__touches_t__6__u[4U] = __Vfunc_sh4_core__DOT__mk_ent__2__uu[4U];
    __Vfunc_sh4_core__DOT__touches_t__6__Vfuncout = (IData)(
                                                            ((0U 
                                                              != 
                                                              (0x700000U 
                                                               & __Vfunc_sh4_core__DOT__touches_t__6__u[1U])) 
                                                             | ((4U 
                                                                 == 
                                                                 (0xf4U 
                                                                  & __Vfunc_sh4_core__DOT__touches_t__6__u[1U])) 
                                                                | (8U 
                                                                   == 
                                                                   (0xf8U 
                                                                    & __Vfunc_sh4_core__DOT__touches_t__6__u[1U])))));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[6U] = ((0xffffdfffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[6U]) 
                                               | ((IData)(__Vfunc_sh4_core__DOT__touches_t__6__Vfuncout) 
                                                  << 0xdU));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[6U] = ((0xffffefffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[6U]) 
                                               | (0x1000U 
                                                  & ((__Vfunc_sh4_core__DOT__mk_ent__2__uu[2U] 
                                                      >> 0x13U) 
                                                     & (((0x27U 
                                                          == 
                                                          (0x3fU 
                                                           & (__Vfunc_sh4_core__DOT__mk_ent__2__uu[2U] 
                                                              >> 0x18U))) 
                                                         | (0x28U 
                                                            == 
                                                            (0x3fU 
                                                             & (__Vfunc_sh4_core__DOT__mk_ent__2__uu[2U] 
                                                                >> 0x18U)))) 
                                                        << 0xcU))));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[6U] = ((0xfffff7ffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[6U]) 
                                               | ((IData)(
                                                          (4U 
                                                           == 
                                                           (0xf4U 
                                                            & __Vfunc_sh4_core__DOT__mk_ent__2__uu[1U]))) 
                                                  << 0xbU));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[6U] = ((0xfffffbffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[6U]) 
                                               | (0x1c00U 
                                                  & ((__Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] 
                                                      >> 0x13U) 
                                                     & (((0U 
                                                          == 
                                                          (0xfU 
                                                           & ((__Vfunc_sh4_core__DOT__mk_ent__2__uu[1U] 
                                                               << 2U) 
                                                              | (__Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] 
                                                                 >> 0x1eU)))) 
                                                         | (8U 
                                                            == 
                                                            (0xfU 
                                                             & ((__Vfunc_sh4_core__DOT__mk_ent__2__uu[1U] 
                                                                 << 2U) 
                                                                | (__Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] 
                                                                   >> 0x1eU))))) 
                                                        << 0xaU))));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[6U] = ((0xfffffdffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[6U]) 
                                               | (0x200U 
                                                  & ((0xe00U 
                                                      & (__Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] 
                                                         >> 0x14U)) 
                                                     | ((0U 
                                                         != 
                                                         (0xfU 
                                                          & ((__Vfunc_sh4_core__DOT__mk_ent__2__uu[1U] 
                                                              << 2U) 
                                                             | (__Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] 
                                                                >> 0x1eU)))) 
                                                        << 9U))));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[6U] = ((0xfffffeffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[6U]) 
                                               | (0x100U 
                                                  & (((0U 
                                                       != 
                                                       (0xfU 
                                                        & ((__Vfunc_sh4_core__DOT__mk_ent__2__uu[1U] 
                                                            << 2U) 
                                                           | (__Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] 
                                                              >> 0x1eU)))) 
                                                      | (IData)(
                                                                ((0x800000U 
                                                                  == 
                                                                  (0x800006U 
                                                                   & __Vfunc_sh4_core__DOT__mk_ent__2__uu[0U])) 
                                                                 & (0U 
                                                                    == 
                                                                    (0xcU 
                                                                     & __Vfunc_sh4_core__DOT__mk_ent__2__uu[1U]))))) 
                                                     << 8U)));
    VL_ASSIGNSEL_WI(274,13,0xb8U, __Vfunc_sh4_core__DOT__mk_ent__2__r, 
                    ((([&]() {
                        vlSelf->__Vfunc_fp_class__7__u[0U] 
                            = __Vfunc_sh4_core__DOT__mk_ent__2__uu[0U];
                        vlSelf->__Vfunc_fp_class__7__u[1U] 
                            = __Vfunc_sh4_core__DOT__mk_ent__2__uu[1U];
                        vlSelf->__Vfunc_fp_class__7__u[2U] 
                            = __Vfunc_sh4_core__DOT__mk_ent__2__uu[2U];
                        vlSelf->__Vfunc_fp_class__7__u[3U] 
                            = __Vfunc_sh4_core__DOT__mk_ent__2__uu[3U];
                        vlSelf->__Vfunc_fp_class__7__u[4U] 
                            = __Vfunc_sh4_core__DOT__mk_ent__2__uu[4U];
                        vlSelf->__Vfunc_fp_class__7__c = 0U;
                        if ((0x800000U & vlSelf->__Vfunc_fp_class__7__u[0U])) {
                            vlSelf->__Vfunc_fp_class__7__c 
                                = ((0x200000U & vlSelf->__Vfunc_fp_class__7__u[0U])
                                    ? ((0x100000U & 
                                        vlSelf->__Vfunc_fp_class__7__u[0U])
                                        ? ((0x80000U 
                                            & vlSelf->__Vfunc_fp_class__7__u[0U])
                                            ? 3U : 
                                           ((0x40000U 
                                             & vlSelf->__Vfunc_fp_class__7__u[0U])
                                             ? 3U : 1U))
                                        : ((0x80000U 
                                            & vlSelf->__Vfunc_fp_class__7__u[0U])
                                            ? ((0x40000U 
                                                & vlSelf->__Vfunc_fp_class__7__u[0U])
                                                ? 1U
                                                : 3U)
                                            : 1U)) : 
                                   ((0x100000U & vlSelf->__Vfunc_fp_class__7__u[0U])
                                     ? ((0x80000U & 
                                         vlSelf->__Vfunc_fp_class__7__u[0U])
                                         ? ((0x40000U 
                                             & vlSelf->__Vfunc_fp_class__7__u[0U])
                                             ? 1U : 
                                            ((0x20000U 
                                              & vlSelf->__Vfunc_fp_class__7__u[0U])
                                              ? 1U : 3U))
                                         : ((0x40000U 
                                             & vlSelf->__Vfunc_fp_class__7__u[0U])
                                             ? ((0x20000U 
                                                 & vlSelf->__Vfunc_fp_class__7__u[0U])
                                                 ? 3U
                                                 : 2U)
                                             : ((0x20000U 
                                                 & vlSelf->__Vfunc_fp_class__7__u[0U])
                                                 ? 5U
                                                 : 2U)))
                                     : ((0x80000U & 
                                         vlSelf->__Vfunc_fp_class__7__u[0U])
                                         ? ((0x40000U 
                                             & vlSelf->__Vfunc_fp_class__7__u[0U])
                                             ? 2U : 
                                            ((0x20000U 
                                              & vlSelf->__Vfunc_fp_class__7__u[0U])
                                              ? 2U : 5U))
                                         : ((0x40000U 
                                             & vlSelf->__Vfunc_fp_class__7__u[0U])
                                             ? 2U : 
                                            ((0x20000U 
                                              & vlSelf->__Vfunc_fp_class__7__u[0U])
                                              ? 2U : 
                                             ((0xbU 
                                               == (0xfU 
                                                   & (vlSelf->__Vfunc_fp_class__7__u[1U] 
                                                      >> 4U)))
                                               ? 3U
                                               : 1U))))));
                        } else if (((IData)((0U != 
                                             (0xcU 
                                              & vlSelf->__Vfunc_fp_class__7__u[1U]))) 
                                    & ((0xaU == (0xfU 
                                                 & (vlSelf->__Vfunc_fp_class__7__u[1U] 
                                                    >> 4U))) 
                                       | (0xbU == (0xfU 
                                                   & (vlSelf->__Vfunc_fp_class__7__u[1U] 
                                                      >> 4U)))))) {
                            vlSelf->__Vfunc_fp_class__7__c = 4U;
                        }
                        vlSelf->__Vfunc_fp_class__7__Vfuncout 
                            = vlSelf->__Vfunc_fp_class__7__c;
                    }(), (IData)(vlSelf->__Vfunc_fp_class__7__Vfuncout)) 
                      << 0xaU) | ([&]() {
                    vlSelf->__Vfunc_fp_flags__8__u[0U] 
                        = __Vfunc_sh4_core__DOT__mk_ent__2__uu[0U];
                    vlSelf->__Vfunc_fp_flags__8__u[1U] 
                        = __Vfunc_sh4_core__DOT__mk_ent__2__uu[1U];
                    vlSelf->__Vfunc_fp_flags__8__u[2U] 
                        = __Vfunc_sh4_core__DOT__mk_ent__2__uu[2U];
                    vlSelf->__Vfunc_fp_flags__8__u[3U] 
                        = __Vfunc_sh4_core__DOT__mk_ent__2__uu[3U];
                    vlSelf->__Vfunc_fp_flags__8__u[4U] 
                        = __Vfunc_sh4_core__DOT__mk_ent__2__uu[4U];
                    vlSelf->__Vfunc_fp_flags__8__rn = 0U;
                    vlSelf->__Vfunc_fp_flags__8__rm = 0U;
                    vlSelf->__Vfunc_fp_flags__8__r0 = 0U;
                    vlSelf->__Vfunc_fp_flags__8__wn = 0U;
                    vlSelf->__Vfunc_fp_flags__8__ru = 0U;
                    vlSelf->__Vfunc_fp_flags__8__wu = 0U;
                    vlSelf->__Vfunc_fp_flags__8__ws = 0U;
                    vlSelf->__Vfunc_fp_flags__8__mac = 0U;
                    if ((0x800000U & vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                        if ((0x200000U & vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                            if ((0x100000U & vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                                if ((1U & (~ (vlSelf->__Vfunc_fp_flags__8__u[0U] 
                                              >> 0x13U)))) {
                                    if ((1U & (~ (vlSelf->__Vfunc_fp_flags__8__u[0U] 
                                                  >> 0x12U)))) {
                                        if ((0x20000U 
                                             & vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                                            vlSelf->__Vfunc_fp_flags__8__rm = 1U;
                                        } else {
                                            vlSelf->__Vfunc_fp_flags__8__wn = 1U;
                                            vlSelf->__Vfunc_fp_flags__8__ws = 1U;
                                        }
                                    }
                                }
                            } else if ((1U & (~ (vlSelf->__Vfunc_fp_flags__8__u[0U] 
                                                 >> 0x13U)))) {
                                if ((0x40000U & vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                                    if ((0x20000U & 
                                         vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                                        vlSelf->__Vfunc_fp_flags__8__ru = 1U;
                                        vlSelf->__Vfunc_fp_flags__8__wn = 1U;
                                        vlSelf->__Vfunc_fp_flags__8__ws = 2U;
                                    } else {
                                        vlSelf->__Vfunc_fp_flags__8__rm = 1U;
                                        vlSelf->__Vfunc_fp_flags__8__wu = 1U;
                                    }
                                } else if ((0x20000U 
                                            & vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                                    vlSelf->__Vfunc_fp_flags__8__rm = 1U;
                                    vlSelf->__Vfunc_fp_flags__8__wn = 1U;
                                    vlSelf->__Vfunc_fp_flags__8__ws = 2U;
                                } else {
                                    vlSelf->__Vfunc_fp_flags__8__wn = 1U;
                                    vlSelf->__Vfunc_fp_flags__8__ws = 2U;
                                }
                            }
                        } else if ((0x100000U & vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                            if ((0x80000U & vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                                if ((0x40000U & vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                                    if ((0x20000U & 
                                         vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                                        vlSelf->__Vfunc_fp_flags__8__wn = 1U;
                                        vlSelf->__Vfunc_fp_flags__8__ws = 2U;
                                    } else {
                                        vlSelf->__Vfunc_fp_flags__8__rn = 1U;
                                        vlSelf->__Vfunc_fp_flags__8__wn = 1U;
                                        vlSelf->__Vfunc_fp_flags__8__ws = 2U;
                                    }
                                } else if ((0x20000U 
                                            & vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                                    vlSelf->__Vfunc_fp_flags__8__rn = 1U;
                                    vlSelf->__Vfunc_fp_flags__8__wn = 1U;
                                    vlSelf->__Vfunc_fp_flags__8__ws = 2U;
                                }
                            } else if ((0x40000U & 
                                        vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                                if ((1U & (~ (vlSelf->__Vfunc_fp_flags__8__u[0U] 
                                              >> 0x11U)))) {
                                    vlSelf->__Vfunc_fp_flags__8__rn = 1U;
                                    vlSelf->__Vfunc_fp_flags__8__rm = 1U;
                                    vlSelf->__Vfunc_fp_flags__8__r0 = 1U;
                                    vlSelf->__Vfunc_fp_flags__8__wn = 1U;
                                    vlSelf->__Vfunc_fp_flags__8__ws = 3U;
                                    vlSelf->__Vfunc_fp_flags__8__mac = 1U;
                                }
                            } else if ((0x20000U & 
                                        vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                                vlSelf->__Vfunc_fp_flags__8__rn = 1U;
                                vlSelf->__Vfunc_fp_flags__8__wn = 1U;
                            } else {
                                vlSelf->__Vfunc_fp_flags__8__rm = 1U;
                                vlSelf->__Vfunc_fp_flags__8__wu = 1U;
                                vlSelf->__Vfunc_fp_flags__8__ws = 3U;
                            }
                        } else if ((0x80000U & vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                            if ((0x40000U & vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                                if ((0x20000U & vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                                    vlSelf->__Vfunc_fp_flags__8__ru = 1U;
                                    vlSelf->__Vfunc_fp_flags__8__wn = 1U;
                                    vlSelf->__Vfunc_fp_flags__8__ws = 3U;
                                } else {
                                    vlSelf->__Vfunc_fp_flags__8__rn = 1U;
                                    vlSelf->__Vfunc_fp_flags__8__rm = 1U;
                                }
                            } else if ((0x20000U & 
                                        vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                                vlSelf->__Vfunc_fp_flags__8__rn = 1U;
                                vlSelf->__Vfunc_fp_flags__8__rm = 1U;
                            } else {
                                vlSelf->__Vfunc_fp_flags__8__rn = 1U;
                                vlSelf->__Vfunc_fp_flags__8__rm = 1U;
                                vlSelf->__Vfunc_fp_flags__8__wn = 1U;
                            }
                        } else if ((0x40000U & vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                            vlSelf->__Vfunc_fp_flags__8__rn = 1U;
                            vlSelf->__Vfunc_fp_flags__8__rm = 1U;
                            vlSelf->__Vfunc_fp_flags__8__wn = 1U;
                            vlSelf->__Vfunc_fp_flags__8__ws = 3U;
                        } else if ((0x20000U & vlSelf->__Vfunc_fp_flags__8__u[0U])) {
                            vlSelf->__Vfunc_fp_flags__8__rn = 1U;
                            vlSelf->__Vfunc_fp_flags__8__rm = 1U;
                            vlSelf->__Vfunc_fp_flags__8__wn = 1U;
                            vlSelf->__Vfunc_fp_flags__8__ws = 3U;
                        } else {
                            vlSelf->__Vfunc_fp_flags__8__ru 
                                = (IData)((0xa4U == 
                                           (0xf4U & 
                                            vlSelf->__Vfunc_fp_flags__8__u[1U])));
                            vlSelf->__Vfunc_fp_flags__8__wu 
                                = (IData)((0xa8U == 
                                           (0xf8U & 
                                            vlSelf->__Vfunc_fp_flags__8__u[1U])));
                        }
                    } else {
                        vlSelf->__Vfunc_fp_flags__8__ru 
                            = (IData)((0xa4U == (0xf4U 
                                                 & vlSelf->__Vfunc_fp_flags__8__u[1U])));
                        vlSelf->__Vfunc_fp_flags__8__wu 
                            = (IData)((0xa8U == (0xf8U 
                                                 & vlSelf->__Vfunc_fp_flags__8__u[1U])));
                    }
                    vlSelf->__Vfunc_fp_flags__8__Vfuncout 
                        = (((IData)(vlSelf->__Vfunc_fp_flags__8__rn) 
                            << 9U) | (((IData)(vlSelf->__Vfunc_fp_flags__8__rm) 
                                       << 8U) | (((IData)(vlSelf->__Vfunc_fp_flags__8__r0) 
                                                  << 7U) 
                                                 | (((IData)(vlSelf->__Vfunc_fp_flags__8__wn) 
                                                     << 6U) 
                                                    | (((IData)(vlSelf->__Vfunc_fp_flags__8__ru) 
                                                        << 5U) 
                                                       | (((IData)(vlSelf->__Vfunc_fp_flags__8__wu) 
                                                           << 4U) 
                                                          | (((IData)(vlSelf->__Vfunc_fp_flags__8__ws) 
                                                              << 1U) 
                                                             | (IData)(vlSelf->__Vfunc_fp_flags__8__mac))))))));
                }(), (IData)(vlSelf->__Vfunc_fp_flags__8__Vfuncout))));
    if (vlSelf->sh4_core__DOT__qc_resp) {
        vlSelf->sh4_core__DOT__qc_nx_k = vlSelf->sh4_core__DOT__qk_r;
        vlSelf->sh4_core__DOT__qc_nx_d = vlSelf->sh4_core__DOT__qd_r;
    } else {
        vlSelf->sh4_core__DOT__qc_nx_k = vlSelf->sh4_core__DOT__qk_n;
        vlSelf->sh4_core__DOT__qc_nx_d = vlSelf->sh4_core__DOT__qd_n;
    }
    __Vfunc_sh4_core__DOT__mk_ent__2__r[6U] = ((0xffffffdfU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[6U]) 
                                               | ((IData)(
                                                          (0xae0000U 
                                                           == 
                                                           (0xbe0000U 
                                                            & __Vfunc_sh4_core__DOT__mk_ent__2__uu[0U]))) 
                                                  << 5U));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[5U] = ((0xff7fffffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[5U]) 
                                               | (0xff800000U 
                                                  & (__Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] 
                                                     & ((((0x18U 
                                                           == 
                                                           (0x1fU 
                                                            & (__Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] 
                                                               >> 0x11U))) 
                                                          | (0xfU 
                                                             == 
                                                             (0x1fU 
                                                              & (__Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] 
                                                                 >> 0x11U)))) 
                                                         | (0x10U 
                                                            == 
                                                            (0x1fU 
                                                             & (__Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] 
                                                                >> 0x11U)))) 
                                                        << 0x17U))));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[5U] = ((0xff9fffffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[5U]) 
                                               | (0xffe00000U 
                                                  & (((IData)(
                                                              (0x980000U 
                                                               == 
                                                               (0xbe0000U 
                                                                & __Vfunc_sh4_core__DOT__mk_ent__2__uu[0U]))) 
                                                      << 0x16U) 
                                                     | (0x3fe00000U 
                                                        & ((__Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] 
                                                            >> 2U) 
                                                           & (((0xbU 
                                                                == 
                                                                (0x1fU 
                                                                 & (__Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] 
                                                                    >> 0x11U))) 
                                                               | (0xcU 
                                                                  == 
                                                                  (0x1fU 
                                                                   & (__Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] 
                                                                      >> 0x11U)))) 
                                                              << 0x15U))))));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[6U] = ((0xffffff7fU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[6U]) 
                                               | ((IData)(
                                                          (0U 
                                                           != 
                                                           (0x40e00U 
                                                            & __Vfunc_sh4_core__DOT__mk_ent__2__uu[1U]))) 
                                                  << 7U));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[0U] = ((0x7fffffffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[0U]) 
                                               | (__Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] 
                                                  << 0x1fU));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[1U] = ((__Vfunc_sh4_core__DOT__mk_ent__2__uu[0U] 
                                                >> 1U) 
                                               | (__Vfunc_sh4_core__DOT__mk_ent__2__uu[1U] 
                                                  << 0x1fU));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[2U] = ((__Vfunc_sh4_core__DOT__mk_ent__2__uu[1U] 
                                                >> 1U) 
                                               | (__Vfunc_sh4_core__DOT__mk_ent__2__uu[2U] 
                                                  << 0x1fU));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[3U] = ((__Vfunc_sh4_core__DOT__mk_ent__2__uu[2U] 
                                                >> 1U) 
                                               | (__Vfunc_sh4_core__DOT__mk_ent__2__uu[3U] 
                                                  << 0x1fU));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[4U] = ((__Vfunc_sh4_core__DOT__mk_ent__2__uu[3U] 
                                                >> 1U) 
                                               | (__Vfunc_sh4_core__DOT__mk_ent__2__uu[4U] 
                                                  << 0x1fU));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[5U] = ((0xffff8000U 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[5U]) 
                                               | (__Vfunc_sh4_core__DOT__mk_ent__2__uu[4U] 
                                                  >> 1U));
    __Vfunc_sh4_core__DOT__phys__9__bank = __Vfunc_sh4_core__DOT__mk_ent__2__bank;
    __Vfunc_sh4_core__DOT__phys__9__r = (0x3fU & (__Vfunc_sh4_core__DOT__mk_ent__2__uu[3U] 
                                                  >> 0x17U));
    __Vfunc_sh4_core__DOT__phys__9__b = (1U & ((0x20U 
                                                & (IData)(__Vfunc_sh4_core__DOT__phys__9__r))
                                                ? (~ (IData)(__Vfunc_sh4_core__DOT__phys__9__bank))
                                                : (IData)(__Vfunc_sh4_core__DOT__phys__9__bank)));
    __Vfunc_sh4_core__DOT__phys__9__Vfuncout = (0x1fU 
                                                & ((0x10U 
                                                    & (IData)(__Vfunc_sh4_core__DOT__phys__9__r))
                                                    ? 
                                                   ((IData)(0x18U) 
                                                    + 
                                                    (1U 
                                                     & (IData)(__Vfunc_sh4_core__DOT__phys__9__r)))
                                                    : 
                                                   ((8U 
                                                     & (IData)(__Vfunc_sh4_core__DOT__phys__9__r))
                                                     ? 
                                                    ((IData)(0x10U) 
                                                     + 
                                                     (7U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__9__r)))
                                                     : 
                                                    (((IData)(__Vfunc_sh4_core__DOT__phys__9__b) 
                                                      << 3U) 
                                                     | (7U 
                                                        & (IData)(__Vfunc_sh4_core__DOT__phys__9__r))))));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[0U] = ((0x83ffffffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[0U]) 
                                               | ((IData)(__Vfunc_sh4_core__DOT__phys__9__Vfuncout) 
                                                  << 0x1aU));
    __Vfunc_sh4_core__DOT__phys__10__bank = __Vfunc_sh4_core__DOT__mk_ent__2__bank;
    __Vfunc_sh4_core__DOT__phys__10__r = (0x3fU & (
                                                   __Vfunc_sh4_core__DOT__mk_ent__2__uu[3U] 
                                                   >> 0x11U));
    __Vfunc_sh4_core__DOT__phys__10__b = (1U & ((0x20U 
                                                 & (IData)(__Vfunc_sh4_core__DOT__phys__10__r))
                                                 ? 
                                                (~ (IData)(__Vfunc_sh4_core__DOT__phys__10__bank))
                                                 : (IData)(__Vfunc_sh4_core__DOT__phys__10__bank)));
    __Vfunc_sh4_core__DOT__phys__10__Vfuncout = (0x1fU 
                                                 & ((0x10U 
                                                     & (IData)(__Vfunc_sh4_core__DOT__phys__10__r))
                                                     ? 
                                                    ((IData)(0x18U) 
                                                     + 
                                                     (1U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__10__r)))
                                                     : 
                                                    ((8U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__10__r))
                                                      ? 
                                                     ((IData)(0x10U) 
                                                      + 
                                                      (7U 
                                                       & (IData)(__Vfunc_sh4_core__DOT__phys__10__r)))
                                                      : 
                                                     (((IData)(__Vfunc_sh4_core__DOT__phys__10__b) 
                                                       << 3U) 
                                                      | (7U 
                                                         & (IData)(__Vfunc_sh4_core__DOT__phys__10__r))))));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[0U] = ((0xfc1fffffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[0U]) 
                                               | ((IData)(__Vfunc_sh4_core__DOT__phys__10__Vfuncout) 
                                                  << 0x15U));
    __Vfunc_sh4_core__DOT__phys__11__bank = __Vfunc_sh4_core__DOT__mk_ent__2__bank;
    __Vfunc_sh4_core__DOT__phys__11__b = __Vfunc_sh4_core__DOT__phys__11__bank;
    __Vfunc_sh4_core__DOT__phys__11__Vfuncout = ((IData)(__Vfunc_sh4_core__DOT__phys__11__b) 
                                                 << 3U);
    __Vfunc_sh4_core__DOT__mk_ent__2__r[0U] = ((0xffe0ffffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[0U]) 
                                               | ((IData)(__Vfunc_sh4_core__DOT__phys__11__Vfuncout) 
                                                  << 0x10U));
    __Vfunc_sh4_core__DOT__phys__12__bank = __Vfunc_sh4_core__DOT__mk_ent__2__bank;
    __Vfunc_sh4_core__DOT__phys__12__r = (0x3fU & (
                                                   __Vfunc_sh4_core__DOT__mk_ent__2__uu[3U] 
                                                   >> 8U));
    __Vfunc_sh4_core__DOT__phys__12__b = (1U & ((0x20U 
                                                 & (IData)(__Vfunc_sh4_core__DOT__phys__12__r))
                                                 ? 
                                                (~ (IData)(__Vfunc_sh4_core__DOT__phys__12__bank))
                                                 : (IData)(__Vfunc_sh4_core__DOT__phys__12__bank)));
    __Vfunc_sh4_core__DOT__phys__12__Vfuncout = (0x1fU 
                                                 & ((0x10U 
                                                     & (IData)(__Vfunc_sh4_core__DOT__phys__12__r))
                                                     ? 
                                                    ((IData)(0x18U) 
                                                     + 
                                                     (1U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__12__r)))
                                                     : 
                                                    ((8U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__12__r))
                                                      ? 
                                                     ((IData)(0x10U) 
                                                      + 
                                                      (7U 
                                                       & (IData)(__Vfunc_sh4_core__DOT__phys__12__r)))
                                                      : 
                                                     (((IData)(__Vfunc_sh4_core__DOT__phys__12__b) 
                                                       << 3U) 
                                                      | (7U 
                                                         & (IData)(__Vfunc_sh4_core__DOT__phys__12__r))))));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[0U] = ((0xffff07ffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[0U]) 
                                               | ((IData)(__Vfunc_sh4_core__DOT__phys__12__Vfuncout) 
                                                  << 0xbU));
    __Vfunc_sh4_core__DOT__phys__13__bank = __Vfunc_sh4_core__DOT__mk_ent__2__bank;
    __Vfunc_sh4_core__DOT__phys__13__r = (0x3fU & (
                                                   __Vfunc_sh4_core__DOT__mk_ent__2__uu[3U] 
                                                   >> 1U));
    __Vfunc_sh4_core__DOT__phys__13__b = (1U & ((0x20U 
                                                 & (IData)(__Vfunc_sh4_core__DOT__phys__13__r))
                                                 ? 
                                                (~ (IData)(__Vfunc_sh4_core__DOT__phys__13__bank))
                                                 : (IData)(__Vfunc_sh4_core__DOT__phys__13__bank)));
    __Vfunc_sh4_core__DOT__phys__13__Vfuncout = (0x1fU 
                                                 & ((0x10U 
                                                     & (IData)(__Vfunc_sh4_core__DOT__phys__13__r))
                                                     ? 
                                                    ((IData)(0x18U) 
                                                     + 
                                                     (1U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__13__r)))
                                                     : 
                                                    ((8U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__13__r))
                                                      ? 
                                                     ((IData)(0x10U) 
                                                      + 
                                                      (7U 
                                                       & (IData)(__Vfunc_sh4_core__DOT__phys__13__r)))
                                                      : 
                                                     (((IData)(__Vfunc_sh4_core__DOT__phys__13__b) 
                                                       << 3U) 
                                                      | (7U 
                                                         & (IData)(__Vfunc_sh4_core__DOT__phys__13__r))))));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[0U] = ((0xfffff83fU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[0U]) 
                                               | ((IData)(__Vfunc_sh4_core__DOT__phys__13__Vfuncout) 
                                                  << 6U));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[5U] = ((0xffe7ffffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[5U]) 
                                               | ((((5U 
                                                     == 
                                                     (7U 
                                                      & (__Vfunc_sh4_core__DOT__mk_ent__2__uu[1U] 
                                                         >> 0xcU))) 
                                                    | (6U 
                                                       == 
                                                       (7U 
                                                        & (__Vfunc_sh4_core__DOT__mk_ent__2__uu[1U] 
                                                           >> 0xcU))))
                                                    ? 1U
                                                    : 
                                                   ((7U 
                                                     == 
                                                     (7U 
                                                      & (__Vfunc_sh4_core__DOT__mk_ent__2__uu[1U] 
                                                         >> 0xcU)))
                                                     ? 2U
                                                     : 0U)) 
                                                  << 0x13U));
    __Vfunc_sh4_core__DOT__mk_ent__2__r[5U] = ((0xfff8ffffU 
                                                & __Vfunc_sh4_core__DOT__mk_ent__2__r[5U]) 
                                               | (((0x4000U 
                                                    & __Vfunc_sh4_core__DOT__mk_ent__2__uu[1U])
                                                    ? 
                                                   ((0x1000U 
                                                     & __Vfunc_sh4_core__DOT__mk_ent__2__uu[1U])
                                                     ? 1U
                                                     : 2U)
                                                    : 
                                                   ((0x2000U 
                                                     & __Vfunc_sh4_core__DOT__mk_ent__2__uu[1U])
                                                     ? 
                                                    ((0x1000U 
                                                      & __Vfunc_sh4_core__DOT__mk_ent__2__uu[1U])
                                                      ? 1U
                                                      : 3U)
                                                     : 0U)) 
                                                  << 0x10U));
    __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[0U] 
        = __Vfunc_sh4_core__DOT__mk_ent__2__r[0U];
    __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[1U] 
        = __Vfunc_sh4_core__DOT__mk_ent__2__r[1U];
    __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[2U] 
        = __Vfunc_sh4_core__DOT__mk_ent__2__r[2U];
    __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[3U] 
        = __Vfunc_sh4_core__DOT__mk_ent__2__r[3U];
    __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[4U] 
        = __Vfunc_sh4_core__DOT__mk_ent__2__r[4U];
    __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[5U] 
        = __Vfunc_sh4_core__DOT__mk_ent__2__r[5U];
    __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[6U] 
        = __Vfunc_sh4_core__DOT__mk_ent__2__r[6U];
    __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[7U] 
        = __Vfunc_sh4_core__DOT__mk_ent__2__r[7U];
    __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[8U] 
        = __Vfunc_sh4_core__DOT__mk_ent__2__r[8U];
    vlSelf->sh4_core__DOT__d_entp[0U] = __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[0U];
    vlSelf->sh4_core__DOT__d_entp[1U] = __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[1U];
    vlSelf->sh4_core__DOT__d_entp[2U] = __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[2U];
    vlSelf->sh4_core__DOT__d_entp[3U] = __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[3U];
    vlSelf->sh4_core__DOT__d_entp[4U] = __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[4U];
    vlSelf->sh4_core__DOT__d_entp[5U] = __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[5U];
    vlSelf->sh4_core__DOT__d_entp[6U] = __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[6U];
    vlSelf->sh4_core__DOT__d_entp[7U] = __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[7U];
    vlSelf->sh4_core__DOT__d_entp[8U] = __Vfunc_sh4_core__DOT__mk_ent__2__Vfuncout[8U];
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_rd__BRA__0__KET____DOT__p__DOT__wd 
        = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wd;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_rd__BRA__1__KET____DOT__p__DOT__wd 
        = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wd;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_rd__BRA__2__KET____DOT__p__DOT__wd 
        = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wd;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_rd__BRA__3__KET____DOT__p__DOT__wd 
        = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__wd;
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
    vlSelf->sh4_core__DOT__lv_l0 = ((IData)(vlSelf->sh4_core__DOT__dc_q0) 
                                    & (IData)(vlSelf->sh4_core__DOT__qc_ok));
    vlSelf->sh4_core__DOT__ld_pz = ((~ (IData)(vlSelf->sh4_core__DOT__byp)) 
                                    & (IData)(vlSelf->sh4_core__DOT____VdfgTmp_h67e98488__0));
    vlSelf->sh4_core__DOT__ld_ir = ((IData)(vlSelf->sh4_core__DOT__byp)
                                     ? vlSelf->sh4_core__DOT__hw
                                    [(3U & (IData)(vlSelf->if_rtag))]
                                     : (IData)(vlSelf->sh4_core__DOT____VdfgTmp_h1218ab09__0));
    vlSelf->sh4_core__DOT__dq_pb = ((IData)(vlSelf->sh4_core__DOT__qc_nz) 
                                    | (IData)(vlSelf->sh4_core__DOT__byp));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__fma_v 
        = (((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__lau) 
            & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__op_fmu)) 
           | ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__lv) 
              | (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__go_pf)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__x_fin 
        = ((~ (IData)(vlSelf->sh4_core__DOT__fp_go)) 
           & ((~ (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__go_r)) 
              & (0U == (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__st_n))));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_rd__BRA__0__KET____DOT__p__DOT__we 
        = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__we;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_rd__BRA__1__KET____DOT__p__DOT__we 
        = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__we;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_rd__BRA__2__KET____DOT__p__DOT__we 
        = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__we;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_rd__BRA__3__KET____DOT__p__DOT__we 
        = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__we;
    vlSelf->sh4_core__DOT__if_addr = vlSelf->if_addr;
    vlSelf->sh4_core__DOT__if_tag = vlSelf->if_tag;
    vlSelf->if_hx = vlSelf->sh4_core__DOT__if_hx;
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
    vlSelf->dbg_st = (QData)((IData)((((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__dbg_f) 
                                       << 0x15U) | 
                                      (((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__busy) 
                                        << 0x14U) | 
                                       (((IData)(vlSelf->sh4_core__DOT__hz_fp) 
                                         << 0x13U) 
                                        | (((IData)(vlSelf->sh4_core__DOT__dbg_ib0_v) 
                                            << 0x12U) 
                                           | (((IData)(vlSelf->sh4_core__DOT__dq_v) 
                                               << 0x11U) 
                                              | (((IData)(vlSelf->sh4_core__DOT__e_fp) 
                                                  << 0x10U) 
                                                 | (((IData)(vlSelf->sh4_core__DOT__m_fplong) 
                                                     << 0xfU) 
                                                    | (((IData)(vlSelf->sh4_core__DOT__pe_r) 
                                                        << 0xeU) 
                                                       | (((IData)(vlSelf->sh4_core__DOT__hz_ld) 
                                                           << 0xdU) 
                                                          | (((IData)(vlSelf->sh4_core__DOT__hz_cr) 
                                                              << 0xcU) 
                                                             | (((IData)(vlSelf->sh4_core__DOT__hz_mac) 
                                                                 << 0xbU) 
                                                                | (((IData)(vlSelf->sh4_core__DOT__hz_misc) 
                                                                    << 0xaU) 
                                                                   | (((IData)(vlSelf->sh4_core__DOT__blk) 
                                                                       << 9U) 
                                                                      | ((IData)(vlSelf->sh4_core__DOT__sleep_q) 
                                                                         << 8U))))))))))))))));
    vlSelf->sh4_core__DOT__stall = ((IData)(vlSelf->sh4_core__DOT__blk) 
                                    | (((~ (IData)(vlSelf->sh4_core__DOT__ib0_ex)) 
                                        & ((IData)(vlSelf->sh4_core__DOT__hz_ld) 
                                           | ((IData)(vlSelf->sh4_core__DOT__hz_cr) 
                                              | ((IData)(vlSelf->sh4_core__DOT__hz_mac) 
                                                 | ((IData)(vlSelf->sh4_core__DOT__hz_fp) 
                                                    | (IData)(vlSelf->sh4_core__DOT__hz_misc)))))) 
                                       | ((~ (IData)(vlSelf->sh4_core__DOT__dqds)) 
                                          & (IData)(vlSelf->sh4_core__DOT__need_ds))));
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
    vlSelf->sh4_core__DOT__dc_q2 = ((IData)(vlSelf->sh4_core__DOT__dc_q0) 
                                    | (IData)(vlSelf->sh4_core__DOT__dtn0));
    vlSelf->sh4_core__DOT__dt_r = ((~ (IData)(vlSelf->sh4_core__DOT__dq_keep)) 
                                   & (IData)(vlSelf->sh4_core__DOT__fe_redir));
    vlSelf->dr_xflush = ((~ (IData)(vlSelf->sh4_core__DOT__x_busy_q)) 
                         & ((IData)(vlSelf->sh4_core__DOT__take) 
                            | ((IData)(vlSelf->sh4_core__DOT__fpx_go) 
                               | (IData)(vlSelf->sh4_core__DOT__irq_go))));
    vlSelf->sh4_core__DOT__dsu[0U] = vlSelf->sh4_core__DOT__dec__DOT__us[0U];
    vlSelf->sh4_core__DOT__dsu[1U] = vlSelf->sh4_core__DOT__dec__DOT__us[1U];
    vlSelf->sh4_core__DOT__dsu[2U] = vlSelf->sh4_core__DOT__dec__DOT__us[2U];
    vlSelf->sh4_core__DOT__dsu[3U] = vlSelf->sh4_core__DOT__dec__DOT__us[3U];
    vlSelf->sh4_core__DOT__dsu[4U] = vlSelf->sh4_core__DOT__dec__DOT__us[4U];
    __Vfunc_sh4_core__DOT__mk_ent__14__pr = (1U & (vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__fpscr_o 
                                                   >> 0x13U));
    __Vfunc_sh4_core__DOT__mk_ent__14__bank = vlSelf->sh4_core__DOT__bk;
    __Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] = vlSelf->sh4_core__DOT__dec__DOT__us[0U];
    __Vfunc_sh4_core__DOT__mk_ent__14__uu[1U] = vlSelf->sh4_core__DOT__dec__DOT__us[1U];
    __Vfunc_sh4_core__DOT__mk_ent__14__uu[2U] = vlSelf->sh4_core__DOT__dec__DOT__us[2U];
    __Vfunc_sh4_core__DOT__mk_ent__14__uu[3U] = vlSelf->sh4_core__DOT__dec__DOT__us[3U];
    __Vfunc_sh4_core__DOT__mk_ent__14__uu[4U] = vlSelf->sh4_core__DOT__dec__DOT__us[4U];
    __Vfunc_sh4_core__DOT__mk_ent__14__r[0U] = Vsh4_core__ConstPool__CONST_hed984950_0[0U];
    __Vfunc_sh4_core__DOT__mk_ent__14__r[1U] = Vsh4_core__ConstPool__CONST_hed984950_0[1U];
    __Vfunc_sh4_core__DOT__mk_ent__14__r[2U] = Vsh4_core__ConstPool__CONST_hed984950_0[2U];
    __Vfunc_sh4_core__DOT__mk_ent__14__r[3U] = Vsh4_core__ConstPool__CONST_hed984950_0[3U];
    __Vfunc_sh4_core__DOT__mk_ent__14__r[4U] = Vsh4_core__ConstPool__CONST_hed984950_0[4U];
    __Vfunc_sh4_core__DOT__mk_ent__14__r[5U] = Vsh4_core__ConstPool__CONST_hed984950_0[5U];
    __Vfunc_sh4_core__DOT__mk_ent__14__r[6U] = Vsh4_core__ConstPool__CONST_hed984950_0[6U];
    __Vfunc_sh4_core__DOT__mk_ent__14__r[7U] = Vsh4_core__ConstPool__CONST_hed984950_0[7U];
    __Vfunc_sh4_core__DOT__mk_ent__14__r[8U] = Vsh4_core__ConstPool__CONST_hed984950_0[8U];
    __Vfunc_sh4_core__DOT__mk_frf__15__pr = __Vfunc_sh4_core__DOT__mk_ent__14__pr;
    __Vfunc_sh4_core__DOT__mk_frf__15__uu[0U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[0U];
    __Vfunc_sh4_core__DOT__mk_frf__15__uu[1U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[1U];
    __Vfunc_sh4_core__DOT__mk_frf__15__uu[2U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[2U];
    __Vfunc_sh4_core__DOT__mk_frf__15__uu[3U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[3U];
    __Vfunc_sh4_core__DOT__mk_frf__15__uu[4U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[4U];
    __Vfunc_sh4_core__DOT__mk_frf__15__dbl = ((IData)(__Vfunc_sh4_core__DOT__mk_frf__15__pr) 
                                              & (((((((((1U 
                                                         == 
                                                         (0x1fU 
                                                          & (__Vfunc_sh4_core__DOT__mk_frf__15__uu[0U] 
                                                             >> 0x11U))) 
                                                        | (2U 
                                                           == 
                                                           (0x1fU 
                                                            & (__Vfunc_sh4_core__DOT__mk_frf__15__uu[0U] 
                                                               >> 0x11U)))) 
                                                       | (3U 
                                                          == 
                                                          (0x1fU 
                                                           & (__Vfunc_sh4_core__DOT__mk_frf__15__uu[0U] 
                                                              >> 0x11U)))) 
                                                      | (4U 
                                                         == 
                                                         (0x1fU 
                                                          & (__Vfunc_sh4_core__DOT__mk_frf__15__uu[0U] 
                                                             >> 0x11U)))) 
                                                     | (9U 
                                                        == 
                                                        (0x1fU 
                                                         & (__Vfunc_sh4_core__DOT__mk_frf__15__uu[0U] 
                                                            >> 0x11U)))) 
                                                    | (5U 
                                                       == 
                                                       (0x1fU 
                                                        & (__Vfunc_sh4_core__DOT__mk_frf__15__uu[0U] 
                                                           >> 0x11U)))) 
                                                   | (6U 
                                                      == 
                                                      (0x1fU 
                                                       & (__Vfunc_sh4_core__DOT__mk_frf__15__uu[0U] 
                                                          >> 0x11U)))) 
                                                  | (8U 
                                                     == 
                                                     (0x1fU 
                                                      & (__Vfunc_sh4_core__DOT__mk_frf__15__uu[0U] 
                                                         >> 0x11U)))) 
                                                 | (0x15U 
                                                    == 
                                                    (0x1fU 
                                                     & (__Vfunc_sh4_core__DOT__mk_frf__15__uu[0U] 
                                                        >> 0x11U)))));
    __Vfunc_sh4_core__DOT__mk_frf__15__Vfuncout = (
                                                   (((0xbU 
                                                      == 
                                                      (0x1fU 
                                                       & (__Vfunc_sh4_core__DOT__mk_frf__15__uu[0U] 
                                                          >> 0x11U))) 
                                                     | (0xcU 
                                                        == 
                                                        (0x1fU 
                                                         & (__Vfunc_sh4_core__DOT__mk_frf__15__uu[0U] 
                                                            >> 0x11U)))) 
                                                    << 2U) 
                                                   | (((IData)(__Vfunc_sh4_core__DOT__mk_frf__15__dbl) 
                                                       << 1U) 
                                                      | (0x19U 
                                                         == 
                                                         (0x1fU 
                                                          & (__Vfunc_sh4_core__DOT__mk_frf__15__uu[0U] 
                                                             >> 0x11U)))));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[6U] = ((0xe3ffffffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[6U]) 
                                                | ((IData)(__Vfunc_sh4_core__DOT__mk_frf__15__Vfuncout) 
                                                   << 0x1aU));
    __Vfunc_cr_rmask__16__u[0U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[0U];
    __Vfunc_cr_rmask__16__u[1U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[1U];
    __Vfunc_cr_rmask__16__u[2U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[2U];
    __Vfunc_cr_rmask__16__u[3U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[3U];
    __Vfunc_cr_rmask__16__u[4U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[4U];
    __Vfunc_cr_rmask__16__mk = 0U;
    if ((4U & __Vfunc_cr_rmask__16__u[1U])) {
        __Vfunc_cr_rmask__16__mk = (0xfffU & ((IData)(__Vfunc_cr_rmask__16__mk) 
                                              | ((IData)(1U) 
                                                 << 
                                                 (0xfU 
                                                  & (__Vfunc_cr_rmask__16__u[1U] 
                                                     >> 4U)))));
    }
    if (((IData)((0U != (0xc0000U & __Vfunc_cr_rmask__16__u[1U]))) 
         & ((5U == (7U & (__Vfunc_cr_rmask__16__u[1U] 
                          >> 0xcU))) | (6U == (7U & 
                                               (__Vfunc_cr_rmask__16__u[1U] 
                                                >> 0xcU)))))) {
        __Vfunc_cr_rmask__16__mk = (2U | (IData)(__Vfunc_cr_rmask__16__mk));
    }
    if (((__Vfunc_cr_rmask__16__u[4U] >> 3U) & (7U 
                                                == 
                                                (0xfU 
                                                 & ((__Vfunc_cr_rmask__16__u[4U] 
                                                     << 2U) 
                                                    | (__Vfunc_cr_rmask__16__u[3U] 
                                                       >> 0x1eU)))))) {
        __Vfunc_cr_rmask__16__mk = (0x200U | (IData)(__Vfunc_cr_rmask__16__mk));
    }
    if (((__Vfunc_cr_rmask__16__u[4U] >> 3U) & (0xaU 
                                                == 
                                                (0xfU 
                                                 & ((__Vfunc_cr_rmask__16__u[4U] 
                                                     << 2U) 
                                                    | (__Vfunc_cr_rmask__16__u[3U] 
                                                       >> 0x1eU)))))) {
        __Vfunc_cr_rmask__16__mk = (0x18U | (IData)(__Vfunc_cr_rmask__16__mk));
    }
    if (((__Vfunc_cr_rmask__16__u[0U] >> 0x17U) & (
                                                   ((7U 
                                                     == 
                                                     (0x1fU 
                                                      & (__Vfunc_cr_rmask__16__u[0U] 
                                                         >> 0x11U))) 
                                                    | (0x14U 
                                                       == 
                                                       (0x1fU 
                                                        & (__Vfunc_cr_rmask__16__u[0U] 
                                                           >> 0x11U)))) 
                                                   | (0x13U 
                                                      == 
                                                      (0x1fU 
                                                       & (__Vfunc_cr_rmask__16__u[0U] 
                                                          >> 0x11U)))))) {
        __Vfunc_cr_rmask__16__mk = (0x400U | (IData)(__Vfunc_cr_rmask__16__mk));
    }
    __Vfunc_cr_rmask__16__Vfuncout = __Vfunc_cr_rmask__16__mk;
    __Vfunc_sh4_core__DOT__mk_ent__14__r[6U] = ((0xfc003fffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[6U]) 
                                                | ((IData)(__Vfunc_cr_rmask__16__Vfuncout) 
                                                   << 0xeU));
    __Vfunc_sh4_core__DOT__srw_of__17__u[0U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[0U];
    __Vfunc_sh4_core__DOT__srw_of__17__u[1U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[1U];
    __Vfunc_sh4_core__DOT__srw_of__17__u[2U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[2U];
    __Vfunc_sh4_core__DOT__srw_of__17__u[3U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[3U];
    __Vfunc_sh4_core__DOT__srw_of__17__u[4U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[4U];
    __Vfunc_sh4_core__DOT__srw_of__17__Vfuncout = (1U 
                                                   & ((0U 
                                                       != 
                                                       (0x16000000U 
                                                        & __Vfunc_sh4_core__DOT__srw_of__17__u[0U])) 
                                                      | ((((8U 
                                                            == 
                                                            (0xf8U 
                                                             & __Vfunc_sh4_core__DOT__srw_of__17__u[1U])) 
                                                           | ((__Vfunc_sh4_core__DOT__srw_of__17__u[4U] 
                                                               >> 3U) 
                                                              & (0xaU 
                                                                 == 
                                                                 (0xfU 
                                                                  & ((__Vfunc_sh4_core__DOT__srw_of__17__u[4U] 
                                                                      << 2U) 
                                                                     | (__Vfunc_sh4_core__DOT__srw_of__17__u[3U] 
                                                                        >> 0x1eU)))))) 
                                                          | (0xb8U 
                                                             == 
                                                             (0xf8U 
                                                              & __Vfunc_sh4_core__DOT__srw_of__17__u[1U]))) 
                                                         | ((__Vfunc_sh4_core__DOT__srw_of__17__u[0U] 
                                                             >> 0x17U) 
                                                            & ((0x16U 
                                                                == 
                                                                (0x1fU 
                                                                 & (__Vfunc_sh4_core__DOT__srw_of__17__u[0U] 
                                                                    >> 0x11U))) 
                                                               | (0x17U 
                                                                  == 
                                                                  (0x1fU 
                                                                   & (__Vfunc_sh4_core__DOT__srw_of__17__u[0U] 
                                                                      >> 0x11U))))))));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[6U] = ((0xffffffbfU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[6U]) 
                                                | ((IData)(__Vfunc_sh4_core__DOT__srw_of__17__Vfuncout) 
                                                   << 6U));
    __Vfunc_sh4_core__DOT__touches_t__18__u[0U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[0U];
    __Vfunc_sh4_core__DOT__touches_t__18__u[1U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[1U];
    __Vfunc_sh4_core__DOT__touches_t__18__u[2U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[2U];
    __Vfunc_sh4_core__DOT__touches_t__18__u[3U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[3U];
    __Vfunc_sh4_core__DOT__touches_t__18__u[4U] = __Vfunc_sh4_core__DOT__mk_ent__14__uu[4U];
    __Vfunc_sh4_core__DOT__touches_t__18__Vfuncout 
        = (IData)(((0U != (0x700000U & __Vfunc_sh4_core__DOT__touches_t__18__u[1U])) 
                   | ((4U == (0xf4U & __Vfunc_sh4_core__DOT__touches_t__18__u[1U])) 
                      | (8U == (0xf8U & __Vfunc_sh4_core__DOT__touches_t__18__u[1U])))));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[6U] = ((0xffffdfffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[6U]) 
                                                | ((IData)(__Vfunc_sh4_core__DOT__touches_t__18__Vfuncout) 
                                                   << 0xdU));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[6U] = ((0xffffefffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[6U]) 
                                                | (0x1000U 
                                                   & ((__Vfunc_sh4_core__DOT__mk_ent__14__uu[2U] 
                                                       >> 0x13U) 
                                                      & (((0x27U 
                                                           == 
                                                           (0x3fU 
                                                            & (__Vfunc_sh4_core__DOT__mk_ent__14__uu[2U] 
                                                               >> 0x18U))) 
                                                          | (0x28U 
                                                             == 
                                                             (0x3fU 
                                                              & (__Vfunc_sh4_core__DOT__mk_ent__14__uu[2U] 
                                                                 >> 0x18U)))) 
                                                         << 0xcU))));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[6U] = ((0xfffff7ffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[6U]) 
                                                | ((IData)(
                                                           (4U 
                                                            == 
                                                            (0xf4U 
                                                             & __Vfunc_sh4_core__DOT__mk_ent__14__uu[1U]))) 
                                                   << 0xbU));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[6U] = ((0xfffffbffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[6U]) 
                                                | (0x1c00U 
                                                   & ((__Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] 
                                                       >> 0x13U) 
                                                      & (((0U 
                                                           == 
                                                           (0xfU 
                                                            & ((__Vfunc_sh4_core__DOT__mk_ent__14__uu[1U] 
                                                                << 2U) 
                                                               | (__Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] 
                                                                  >> 0x1eU)))) 
                                                          | (8U 
                                                             == 
                                                             (0xfU 
                                                              & ((__Vfunc_sh4_core__DOT__mk_ent__14__uu[1U] 
                                                                  << 2U) 
                                                                 | (__Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] 
                                                                    >> 0x1eU))))) 
                                                         << 0xaU))));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[6U] = ((0xfffffdffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[6U]) 
                                                | (0x200U 
                                                   & ((0xe00U 
                                                       & (__Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] 
                                                          >> 0x14U)) 
                                                      | ((0U 
                                                          != 
                                                          (0xfU 
                                                           & ((__Vfunc_sh4_core__DOT__mk_ent__14__uu[1U] 
                                                               << 2U) 
                                                              | (__Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] 
                                                                 >> 0x1eU)))) 
                                                         << 9U))));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[6U] = ((0xfffffeffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[6U]) 
                                                | (0x100U 
                                                   & (((0U 
                                                        != 
                                                        (0xfU 
                                                         & ((__Vfunc_sh4_core__DOT__mk_ent__14__uu[1U] 
                                                             << 2U) 
                                                            | (__Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] 
                                                               >> 0x1eU)))) 
                                                       | (IData)(
                                                                 ((0x800000U 
                                                                   == 
                                                                   (0x800006U 
                                                                    & __Vfunc_sh4_core__DOT__mk_ent__14__uu[0U])) 
                                                                  & (0U 
                                                                     == 
                                                                     (0xcU 
                                                                      & __Vfunc_sh4_core__DOT__mk_ent__14__uu[1U]))))) 
                                                      << 8U)));
    VL_ASSIGNSEL_WI(274,13,0xb8U, __Vfunc_sh4_core__DOT__mk_ent__14__r, 
                    ((([&]() {
                        vlSelf->__Vfunc_fp_class__19__u[0U] 
                            = __Vfunc_sh4_core__DOT__mk_ent__14__uu[0U];
                        vlSelf->__Vfunc_fp_class__19__u[1U] 
                            = __Vfunc_sh4_core__DOT__mk_ent__14__uu[1U];
                        vlSelf->__Vfunc_fp_class__19__u[2U] 
                            = __Vfunc_sh4_core__DOT__mk_ent__14__uu[2U];
                        vlSelf->__Vfunc_fp_class__19__u[3U] 
                            = __Vfunc_sh4_core__DOT__mk_ent__14__uu[3U];
                        vlSelf->__Vfunc_fp_class__19__u[4U] 
                            = __Vfunc_sh4_core__DOT__mk_ent__14__uu[4U];
                        vlSelf->__Vfunc_fp_class__19__c = 0U;
                        if ((0x800000U & vlSelf->__Vfunc_fp_class__19__u[0U])) {
                            vlSelf->__Vfunc_fp_class__19__c 
                                = ((0x200000U & vlSelf->__Vfunc_fp_class__19__u[0U])
                                    ? ((0x100000U & 
                                        vlSelf->__Vfunc_fp_class__19__u[0U])
                                        ? ((0x80000U 
                                            & vlSelf->__Vfunc_fp_class__19__u[0U])
                                            ? 3U : 
                                           ((0x40000U 
                                             & vlSelf->__Vfunc_fp_class__19__u[0U])
                                             ? 3U : 1U))
                                        : ((0x80000U 
                                            & vlSelf->__Vfunc_fp_class__19__u[0U])
                                            ? ((0x40000U 
                                                & vlSelf->__Vfunc_fp_class__19__u[0U])
                                                ? 1U
                                                : 3U)
                                            : 1U)) : 
                                   ((0x100000U & vlSelf->__Vfunc_fp_class__19__u[0U])
                                     ? ((0x80000U & 
                                         vlSelf->__Vfunc_fp_class__19__u[0U])
                                         ? ((0x40000U 
                                             & vlSelf->__Vfunc_fp_class__19__u[0U])
                                             ? 1U : 
                                            ((0x20000U 
                                              & vlSelf->__Vfunc_fp_class__19__u[0U])
                                              ? 1U : 3U))
                                         : ((0x40000U 
                                             & vlSelf->__Vfunc_fp_class__19__u[0U])
                                             ? ((0x20000U 
                                                 & vlSelf->__Vfunc_fp_class__19__u[0U])
                                                 ? 3U
                                                 : 2U)
                                             : ((0x20000U 
                                                 & vlSelf->__Vfunc_fp_class__19__u[0U])
                                                 ? 5U
                                                 : 2U)))
                                     : ((0x80000U & 
                                         vlSelf->__Vfunc_fp_class__19__u[0U])
                                         ? ((0x40000U 
                                             & vlSelf->__Vfunc_fp_class__19__u[0U])
                                             ? 2U : 
                                            ((0x20000U 
                                              & vlSelf->__Vfunc_fp_class__19__u[0U])
                                              ? 2U : 5U))
                                         : ((0x40000U 
                                             & vlSelf->__Vfunc_fp_class__19__u[0U])
                                             ? 2U : 
                                            ((0x20000U 
                                              & vlSelf->__Vfunc_fp_class__19__u[0U])
                                              ? 2U : 
                                             ((0xbU 
                                               == (0xfU 
                                                   & (vlSelf->__Vfunc_fp_class__19__u[1U] 
                                                      >> 4U)))
                                               ? 3U
                                               : 1U))))));
                        } else if (((IData)((0U != 
                                             (0xcU 
                                              & vlSelf->__Vfunc_fp_class__19__u[1U]))) 
                                    & ((0xaU == (0xfU 
                                                 & (vlSelf->__Vfunc_fp_class__19__u[1U] 
                                                    >> 4U))) 
                                       | (0xbU == (0xfU 
                                                   & (vlSelf->__Vfunc_fp_class__19__u[1U] 
                                                      >> 4U)))))) {
                            vlSelf->__Vfunc_fp_class__19__c = 4U;
                        }
                        vlSelf->__Vfunc_fp_class__19__Vfuncout 
                            = vlSelf->__Vfunc_fp_class__19__c;
                    }(), (IData)(vlSelf->__Vfunc_fp_class__19__Vfuncout)) 
                      << 0xaU) | ([&]() {
                    vlSelf->__Vfunc_fp_flags__20__u[0U] 
                        = __Vfunc_sh4_core__DOT__mk_ent__14__uu[0U];
                    vlSelf->__Vfunc_fp_flags__20__u[1U] 
                        = __Vfunc_sh4_core__DOT__mk_ent__14__uu[1U];
                    vlSelf->__Vfunc_fp_flags__20__u[2U] 
                        = __Vfunc_sh4_core__DOT__mk_ent__14__uu[2U];
                    vlSelf->__Vfunc_fp_flags__20__u[3U] 
                        = __Vfunc_sh4_core__DOT__mk_ent__14__uu[3U];
                    vlSelf->__Vfunc_fp_flags__20__u[4U] 
                        = __Vfunc_sh4_core__DOT__mk_ent__14__uu[4U];
                    vlSelf->__Vfunc_fp_flags__20__rn = 0U;
                    vlSelf->__Vfunc_fp_flags__20__rm = 0U;
                    vlSelf->__Vfunc_fp_flags__20__r0 = 0U;
                    vlSelf->__Vfunc_fp_flags__20__wn = 0U;
                    vlSelf->__Vfunc_fp_flags__20__ru = 0U;
                    vlSelf->__Vfunc_fp_flags__20__wu = 0U;
                    vlSelf->__Vfunc_fp_flags__20__ws = 0U;
                    vlSelf->__Vfunc_fp_flags__20__mac = 0U;
                    if ((0x800000U & vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                        if ((0x200000U & vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                            if ((0x100000U & vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                                if ((1U & (~ (vlSelf->__Vfunc_fp_flags__20__u[0U] 
                                              >> 0x13U)))) {
                                    if ((1U & (~ (vlSelf->__Vfunc_fp_flags__20__u[0U] 
                                                  >> 0x12U)))) {
                                        if ((0x20000U 
                                             & vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                                            vlSelf->__Vfunc_fp_flags__20__rm = 1U;
                                        } else {
                                            vlSelf->__Vfunc_fp_flags__20__wn = 1U;
                                            vlSelf->__Vfunc_fp_flags__20__ws = 1U;
                                        }
                                    }
                                }
                            } else if ((1U & (~ (vlSelf->__Vfunc_fp_flags__20__u[0U] 
                                                 >> 0x13U)))) {
                                if ((0x40000U & vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                                    if ((0x20000U & 
                                         vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                                        vlSelf->__Vfunc_fp_flags__20__ru = 1U;
                                        vlSelf->__Vfunc_fp_flags__20__wn = 1U;
                                        vlSelf->__Vfunc_fp_flags__20__ws = 2U;
                                    } else {
                                        vlSelf->__Vfunc_fp_flags__20__rm = 1U;
                                        vlSelf->__Vfunc_fp_flags__20__wu = 1U;
                                    }
                                } else if ((0x20000U 
                                            & vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                                    vlSelf->__Vfunc_fp_flags__20__rm = 1U;
                                    vlSelf->__Vfunc_fp_flags__20__wn = 1U;
                                    vlSelf->__Vfunc_fp_flags__20__ws = 2U;
                                } else {
                                    vlSelf->__Vfunc_fp_flags__20__wn = 1U;
                                    vlSelf->__Vfunc_fp_flags__20__ws = 2U;
                                }
                            }
                        } else if ((0x100000U & vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                            if ((0x80000U & vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                                if ((0x40000U & vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                                    if ((0x20000U & 
                                         vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                                        vlSelf->__Vfunc_fp_flags__20__wn = 1U;
                                        vlSelf->__Vfunc_fp_flags__20__ws = 2U;
                                    } else {
                                        vlSelf->__Vfunc_fp_flags__20__rn = 1U;
                                        vlSelf->__Vfunc_fp_flags__20__wn = 1U;
                                        vlSelf->__Vfunc_fp_flags__20__ws = 2U;
                                    }
                                } else if ((0x20000U 
                                            & vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                                    vlSelf->__Vfunc_fp_flags__20__rn = 1U;
                                    vlSelf->__Vfunc_fp_flags__20__wn = 1U;
                                    vlSelf->__Vfunc_fp_flags__20__ws = 2U;
                                }
                            } else if ((0x40000U & 
                                        vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                                if ((1U & (~ (vlSelf->__Vfunc_fp_flags__20__u[0U] 
                                              >> 0x11U)))) {
                                    vlSelf->__Vfunc_fp_flags__20__rn = 1U;
                                    vlSelf->__Vfunc_fp_flags__20__rm = 1U;
                                    vlSelf->__Vfunc_fp_flags__20__r0 = 1U;
                                    vlSelf->__Vfunc_fp_flags__20__wn = 1U;
                                    vlSelf->__Vfunc_fp_flags__20__ws = 3U;
                                    vlSelf->__Vfunc_fp_flags__20__mac = 1U;
                                }
                            } else if ((0x20000U & 
                                        vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                                vlSelf->__Vfunc_fp_flags__20__rn = 1U;
                                vlSelf->__Vfunc_fp_flags__20__wn = 1U;
                            } else {
                                vlSelf->__Vfunc_fp_flags__20__rm = 1U;
                                vlSelf->__Vfunc_fp_flags__20__wu = 1U;
                                vlSelf->__Vfunc_fp_flags__20__ws = 3U;
                            }
                        } else if ((0x80000U & vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                            if ((0x40000U & vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                                if ((0x20000U & vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                                    vlSelf->__Vfunc_fp_flags__20__ru = 1U;
                                    vlSelf->__Vfunc_fp_flags__20__wn = 1U;
                                    vlSelf->__Vfunc_fp_flags__20__ws = 3U;
                                } else {
                                    vlSelf->__Vfunc_fp_flags__20__rn = 1U;
                                    vlSelf->__Vfunc_fp_flags__20__rm = 1U;
                                }
                            } else if ((0x20000U & 
                                        vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                                vlSelf->__Vfunc_fp_flags__20__rn = 1U;
                                vlSelf->__Vfunc_fp_flags__20__rm = 1U;
                            } else {
                                vlSelf->__Vfunc_fp_flags__20__rn = 1U;
                                vlSelf->__Vfunc_fp_flags__20__rm = 1U;
                                vlSelf->__Vfunc_fp_flags__20__wn = 1U;
                            }
                        } else if ((0x40000U & vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                            vlSelf->__Vfunc_fp_flags__20__rn = 1U;
                            vlSelf->__Vfunc_fp_flags__20__rm = 1U;
                            vlSelf->__Vfunc_fp_flags__20__wn = 1U;
                            vlSelf->__Vfunc_fp_flags__20__ws = 3U;
                        } else if ((0x20000U & vlSelf->__Vfunc_fp_flags__20__u[0U])) {
                            vlSelf->__Vfunc_fp_flags__20__rn = 1U;
                            vlSelf->__Vfunc_fp_flags__20__rm = 1U;
                            vlSelf->__Vfunc_fp_flags__20__wn = 1U;
                            vlSelf->__Vfunc_fp_flags__20__ws = 3U;
                        } else {
                            vlSelf->__Vfunc_fp_flags__20__ru 
                                = (IData)((0xa4U == 
                                           (0xf4U & 
                                            vlSelf->__Vfunc_fp_flags__20__u[1U])));
                            vlSelf->__Vfunc_fp_flags__20__wu 
                                = (IData)((0xa8U == 
                                           (0xf8U & 
                                            vlSelf->__Vfunc_fp_flags__20__u[1U])));
                        }
                    } else {
                        vlSelf->__Vfunc_fp_flags__20__ru 
                            = (IData)((0xa4U == (0xf4U 
                                                 & vlSelf->__Vfunc_fp_flags__20__u[1U])));
                        vlSelf->__Vfunc_fp_flags__20__wu 
                            = (IData)((0xa8U == (0xf8U 
                                                 & vlSelf->__Vfunc_fp_flags__20__u[1U])));
                    }
                    vlSelf->__Vfunc_fp_flags__20__Vfuncout 
                        = (((IData)(vlSelf->__Vfunc_fp_flags__20__rn) 
                            << 9U) | (((IData)(vlSelf->__Vfunc_fp_flags__20__rm) 
                                       << 8U) | (((IData)(vlSelf->__Vfunc_fp_flags__20__r0) 
                                                  << 7U) 
                                                 | (((IData)(vlSelf->__Vfunc_fp_flags__20__wn) 
                                                     << 6U) 
                                                    | (((IData)(vlSelf->__Vfunc_fp_flags__20__ru) 
                                                        << 5U) 
                                                       | (((IData)(vlSelf->__Vfunc_fp_flags__20__wu) 
                                                           << 4U) 
                                                          | (((IData)(vlSelf->__Vfunc_fp_flags__20__ws) 
                                                              << 1U) 
                                                             | (IData)(vlSelf->__Vfunc_fp_flags__20__mac))))))));
                }(), (IData)(vlSelf->__Vfunc_fp_flags__20__Vfuncout))));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[6U] = ((0xffffffdfU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[6U]) 
                                                | ((IData)(
                                                           (0xae0000U 
                                                            == 
                                                            (0xbe0000U 
                                                             & __Vfunc_sh4_core__DOT__mk_ent__14__uu[0U]))) 
                                                   << 5U));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[5U] = ((0xff7fffffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[5U]) 
                                                | (0xff800000U 
                                                   & (__Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] 
                                                      & ((((0x18U 
                                                            == 
                                                            (0x1fU 
                                                             & (__Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] 
                                                                >> 0x11U))) 
                                                           | (0xfU 
                                                              == 
                                                              (0x1fU 
                                                               & (__Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] 
                                                                  >> 0x11U)))) 
                                                          | (0x10U 
                                                             == 
                                                             (0x1fU 
                                                              & (__Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] 
                                                                 >> 0x11U)))) 
                                                         << 0x17U))));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[5U] = ((0xff9fffffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[5U]) 
                                                | (0xffe00000U 
                                                   & (((IData)(
                                                               (0x980000U 
                                                                == 
                                                                (0xbe0000U 
                                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__uu[0U]))) 
                                                       << 0x16U) 
                                                      | (0x3fe00000U 
                                                         & ((__Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] 
                                                             >> 2U) 
                                                            & (((0xbU 
                                                                 == 
                                                                 (0x1fU 
                                                                  & (__Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] 
                                                                     >> 0x11U))) 
                                                                | (0xcU 
                                                                   == 
                                                                   (0x1fU 
                                                                    & (__Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] 
                                                                       >> 0x11U)))) 
                                                               << 0x15U))))));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[6U] = ((0xffffff7fU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[6U]) 
                                                | ((IData)(
                                                           (0U 
                                                            != 
                                                            (0x40e00U 
                                                             & __Vfunc_sh4_core__DOT__mk_ent__14__uu[1U]))) 
                                                   << 7U));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[0U] = ((0x7fffffffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[0U]) 
                                                | (__Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] 
                                                   << 0x1fU));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[1U] = ((__Vfunc_sh4_core__DOT__mk_ent__14__uu[0U] 
                                                 >> 1U) 
                                                | (__Vfunc_sh4_core__DOT__mk_ent__14__uu[1U] 
                                                   << 0x1fU));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[2U] = ((__Vfunc_sh4_core__DOT__mk_ent__14__uu[1U] 
                                                 >> 1U) 
                                                | (__Vfunc_sh4_core__DOT__mk_ent__14__uu[2U] 
                                                   << 0x1fU));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[3U] = ((__Vfunc_sh4_core__DOT__mk_ent__14__uu[2U] 
                                                 >> 1U) 
                                                | (__Vfunc_sh4_core__DOT__mk_ent__14__uu[3U] 
                                                   << 0x1fU));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[4U] = ((__Vfunc_sh4_core__DOT__mk_ent__14__uu[3U] 
                                                 >> 1U) 
                                                | (__Vfunc_sh4_core__DOT__mk_ent__14__uu[4U] 
                                                   << 0x1fU));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[5U] = ((0xffff8000U 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[5U]) 
                                                | (__Vfunc_sh4_core__DOT__mk_ent__14__uu[4U] 
                                                   >> 1U));
    __Vfunc_sh4_core__DOT__phys__21__bank = __Vfunc_sh4_core__DOT__mk_ent__14__bank;
    __Vfunc_sh4_core__DOT__phys__21__r = (0x3fU & (
                                                   __Vfunc_sh4_core__DOT__mk_ent__14__uu[3U] 
                                                   >> 0x17U));
    __Vfunc_sh4_core__DOT__phys__21__b = (1U & ((0x20U 
                                                 & (IData)(__Vfunc_sh4_core__DOT__phys__21__r))
                                                 ? 
                                                (~ (IData)(__Vfunc_sh4_core__DOT__phys__21__bank))
                                                 : (IData)(__Vfunc_sh4_core__DOT__phys__21__bank)));
    __Vfunc_sh4_core__DOT__phys__21__Vfuncout = (0x1fU 
                                                 & ((0x10U 
                                                     & (IData)(__Vfunc_sh4_core__DOT__phys__21__r))
                                                     ? 
                                                    ((IData)(0x18U) 
                                                     + 
                                                     (1U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__21__r)))
                                                     : 
                                                    ((8U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__21__r))
                                                      ? 
                                                     ((IData)(0x10U) 
                                                      + 
                                                      (7U 
                                                       & (IData)(__Vfunc_sh4_core__DOT__phys__21__r)))
                                                      : 
                                                     (((IData)(__Vfunc_sh4_core__DOT__phys__21__b) 
                                                       << 3U) 
                                                      | (7U 
                                                         & (IData)(__Vfunc_sh4_core__DOT__phys__21__r))))));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[0U] = ((0x83ffffffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[0U]) 
                                                | ((IData)(__Vfunc_sh4_core__DOT__phys__21__Vfuncout) 
                                                   << 0x1aU));
    __Vfunc_sh4_core__DOT__phys__22__bank = __Vfunc_sh4_core__DOT__mk_ent__14__bank;
    __Vfunc_sh4_core__DOT__phys__22__r = (0x3fU & (
                                                   __Vfunc_sh4_core__DOT__mk_ent__14__uu[3U] 
                                                   >> 0x11U));
    __Vfunc_sh4_core__DOT__phys__22__b = (1U & ((0x20U 
                                                 & (IData)(__Vfunc_sh4_core__DOT__phys__22__r))
                                                 ? 
                                                (~ (IData)(__Vfunc_sh4_core__DOT__phys__22__bank))
                                                 : (IData)(__Vfunc_sh4_core__DOT__phys__22__bank)));
    __Vfunc_sh4_core__DOT__phys__22__Vfuncout = (0x1fU 
                                                 & ((0x10U 
                                                     & (IData)(__Vfunc_sh4_core__DOT__phys__22__r))
                                                     ? 
                                                    ((IData)(0x18U) 
                                                     + 
                                                     (1U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__22__r)))
                                                     : 
                                                    ((8U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__22__r))
                                                      ? 
                                                     ((IData)(0x10U) 
                                                      + 
                                                      (7U 
                                                       & (IData)(__Vfunc_sh4_core__DOT__phys__22__r)))
                                                      : 
                                                     (((IData)(__Vfunc_sh4_core__DOT__phys__22__b) 
                                                       << 3U) 
                                                      | (7U 
                                                         & (IData)(__Vfunc_sh4_core__DOT__phys__22__r))))));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[0U] = ((0xfc1fffffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[0U]) 
                                                | ((IData)(__Vfunc_sh4_core__DOT__phys__22__Vfuncout) 
                                                   << 0x15U));
    __Vfunc_sh4_core__DOT__phys__23__bank = __Vfunc_sh4_core__DOT__mk_ent__14__bank;
    __Vfunc_sh4_core__DOT__phys__23__b = __Vfunc_sh4_core__DOT__phys__23__bank;
    __Vfunc_sh4_core__DOT__phys__23__Vfuncout = ((IData)(__Vfunc_sh4_core__DOT__phys__23__b) 
                                                 << 3U);
    __Vfunc_sh4_core__DOT__mk_ent__14__r[0U] = ((0xffe0ffffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[0U]) 
                                                | ((IData)(__Vfunc_sh4_core__DOT__phys__23__Vfuncout) 
                                                   << 0x10U));
    __Vfunc_sh4_core__DOT__phys__24__bank = __Vfunc_sh4_core__DOT__mk_ent__14__bank;
    __Vfunc_sh4_core__DOT__phys__24__r = (0x3fU & (
                                                   __Vfunc_sh4_core__DOT__mk_ent__14__uu[3U] 
                                                   >> 8U));
    __Vfunc_sh4_core__DOT__phys__24__b = (1U & ((0x20U 
                                                 & (IData)(__Vfunc_sh4_core__DOT__phys__24__r))
                                                 ? 
                                                (~ (IData)(__Vfunc_sh4_core__DOT__phys__24__bank))
                                                 : (IData)(__Vfunc_sh4_core__DOT__phys__24__bank)));
    __Vfunc_sh4_core__DOT__phys__24__Vfuncout = (0x1fU 
                                                 & ((0x10U 
                                                     & (IData)(__Vfunc_sh4_core__DOT__phys__24__r))
                                                     ? 
                                                    ((IData)(0x18U) 
                                                     + 
                                                     (1U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__24__r)))
                                                     : 
                                                    ((8U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__24__r))
                                                      ? 
                                                     ((IData)(0x10U) 
                                                      + 
                                                      (7U 
                                                       & (IData)(__Vfunc_sh4_core__DOT__phys__24__r)))
                                                      : 
                                                     (((IData)(__Vfunc_sh4_core__DOT__phys__24__b) 
                                                       << 3U) 
                                                      | (7U 
                                                         & (IData)(__Vfunc_sh4_core__DOT__phys__24__r))))));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[0U] = ((0xffff07ffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[0U]) 
                                                | ((IData)(__Vfunc_sh4_core__DOT__phys__24__Vfuncout) 
                                                   << 0xbU));
    __Vfunc_sh4_core__DOT__phys__25__bank = __Vfunc_sh4_core__DOT__mk_ent__14__bank;
    __Vfunc_sh4_core__DOT__phys__25__r = (0x3fU & (
                                                   __Vfunc_sh4_core__DOT__mk_ent__14__uu[3U] 
                                                   >> 1U));
    __Vfunc_sh4_core__DOT__phys__25__b = (1U & ((0x20U 
                                                 & (IData)(__Vfunc_sh4_core__DOT__phys__25__r))
                                                 ? 
                                                (~ (IData)(__Vfunc_sh4_core__DOT__phys__25__bank))
                                                 : (IData)(__Vfunc_sh4_core__DOT__phys__25__bank)));
    __Vfunc_sh4_core__DOT__phys__25__Vfuncout = (0x1fU 
                                                 & ((0x10U 
                                                     & (IData)(__Vfunc_sh4_core__DOT__phys__25__r))
                                                     ? 
                                                    ((IData)(0x18U) 
                                                     + 
                                                     (1U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__25__r)))
                                                     : 
                                                    ((8U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__25__r))
                                                      ? 
                                                     ((IData)(0x10U) 
                                                      + 
                                                      (7U 
                                                       & (IData)(__Vfunc_sh4_core__DOT__phys__25__r)))
                                                      : 
                                                     (((IData)(__Vfunc_sh4_core__DOT__phys__25__b) 
                                                       << 3U) 
                                                      | (7U 
                                                         & (IData)(__Vfunc_sh4_core__DOT__phys__25__r))))));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[0U] = ((0xfffff83fU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[0U]) 
                                                | ((IData)(__Vfunc_sh4_core__DOT__phys__25__Vfuncout) 
                                                   << 6U));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[5U] = ((0xffe7ffffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[5U]) 
                                                | ((((5U 
                                                      == 
                                                      (7U 
                                                       & (__Vfunc_sh4_core__DOT__mk_ent__14__uu[1U] 
                                                          >> 0xcU))) 
                                                     | (6U 
                                                        == 
                                                        (7U 
                                                         & (__Vfunc_sh4_core__DOT__mk_ent__14__uu[1U] 
                                                            >> 0xcU))))
                                                     ? 1U
                                                     : 
                                                    ((7U 
                                                      == 
                                                      (7U 
                                                       & (__Vfunc_sh4_core__DOT__mk_ent__14__uu[1U] 
                                                          >> 0xcU)))
                                                      ? 2U
                                                      : 0U)) 
                                                   << 0x13U));
    __Vfunc_sh4_core__DOT__mk_ent__14__r[5U] = ((0xfff8ffffU 
                                                 & __Vfunc_sh4_core__DOT__mk_ent__14__r[5U]) 
                                                | (((0x4000U 
                                                     & __Vfunc_sh4_core__DOT__mk_ent__14__uu[1U])
                                                     ? 
                                                    ((0x1000U 
                                                      & __Vfunc_sh4_core__DOT__mk_ent__14__uu[1U])
                                                      ? 1U
                                                      : 2U)
                                                     : 
                                                    ((0x2000U 
                                                      & __Vfunc_sh4_core__DOT__mk_ent__14__uu[1U])
                                                      ? 
                                                     ((0x1000U 
                                                       & __Vfunc_sh4_core__DOT__mk_ent__14__uu[1U])
                                                       ? 1U
                                                       : 3U)
                                                      : 0U)) 
                                                   << 0x10U));
    __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[0U] 
        = __Vfunc_sh4_core__DOT__mk_ent__14__r[0U];
    __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[1U] 
        = __Vfunc_sh4_core__DOT__mk_ent__14__r[1U];
    __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[2U] 
        = __Vfunc_sh4_core__DOT__mk_ent__14__r[2U];
    __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[3U] 
        = __Vfunc_sh4_core__DOT__mk_ent__14__r[3U];
    __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[4U] 
        = __Vfunc_sh4_core__DOT__mk_ent__14__r[4U];
    __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[5U] 
        = __Vfunc_sh4_core__DOT__mk_ent__14__r[5U];
    __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[6U] 
        = __Vfunc_sh4_core__DOT__mk_ent__14__r[6U];
    __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[7U] 
        = __Vfunc_sh4_core__DOT__mk_ent__14__r[7U];
    __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[8U] 
        = __Vfunc_sh4_core__DOT__mk_ent__14__r[8U];
    vlSelf->sh4_core__DOT__d_ents[0U] = __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[0U];
    vlSelf->sh4_core__DOT__d_ents[1U] = __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[1U];
    vlSelf->sh4_core__DOT__d_ents[2U] = __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[2U];
    vlSelf->sh4_core__DOT__d_ents[3U] = __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[3U];
    vlSelf->sh4_core__DOT__d_ents[4U] = __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[4U];
    vlSelf->sh4_core__DOT__d_ents[5U] = __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[5U];
    vlSelf->sh4_core__DOT__d_ents[6U] = __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[6U];
    vlSelf->sh4_core__DOT__d_ents[7U] = __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[7U];
    vlSelf->sh4_core__DOT__d_ents[8U] = __Vfunc_sh4_core__DOT__mk_ent__14__Vfuncout[8U];
    vlSelf->sh4_core__DOT__dql1 = ((IData)(vlSelf->sh4_core__DOT__dq_pb) 
                                   & ((IData)(vlSelf->sh4_core__DOT__dtn1) 
                                      & (IData)(vlSelf->sh4_core__DOT__d_last)));
    vlSelf->sh4_core__DOT__dql0 = ((IData)(vlSelf->sh4_core__DOT__dq_pb) 
                                   & ((IData)(vlSelf->sh4_core__DOT__dc_q0) 
                                      | ((IData)(vlSelf->sh4_core__DOT__dtn0) 
                                         & (IData)(vlSelf->sh4_core__DOT__d_last))));
    vlSelf->sh4_core__DOT__qc_nx_l0 = ((IData)(vlSelf->sh4_core__DOT__lv_l0)
                                        ? (IData)(vlSelf->sh4_core__DOT__qc_nx_d)
                                        : (IData)(vlSelf->sh4_core__DOT__qc_nx_k));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT____Vcellinp__fma__in_v 
        = ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__fma_v) 
           | (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__trg__DOT__fma_v));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__ld_v 
        = vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__ld_v;
    vlSelf->sh4_core__DOT__ret_n = vlSelf->ret_n;
    vlSelf->sh4_core__DOT__dbg_st = vlSelf->dbg_st;
    sh4_core__DOT____VdfgTmp_h147b1e0d__0 = (1U & (
                                                   (~ (IData)(vlSelf->sh4_core__DOT__irq_hold)) 
                                                   & (~ (IData)(vlSelf->sh4_core__DOT__stall))));
    vlSelf->sh4_core__DOT__dr_xflush = vlSelf->dr_xflush;
    vlSelf->sh4_core__DOT__x_start = vlSelf->dr_xflush;
    vlSelf->sh4_core__DOT__resp_ok = ((~ (IData)(vlSelf->dr_xflush)) 
                                      & (IData)(vlSelf->sh4_core__DOT__qc_resp));
    vlSelf->sh4_core__DOT__fpu_exc_ack = ((IData)(vlSelf->dr_xflush) 
                                          & (IData)(vlSelf->sh4_core__DOT__fpx_go));
    vlSelf->sh4_core__DOT__fe_fast = ((~ (IData)(vlSelf->dr_xflush)) 
                                      & (IData)(vlSelf->sh4_core__DOT__fe_fast_a));
    sh4_core__DOT____VdfgTmp_h9e99f2b2__0 = (1U & (
                                                   (~ (IData)(vlSelf->dr_xflush)) 
                                                   & (~ (IData)(vlSelf->sh4_core__DOT__rp_v))));
    vlSelf->sh4_core__DOT__aerr_k = vlSelf->sh4_core__DOT__ls_aerr;
    vlSelf->sh4_core__DOT__m_n[0U] = 0U;
    vlSelf->sh4_core__DOT__m_n[1U] = 0U;
    vlSelf->sh4_core__DOT__m_n[2U] = 0U;
    vlSelf->sh4_core__DOT__m_n[3U] = 0U;
    vlSelf->sh4_core__DOT__m_n[4U] = 0U;
    vlSelf->sh4_core__DOT__m_n[5U] = 0U;
    vlSelf->sh4_core__DOT__m_n[5U] = ((0xffffU & vlSelf->sh4_core__DOT__m_n[5U]) 
                                      | (0x1ffffU & 
                                         ((IData)((
                                                   ((vlSelf->sh4_core__DOT__e[0xdU] 
                                                     >> 3U) 
                                                    & (~ (IData)(vlSelf->sh4_core__DOT__e_kill))) 
                                                   & (~ (IData)(vlSelf->dr_xflush)))) 
                                          << 0x10U)));
    vlSelf->sh4_core__DOT__m_n[4U] = ((0x1fffU & vlSelf->sh4_core__DOT__m_n[4U]) 
                                      | ((IData)(((0x7fffffffeULL 
                                                   & (((QData)((IData)(
                                                                       vlSelf->sh4_core__DOT__e[8U])) 
                                                       << 0x10U) 
                                                      | (0xfffffffffffeULL 
                                                         & ((QData)((IData)(
                                                                            vlSelf->sh4_core__DOT__e[7U])) 
                                                            >> 0x10U)))) 
                                                  | (QData)((IData)(
                                                                    (1U 
                                                                     & ((vlSelf->sh4_core__DOT__e[7U] 
                                                                         >> 0x10U) 
                                                                        | (IData)(vlSelf->sh4_core__DOT__aerr_k))))))) 
                                         << 0xdU));
    vlSelf->sh4_core__DOT__m_n[5U] = ((0x10000U & vlSelf->sh4_core__DOT__m_n[5U]) 
                                      | (0x1ffffU & 
                                         (((IData)(
                                                   ((0x7fffffffeULL 
                                                     & (((QData)((IData)(
                                                                         vlSelf->sh4_core__DOT__e[8U])) 
                                                         << 0x10U) 
                                                        | (0xfffffffffffeULL 
                                                           & ((QData)((IData)(
                                                                              vlSelf->sh4_core__DOT__e[7U])) 
                                                              >> 0x10U)))) 
                                                    | (QData)((IData)(
                                                                      (1U 
                                                                       & ((vlSelf->sh4_core__DOT__e[7U] 
                                                                           >> 0x10U) 
                                                                          | (IData)(vlSelf->sh4_core__DOT__aerr_k))))))) 
                                           >> 0x13U) 
                                          | ((IData)(
                                                     (((0x7fffffffeULL 
                                                        & (((QData)((IData)(
                                                                            vlSelf->sh4_core__DOT__e[8U])) 
                                                            << 0x10U) 
                                                           | (0xfffffffffffeULL 
                                                              & ((QData)((IData)(
                                                                                vlSelf->sh4_core__DOT__e[7U])) 
                                                                 >> 0x10U)))) 
                                                       | (QData)((IData)(
                                                                         (1U 
                                                                          & ((vlSelf->sh4_core__DOT__e[7U] 
                                                                              >> 0x10U) 
                                                                             | (IData)(vlSelf->sh4_core__DOT__aerr_k)))))) 
                                                      >> 0x20U)) 
                                             << 0xdU))));
    vlSelf->sh4_core__DOT__m_n[1U] = ((0xfffbffffU 
                                       & vlSelf->sh4_core__DOT__m_n[1U]) 
                                      | (0x40000U & 
                                         (((0xfffc0000U 
                                            & (vlSelf->sh4_core__DOT__e[7U] 
                                               << 2U)) 
                                           | ((IData)(vlSelf->sh4_core__DOT__aerr_k) 
                                              << 0x12U)) 
                                          | (0xfffc0000U 
                                             & (vlSelf->sh4_core__DOT__e[9U] 
                                                << 7U)))));
    VL_ASSIGNSEL_WI(177,5,0x88U, vlSelf->sh4_core__DOT__m_n, 
                    (0x1fU & ((0x10000U & vlSelf->sh4_core__DOT__e[7U])
                               ? ((vlSelf->sh4_core__DOT__e[7U] 
                                   << 0x15U) | (vlSelf->sh4_core__DOT__e[7U] 
                                                >> 0xbU))
                               : ([&]() {
                        vlSelf->__Vfunc_ecode_c__50__c 
                            = ((0x20U & vlSelf->sh4_core__DOT__e[0xaU])
                                ? 0x100U : 0xe0U);
                        vlSelf->__Vfunc_ecode_c__50__Vfuncout 
                            = ((0x10U & ((IData)(vlSelf->__Vfunc_ecode_c__50__c) 
                                         >> 7U)) | 
                               (0xfU & ((IData)(vlSelf->__Vfunc_ecode_c__50__c) 
                                        >> 5U)));
                    }(), (IData)(vlSelf->__Vfunc_ecode_c__50__Vfuncout)))));
    vlSelf->sh4_core__DOT__m_n[3U] = ((0x7fU & vlSelf->sh4_core__DOT__m_n[3U]) 
                                      | ((IData)((((QData)((IData)(
                                                                   (1U 
                                                                    & (vlSelf->sh4_core__DOT__e[9U] 
                                                                       >> 0xbU)))) 
                                                   << 0x20U) 
                                                  | (QData)((IData)(
                                                                    ((0x10000U 
                                                                      & vlSelf->sh4_core__DOT__e[7U])
                                                                      ? 
                                                                     ((vlSelf->sh4_core__DOT__e[8U] 
                                                                       << 0xdU) 
                                                                      | (vlSelf->sh4_core__DOT__e[7U] 
                                                                         >> 0x13U))
                                                                      : vlSelf->dr_addr))))) 
                                         << 7U));
    vlSelf->sh4_core__DOT__m_n[4U] = ((0xffffff00U 
                                       & vlSelf->sh4_core__DOT__m_n[4U]) 
                                      | (((IData)((
                                                   ((QData)((IData)(
                                                                    (1U 
                                                                     & (vlSelf->sh4_core__DOT__e[9U] 
                                                                        >> 0xbU)))) 
                                                    << 0x20U) 
                                                   | (QData)((IData)(
                                                                     ((0x10000U 
                                                                       & vlSelf->sh4_core__DOT__e[7U])
                                                                       ? 
                                                                      ((vlSelf->sh4_core__DOT__e[8U] 
                                                                        << 0xdU) 
                                                                       | (vlSelf->sh4_core__DOT__e[7U] 
                                                                          >> 0x13U))
                                                                       : vlSelf->dr_addr))))) 
                                          >> 0x19U) 
                                         | ((IData)(
                                                    ((((QData)((IData)(
                                                                       (1U 
                                                                        & (vlSelf->sh4_core__DOT__e[9U] 
                                                                           >> 0xbU)))) 
                                                       << 0x20U) 
                                                      | (QData)((IData)(
                                                                        ((0x10000U 
                                                                          & vlSelf->sh4_core__DOT__e[7U])
                                                                          ? 
                                                                         ((vlSelf->sh4_core__DOT__e[8U] 
                                                                           << 0xdU) 
                                                                          | (vlSelf->sh4_core__DOT__e[7U] 
                                                                             >> 0x13U))
                                                                          : vlSelf->dr_addr)))) 
                                                     >> 0x20U)) 
                                            << 7U)));
    vlSelf->sh4_core__DOT__m_n[2U] = ((0x7fU & vlSelf->sh4_core__DOT__m_n[2U]) 
                                      | (((0x400000U 
                                           & vlSelf->sh4_core__DOT__e[9U])
                                           ? vlSelf->sh4_core__DOT__opa2
                                           : vlSelf->sh4_core__DOT__st_data_l) 
                                         << 7U));
    vlSelf->sh4_core__DOT__m_n[3U] = ((0xffffff80U 
                                       & vlSelf->sh4_core__DOT__m_n[3U]) 
                                      | (((0x400000U 
                                           & vlSelf->sh4_core__DOT__e[9U])
                                           ? vlSelf->sh4_core__DOT__opa2
                                           : vlSelf->sh4_core__DOT__st_data_l) 
                                         >> 0x19U));
    VL_ASSIGNBIT_WI(0x46U, vlSelf->sh4_core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__51__u[0U] 
                        = ((vlSelf->sh4_core__DOT__e[9U] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[8U] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__51__u[1U] 
                        = ((vlSelf->sh4_core__DOT__e[0xaU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[9U] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__51__u[2U] 
                        = ((vlSelf->sh4_core__DOT__e[0xbU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[0xaU] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__51__u[3U] 
                        = ((vlSelf->sh4_core__DOT__e[0xcU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[0xbU] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__51__u[4U] 
                        = (0xffffU & ((vlSelf->sh4_core__DOT__e[0xdU] 
                                       << 0xdU) | (
                                                   vlSelf->sh4_core__DOT__e[0xcU] 
                                                   >> 0x13U)));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__51__Vfuncout 
                        = (IData)((0U != (0xc0e00U 
                                          & vlSelf->__Vfunc_sh4_core__DOT__is_memop__51__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__is_memop__51__Vfuncout)) 
                     & ((((vlSelf->sh4_core__DOT__e[0xaU] 
                           >> 5U) | (1U == (7U & (vlSelf->sh4_core__DOT__e[9U] 
                                                  >> 0x1cU)))) 
                         | (3U == (7U & (vlSelf->sh4_core__DOT__e[9U] 
                                         >> 0x1cU)))) 
                        | (2U == (7U & (vlSelf->sh4_core__DOT__e[9U] 
                                        >> 0x1cU))))));
    vlSelf->sh4_core__DOT__m_n[2U] = ((0xffffffc3U 
                                       & vlSelf->sh4_core__DOT__m_n[2U]) 
                                      | ((IData)(vlSelf->sh4_core__DOT__st_be_l) 
                                         << 2U));
    vlSelf->sh4_core__DOT__m_n[1U] = ((0x7fffffffU 
                                       & vlSelf->sh4_core__DOT__m_n[1U]) 
                                      | (((0x20U & 
                                           vlSelf->sh4_core__DOT__e[0xaU])
                                           ? 0U : (
                                                   ((1U 
                                                     == 
                                                     (7U 
                                                      & (vlSelf->sh4_core__DOT__e[9U] 
                                                         >> 0x1cU))) 
                                                    | (3U 
                                                       == 
                                                       (7U 
                                                        & (vlSelf->sh4_core__DOT__e[9U] 
                                                           >> 0x1cU))))
                                                    ? 1U
                                                    : 2U)) 
                                         << 0x1fU));
    vlSelf->sh4_core__DOT__m_n[2U] = ((0xfffffffcU 
                                       & vlSelf->sh4_core__DOT__m_n[2U]) 
                                      | (((0x20U & 
                                           vlSelf->sh4_core__DOT__e[0xaU])
                                           ? 0U : (
                                                   ((1U 
                                                     == 
                                                     (7U 
                                                      & (vlSelf->sh4_core__DOT__e[9U] 
                                                         >> 0x1cU))) 
                                                    | (3U 
                                                       == 
                                                       (7U 
                                                        & (vlSelf->sh4_core__DOT__e[9U] 
                                                           >> 0x1cU))))
                                                    ? 1U
                                                    : 2U)) 
                                         >> 1U));
    vlSelf->sh4_core__DOT__m_n[1U] = ((0x8007ffffU 
                                       & vlSelf->sh4_core__DOT__m_n[1U]) 
                                      | (0x7ff80000U 
                                         & (vlSelf->sh4_core__DOT__e[6U] 
                                            << 2U)));
    vlSelf->sh4_core__DOT__m_n[1U] = ((0xfffc7fffU 
                                       & vlSelf->sh4_core__DOT__m_n[1U]) 
                                      | (0x38000U & 
                                         (vlSelf->sh4_core__DOT__e[6U] 
                                          >> 0xeU)));
    __Vfunc_sh4_core__DOT__is_memop__52__u[0U] = ((
                                                   vlSelf->sh4_core__DOT__e[9U] 
                                                   << 0xdU) 
                                                  | (vlSelf->sh4_core__DOT__e[8U] 
                                                     >> 0x13U));
    __Vfunc_sh4_core__DOT__is_memop__52__u[1U] = ((
                                                   vlSelf->sh4_core__DOT__e[0xaU] 
                                                   << 0xdU) 
                                                  | (vlSelf->sh4_core__DOT__e[9U] 
                                                     >> 0x13U));
    __Vfunc_sh4_core__DOT__is_memop__52__u[2U] = ((
                                                   vlSelf->sh4_core__DOT__e[0xbU] 
                                                   << 0xdU) 
                                                  | (vlSelf->sh4_core__DOT__e[0xaU] 
                                                     >> 0x13U));
    __Vfunc_sh4_core__DOT__is_memop__52__u[3U] = ((
                                                   vlSelf->sh4_core__DOT__e[0xcU] 
                                                   << 0xdU) 
                                                  | (vlSelf->sh4_core__DOT__e[0xbU] 
                                                     >> 0x13U));
    __Vfunc_sh4_core__DOT__is_memop__52__u[4U] = (0xffffU 
                                                  & ((vlSelf->sh4_core__DOT__e[0xdU] 
                                                      << 0xdU) 
                                                     | (vlSelf->sh4_core__DOT__e[0xcU] 
                                                        >> 0x13U)));
    __Vfunc_sh4_core__DOT__is_memop__52__Vfuncout = (IData)(
                                                            (0U 
                                                             != 
                                                             (0xc0e00U 
                                                              & __Vfunc_sh4_core__DOT__is_memop__52__u[1U])));
    vlSelf->sh4_core__DOT__m_n[1U] = ((0xffffbfffU 
                                       & vlSelf->sh4_core__DOT__m_n[1U]) 
                                      | ((IData)(__Vfunc_sh4_core__DOT__is_memop__52__Vfuncout) 
                                         << 0xeU));
    VL_ASSIGNBIT_WI(0x2dU, vlSelf->sh4_core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__53__u[0U] 
                        = ((vlSelf->sh4_core__DOT__e[9U] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[8U] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__53__u[1U] 
                        = ((vlSelf->sh4_core__DOT__e[0xaU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[9U] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__53__u[2U] 
                        = ((vlSelf->sh4_core__DOT__e[0xbU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[0xaU] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__53__u[3U] 
                        = ((vlSelf->sh4_core__DOT__e[0xcU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[0xbU] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__53__u[4U] 
                        = (0xffffU & ((vlSelf->sh4_core__DOT__e[0xdU] 
                                       << 0xdU) | (
                                                   vlSelf->sh4_core__DOT__e[0xcU] 
                                                   >> 0x13U)));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__53__Vfuncout 
                        = (IData)((0U != (0xc0e00U 
                                          & vlSelf->__Vfunc_sh4_core__DOT__is_memop__53__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__is_memop__53__Vfuncout)) 
                     & (IData)(vlSelf->sh4_core__DOT__ls_core_sel)));
    VL_ASSIGNBIT_WI(0x2cU, vlSelf->sh4_core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__54__u[0U] 
                        = ((vlSelf->sh4_core__DOT__e[9U] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[8U] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__54__u[1U] 
                        = ((vlSelf->sh4_core__DOT__e[0xaU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[9U] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__54__u[2U] 
                        = ((vlSelf->sh4_core__DOT__e[0xbU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[0xaU] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__54__u[3U] 
                        = ((vlSelf->sh4_core__DOT__e[0xcU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[0xbU] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__54__u[4U] 
                        = (0xffffU & ((vlSelf->sh4_core__DOT__e[0xdU] 
                                       << 0xdU) | (
                                                   vlSelf->sh4_core__DOT__e[0xcU] 
                                                   >> 0x13U)));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__54__Vfuncout 
                        = (IData)((0U != (0xc0e00U 
                                          & vlSelf->__Vfunc_sh4_core__DOT__is_memop__54__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__is_memop__54__Vfuncout)) 
                     & (IData)(vlSelf->sh4_core__DOT__ls_creg_sel)));
    VL_ASSIGNBIT_WI(0x26U, vlSelf->sh4_core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__55__u[0U] 
                        = ((vlSelf->sh4_core__DOT__e[9U] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[8U] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__55__u[1U] 
                        = ((vlSelf->sh4_core__DOT__e[0xaU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[9U] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__55__u[2U] 
                        = ((vlSelf->sh4_core__DOT__e[0xbU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[0xaU] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__55__u[3U] 
                        = ((vlSelf->sh4_core__DOT__e[0xcU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[0xbU] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__55__u[4U] 
                        = (0xffffU & ((vlSelf->sh4_core__DOT__e[0xdU] 
                                       << 0xdU) | (
                                                   vlSelf->sh4_core__DOT__e[0xcU] 
                                                   >> 0x13U)));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__55__Vfuncout 
                        = (IData)((0U != (0xc0e00U 
                                          & vlSelf->__Vfunc_sh4_core__DOT__is_memop__55__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__is_memop__55__Vfuncout)) 
                     & (vlSelf->sh4_core__DOT__e[0xaU] 
                        >> 6U)));
    vlSelf->sh4_core__DOT__m_n[1U] = ((0xffffffcfU 
                                       & vlSelf->sh4_core__DOT__m_n[1U]) 
                                      | (0x30U & (vlSelf->sh4_core__DOT__e[0xaU] 
                                                  << 1U)));
    vlSelf->sh4_core__DOT__m_n[0U] = ((0xfeffffffU 
                                       & vlSelf->sh4_core__DOT__m_n[0U]) 
                                      | (0x1000000U 
                                         & (vlSelf->sh4_core__DOT__e[0xaU] 
                                            << 0x16U)));
    if ((0U == (3U & (vlSelf->sh4_core__DOT__e[0xaU] 
                      >> 3U)))) {
        vlSelf->sh4_core__DOT__m_n[0U] = (0x1fffffffU 
                                          & vlSelf->sh4_core__DOT__m_n[0U]);
        vlSelf->sh4_core__DOT__m_n[1U] = ((0xfffffff0U 
                                           & vlSelf->sh4_core__DOT__m_n[1U]) 
                                          | (0xfU & 
                                             ((IData)(1U) 
                                              << (3U 
                                                  & vlSelf->dr_addr))));
        vlSelf->sh4_core__DOT__m_n[0U] = ((0xe1ffffffU 
                                           & vlSelf->sh4_core__DOT__m_n[0U]) 
                                          | (((4U & 
                                               vlSelf->sh4_core__DOT__e[0xaU])
                                               ? (0xfU 
                                                  & ((IData)(1U) 
                                                     << 
                                                     (3U 
                                                      & vlSelf->dr_addr)))
                                               : 0U) 
                                             << 0x19U));
    } else if ((1U == (3U & (vlSelf->sh4_core__DOT__e[0xaU] 
                             >> 3U)))) {
        vlSelf->sh4_core__DOT__m_n[0U] = ((0x1fffffffU 
                                           & vlSelf->sh4_core__DOT__m_n[0U]) 
                                          | (0xe0000000U 
                                             & (((2U 
                                                  & vlSelf->dr_addr)
                                                  ? 2U
                                                  : 1U) 
                                                << 0x1eU)));
        vlSelf->sh4_core__DOT__m_n[1U] = ((0xfffffff0U 
                                           & vlSelf->sh4_core__DOT__m_n[1U]) 
                                          | (0x1fffffffU 
                                             & (((2U 
                                                  & vlSelf->dr_addr)
                                                  ? 4U
                                                  : 1U) 
                                                | (0x1fffffffU 
                                                   & (((2U 
                                                        & vlSelf->dr_addr)
                                                        ? 2U
                                                        : 1U) 
                                                      >> 2U)))));
        vlSelf->sh4_core__DOT__m_n[0U] = ((0xe1ffffffU 
                                           & vlSelf->sh4_core__DOT__m_n[0U]) 
                                          | (((4U & 
                                               vlSelf->sh4_core__DOT__e[0xaU])
                                               ? ((2U 
                                                   & vlSelf->dr_addr)
                                                   ? 8U
                                                   : 2U)
                                               : 0U) 
                                             << 0x19U));
    } else {
        vlSelf->sh4_core__DOT__m_n[0U] = (0x60000000U 
                                          | (0x1ffffffU 
                                             & vlSelf->sh4_core__DOT__m_n[0U]));
        vlSelf->sh4_core__DOT__m_n[1U] = (1U | (0xfffffff0U 
                                                & vlSelf->sh4_core__DOT__m_n[1U]));
    }
    VL_ASSIGNBIT_WI(0x17U, vlSelf->sh4_core__DOT__m_n, 
                    (([&]() {
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__56__u[0U] 
                        = ((vlSelf->sh4_core__DOT__e[9U] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[8U] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__56__u[1U] 
                        = ((vlSelf->sh4_core__DOT__e[0xaU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[9U] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__56__u[2U] 
                        = ((vlSelf->sh4_core__DOT__e[0xbU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[0xaU] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__56__u[3U] 
                        = ((vlSelf->sh4_core__DOT__e[0xcU] 
                            << 0xdU) | (vlSelf->sh4_core__DOT__e[0xbU] 
                                        >> 0x13U));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__56__u[4U] 
                        = (0xffffU & ((vlSelf->sh4_core__DOT__e[0xdU] 
                                       << 0xdU) | (
                                                   vlSelf->sh4_core__DOT__e[0xcU] 
                                                   >> 0x13U)));
                    vlSelf->__Vfunc_sh4_core__DOT__is_memop__56__Vfuncout 
                        = (IData)((0U != (0xc0e00U 
                                          & vlSelf->__Vfunc_sh4_core__DOT__is_memop__56__u[1U])));
                }(), (IData)(vlSelf->__Vfunc_sh4_core__DOT__is_memop__56__Vfuncout)) 
                     & (vlSelf->sh4_core__DOT__e[8U] 
                        >> 0x15U)));
    vlSelf->sh4_core__DOT__m_n[0U] = ((0xff81ffffU 
                                       & vlSelf->sh4_core__DOT__m_n[0U]) 
                                      | (0xfffe0000U 
                                         & ((0x7c0000U 
                                             & ((vlSelf->sh4_core__DOT__e[9U] 
                                                 << 0x13U) 
                                                | (0x40000U 
                                                   & (vlSelf->sh4_core__DOT__e[8U] 
                                                      >> 0xdU)))) 
                                            | (0x20000U 
                                               & (vlSelf->sh4_core__DOT__e[0xaU] 
                                                  << 9U)))));
    vlSelf->sh4_core__DOT__m_n[0U] = ((0xfffeffffU 
                                       & vlSelf->sh4_core__DOT__m_n[0U]) 
                                      | (0x10000U & 
                                         ((((((0xffff0000U 
                                               & ((((vlSelf->sh4_core__DOT__e[5U] 
                                                     << 2U) 
                                                    & ((IData)(vlSelf->sh4_core__DOT__a_tc) 
                                                       << 0x10U)) 
                                                   | ((vlSelf->sh4_core__DOT__e[5U] 
                                                       << 1U) 
                                                      & ((~ (IData)(vlSelf->sh4_core__DOT__a_tc)) 
                                                         << 0x10U))) 
                                                  | (vlSelf->sh4_core__DOT__e[5U] 
                                                     & ((IData)(vlSelf->sh4_core__DOT__a_tv) 
                                                        << 0x10U)))) 
                                              | (0x7fff0000U 
                                                 & ((vlSelf->sh4_core__DOT__e[5U] 
                                                     >> 1U) 
                                                    & ((IData)(vlSelf->sh4_core__DOT__a_tdt) 
                                                       << 0x10U)))) 
                                             | (0x3fff0000U 
                                                & ((vlSelf->sh4_core__DOT__e[5U] 
                                                    >> 2U) 
                                                   & ((IData)(vlSelf->sh4_core__DOT__a_td1) 
                                                      << 0x10U)))) 
                                            | (0x1fff0000U 
                                               & ((vlSelf->sh4_core__DOT__e[5U] 
                                                   >> 3U) 
                                                  & ((IData)(vlSelf->sh4_core__DOT__alu_toth) 
                                                     << 0x10U)))) 
                                           | (0x70000U 
                                              & (vlSelf->sh4_core__DOT__e[5U] 
                                                 >> 0xdU))) 
                                          | ((((((0xfff0000U 
                                                  & ((vlSelf->sh4_core__DOT__e[5U] 
                                                      >> 4U) 
                                                     & ((IData)(vlSelf->sh4_core__DOT__c_eq) 
                                                        << 0x10U))) 
                                                 | (((IData)(
                                                             (0U 
                                                              != 
                                                              (0x1e00000U 
                                                               & vlSelf->sh4_core__DOT__e[5U]))) 
                                                     & (IData)(vlSelf->sh4_core__DOT__c_ge)) 
                                                    << 0x10U)) 
                                                | (0x7f0000U 
                                                   & ((vlSelf->sh4_core__DOT__e[5U] 
                                                       >> 9U) 
                                                      & ((IData)(vlSelf->sh4_core__DOT__c_pz) 
                                                         << 0x10U)))) 
                                               | (0x3f0000U 
                                                  & ((vlSelf->sh4_core__DOT__e[5U] 
                                                      >> 0xaU) 
                                                     & ((IData)(vlSelf->sh4_core__DOT__c_pl) 
                                                        << 0x10U)))) 
                                              | (0x1f0000U 
                                                 & ((vlSelf->sh4_core__DOT__e[5U] 
                                                     >> 0xbU) 
                                                    & ((IData)(vlSelf->sh4_core__DOT__c_str) 
                                                       << 0x10U)))) 
                                             | (0xf0000U 
                                                & ((vlSelf->sh4_core__DOT__e[5U] 
                                                    >> 0xcU) 
                                                   & ((IData)(vlSelf->sh4_core__DOT__c_tst) 
                                                      << 0x10U)))))));
    vlSelf->sh4_core__DOT__m_n[0U] = ((0xffff0fffU 
                                       & vlSelf->sh4_core__DOT__m_n[0U]) 
                                      | (0xfffff000U 
                                         & ((0x8000U 
                                             & (vlSelf->sh4_core__DOT__e[0xaU] 
                                                << 8U)) 
                                            | (((IData)(vlSelf->sh4_core__DOT__alu_m) 
                                                << 0xeU) 
                                               | (((IData)(vlSelf->sh4_core__DOT__alu_q) 
                                                   << 0xdU) 
                                                  | (0x1000U 
                                                     & (vlSelf->sh4_core__DOT__e[9U] 
                                                        >> 0xaU)))))));
    vlSelf->sh4_core__DOT__m_n[0U] = ((0xfffff07fU 
                                       & vlSelf->sh4_core__DOT__m_n[0U]) 
                                      | (0xffffff80U 
                                         & ((0xf00U 
                                             & (vlSelf->sh4_core__DOT__e[9U] 
                                                >> 0xfU)) 
                                            | (0x80U 
                                               & (vlSelf->sh4_core__DOT__e[0xcU] 
                                                  >> 9U)))));
    vlSelf->sh4_core__DOT__m_n[0U] = ((0xffffffbfU 
                                       & vlSelf->sh4_core__DOT__m_n[0U]) 
                                      | ((IData)((0x540000U 
                                                  == 
                                                  (0x5e0000U 
                                                   & vlSelf->sh4_core__DOT__e[0xcU]))) 
                                         << 6U));
    vlSelf->sh4_core__DOT__m_n[0U] = ((0xffffffc7U 
                                       & vlSelf->sh4_core__DOT__m_n[0U]) 
                                      | (0xfffffff8U 
                                         & ((0x20U 
                                             & (vlSelf->sh4_core__DOT__e[9U] 
                                                >> 7U)) 
                                            | ((0x10U 
                                                & (vlSelf->sh4_core__DOT__e[9U] 
                                                   >> 9U)) 
                                               | (8U 
                                                  & (vlSelf->sh4_core__DOT__e[9U] 
                                                     >> 0xcU))))));
    vlSelf->sh4_core__DOT__m_n[0U] = ((0xfffffffbU 
                                       & vlSelf->sh4_core__DOT__m_n[0U]) 
                                      | (4U & (vlSelf->sh4_core__DOT__e[9U] 
                                               >> 0xcU)));
    __Vfunc_sh4_core__DOT__srw_of__57__u[0U] = ((vlSelf->sh4_core__DOT__e[9U] 
                                                 << 0xdU) 
                                                | (vlSelf->sh4_core__DOT__e[8U] 
                                                   >> 0x13U));
    __Vfunc_sh4_core__DOT__srw_of__57__u[1U] = ((vlSelf->sh4_core__DOT__e[0xaU] 
                                                 << 0xdU) 
                                                | (vlSelf->sh4_core__DOT__e[9U] 
                                                   >> 0x13U));
    __Vfunc_sh4_core__DOT__srw_of__57__u[2U] = ((vlSelf->sh4_core__DOT__e[0xbU] 
                                                 << 0xdU) 
                                                | (vlSelf->sh4_core__DOT__e[0xaU] 
                                                   >> 0x13U));
    __Vfunc_sh4_core__DOT__srw_of__57__u[3U] = ((vlSelf->sh4_core__DOT__e[0xcU] 
                                                 << 0xdU) 
                                                | (vlSelf->sh4_core__DOT__e[0xbU] 
                                                   >> 0x13U));
    __Vfunc_sh4_core__DOT__srw_of__57__u[4U] = (0xffffU 
                                                & ((vlSelf->sh4_core__DOT__e[0xdU] 
                                                    << 0xdU) 
                                                   | (vlSelf->sh4_core__DOT__e[0xcU] 
                                                      >> 0x13U)));
    __Vfunc_sh4_core__DOT__srw_of__57__Vfuncout = (1U 
                                                   & ((0U 
                                                       != 
                                                       (0x16000000U 
                                                        & __Vfunc_sh4_core__DOT__srw_of__57__u[0U])) 
                                                      | ((((8U 
                                                            == 
                                                            (0xf8U 
                                                             & __Vfunc_sh4_core__DOT__srw_of__57__u[1U])) 
                                                           | ((__Vfunc_sh4_core__DOT__srw_of__57__u[4U] 
                                                               >> 3U) 
                                                              & (0xaU 
                                                                 == 
                                                                 (0xfU 
                                                                  & ((__Vfunc_sh4_core__DOT__srw_of__57__u[4U] 
                                                                      << 2U) 
                                                                     | (__Vfunc_sh4_core__DOT__srw_of__57__u[3U] 
                                                                        >> 0x1eU)))))) 
                                                          | (0xb8U 
                                                             == 
                                                             (0xf8U 
                                                              & __Vfunc_sh4_core__DOT__srw_of__57__u[1U]))) 
                                                         | ((__Vfunc_sh4_core__DOT__srw_of__57__u[0U] 
                                                             >> 0x17U) 
                                                            & ((0x16U 
                                                                == 
                                                                (0x1fU 
                                                                 & (__Vfunc_sh4_core__DOT__srw_of__57__u[0U] 
                                                                    >> 0x11U))) 
                                                               | (0x17U 
                                                                  == 
                                                                  (0x1fU 
                                                                   & (__Vfunc_sh4_core__DOT__srw_of__57__u[0U] 
                                                                      >> 0x11U))))))));
    vlSelf->sh4_core__DOT__m_n[0U] = ((0xfffffffcU 
                                       & vlSelf->sh4_core__DOT__m_n[0U]) 
                                      | (((IData)(__Vfunc_sh4_core__DOT__srw_of__57__Vfuncout) 
                                          << 1U) | 
                                         (1U & (vlSelf->sh4_core__DOT__e[4U] 
                                                >> 0x1aU))));
    vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__flush 
        = ((IData)(vlSelf->dr_xflush) | (IData)(vlSelf->sh4_core__DOT__rp_v));
    if (vlSelf->sh4_core__DOT__d_seq) {
        vlSelf->sh4_core__DOT__d_ent[0U] = vlSelf->sh4_core__DOT__d_ents[0U];
        vlSelf->sh4_core__DOT__d_ent[1U] = vlSelf->sh4_core__DOT__d_ents[1U];
        vlSelf->sh4_core__DOT__d_ent[2U] = vlSelf->sh4_core__DOT__d_ents[2U];
        vlSelf->sh4_core__DOT__d_ent[3U] = vlSelf->sh4_core__DOT__d_ents[3U];
        vlSelf->sh4_core__DOT__d_ent[4U] = vlSelf->sh4_core__DOT__d_ents[4U];
        vlSelf->sh4_core__DOT__d_ent[5U] = vlSelf->sh4_core__DOT__d_ents[5U];
        vlSelf->sh4_core__DOT__d_ent[6U] = vlSelf->sh4_core__DOT__d_ents[6U];
        vlSelf->sh4_core__DOT__d_ent[7U] = vlSelf->sh4_core__DOT__d_ents[7U];
        vlSelf->sh4_core__DOT__d_ent[8U] = vlSelf->sh4_core__DOT__d_ents[8U];
    } else {
        vlSelf->sh4_core__DOT__d_ent[0U] = vlSelf->sh4_core__DOT__d_entp[0U];
        vlSelf->sh4_core__DOT__d_ent[1U] = vlSelf->sh4_core__DOT__d_entp[1U];
        vlSelf->sh4_core__DOT__d_ent[2U] = vlSelf->sh4_core__DOT__d_entp[2U];
        vlSelf->sh4_core__DOT__d_ent[3U] = vlSelf->sh4_core__DOT__d_entp[3U];
        vlSelf->sh4_core__DOT__d_ent[4U] = vlSelf->sh4_core__DOT__d_entp[4U];
        vlSelf->sh4_core__DOT__d_ent[5U] = vlSelf->sh4_core__DOT__d_entp[5U];
        vlSelf->sh4_core__DOT__d_ent[6U] = vlSelf->sh4_core__DOT__d_entp[6U];
        vlSelf->sh4_core__DOT__d_ent[7U] = vlSelf->sh4_core__DOT__d_entp[7U];
        vlSelf->sh4_core__DOT__d_ent[8U] = vlSelf->sh4_core__DOT__d_entp[8U];
    }
    vlSelf->sh4_core__DOT__d_ent[6U] = ((0xffffffbfU 
                                         & vlSelf->sh4_core__DOT__d_ent[6U]) 
                                        | (0x40U & 
                                           (vlSelf->sh4_core__DOT__d_ent[6U] 
                                            & ((~ (
                                                   vlSelf->sh4_core__DOT__dec__DOT__up[4U] 
                                                   >> 3U)) 
                                               << 6U))));
    vlSelf->sh4_core__DOT__d_ent[7U] = (IData)((0x2000000000000ULL 
                                                | (((QData)((IData)(vlSelf->sh4_core__DOT__dq_pc)) 
                                                    << 0x11U) 
                                                   | (QData)((IData)(
                                                                     (((IData)(vlSelf->sh4_core__DOT__dq_ir) 
                                                                       << 1U) 
                                                                      | (IData)(vlSelf->sh4_core__DOT__dq_pz)))))));
    vlSelf->sh4_core__DOT__d_ent[8U] = (0x3ffffU & (IData)(
                                                           ((0x2000000000000ULL 
                                                             | (((QData)((IData)(vlSelf->sh4_core__DOT__dq_pc)) 
                                                                 << 0x11U) 
                                                                | (QData)((IData)(
                                                                                (((IData)(vlSelf->sh4_core__DOT__dq_ir) 
                                                                                << 1U) 
                                                                                | (IData)(vlSelf->sh4_core__DOT__dq_pz)))))) 
                                                            >> 0x20U)));
    vlSelf->sh4_core__DOT__d_ent[5U] = ((0xffff7fffU 
                                         & vlSelf->sh4_core__DOT__d_ent[5U]) 
                                        | ((IData)(vlSelf->sh4_core__DOT__dec_ds) 
                                           << 0xfU));
    vlSelf->sh4_core__DOT__d_ent[6U] = ((0x7fffffffU 
                                         & vlSelf->sh4_core__DOT__d_ent[6U]) 
                                        | (0x80000000U 
                                           & ((vlSelf->sh4_core__DOT__dec__DOT__up[4U] 
                                               << 0x10U) 
                                              | (((IData)(vlSelf->sh4_core__DOT__dec_ds) 
                                                  << 0x1fU) 
                                                 & (vlSelf->sh4_core__DOT__dec__DOT__up[4U] 
                                                    << 0x13U)))));
    vlSelf->sh4_core__DOT__d_ent[6U] = ((0x9fffffffU 
                                         & vlSelf->sh4_core__DOT__d_ent[6U]) 
                                        | (0x60000000U 
                                           & (vlSelf->sh4_core__DOT__dec__DOT__up[4U] 
                                              << 0x10U)));
    vlSelf->sh4_core__DOT__d_ent[0U] = ((0xffffffdfU 
                                         & vlSelf->sh4_core__DOT__d_ent[0U]) 
                                        | (0xffffffe0U 
                                           & ((vlSelf->sh4_core__DOT__dec__DOT__up[4U] 
                                               << 2U) 
                                              & ((((1U 
                                                    == 
                                                    (0xfU 
                                                     & ((vlSelf->sh4_core__DOT__dec__DOT__up[4U] 
                                                         << 2U) 
                                                        | (vlSelf->sh4_core__DOT__dec__DOT__up[3U] 
                                                           >> 0x1eU)))) 
                                                   | (2U 
                                                      == 
                                                      (0xfU 
                                                       & ((vlSelf->sh4_core__DOT__dec__DOT__up[4U] 
                                                           << 2U) 
                                                          | (vlSelf->sh4_core__DOT__dec__DOT__up[3U] 
                                                             >> 0x1eU))))) 
                                                  << 5U) 
                                                 | ((((3U 
                                                       == 
                                                       (0xfU 
                                                        & ((vlSelf->sh4_core__DOT__dec__DOT__up[4U] 
                                                            << 2U) 
                                                           | (vlSelf->sh4_core__DOT__dec__DOT__up[3U] 
                                                              >> 0x1eU)))) 
                                                      | (4U 
                                                         == 
                                                         (0xfU 
                                                          & ((vlSelf->sh4_core__DOT__dec__DOT__up[4U] 
                                                              << 2U) 
                                                             | (vlSelf->sh4_core__DOT__dec__DOT__up[3U] 
                                                                >> 0x1eU))))) 
                                                     << 5U) 
                                                    & ((0x3fffffe0U 
                                                        & (((IData)(vlSelf->sh4_core__DOT__d_ir) 
                                                            >> 2U) 
                                                           & ((~ (IData)(
                                                                         (0x3fU 
                                                                          == 
                                                                          (0x3fU 
                                                                           & ((IData)(vlSelf->sh4_core__DOT__d_ir) 
                                                                              >> 1U))))) 
                                                              << 5U))) 
                                                       | (((IData)(vlSelf->sh4_core__DOT__bht_d) 
                                                           & (~ 
                                                              (vlSelf->sh4_core__DOT__dec__DOT__up[4U] 
                                                               >> 2U))) 
                                                          << 5U)))))));
    vlSelf->sh4_core__DOT__d_ent[0U] = ((0xffffffe0U 
                                         & vlSelf->sh4_core__DOT__d_ent[0U]) 
                                        | (((IData)(vlSelf->sh4_core__DOT__d_seq) 
                                            << 4U) 
                                           | (((IData)(vlSelf->sh4_core__DOT__dstep) 
                                               << 1U) 
                                              | (IData)(vlSelf->sh4_core__DOT__d_last))));
    __Vfunc_crm_of__26__step = vlSelf->sh4_core__DOT__dstep;
    __Vfunc_crm_of__26__x = vlSelf->sh4_core__DOT__d_ir;
    __Vfunc_crm_of__26__mk = 0U;
    __Vfunc_crm_of__26__cs = ((0x40U & (IData)(__Vfunc_crm_of__26__x))
                               ? ((0x20U & (IData)(__Vfunc_crm_of__26__x))
                                   ? 0xfU : ((0x10U 
                                              & (IData)(__Vfunc_crm_of__26__x))
                                              ? 0xfU
                                              : 4U))
                               : ((0x20U & (IData)(__Vfunc_crm_of__26__x))
                                   ? ((0x10U & (IData)(__Vfunc_crm_of__26__x))
                                       ? 3U : 2U) : 
                                  ((0x10U & (IData)(__Vfunc_crm_of__26__x))
                                    ? 1U : 0U)));
    __Vfunc_crm_of__26__cl = ((0x80U & (IData)(__Vfunc_crm_of__26__x))
                               ? ((0x40U & (IData)(__Vfunc_crm_of__26__x))
                                   ? ((0x20U & (IData)(__Vfunc_crm_of__26__x))
                                       ? ((0x10U & (IData)(__Vfunc_crm_of__26__x))
                                           ? 6U : 0xfU)
                                       : 0xfU) : 0xfU)
                               : ((0x40U & (IData)(__Vfunc_crm_of__26__x))
                                   ? ((0x20U & (IData)(__Vfunc_crm_of__26__x))
                                       ? ((0x10U & (IData)(__Vfunc_crm_of__26__x))
                                           ? 0xfU : 0xbU)
                                       : ((0x10U & (IData)(__Vfunc_crm_of__26__x))
                                           ? 0xaU : 0xfU))
                                   : ((0x20U & (IData)(__Vfunc_crm_of__26__x))
                                       ? ((0x10U & (IData)(__Vfunc_crm_of__26__x))
                                           ? 5U : 9U)
                                       : ((0x10U & (IData)(__Vfunc_crm_of__26__x))
                                           ? 8U : 7U))));
    if ((0x8000U & (IData)(__Vfunc_crm_of__26__x))) {
        if ((0x4000U & (IData)(__Vfunc_crm_of__26__x))) {
            if ((0x2000U & (IData)(__Vfunc_crm_of__26__x))) {
                if ((0x1000U & (IData)(__Vfunc_crm_of__26__x))) {
                    if (((0xdU == (0xfU & (IData)(__Vfunc_crm_of__26__x))) 
                         & (((0U == (0xfU & ((IData)(__Vfunc_crm_of__26__x) 
                                             >> 4U))) 
                             | (2U == (0xfU & ((IData)(__Vfunc_crm_of__26__x) 
                                               >> 4U)))) 
                            | (0xaU == (0xfU & ((IData)(__Vfunc_crm_of__26__x) 
                                                >> 4U)))))) {
                        __Vfunc_crm_of__26__mk = (0x400U 
                                                  | (IData)(__Vfunc_crm_of__26__mk));
                    }
                }
            } else if ((1U & (~ ((IData)(__Vfunc_crm_of__26__x) 
                                 >> 0xcU)))) {
                if (((((2U >= (0xfU & ((IData)(__Vfunc_crm_of__26__x) 
                                       >> 8U))) | (
                                                   (4U 
                                                    <= 
                                                    (0xfU 
                                                     & ((IData)(__Vfunc_crm_of__26__x) 
                                                        >> 8U))) 
                                                   & (6U 
                                                      >= 
                                                      (0xfU 
                                                       & ((IData)(__Vfunc_crm_of__26__x) 
                                                          >> 8U))))) 
                      | (IData)(((0xc00U == (0xf00U 
                                             & (IData)(__Vfunc_crm_of__26__x))) 
                                 & (0U == (IData)(__Vfunc_crm_of__26__step))))) 
                     | ((0xdU <= (0xfU & ((IData)(__Vfunc_crm_of__26__x) 
                                          >> 8U))) 
                        & ((0U == (IData)(__Vfunc_crm_of__26__step)) 
                           | (2U == (IData)(__Vfunc_crm_of__26__step)))))) {
                    __Vfunc_crm_of__26__mk = (2U | (IData)(__Vfunc_crm_of__26__mk));
                }
            }
        }
    } else if ((0x4000U & (IData)(__Vfunc_crm_of__26__x))) {
        if ((1U & (~ ((IData)(__Vfunc_crm_of__26__x) 
                      >> 0xdU)))) {
            if ((1U & (~ ((IData)(__Vfunc_crm_of__26__x) 
                          >> 0xcU)))) {
                if ((((2U == (0xfU & (IData)(__Vfunc_crm_of__26__x))) 
                      & (0U == (IData)(__Vfunc_crm_of__26__step))) 
                     & (0xfU != (IData)(__Vfunc_crm_of__26__cl)))) {
                    vlSymsp->TOP__sh4_pkg.__Vlvbound_hcc9f8cc0__1 = 1U;
                    if ((0xbU >= (IData)(__Vfunc_crm_of__26__cl))) {
                        __Vfunc_crm_of__26__mk = ((
                                                   (~ 
                                                    ((IData)(1U) 
                                                     << (IData)(__Vfunc_crm_of__26__cl))) 
                                                   & (IData)(__Vfunc_crm_of__26__mk)) 
                                                  | (0xfffU 
                                                     & ((IData)(vlSymsp->TOP__sh4_pkg.__Vlvbound_hcc9f8cc0__1) 
                                                        << (IData)(__Vfunc_crm_of__26__cl))));
                    }
                }
                if (((IData)(((3U == (0x8fU & (IData)(__Vfunc_crm_of__26__x))) 
                              & (0U == (IData)(__Vfunc_crm_of__26__step)))) 
                     & (0xfU != (IData)(__Vfunc_crm_of__26__cs)))) {
                    vlSymsp->TOP__sh4_pkg.__Vlvbound_hce7a2151__1 = 1U;
                    if ((0xbU >= (IData)(__Vfunc_crm_of__26__cs))) {
                        __Vfunc_crm_of__26__mk = ((
                                                   (~ 
                                                    ((IData)(1U) 
                                                     << (IData)(__Vfunc_crm_of__26__cs))) 
                                                   & (IData)(__Vfunc_crm_of__26__mk)) 
                                                  | (0xfffU 
                                                     & ((IData)(vlSymsp->TOP__sh4_pkg.__Vlvbound_hce7a2151__1) 
                                                        << (IData)(__Vfunc_crm_of__26__cs))));
                    }
                }
            }
        }
    } else if ((1U & (~ ((IData)(__Vfunc_crm_of__26__x) 
                         >> 0xdU)))) {
        if ((1U & (~ ((IData)(__Vfunc_crm_of__26__x) 
                      >> 0xcU)))) {
            if (((IData)((2U == (0x8fU & (IData)(__Vfunc_crm_of__26__x)))) 
                 & (0xfU != (IData)(__Vfunc_crm_of__26__cs)))) {
                vlSymsp->TOP__sh4_pkg.__Vlvbound_hce7a2151__0 = 1U;
                if ((0xbU >= (IData)(__Vfunc_crm_of__26__cs))) {
                    __Vfunc_crm_of__26__mk = (((~ ((IData)(1U) 
                                                   << (IData)(__Vfunc_crm_of__26__cs))) 
                                               & (IData)(__Vfunc_crm_of__26__mk)) 
                                              | (0xfffU 
                                                 & ((IData)(vlSymsp->TOP__sh4_pkg.__Vlvbound_hce7a2151__0) 
                                                    << (IData)(__Vfunc_crm_of__26__cs))));
                }
            }
            if (((0xaU == (0xfU & (IData)(__Vfunc_crm_of__26__x))) 
                 & (0xfU != (IData)(__Vfunc_crm_of__26__cl)))) {
                vlSymsp->TOP__sh4_pkg.__Vlvbound_hcc9f8cc0__0 = 1U;
                if ((0xbU >= (IData)(__Vfunc_crm_of__26__cl))) {
                    __Vfunc_crm_of__26__mk = (((~ ((IData)(1U) 
                                                   << (IData)(__Vfunc_crm_of__26__cl))) 
                                               & (IData)(__Vfunc_crm_of__26__mk)) 
                                              | (0xfffU 
                                                 & ((IData)(vlSymsp->TOP__sh4_pkg.__Vlvbound_hcc9f8cc0__0) 
                                                    << (IData)(__Vfunc_crm_of__26__cl))));
                }
            }
            if ((0xbU == (IData)(__Vfunc_crm_of__26__x))) {
                __Vfunc_crm_of__26__mk = (0x200U | (IData)(__Vfunc_crm_of__26__mk));
            }
            if ((0x2bU == (IData)(__Vfunc_crm_of__26__x))) {
                __Vfunc_crm_of__26__mk = (0x18U | (IData)(__Vfunc_crm_of__26__mk));
            }
        }
    }
    __Vfunc_crm_of__26__Vfuncout = __Vfunc_crm_of__26__mk;
    vlSelf->sh4_core__DOT__d_ent[6U] = ((0xfc003fffU 
                                         & vlSelf->sh4_core__DOT__d_ent[6U]) 
                                        | ((IData)(__Vfunc_crm_of__26__Vfuncout) 
                                           << 0xeU));
    vlSelf->sh4_core__DOT__d_ent[6U] = ((0xffffefffU 
                                         & vlSelf->sh4_core__DOT__d_ent[6U]) 
                                        | (((IData)(
                                                    (0x400cU 
                                                     == 
                                                     (0xf00eU 
                                                      & (IData)(vlSelf->sh4_core__DOT__d_ir)))) 
                                            & (0U != (IData)(vlSelf->sh4_core__DOT__dstep))) 
                                           << 0xcU));
    __Vfunc_sh4_core__DOT__phys__27__bank = vlSelf->sh4_core__DOT__bk;
    __Vfunc_ra_of__28__sz = vlSelf->sh4_core__DOT__fp_sz;
    __Vfunc_ra_of__28__step = vlSelf->sh4_core__DOT__dstep;
    __Vfunc_ra_of__28__x = vlSelf->sh4_core__DOT__d_ir;
    __Vfunc_ra_of__28__rn = (0xfU & ((IData)(__Vfunc_ra_of__28__x) 
                                     >> 8U));
    __Vfunc_ra_of__28__rm = (0xfU & ((IData)(__Vfunc_ra_of__28__x) 
                                     >> 4U));
    __Vfunc_ra_of__28__t1 = 0x10U;
    __Vfunc_ra_of__28__r0 = 0U;
    __Vfunc_ra_of__28__Vfuncout = __Vfunc_ra_of__28__rn;
    if ((0x8000U & (IData)(__Vfunc_ra_of__28__x))) {
        if ((0x4000U & (IData)(__Vfunc_ra_of__28__x))) {
            if ((0x2000U & (IData)(__Vfunc_ra_of__28__x))) {
                if ((0x1000U & (IData)(__Vfunc_ra_of__28__x))) {
                    if ((8U & (IData)(__Vfunc_ra_of__28__x))) {
                        if ((1U & (~ ((IData)(__Vfunc_ra_of__28__x) 
                                      >> 2U)))) {
                            if ((1U & (~ ((IData)(__Vfunc_ra_of__28__x) 
                                          >> 1U)))) {
                                __Vfunc_ra_of__28__Vfuncout 
                                    = ((((IData)(__Vfunc_ra_of__28__sz) 
                                         & (6U == (0xfU 
                                                   & (IData)(__Vfunc_ra_of__28__x)))) 
                                        & (0U != (IData)(__Vfunc_ra_of__28__step)))
                                        ? (IData)(__Vfunc_ra_of__28__t1)
                                        : (IData)(__Vfunc_ra_of__28__rm));
                            }
                        }
                    } else if ((4U & (IData)(__Vfunc_ra_of__28__x))) {
                        if ((2U & (IData)(__Vfunc_ra_of__28__x))) {
                            __Vfunc_ra_of__28__Vfuncout 
                                = ((1U & (IData)(__Vfunc_ra_of__28__x))
                                    ? (((IData)(__Vfunc_ra_of__28__sz) 
                                        & (0U != (IData)(__Vfunc_ra_of__28__step)))
                                        ? (IData)(__Vfunc_ra_of__28__t1)
                                        : (IData)(__Vfunc_ra_of__28__rn))
                                    : ((((IData)(__Vfunc_ra_of__28__sz) 
                                         & (6U == (0xfU 
                                                   & (IData)(__Vfunc_ra_of__28__x)))) 
                                        & (0U != (IData)(__Vfunc_ra_of__28__step)))
                                        ? (IData)(__Vfunc_ra_of__28__t1)
                                        : (IData)(__Vfunc_ra_of__28__rm)));
                        }
                    }
                }
            } else if ((1U & (~ ((IData)(__Vfunc_ra_of__28__x) 
                                 >> 0xcU)))) {
                __Vfunc_ra_of__28__Vfuncout = ((2U 
                                                == 
                                                (3U 
                                                 & ((IData)(__Vfunc_ra_of__28__x) 
                                                    >> 0xaU)))
                                                ? (IData)(__Vfunc_ra_of__28__r0)
                                                : (IData)(__Vfunc_ra_of__28__t1));
            }
        } else if ((1U & (~ ((IData)(__Vfunc_ra_of__28__x) 
                             >> 0xdU)))) {
            if ((1U & (~ ((IData)(__Vfunc_ra_of__28__x) 
                          >> 0xcU)))) {
                __Vfunc_ra_of__28__Vfuncout = ((8U 
                                                == 
                                                (0xfU 
                                                 & ((IData)(__Vfunc_ra_of__28__x) 
                                                    >> 8U)))
                                                ? (IData)(__Vfunc_ra_of__28__r0)
                                                : (IData)(__Vfunc_ra_of__28__rm));
            }
        }
    } else if ((0x4000U & (IData)(__Vfunc_ra_of__28__x))) {
        if ((0x2000U & (IData)(__Vfunc_ra_of__28__x))) {
            if ((1U & (~ ((IData)(__Vfunc_ra_of__28__x) 
                          >> 0xcU)))) {
                __Vfunc_ra_of__28__Vfuncout = __Vfunc_ra_of__28__rm;
            }
        } else if ((0x1000U & (IData)(__Vfunc_ra_of__28__x))) {
            __Vfunc_ra_of__28__Vfuncout = __Vfunc_ra_of__28__rm;
        } else if ((8U & (IData)(__Vfunc_ra_of__28__x))) {
            if ((4U & (IData)(__Vfunc_ra_of__28__x))) {
                if ((2U & (IData)(__Vfunc_ra_of__28__x))) {
                    if ((1U & (IData)(__Vfunc_ra_of__28__x))) {
                        __Vfunc_ra_of__28__Vfuncout 
                            = (((1U == (IData)(__Vfunc_ra_of__28__step)) 
                                | (4U == (IData)(__Vfunc_ra_of__28__step)))
                                ? (IData)(__Vfunc_ra_of__28__rm)
                                : ((2U == (IData)(__Vfunc_ra_of__28__step))
                                    ? (IData)(__Vfunc_ra_of__28__t1)
                                    : (IData)(__Vfunc_ra_of__28__rn)));
                    }
                } else {
                    __Vfunc_ra_of__28__Vfuncout = (
                                                   (0U 
                                                    == (IData)(__Vfunc_ra_of__28__step))
                                                    ? (IData)(__Vfunc_ra_of__28__rn)
                                                    : (IData)(__Vfunc_ra_of__28__t1));
                }
            } else if ((2U & (IData)(__Vfunc_ra_of__28__x))) {
                if ((1U & (IData)(__Vfunc_ra_of__28__x))) {
                    __Vfunc_ra_of__28__Vfuncout = ((IData)(
                                                           ((0x10U 
                                                             == 
                                                             (0xf0U 
                                                              & (IData)(__Vfunc_ra_of__28__x))) 
                                                            & ((1U 
                                                                == (IData)(__Vfunc_ra_of__28__step)) 
                                                               | (2U 
                                                                  == (IData)(__Vfunc_ra_of__28__step)))))
                                                    ? (IData)(__Vfunc_ra_of__28__t1)
                                                    : (IData)(__Vfunc_ra_of__28__rn));
                }
            }
        } else if ((4U & (IData)(__Vfunc_ra_of__28__x))) {
            if ((2U & (IData)(__Vfunc_ra_of__28__x))) {
                __Vfunc_ra_of__28__Vfuncout = ((0U 
                                                == (IData)(__Vfunc_ra_of__28__step))
                                                ? (IData)(__Vfunc_ra_of__28__rn)
                                                : (IData)(__Vfunc_ra_of__28__t1));
            }
        }
    } else if ((1U & (~ ((IData)(__Vfunc_ra_of__28__x) 
                         >> 0xdU)))) {
        if ((1U & (~ ((IData)(__Vfunc_ra_of__28__x) 
                      >> 0xcU)))) {
            if ((8U & (IData)(__Vfunc_ra_of__28__x))) {
                if ((4U & (IData)(__Vfunc_ra_of__28__x))) {
                    __Vfunc_ra_of__28__Vfuncout = (
                                                   (2U 
                                                    & (IData)(__Vfunc_ra_of__28__x))
                                                    ? 
                                                   ((1U 
                                                     & (IData)(__Vfunc_ra_of__28__x))
                                                     ? 
                                                    (((1U 
                                                       == (IData)(__Vfunc_ra_of__28__step)) 
                                                      | (4U 
                                                         == (IData)(__Vfunc_ra_of__28__step)))
                                                      ? (IData)(__Vfunc_ra_of__28__rm)
                                                      : 
                                                     ((2U 
                                                       == (IData)(__Vfunc_ra_of__28__step))
                                                       ? (IData)(__Vfunc_ra_of__28__t1)
                                                       : (IData)(__Vfunc_ra_of__28__rn)))
                                                     : (IData)(__Vfunc_ra_of__28__rm))
                                                    : (IData)(__Vfunc_ra_of__28__rm));
                }
            }
        }
    }
    __Vfunc_sh4_core__DOT__phys__27__r = __Vfunc_ra_of__28__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__27__b = (1U & ((0x20U 
                                                 & (IData)(__Vfunc_sh4_core__DOT__phys__27__r))
                                                 ? 
                                                (~ (IData)(__Vfunc_sh4_core__DOT__phys__27__bank))
                                                 : (IData)(__Vfunc_sh4_core__DOT__phys__27__bank)));
    __Vfunc_sh4_core__DOT__phys__27__Vfuncout = (0x1fU 
                                                 & ((0x10U 
                                                     & (IData)(__Vfunc_sh4_core__DOT__phys__27__r))
                                                     ? 
                                                    ((IData)(0x18U) 
                                                     + 
                                                     (1U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__27__r)))
                                                     : 
                                                    ((8U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__27__r))
                                                      ? 
                                                     ((IData)(0x10U) 
                                                      + 
                                                      (7U 
                                                       & (IData)(__Vfunc_sh4_core__DOT__phys__27__r)))
                                                      : 
                                                     (((IData)(__Vfunc_sh4_core__DOT__phys__27__b) 
                                                       << 3U) 
                                                      | (7U 
                                                         & (IData)(__Vfunc_sh4_core__DOT__phys__27__r))))));
    vlSelf->sh4_core__DOT__d_ent[0U] = ((0x83ffffffU 
                                         & vlSelf->sh4_core__DOT__d_ent[0U]) 
                                        | ((IData)(__Vfunc_sh4_core__DOT__phys__27__Vfuncout) 
                                           << 0x1aU));
    __Vfunc_sh4_core__DOT__phys__29__bank = vlSelf->sh4_core__DOT__bk;
    __Vfunc_rb_of__30__step = vlSelf->sh4_core__DOT__dstep;
    __Vfunc_rb_of__30__x = vlSelf->sh4_core__DOT__d_ir;
    __Vfunc_rb_of__30__rn = (0xfU & ((IData)(__Vfunc_rb_of__30__x) 
                                     >> 8U));
    __Vfunc_rb_of__30__rm = (0xfU & ((IData)(__Vfunc_rb_of__30__x) 
                                     >> 4U));
    __Vfunc_rb_of__30__t1 = 0x10U;
    __Vfunc_rb_of__30__t2 = 0x11U;
    __Vfunc_rb_of__30__rbk = (0x20U | (7U & ((IData)(__Vfunc_rb_of__30__x) 
                                             >> 4U)));
    __Vfunc_rb_of__30__Vfuncout = __Vfunc_rb_of__30__rm;
    if ((0x8000U & (IData)(__Vfunc_rb_of__30__x))) {
        if ((0x4000U & (IData)(__Vfunc_rb_of__30__x))) {
            if ((0x2000U & (IData)(__Vfunc_rb_of__30__x))) {
                if ((0x1000U & (IData)(__Vfunc_rb_of__30__x))) {
                    __Vfunc_rb_of__30__Vfuncout = 0U;
                }
            } else if ((1U & (~ ((IData)(__Vfunc_rb_of__30__x) 
                                 >> 0xcU)))) {
                __Vfunc_rb_of__30__Vfuncout = __Vfunc_rb_of__30__t1;
            }
        }
    } else if ((0x4000U & (IData)(__Vfunc_rb_of__30__x))) {
        if ((1U & (~ ((IData)(__Vfunc_rb_of__30__x) 
                      >> 0xdU)))) {
            if ((1U & (~ ((IData)(__Vfunc_rb_of__30__x) 
                          >> 0xcU)))) {
                if ((8U & (IData)(__Vfunc_rb_of__30__x))) {
                    if ((4U & (IData)(__Vfunc_rb_of__30__x))) {
                        if ((2U & (IData)(__Vfunc_rb_of__30__x))) {
                            __Vfunc_rb_of__30__Vfuncout 
                                = ((1U & (IData)(__Vfunc_rb_of__30__x))
                                    ? (IData)(__Vfunc_rb_of__30__t2)
                                    : (IData)(__Vfunc_rb_of__30__rn));
                        }
                    } else if ((2U & (IData)(__Vfunc_rb_of__30__x))) {
                        if ((1U & (IData)(__Vfunc_rb_of__30__x))) {
                            __Vfunc_rb_of__30__Vfuncout 
                                = __Vfunc_rb_of__30__t1;
                        }
                    }
                } else if ((4U & (IData)(__Vfunc_rb_of__30__x))) {
                    if ((2U & (IData)(__Vfunc_rb_of__30__x))) {
                        __Vfunc_rb_of__30__Vfuncout 
                            = __Vfunc_rb_of__30__t1;
                    }
                } else if ((2U & (IData)(__Vfunc_rb_of__30__x))) {
                    __Vfunc_rb_of__30__Vfuncout = (
                                                   (1U 
                                                    & (IData)(__Vfunc_rb_of__30__x))
                                                    ? 
                                                   ((((IData)(__Vfunc_rb_of__30__x) 
                                                      >> 7U) 
                                                     & (0U 
                                                        == (IData)(__Vfunc_rb_of__30__step)))
                                                     ? (IData)(__Vfunc_rb_of__30__rbk)
                                                     : (IData)(__Vfunc_rb_of__30__t1))
                                                    : (IData)(__Vfunc_rb_of__30__t1));
                }
            }
        }
    } else if ((1U & (~ ((IData)(__Vfunc_rb_of__30__x) 
                         >> 0xdU)))) {
        if ((1U & (~ ((IData)(__Vfunc_rb_of__30__x) 
                      >> 0xcU)))) {
            if ((2U == (0xfU & (IData)(__Vfunc_rb_of__30__x)))) {
                __Vfunc_rb_of__30__Vfuncout = __Vfunc_rb_of__30__rbk;
            } else if ((0xfU == (0xfU & (IData)(__Vfunc_rb_of__30__x)))) {
                __Vfunc_rb_of__30__Vfuncout = __Vfunc_rb_of__30__t2;
            }
        }
    }
    __Vfunc_sh4_core__DOT__phys__29__r = __Vfunc_rb_of__30__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__29__b = (1U & ((0x20U 
                                                 & (IData)(__Vfunc_sh4_core__DOT__phys__29__r))
                                                 ? 
                                                (~ (IData)(__Vfunc_sh4_core__DOT__phys__29__bank))
                                                 : (IData)(__Vfunc_sh4_core__DOT__phys__29__bank)));
    __Vfunc_sh4_core__DOT__phys__29__Vfuncout = (0x1fU 
                                                 & ((0x10U 
                                                     & (IData)(__Vfunc_sh4_core__DOT__phys__29__r))
                                                     ? 
                                                    ((IData)(0x18U) 
                                                     + 
                                                     (1U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__29__r)))
                                                     : 
                                                    ((8U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__29__r))
                                                      ? 
                                                     ((IData)(0x10U) 
                                                      + 
                                                      (7U 
                                                       & (IData)(__Vfunc_sh4_core__DOT__phys__29__r)))
                                                      : 
                                                     (((IData)(__Vfunc_sh4_core__DOT__phys__29__b) 
                                                       << 3U) 
                                                      | (7U 
                                                         & (IData)(__Vfunc_sh4_core__DOT__phys__29__r))))));
    vlSelf->sh4_core__DOT__d_ent[0U] = ((0xfc1fffffU 
                                         & vlSelf->sh4_core__DOT__d_ent[0U]) 
                                        | ((IData)(__Vfunc_sh4_core__DOT__phys__29__Vfuncout) 
                                           << 0x15U));
    __Vfunc_sh4_core__DOT__phys__31__bank = vlSelf->sh4_core__DOT__bk;
    __Vfunc_wd0_of__32__step = vlSelf->sh4_core__DOT__dstep;
    __Vfunc_wd0_of__32__x = vlSelf->sh4_core__DOT__d_ir;
    __Vfunc_wd0_of__32__rn = (0xfU & ((IData)(__Vfunc_wd0_of__32__x) 
                                      >> 8U));
    __Vfunc_wd0_of__32__rm = (0xfU & ((IData)(__Vfunc_wd0_of__32__x) 
                                      >> 4U));
    __Vfunc_wd0_of__32__t1 = 0x10U;
    __Vfunc_wd0_of__32__r0 = 0U;
    __Vfunc_wd0_of__32__rbk = (0x20U | (7U & ((IData)(__Vfunc_wd0_of__32__x) 
                                              >> 4U)));
    __Vfunc_wd0_of__32__Vfuncout = __Vfunc_wd0_of__32__rn;
    if ((0x8000U & (IData)(__Vfunc_wd0_of__32__x))) {
        if ((0x4000U & (IData)(__Vfunc_wd0_of__32__x))) {
            if ((0x2000U & (IData)(__Vfunc_wd0_of__32__x))) {
                if ((0x1000U & (IData)(__Vfunc_wd0_of__32__x))) {
                    if ((9U == (0xfU & (IData)(__Vfunc_wd0_of__32__x)))) {
                        __Vfunc_wd0_of__32__Vfuncout 
                            = __Vfunc_wd0_of__32__rm;
                    } else if (((6U == (0xfU & (IData)(__Vfunc_wd0_of__32__x))) 
                                || (7U == (0xfU & (IData)(__Vfunc_wd0_of__32__x))))) {
                        __Vfunc_wd0_of__32__Vfuncout 
                            = __Vfunc_wd0_of__32__t1;
                    }
                }
            } else if ((1U & (~ ((IData)(__Vfunc_wd0_of__32__x) 
                                 >> 0xcU)))) {
                __Vfunc_wd0_of__32__Vfuncout = ((3U 
                                                 == 
                                                 (3U 
                                                  & ((IData)(__Vfunc_wd0_of__32__x) 
                                                     >> 0xaU)))
                                                 ? (IData)(__Vfunc_wd0_of__32__t1)
                                                 : (IData)(__Vfunc_wd0_of__32__r0));
            }
        }
    } else if ((0x4000U & (IData)(__Vfunc_wd0_of__32__x))) {
        if ((0x2000U & (IData)(__Vfunc_wd0_of__32__x))) {
            if ((1U & (~ ((IData)(__Vfunc_wd0_of__32__x) 
                          >> 0xcU)))) {
                if ((((4U == (0xfU & (IData)(__Vfunc_wd0_of__32__x))) 
                      | (5U == (0xfU & (IData)(__Vfunc_wd0_of__32__x)))) 
                     | (6U == (0xfU & (IData)(__Vfunc_wd0_of__32__x))))) {
                    __Vfunc_wd0_of__32__Vfuncout = __Vfunc_wd0_of__32__rm;
                }
            }
        } else if ((1U & (~ ((IData)(__Vfunc_wd0_of__32__x) 
                             >> 0xcU)))) {
            if ((8U & (IData)(__Vfunc_wd0_of__32__x))) {
                if ((4U & (IData)(__Vfunc_wd0_of__32__x))) {
                    __Vfunc_wd0_of__32__Vfuncout = 
                        ((2U & (IData)(__Vfunc_wd0_of__32__x))
                          ? ((1U & (IData)(__Vfunc_wd0_of__32__x))
                              ? ((1U & (IData)(__Vfunc_wd0_of__32__step))
                                  ? (IData)(__Vfunc_wd0_of__32__rn)
                                  : (IData)(__Vfunc_wd0_of__32__rm))
                              : (IData)(__Vfunc_wd0_of__32__rbk))
                          : ((0U == (IData)(__Vfunc_wd0_of__32__step))
                              ? (IData)(__Vfunc_wd0_of__32__t1)
                              : (IData)(__Vfunc_wd0_of__32__rn)));
                } else if ((2U & (IData)(__Vfunc_wd0_of__32__x))) {
                    if ((1U & (IData)(__Vfunc_wd0_of__32__x))) {
                        __Vfunc_wd0_of__32__Vfuncout 
                            = __Vfunc_wd0_of__32__t1;
                    }
                }
            } else if ((4U & (IData)(__Vfunc_wd0_of__32__x))) {
                if ((2U & (IData)(__Vfunc_wd0_of__32__x))) {
                    if ((1U & (IData)(__Vfunc_wd0_of__32__x))) {
                        __Vfunc_wd0_of__32__Vfuncout 
                            = ((0U == (IData)(__Vfunc_wd0_of__32__step))
                                ? (IData)(__Vfunc_wd0_of__32__rn)
                                : (IData)(__Vfunc_wd0_of__32__rbk));
                    }
                }
            } else if ((2U & (IData)(__Vfunc_wd0_of__32__x))) {
                __Vfunc_wd0_of__32__Vfuncout = ((0U 
                                                 == (IData)(__Vfunc_wd0_of__32__step))
                                                 ? (IData)(__Vfunc_wd0_of__32__t1)
                                                 : (IData)(__Vfunc_wd0_of__32__rn));
            }
        }
    } else if ((1U & (~ ((IData)(__Vfunc_wd0_of__32__x) 
                         >> 0xdU)))) {
        if ((1U & (~ ((IData)(__Vfunc_wd0_of__32__x) 
                      >> 0xcU)))) {
            if ((0xfU == (0xfU & (IData)(__Vfunc_wd0_of__32__x)))) {
                __Vfunc_wd0_of__32__Vfuncout = ((1U 
                                                 & (IData)(__Vfunc_wd0_of__32__step))
                                                 ? (IData)(__Vfunc_wd0_of__32__rn)
                                                 : (IData)(__Vfunc_wd0_of__32__rm));
            }
        }
    }
    __Vfunc_sh4_core__DOT__phys__31__r = __Vfunc_wd0_of__32__Vfuncout;
    __Vfunc_sh4_core__DOT__phys__31__b = (1U & ((0x20U 
                                                 & (IData)(__Vfunc_sh4_core__DOT__phys__31__r))
                                                 ? 
                                                (~ (IData)(__Vfunc_sh4_core__DOT__phys__31__bank))
                                                 : (IData)(__Vfunc_sh4_core__DOT__phys__31__bank)));
    __Vfunc_sh4_core__DOT__phys__31__Vfuncout = (0x1fU 
                                                 & ((0x10U 
                                                     & (IData)(__Vfunc_sh4_core__DOT__phys__31__r))
                                                     ? 
                                                    ((IData)(0x18U) 
                                                     + 
                                                     (1U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__31__r)))
                                                     : 
                                                    ((8U 
                                                      & (IData)(__Vfunc_sh4_core__DOT__phys__31__r))
                                                      ? 
                                                     ((IData)(0x10U) 
                                                      + 
                                                      (7U 
                                                       & (IData)(__Vfunc_sh4_core__DOT__phys__31__r)))
                                                      : 
                                                     (((IData)(__Vfunc_sh4_core__DOT__phys__31__b) 
                                                       << 3U) 
                                                      | (7U 
                                                         & (IData)(__Vfunc_sh4_core__DOT__phys__31__r))))));
    vlSelf->sh4_core__DOT__d_ent[0U] = ((0xffff07ffU 
                                         & vlSelf->sh4_core__DOT__d_ent[0U]) 
                                        | ((IData)(__Vfunc_sh4_core__DOT__phys__31__Vfuncout) 
                                           << 0xbU));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__fma__DOT__in_v 
        = vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT____Vcellinp__fma__in_v;
    sh4_core__DOT____VdfgTmp_hf0dd904f__0 = ((IData)(vlSelf->sh4_core__DOT__dql0) 
                                             | ((IData)(vlSelf->sh4_core__DOT__dql1) 
                                                & (IData)(sh4_core__DOT____VdfgTmp_h147b1e0d__0)));
    sh4_core__DOT____VdfgTmp_hb000d10b__0 = ((IData)(vlSelf->sh4_core__DOT__dtn0) 
                                             | ((IData)(vlSelf->sh4_core__DOT__dtn1) 
                                                & (IData)(sh4_core__DOT____VdfgTmp_h147b1e0d__0)));
    vlSelf->sh4_core__DOT__iss = ((IData)(vlSelf->sh4_core__DOT__iss_b) 
                                  & (IData)(sh4_core__DOT____VdfgTmp_h147b1e0d__0));
    vlSelf->sh4_core__DOT__enq_n = ((IData)(vlSelf->sh4_core__DOT__resp_ok)
                                     ? (7U & ((IData)(4U) 
                                              - (IData)(vlSelf->sh4_core__DOT__off_r)))
                                     : 0U);
    vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__exc_ack 
        = ((IData)(vlSelf->sh4_core__DOT__fpu_exc_ack) 
           & (IData)(vlSelf->sh4_core__DOT__ft0));
    vlSelf->if_req = ((IData)(vlSelf->sh4_core__DOT__fe_fast) 
                      | ((IData)(vlSelf->sh4_core__DOT____VdfgTmp_h51efad30__0) 
                         & ((~ (IData)(vlSelf->sh4_core__DOT__iaerr_seq)) 
                            & ((~ (IData)(vlSelf->sh4_core__DOT__rp_fe)) 
                               & (~ (IData)(vlSelf->dr_xflush))))));
    vlSelf->sh4_core__DOT__mv_nx = ((IData)(vlSelf->sh4_core__DOT____VdfgTmp_h35f1abec__0) 
                                    & (IData)(sh4_core__DOT____VdfgTmp_h9e99f2b2__0));
    vlSelf->sh4_core__DOT__br_a = ((IData)(vlSelf->sh4_core__DOT__br_redir) 
                                   & (IData)(sh4_core__DOT____VdfgTmp_h9e99f2b2__0));
    vlSelf->sh4_core__DOT__mul_start = ((IData)(vlSelf->sh4_core__DOT__ev) 
                                        & ((0U != (0xfU 
                                                   & (vlSelf->sh4_core__DOT__e[9U] 
                                                      >> 0x11U))) 
                                           & (IData)(sh4_core__DOT____VdfgTmp_h9e99f2b2__0)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__flush 
        = vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__flush;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__kill 
        = vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__flush;
    sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_h17bef6e3__0 
        = ((~ (IData)(vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__flush)) 
           & (IData)(vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__go));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c2 
        = ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__s2v) 
           & ((IData)(vlSelf->sh4_core__DOT__ft0) & (IData)(vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__flush)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c1 
        = ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__s1v) 
           & ((IData)(vlSelf->sh4_core__DOT__ft0) & 
              ((~ (IData)(vlSelf->sh4_core__DOT__fp_go)) 
               | (IData)(vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__flush))));
    vlSelf->sh4_core__DOT__dq_load_nx = ((~ (IData)(vlSelf->sh4_core__DOT__fe_redir)) 
                                         & (IData)(sh4_core__DOT____VdfgTmp_hf0dd904f__0));
    vlSelf->sh4_core__DOT__dq_load = ((~ (IData)(vlSelf->sh4_core__DOT__fe_redir)) 
                                      & ((~ (IData)(vlSelf->dr_xflush)) 
                                         & (IData)(sh4_core__DOT____VdfgTmp_hf0dd904f__0)));
    vlSelf->sh4_core__DOT__dec_take_nx = ((~ (IData)(vlSelf->sh4_core__DOT__dt_r)) 
                                          & (IData)(sh4_core__DOT____VdfgTmp_hb000d10b__0));
    vlSelf->sh4_core__DOT__dec_take = ((~ (IData)(vlSelf->sh4_core__DOT__dt_r)) 
                                       & ((~ (IData)(vlSelf->dr_xflush)) 
                                          & (IData)(sh4_core__DOT____VdfgTmp_hb000d10b__0)));
    vlSelf->sh4_core__DOT__pop = vlSelf->sh4_core__DOT__iss;
    vlSelf->sh4_core__DOT__ev_nx = ((IData)(vlSelf->sh4_core__DOT__iss) 
                                    & (IData)(sh4_core__DOT____VdfgTmp_h9e99f2b2__0));
    sh4_core__DOT____VdfgTmp_h33a190ff__0 = ((~ (IData)(vlSelf->sh4_core__DOT__iss)) 
                                             & (IData)(vlSelf->sh4_core__DOT__dbg_ib0_v));
    vlSelf->sh4_core__DOT__lv_l1 = ((IData)(vlSelf->sh4_core__DOT__qc_ok) 
                                    & ((IData)(vlSelf->sh4_core__DOT__iss)
                                        ? (IData)(vlSelf->sh4_core__DOT__dc_q1)
                                        : (IData)(vlSelf->sh4_core__DOT__dc_q2)));
    sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__i_iss 
        = ((IData)(vlSelf->sh4_core__DOT__iss) & ((~ (IData)(vlSelf->sh4_core__DOT__ib0_ex)) 
                                                  & (IData)(vlSelf->sh4_core__DOT__ft0)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__exc_ack 
        = vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__exc_ack;
    vlSelf->sh4_core__DOT__if_req = vlSelf->if_req;
    vlSelf->sh4_core__DOT__f_infl_n = (7U & (((IData)(vlSelf->sh4_core__DOT__f_infl) 
                                              + ((IData)(vlSelf->if_req) 
                                                 & (IData)(vlSelf->if_ready))) 
                                             - (IData)(vlSelf->if_rvalid)));
    vlSelf->sh4_core__DOT__mulu__DOT__start = vlSelf->sh4_core__DOT__mul_start;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_qw 
        = ((IData)(sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_h17bef6e3__0) 
           & ((0x11U == (0x1fU & (vlSelf->sh4_core__DOT__e[9U] 
                                  >> 4U))) | ((0xdU 
                                               == (0x1fU 
                                                   & (vlSelf->sh4_core__DOT__e[9U] 
                                                      >> 4U))) 
                                              | ((0xeU 
                                                  == 
                                                  (0x1fU 
                                                   & (vlSelf->sh4_core__DOT__e[9U] 
                                                      >> 4U))) 
                                                 | ((0xfU 
                                                     == 
                                                     (0x1fU 
                                                      & (vlSelf->sh4_core__DOT__e[9U] 
                                                         >> 4U))) 
                                                    | ((0x10U 
                                                        == 
                                                        (0x1fU 
                                                         & (vlSelf->sh4_core__DOT__e[9U] 
                                                            >> 4U))) 
                                                       | (0x13U 
                                                          == 
                                                          (0x1fU 
                                                           & (vlSelf->sh4_core__DOT__e[9U] 
                                                              >> 4U)))))))));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__g_lds 
        = ((IData)(sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_h17bef6e3__0) 
           & (0x120U == (0x1f0U & vlSelf->sh4_core__DOT__e[9U])));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__clr_ku 
        = ((((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c1) 
             & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__s1u)) 
            | ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c2) 
               & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__s2u))) 
           | ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c3) 
              & (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__s3u)));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__clr_k = 0U;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__clr_k 
        = ((((- (IData)((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c1))) 
             & vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__s1m) 
            | ((- (IData)((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c2))) 
               & vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__s2m)) 
           | ((- (IData)((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__c3))) 
              & vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__s3m));
    vlSelf->sh4_core__DOT__dq_after_dp = (((IData)(vlSelf->sh4_core__DOT__dec_take) 
                                           & ((~ ((IData)(vlSelf->sh4_core__DOT__dec_ds) 
                                                  | (IData)(vlSelf->sh4_core__DOT__dq_qp))) 
                                              & (vlSelf->sh4_core__DOT__d_ent[0U] 
                                                 >> 5U))) 
                                          | (IData)(vlSelf->sh4_core__DOT__rr_d_v));
    vlSelf->sh4_core__DOT__ib0_vn = ((IData)(vlSelf->sh4_core__DOT__dec_take) 
                                     | ((IData)(vlSelf->sh4_core__DOT__ib_flush)
                                         ? ((IData)(vlSelf->sh4_core__DOT__k0) 
                                            & (IData)(sh4_core__DOT____VdfgTmp_h33a190ff__0))
                                         : (IData)(sh4_core__DOT____VdfgTmp_h33a190ff__0)));
    vlSelf->sh4_core__DOT__qc_nx_l1 = ((IData)(vlSelf->sh4_core__DOT__lv_l1)
                                        ? (IData)(vlSelf->sh4_core__DOT__qc_nx_d)
                                        : (IData)(vlSelf->sh4_core__DOT__qc_nx_k));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__i_iss 
        = sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__i_iss;
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__i_fire 
        = ((~ (IData)(vlSelf->sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__flush)) 
           & (IData)(sh4_core__DOT____Vcellinp__g_fpu__DOT__fpu__i_iss));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__p_hold 
        = ((~ (((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_h3389b83e__0)
                 ? ((IData)(1U) << ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__ldw_v)
                                     ? (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__ldw_i)
                                     : ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__qw_v)
                                         ? (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__qw_i)
                                         : (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__p_wi))))
                 : 0U) | (((- (IData)((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__bg_wr))) 
                           & ((IData)(1U) << (IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__bg_wi))) 
                          | vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__clr_k))) 
           & vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__pend);
    vlSelf->sh4_core__DOT__pq = ((IData)(vlSelf->sh4_core__DOT__qc_nz) 
                                 & (((IData)(vlSelf->sh4_core__DOT__dc_q0) 
                                     | ((IData)(vlSelf->sh4_core__DOT__dec_take) 
                                        & (IData)(vlSelf->sh4_core__DOT__d_last))) 
                                    & ((~ (IData)(vlSelf->sh4_core__DOT__fe_redir)) 
                                       & ((~ (IData)(vlSelf->dr_xflush)) 
                                          & ((~ (IData)(vlSelf->sh4_core__DOT____VdfgTmp_h67e98488__0)) 
                                             & ((~ (IData)(vlSelf->sh4_core__DOT__ld_ds)) 
                                                & (((0x89U 
                                                     == 
                                                     (0xffU 
                                                      & ((IData)(vlSelf->sh4_core__DOT____VdfgTmp_h1218ab09__0) 
                                                         >> 8U))) 
                                                    | (0x8bU 
                                                       == 
                                                       (0xffU 
                                                        & ((IData)(vlSelf->sh4_core__DOT____VdfgTmp_h1218ab09__0) 
                                                           >> 8U)))) 
                                                   & ((~ (IData)(vlSelf->sh4_core__DOT__dq_after_dp)) 
                                                      & (((~ (IData)(
                                                                     (0x3fU 
                                                                      == 
                                                                      (0x3fU 
                                                                       & ((IData)(vlSelf->sh4_core__DOT____VdfgTmp_h1218ab09__0) 
                                                                          >> 1U))))) 
                                                          & ((IData)(vlSelf->sh4_core__DOT____VdfgTmp_h1218ab09__0) 
                                                             >> 7U)) 
                                                         | (IData)(vlSelf->sh4_core__DOT__bht_q))))))))));
    vlSelf->sh4_core__DOT__qc_nx = ((IData)(vlSelf->sh4_core__DOT__d_last)
                                     ? (IData)(vlSelf->sh4_core__DOT__qc_nx_l1)
                                     : (IData)(vlSelf->sh4_core__DOT__qc_nx_l0));
    vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__i_tag 
        = ((IData)(vlSelf->sh4_core__DOT__g_fpu__DOT__fpu__DOT__i_fire) 
           & (IData)(sh4_core__DOT__g_fpu__DOT__fpu__DOT____VdfgTmp_hbd2483f0__0));
}
