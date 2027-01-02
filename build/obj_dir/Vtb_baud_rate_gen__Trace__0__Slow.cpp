// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtb_baud_rate_gen__Syms.h"


VL_ATTR_COLD void Vtb_baud_rate_gen___024root__trace_init_sub__TOP__0(Vtb_baud_rate_gen___024root* vlSelf, VerilatedVcd* tracep) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root__trace_init_sub__TOP__0\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const int c = vlSymsp->__Vm_baseCode;
    VL_TRACE_PUSH_PREFIX(tracep, "tb_baud_rate_gen", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+11,0,"SYS_CLK",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+12,0,"BAUD_RATE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+13,0,"BIT_PERIOD",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BIT(tracep,c+8,0,"clk",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+9,0,"rst_n",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+10,0,"en",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+0,0,"rx_clk",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+1,0,"tx_clk",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+2,0,"rx_clk_expect",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+3,0,"tx_clk_expect",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+4,0,"rx_cnt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+5,0,"tx_cnt",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_PUSH_PREFIX(tracep, "dut", VerilatedTracePrefixType::SCOPE_MODULE, 0, 0);
    VL_TRACE_DECL_BUS(tracep,c+11,0,"SYS_CLK",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+12,0,"BAUD_RATE",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BIT(tracep,c+8,0,"sys_clk",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+9,0,"rst_n",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+10,0,"en",-1, VerilatedTraceSigDirection::INPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+0,0,"rx_clk",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BIT(tracep,c+1,0,"tx_clk",-1, VerilatedTraceSigDirection::OUTPUT, VerilatedTraceSigKind::WIRE, VerilatedTraceSigType::LOGIC);
    VL_TRACE_DECL_BUS(tracep,c+13,0,"BIT_PERIOD",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+14,0,"TX_CTR_BIT_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+15,0,"RX_CTR_BIT_WIDTH",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::PARAMETER, VerilatedTraceSigType::INT, 31,0);
    VL_TRACE_DECL_BUS(tracep,c+6,0,"tx_ctr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 7,0);
    VL_TRACE_DECL_BUS(tracep,c+7,0,"rx_ctr",-1, VerilatedTraceSigDirection::NONE, VerilatedTraceSigKind::VAR, VerilatedTraceSigType::LOGIC, 6,0);
    VL_TRACE_POP_PREFIX(tracep);
    VL_TRACE_POP_PREFIX(tracep);
}

VL_ATTR_COLD void Vtb_baud_rate_gen___024root__trace_init_top(Vtb_baud_rate_gen___024root* vlSelf, VerilatedVcd* tracep) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root__trace_init_top\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vtb_baud_rate_gen___024root__trace_init_sub__TOP__0(vlSelf, tracep);
}

VL_ATTR_COLD void Vtb_baud_rate_gen___024root__trace_const_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
VL_ATTR_COLD void Vtb_baud_rate_gen___024root__trace_full_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
void Vtb_baud_rate_gen___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
void Vtb_baud_rate_gen___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/);

VL_ATTR_COLD void Vtb_baud_rate_gen___024root__trace_register(Vtb_baud_rate_gen___024root* vlSelf, VerilatedVcd* tracep) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root__trace_register\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    tracep->addConstCb(&Vtb_baud_rate_gen___024root__trace_const_0, 0, vlSelf);
    tracep->addFullCb(&Vtb_baud_rate_gen___024root__trace_full_0, 0, vlSelf);
    tracep->addChgCb(&Vtb_baud_rate_gen___024root__trace_chg_0, 0, vlSelf);
    tracep->addCleanupCb(&Vtb_baud_rate_gen___024root__trace_cleanup, vlSelf);
}

VL_ATTR_COLD void Vtb_baud_rate_gen___024root__trace_const_0_sub_0(Vtb_baud_rate_gen___024root* vlSelf, VerilatedVcd::Buffer* bufp);

VL_ATTR_COLD void Vtb_baud_rate_gen___024root__trace_const_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root__trace_const_0\n"); );
    // Body
    Vtb_baud_rate_gen___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_baud_rate_gen___024root*>(voidSelf);
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    Vtb_baud_rate_gen___024root__trace_const_0_sub_0((&vlSymsp->vlInst.TOP), bufp);
}

VL_ATTR_COLD void Vtb_baud_rate_gen___024root__trace_const_0_sub_0(Vtb_baud_rate_gen___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root__trace_const_0_sub_0\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    bufp->fullIData(oldp+11,(0x019bfcc0U),32);
    bufp->fullIData(oldp+12,(0x0001c200U),32);
    bufp->fullIData(oldp+13,(0x000000eaU),32);
    bufp->fullIData(oldp+14,(8U),32);
    bufp->fullIData(oldp+15,(7U),32);
}

VL_ATTR_COLD void Vtb_baud_rate_gen___024root__trace_full_0_sub_0(Vtb_baud_rate_gen___024root* vlSelf, VerilatedVcd::Buffer* bufp);

VL_ATTR_COLD void Vtb_baud_rate_gen___024root__trace_full_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root__trace_full_0\n"); );
    // Body
    Vtb_baud_rate_gen___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtb_baud_rate_gen___024root*>(voidSelf);
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    Vtb_baud_rate_gen___024root__trace_full_0_sub_0((&vlSymsp->vlInst.TOP), bufp);
}

VL_ATTR_COLD void Vtb_baud_rate_gen___024root__trace_full_0_sub_0(Vtb_baud_rate_gen___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_baud_rate_gen___024root__trace_full_0_sub_0\n"); );
    Vtb_baud_rate_gen__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    bufp->fullBit(oldp+0,(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__rx_clk));
    bufp->fullBit(oldp+1,(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__tx_clk));
    bufp->fullBit(oldp+2,(vlSelfRef.tb_baud_rate_gen__DOT__rx_clk_expect));
    bufp->fullBit(oldp+3,(vlSelfRef.tb_baud_rate_gen__DOT__tx_clk_expect));
    bufp->fullIData(oldp+4,(vlSelfRef.tb_baud_rate_gen__DOT__rx_cnt),32);
    bufp->fullIData(oldp+5,(vlSelfRef.tb_baud_rate_gen__DOT__tx_cnt),32);
    bufp->fullCData(oldp+6,(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__tx_ctr),8);
    bufp->fullCData(oldp+7,(vlSelfRef.tb_baud_rate_gen__DOT__dut__DOT__rx_ctr),7);
    bufp->fullBit(oldp+8,(vlSelfRef.tb_baud_rate_gen__DOT__clk));
    bufp->fullBit(oldp+9,(vlSelfRef.tb_baud_rate_gen__DOT__rst_n));
    bufp->fullBit(oldp+10,(vlSelfRef.tb_baud_rate_gen__DOT__en));
}
