// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vsh4_core__pch.h"

//============================================================
// Constructors

Vsh4_core::Vsh4_core(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vsh4_core__Syms(contextp(), _vcname__, this)}
    , clk{vlSymsp->TOP.clk}
    , rst_n{vlSymsp->TOP.rst_n}
    , man_rst_n{vlSymsp->TOP.man_rst_n}
    , big_endian{vlSymsp->TOP.big_endian}
    , if_req{vlSymsp->TOP.if_req}
    , if_hx{vlSymsp->TOP.if_hx}
    , if_tag{vlSymsp->TOP.if_tag}
    , if_ready{vlSymsp->TOP.if_ready}
    , if_rvalid{vlSymsp->TOP.if_rvalid}
    , if_rtag{vlSymsp->TOP.if_rtag}
    , dr_req{vlSymsp->TOP.dr_req}
    , dr_st{vlSymsp->TOP.dr_st}
    , dr_size{vlSymsp->TOP.dr_size}
    , dr_regpg{vlSymsp->TOP.dr_regpg}
    , dr_mv{vlSymsp->TOP.dr_mv}
    , dr_done{vlSymsp->TOP.dr_done}
    , dr_xflush{vlSymsp->TOP.dr_xflush}
    , dr_miss{vlSymsp->TOP.dr_miss}
    , replay_hold{vlSymsp->TOP.replay_hold}
    , dw_req{vlSymsp->TOP.dw_req}
    , dw_be{vlSymsp->TOP.dw_be}
    , dw_op{vlSymsp->TOP.dw_op}
    , dw_full{vlSymsp->TOP.dw_full}
    , dw_sqbusy{vlSymsp->TOP.dw_sqbusy}
    , dw_sqsel{vlSymsp->TOP.dw_sqsel}
    , creg_we{vlSymsp->TOP.creg_we}
    , creg_re{vlSymsp->TOP.creg_re}
    , irq_req{vlSymsp->TOP.irq_req}
    , irq_lvl{vlSymsp->TOP.irq_lvl}
    , nmi_req{vlSymsp->TOP.nmi_req}
    , nmi_bl_en{vlSymsp->TOP.nmi_bl_en}
    , irq_ack{vlSymsp->TOP.irq_ack}
    , irq_ack_nmi{vlSymsp->TOP.irq_ack_nmi}
    , sleeping{vlSymsp->TOP.sleeping}
    , ret_n{vlSymsp->TOP.ret_n}
    , trc_v{vlSymsp->TOP.trc_v}
    , irq_code{vlSymsp->TOP.irq_code}
    , if_addr{vlSymsp->TOP.if_addr}
    , dr_addr{vlSymsp->TOP.dr_addr}
    , dr_data{vlSymsp->TOP.dr_data}
    , dw_addr{vlSymsp->TOP.dw_addr}
    , dw_data{vlSymsp->TOP.dw_data}
    , creg_addr{vlSymsp->TOP.creg_addr}
    , creg_wdata{vlSymsp->TOP.creg_wdata}
    , creg_rdata{vlSymsp->TOP.creg_rdata}
    , dbg_pc{vlSymsp->TOP.dbg_pc}
    , trc_pc{vlSymsp->TOP.trc_pc}
    , if_rdata{vlSymsp->TOP.if_rdata}
    , dbg_st{vlSymsp->TOP.dbg_st}
    , __PVT__sh4_pkg{vlSymsp->TOP.__PVT__sh4_pkg}
    , __PVT__sh4_fp_pkg{vlSymsp->TOP.__PVT__sh4_fp_pkg}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vsh4_core::Vsh4_core(const char* _vcname__)
    : Vsh4_core(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vsh4_core::~Vsh4_core() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vsh4_core___024root___eval_debug_assertions(Vsh4_core___024root* vlSelf);
#endif  // VL_DEBUG
void Vsh4_core___024root___eval_static(Vsh4_core___024root* vlSelf);
void Vsh4_core___024root___eval_initial(Vsh4_core___024root* vlSelf);
void Vsh4_core___024root___eval_settle(Vsh4_core___024root* vlSelf);
void Vsh4_core___024root___eval(Vsh4_core___024root* vlSelf);

void Vsh4_core::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vsh4_core::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vsh4_core___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vsh4_core___024root___eval_static(&(vlSymsp->TOP));
        Vsh4_core___024root___eval_initial(&(vlSymsp->TOP));
        Vsh4_core___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vsh4_core___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vsh4_core::eventsPending() { return false; }

uint64_t Vsh4_core::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "%Error: No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vsh4_core::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vsh4_core___024root___eval_final(Vsh4_core___024root* vlSelf);

VL_ATTR_COLD void Vsh4_core::final() {
    Vsh4_core___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vsh4_core::hierName() const { return vlSymsp->name(); }
const char* Vsh4_core::modelName() const { return "Vsh4_core"; }
unsigned Vsh4_core::threads() const { return 1; }
void Vsh4_core::prepareClone() const { contextp()->prepareClone(); }
void Vsh4_core::atClone() const {
    contextp()->threadPoolpOnClone();
}

//============================================================
// Trace configuration

VL_ATTR_COLD void Vsh4_core::trace(VerilatedVcdC* tfp, int levels, int options) {
    vl_fatal(__FILE__, __LINE__, __FILE__,"'Vsh4_core::trace()' called on model that was Verilated without --trace option");
}
