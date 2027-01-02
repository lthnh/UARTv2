// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_uart_tx__Syms.h"


void Vtb_uart_tx___024root__trace_chg_0_sub_0(Vtb_uart_tx___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtb_uart_tx___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root__trace_chg_0\n"); );
    // Body
    Vtb_uart_tx___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_uart_tx___024root*>(voidSelf);
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vtb_uart_tx___024root__trace_chg_0_sub_0((&vlSymsp->vlInst.TOP), bufp);
}

void Vtb_uart_tx___024root__trace_chg_0_sub_0(Vtb_uart_tx___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root__trace_chg_0_sub_0\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    if (VL_UNLIKELY((vlSelfRef.__VtraceActivity[1U]))) {
        bufp->chgCData(oldp+0,(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_data),8);
        bufp->chgBit(oldp+1,(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_ready));
        bufp->chgBit(oldp+2,(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx));
        bufp->chgIData(oldp+3,(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state),32);
        bufp->chgCData(oldp+4,(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_reg),8);
        bufp->chgCData(oldp+5,(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt),3);
    }
    if (VL_UNLIKELY((vlSelfRef.__VtraceActivity[2U]))) {
        bufp->chgCData(oldp+6,(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_data),8);
        bufp->chgBit(oldp+7,(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_ready));
        bufp->chgBit(oldp+8,(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx));
        bufp->chgIData(oldp+9,(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state),32);
        bufp->chgCData(oldp+10,(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_reg),8);
        bufp->chgCData(oldp+11,(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt),3);
    }
    if (VL_UNLIKELY((vlSelfRef.__VtraceActivity[3U]))) {
        bufp->chgCData(oldp+12,(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_data),8);
        bufp->chgBit(oldp+13,(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_ready));
        bufp->chgBit(oldp+14,(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx));
        bufp->chgIData(oldp+15,(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state),32);
        bufp->chgCData(oldp+16,(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_reg),8);
        bufp->chgCData(oldp+17,(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt),3);
    }
    bufp->chgCData(oldp+18,((((0x00000100U <= vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testcnt) 
                              << 2U) | (((0x00000100U 
                                          <= vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testcnt) 
                                         << 1U) | (0x00000100U 
                                                   <= vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testcnt)))),3);
    bufp->chgCData(oldp+19,((((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__fail) 
                              << 2U) | (((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__fail) 
                                         << 1U) | (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__fail)))),3);
    bufp->chgBit(oldp+20,((0x00000100U <= vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testcnt)));
    bufp->chgBit(oldp+21,(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__fail));
    bufp->chgBit(oldp+22,(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_clk));
    bufp->chgBit(oldp+23,(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__rst_n));
    bufp->chgBit(oldp+24,(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_valid));
    bufp->chgIData(oldp+25,(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testcnt),32);
    bufp->chgBit(oldp+26,((0x00000100U <= vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testcnt)));
    bufp->chgBit(oldp+27,(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__fail));
    bufp->chgBit(oldp+28,(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_clk));
    bufp->chgBit(oldp+29,(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__rst_n));
    bufp->chgBit(oldp+30,(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_valid));
    bufp->chgIData(oldp+31,(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testcnt),32);
    bufp->chgBit(oldp+32,((0x00000100U <= vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testcnt)));
    bufp->chgBit(oldp+33,(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__fail));
    bufp->chgBit(oldp+34,(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_clk));
    bufp->chgBit(oldp+35,(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__rst_n));
    bufp->chgBit(oldp+36,(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_valid));
    bufp->chgIData(oldp+37,(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testcnt),32);
}

void Vtb_uart_tx___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root__trace_cleanup\n"); );
    // Body
    Vtb_uart_tx___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_uart_tx___024root*>(voidSelf);
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    vlSymsp->vlInst.TOP.__VtraceActivity[0U] = 0U;
    vlSymsp->vlInst.TOP.__VtraceActivity[1U] = 0U;
    vlSymsp->vlInst.TOP.__VtraceActivity[2U] = 0U;
    vlSymsp->vlInst.TOP.__VtraceActivity[3U] = 0U;
}
