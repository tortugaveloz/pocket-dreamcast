// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Veq_top__pch.h"

//============================================================
// Constructors

Veq_top::Veq_top(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Veq_top__Syms(contextp(), _vcname__, this)}
    , clk{vlSymsp->TOP.clk}
    , rst{vlSymsp->TOP.rst}
    , p_sel{vlSymsp->TOP.p_sel}
    , p_we{vlSymsp->TOP.p_we}
    , p_rdone{vlSymsp->TOP.p_rdone}
    , p_be{vlSymsp->TOP.p_be}
    , m_rd_ready{vlSymsp->TOP.m_rd_ready}
    , m_rd_valid{vlSymsp->TOP.m_rd_valid}
    , m_wr_ready{vlSymsp->TOP.m_wr_ready}
    , disc_present{vlSymsp->TOP.disc_present}
    , disc_done{vlSymsp->TOP.disc_done}
    , a_hit{vlSymsp->TOP.a_hit}
    , b_hit{vlSymsp->TOP.b_hit}
    , a_icmd{vlSymsp->TOP.a_icmd}
    , b_icmd{vlSymsp->TOP.b_icmd}
    , a_idma{vlSymsp->TOP.a_idma}
    , b_idma{vlSymsp->TOP.b_idma}
    , a_rreq{vlSymsp->TOP.a_rreq}
    , b_rreq{vlSymsp->TOP.b_rreq}
    , a_wreq{vlSymsp->TOP.a_wreq}
    , b_wreq{vlSymsp->TOP.b_wreq}
    , a_dreq{vlSymsp->TOP.a_dreq}
    , b_dreq{vlSymsp->TOP.b_dreq}
    , a_dcnt{vlSymsp->TOP.a_dcnt}
    , b_dcnt{vlSymsp->TOP.b_dcnt}
    , p_addr{vlSymsp->TOP.p_addr}
    , p_raddr{vlSymsp->TOP.p_raddr}
    , p_wdata{vlSymsp->TOP.p_wdata}
    , a_rdata{vlSymsp->TOP.a_rdata}
    , b_rdata{vlSymsp->TOP.b_rdata}
    , a_raddr{vlSymsp->TOP.a_raddr}
    , b_raddr{vlSymsp->TOP.b_raddr}
    , a_waddr{vlSymsp->TOP.a_waddr}
    , b_waddr{vlSymsp->TOP.b_waddr}
    , a_dfad{vlSymsp->TOP.a_dfad}
    , b_dfad{vlSymsp->TOP.b_dfad}
    , m_rd_data{vlSymsp->TOP.m_rd_data}
    , a_wdata{vlSymsp->TOP.a_wdata}
    , b_wdata{vlSymsp->TOP.b_wdata}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Veq_top::Veq_top(const char* _vcname__)
    : Veq_top(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Veq_top::~Veq_top() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Veq_top___024root___eval_debug_assertions(Veq_top___024root* vlSelf);
#endif  // VL_DEBUG
void Veq_top___024root___eval_static(Veq_top___024root* vlSelf);
void Veq_top___024root___eval_initial(Veq_top___024root* vlSelf);
void Veq_top___024root___eval_settle(Veq_top___024root* vlSelf);
void Veq_top___024root___eval(Veq_top___024root* vlSelf);

void Veq_top::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Veq_top::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Veq_top___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Veq_top___024root___eval_static(&(vlSymsp->TOP));
        Veq_top___024root___eval_initial(&(vlSymsp->TOP));
        Veq_top___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Veq_top___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Veq_top::eventsPending() { return false; }

uint64_t Veq_top::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "%Error: No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Veq_top::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Veq_top___024root___eval_final(Veq_top___024root* vlSelf);

VL_ATTR_COLD void Veq_top::final() {
    Veq_top___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Veq_top::hierName() const { return vlSymsp->name(); }
const char* Veq_top::modelName() const { return "Veq_top"; }
unsigned Veq_top::threads() const { return 1; }
void Veq_top::prepareClone() const { contextp()->prepareClone(); }
void Veq_top::atClone() const {
    contextp()->threadPoolpOnClone();
}

//============================================================
// Trace configuration

VL_ATTR_COLD void Veq_top::trace(VerilatedVcdC* tfp, int levels, int options) {
    vl_fatal(__FILE__, __LINE__, __FILE__,"'Veq_top::trace()' called on model that was Verilated without --trace option");
}
