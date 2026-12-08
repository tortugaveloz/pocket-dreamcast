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
    , p_addr{vlSymsp->TOP.p_addr}
    , p_be{vlSymsp->TOP.p_be}
    , pad_lt{vlSymsp->TOP.pad_lt}
    , pad_rt{vlSymsp->TOP.pad_rt}
    , pad_jx{vlSymsp->TOP.pad_jx}
    , pad_jy{vlSymsp->TOP.pad_jy}
    , pad_j2x{vlSymsp->TOP.pad_j2x}
    , pad_j2y{vlSymsp->TOP.pad_j2y}
    , a_rd_req{vlSymsp->TOP.a_rd_req}
    , a_rd_ready{vlSymsp->TOP.a_rd_ready}
    , a_rd_valid{vlSymsp->TOP.a_rd_valid}
    , a_wr_req{vlSymsp->TOP.a_wr_req}
    , a_wr_be{vlSymsp->TOP.a_wr_be}
    , a_wr_ready{vlSymsp->TOP.a_wr_ready}
    , a_irq{vlSymsp->TOP.a_irq}
    , b_rd_req{vlSymsp->TOP.b_rd_req}
    , b_rd_ready{vlSymsp->TOP.b_rd_ready}
    , b_rd_valid{vlSymsp->TOP.b_rd_valid}
    , b_wr_req{vlSymsp->TOP.b_wr_req}
    , b_wr_be{vlSymsp->TOP.b_wr_be}
    , b_wr_ready{vlSymsp->TOP.b_wr_ready}
    , b_irq{vlSymsp->TOP.b_irq}
    , pad_btn{vlSymsp->TOP.pad_btn}
    , p_wdata{vlSymsp->TOP.p_wdata}
    , a_rd_addr{vlSymsp->TOP.a_rd_addr}
    , a_wr_addr{vlSymsp->TOP.a_wr_addr}
    , b_rd_addr{vlSymsp->TOP.b_rd_addr}
    , b_wr_addr{vlSymsp->TOP.b_wr_addr}
    , a_rdata{vlSymsp->TOP.a_rdata}
    , b_rdata{vlSymsp->TOP.b_rdata}
    , a_rd_data{vlSymsp->TOP.a_rd_data}
    , a_wr_data{vlSymsp->TOP.a_wr_data}
    , b_rd_data{vlSymsp->TOP.b_rd_data}
    , b_wr_data{vlSymsp->TOP.b_wr_data}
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
