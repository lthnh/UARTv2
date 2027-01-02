// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_baud_rate_gen__Syms.h"


void Vtb_baud_rate_gen___024root__trace_chg_0_sub_0(Vtb_baud_rate_gen___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtb_baud_rate_gen___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root__trace_chg_0\n"); );
    // Body
    Vtb_baud_rate_gen___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_baud_rate_gen___024root*>(voidSelf);
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vtb_baud_rate_gen___024root__trace_chg_0_sub_0((&vlSymsp->vlInst.TOP), bufp);
}

void Vtb_baud_rate_gen___024root__trace_chg_0_sub_0(Vtb_baud_rate_gen___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root__trace_chg_0_sub_0\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    if (VL_UNLIKELY((vlSelfRef.__VtraceActivity[1U]))) {
        bufp->chgBit(oldp+0,(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__rx_clk));
        bufp->chgBit(oldp+1,(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__tx_clk));
        bufp->chgBit(oldp+2,(vlSelfRef.tb_baud_rate_gen__DOT__rx_clk_expect));
        bufp->chgBit(oldp+3,(vlSelfRef.tb_baud_rate_gen__DOT__tx_clk_expect));
        bufp->chgIData(oldp+4,(vlSelfRef.tb_baud_rate_gen__DOT__rx_cnt),32);
        bufp->chgIData(oldp+5,(vlSelfRef.tb_baud_rate_gen__DOT__tx_cnt),32);
        bufp->chgCData(oldp+6,(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__tx_ctr),8);
        bufp->chgCData(oldp+7,(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__rx_ctr),7);
    }
    bufp->chgBit(oldp+8,(vlSelfRef.tb_baud_rate_gen__DOT__clk));
    bufp->chgBit(oldp+9,(vlSelfRef.tb_baud_rate_gen__DOT__rst_n));
    bufp->chgBit(oldp+10,(vlSelfRef.tb_baud_rate_gen__DOT__en));
}

void Vtb_baud_rate_gen___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root__trace_cleanup\n"); );
    // Body
    Vtb_baud_rate_gen___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_baud_rate_gen___024root*>(voidSelf);
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    vlSymsp->vlInst.TOP.__VtraceActivity[0U] = 0U;
    vlSymsp->vlInst.TOP.__VtraceActivity[1U] = 0U;
}
