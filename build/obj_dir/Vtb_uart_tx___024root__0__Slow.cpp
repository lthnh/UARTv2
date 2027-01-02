// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_uart_tx.h for the primary calling header

#include "Vtb_uart_tx__pch.h"

void Vtb_uart_tx___024root___timing_ready(Vtb_uart_tx___024root* vlSelf);

VL_ATTR_COLD void Vtb_uart_tx___024root___eval_static(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_static\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_static__TOP
        vlSelfRef.tb_uart_tx__DOT__cfg11__DOT___Vpast_1_1 = 0U;
        vlSelfRef.tb_uart_tx__DOT__cfg10__DOT___Vpast_1_1 = 0U;
        vlSelfRef.tb_uart_tx__DOT__cfg00__DOT___Vpast_1_1 = 0U;
    }
    vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg11__DOT__rst_n__0 
        = vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__rst_n;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg11__DOT__tx_clk__0 
        = vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg10__DOT__rst_n__0 
        = vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__rst_n;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg10__DOT__tx_clk__0 
        = vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg00__DOT__rst_n__0 
        = vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__rst_n;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg00__DOT__tx_clk__0 
        = vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_clk;
    vlSelfRef.__Vtrigprevexpr_he2efe451__1 = ((0x00000100U 
                                               <= vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__tx_testcnt) 
                                              & ((0x00000100U 
                                                  <= vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__tx_testcnt) 
                                                 & (0x00000100U 
                                                    <= vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__tx_testcnt)));
    Vtb_uart_tx___024root___timing_ready(vlSelf);
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((::IData)(1U) + vlSelfRef.__Vi);
    } while ((0U >= vlSelfRef.__Vi));
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_uart_tx___024root___dump_triggers__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_uart_tx___024root___trigger_anySet__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &in);

VL_ATTR_COLD bool Vtb_uart_tx___024root___eval_stl(Vtb_uart_tx___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_stl\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (::IData)((::IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_uart_tx___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vtb_uart_tx___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((((1ULL & vlSelfRef.__VstlTriggered[0U])) != 0ULL)) {
                {
                    // Inlined CFunc: _stl_comb__TOP__0
                    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_ready 
                        = (1U & ((~ ((1U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state) 
                                     | ((2U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state) 
                                        | ((3U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state) 
                                           | (4U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state))))) 
                                 | (0U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state)));
                    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_ready 
                        = (1U & ((~ ((1U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state) 
                                     | ((2U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state) 
                                        | ((3U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state) 
                                           | (4U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state))))) 
                                 | (0U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state)));
                    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_ready 
                        = (1U & ((~ ((1U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state) 
                                     | ((2U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state) 
                                        | ((3U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state) 
                                           | (4U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state))))) 
                                 | (0U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state)));
                    vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx 
                        = ((0U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state) 
                           | ((1U != vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state) 
                              & ((2U == vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state)
                                  ? ((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_reg) 
                                     >> (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt))
                                  : ((3U != vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state) 
                                     | VL_REDXOR_8(vlSelfRef.tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_reg)))));
                    vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx 
                        = ((0U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state) 
                           | ((1U != vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state) 
                              & ((2U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state)
                                  ? ((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_reg) 
                                     >> (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt))
                                  : (~ ((3U == vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state) 
                                        & VL_REDXOR_8(vlSelfRef.tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_reg))))));
                    vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx 
                        = ((0U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state) 
                           | ((1U != vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state) 
                              & ((2U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state)
                                  ? ((::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_reg) 
                                     >> (::IData)(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt))
                                  : (~ ((3U == vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state) 
                                        & VL_REDXOR_8(vlSelfRef.tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_reg))))));
                }
                {
                    // Inlined CFunc: __VtraceActivitySetAll
                    vlSelfRef.__VtraceActivity[0U] = 1U;
                    vlSelfRef.__VtraceActivity[1U] = 1U;
                    vlSelfRef.__VtraceActivity[2U] = 1U;
                    vlSelfRef.__VtraceActivity[3U] = 1U;
                }
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vtb_uart_tx___024root___eval_dump_triggers__stl(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_dump_triggers__stl\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_uart_tx___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_uart_tx___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_uart_tx___024root___eval_dump_triggers__ico(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_dump_triggers__ico\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_uart_tx___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_uart_tx___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_uart_tx___024root___eval_dump_triggers__act(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_dump_triggers__act\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_uart_tx___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vtb_uart_tx___024root___eval_dump_triggers__nba(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_dump_triggers__nba\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vtb_uart_tx___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vtb_uart_tx___024root___eval_dump_triggers__obs(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_dump_triggers__obs\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_uart_tx___024root___eval_dump_triggers__react(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_dump_triggers__react\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtb_uart_tx___024root___eval_final(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___eval_final\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_uart_tx___024root___dump_triggers__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (::IData)(Vtb_uart_tx___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (::IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_uart_tx___024root___trigger_anySet__stl(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___trigger_anySet__stl\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((::IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

bool Vtb_uart_tx___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_uart_tx___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (::IData)(Vtb_uart_tx___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (::IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vtb_uart_tx___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_uart_tx___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (::IData)(Vtb_uart_tx___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (::IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(negedge tb_uart_tx.cfg11.rst_n)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(posedge tb_uart_tx.cfg11.tx_clk)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @(negedge tb_uart_tx.cfg10.rst_n)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @(posedge tb_uart_tx.cfg10.tx_clk)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @(negedge tb_uart_tx.cfg00.rst_n)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 5U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 5 is active: @(posedge tb_uart_tx.cfg00.tx_clk)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 6U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 6 is active: @( ((32'sh100 <= tb_uart_tx.cfg11.tx_testcnt) & ((32'sh100 <= tb_uart_tx.cfg10.tx_testcnt) & (32'sh100 <= tb_uart_tx.cfg00.tx_testcnt))))\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 7U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 7 is active: @(negedge tb_uart_tx.cfg11.tx_clk)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 8U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 8 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 9U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 9 is active: @(negedge tb_uart_tx.cfg10.tx_clk)\n");
    }
    if ((1U & (::IData)((triggers[0U] >> 0x0000000aU)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 10 is active: @(negedge tb_uart_tx.cfg00.tx_clk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_uart_tx___024root___ctor_var_reset(Vtb_uart_tx___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_uart_tx___024root___ctor_var_reset\n"); );
    Vtb_uart_tx__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_uart_tx__DOT__cfg11__DOT__fail = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12048539824355108375ull);
    vlSelf->tb_uart_tx__DOT__cfg11__DOT__tx_clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14510191783942542298ull);
    vlSelf->tb_uart_tx__DOT__cfg11__DOT__rst_n = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2100569520818598399ull);
    vlSelf->tb_uart_tx__DOT__cfg11__DOT__tx_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 14160458699324888343ull);
    vlSelf->tb_uart_tx__DOT__cfg11__DOT__tx_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11946772975678140003ull);
    vlSelf->tb_uart_tx__DOT__cfg11__DOT__tx_testvec[0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 4860293665791819024ull);
    VL_UNPACKED_FILL(vlSelf->tb_uart_tx__DOT__cfg11__DOT__tx_testvec.data(), sizeof(vlSelf->tb_uart_tx__DOT__cfg11__DOT__tx_testvec[0]), 256);
    vlSelf->tb_uart_tx__DOT__cfg11__DOT__tx_testcnt = 0;
    vlSelf->tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__kill = 0;
    vlSelf->tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s2 = 0;
    vlSelf->tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s4 = 0;
    vlSelf->tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s6 = 0;
    vlSelf->tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s8 = 0;
    vlSelf->tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s10 = 0;
    vlSelf->tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s12 = 0;
    vlSelf->tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s14 = 0;
    vlSelf->tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s16 = 0;
    vlSelf->tb_uart_tx__DOT__cfg11__DOT____Vnfa___0__s18 = 0;
    vlSelf->tb_uart_tx__DOT__cfg11__DOT___Vpast_1_1 = 0;
    vlSelf->tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_ready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5222780709596078593ull);
    vlSelf->tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13550286911603146387ull);
    vlSelf->tb_uart_tx__DOT__cfg11__DOT__dut__DOT__state = 0;
    vlSelf->tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_reg = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 4759410241558553230ull);
    vlSelf->tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_cnt = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 7004639351215511430ull);
    vlSelf->tb_uart_tx__DOT__cfg10__DOT__fail = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17946874110283617114ull);
    vlSelf->tb_uart_tx__DOT__cfg10__DOT__tx_clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 574427979829862844ull);
    vlSelf->tb_uart_tx__DOT__cfg10__DOT__rst_n = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6501026953926579067ull);
    vlSelf->tb_uart_tx__DOT__cfg10__DOT__tx_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 1180978215660586299ull);
    vlSelf->tb_uart_tx__DOT__cfg10__DOT__tx_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12156764387285885876ull);
    vlSelf->tb_uart_tx__DOT__cfg10__DOT__tx_testvec[0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 1269415135495801220ull);
    VL_UNPACKED_FILL(vlSelf->tb_uart_tx__DOT__cfg10__DOT__tx_testvec.data(), sizeof(vlSelf->tb_uart_tx__DOT__cfg10__DOT__tx_testvec[0]), 256);
    vlSelf->tb_uart_tx__DOT__cfg10__DOT__tx_testcnt = 0;
    vlSelf->tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__kill = 0;
    vlSelf->tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s2 = 0;
    vlSelf->tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s4 = 0;
    vlSelf->tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s6 = 0;
    vlSelf->tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s8 = 0;
    vlSelf->tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s10 = 0;
    vlSelf->tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s12 = 0;
    vlSelf->tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s14 = 0;
    vlSelf->tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s16 = 0;
    vlSelf->tb_uart_tx__DOT__cfg10__DOT____Vnfa___0__s18 = 0;
    vlSelf->tb_uart_tx__DOT__cfg10__DOT___Vpast_1_1 = 0;
    vlSelf->tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_ready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9992794389714104514ull);
    vlSelf->tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12934416708284503360ull);
    vlSelf->tb_uart_tx__DOT__cfg10__DOT__dut__DOT__state = 0;
    vlSelf->tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_reg = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 2445161351661654743ull);
    vlSelf->tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_cnt = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 16800901289401011082ull);
    vlSelf->tb_uart_tx__DOT__cfg00__DOT__fail = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10276769051284435761ull);
    vlSelf->tb_uart_tx__DOT__cfg00__DOT__tx_clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16897847412158419686ull);
    vlSelf->tb_uart_tx__DOT__cfg00__DOT__rst_n = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5844322701351638862ull);
    vlSelf->tb_uart_tx__DOT__cfg00__DOT__tx_data = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 6326597595441346197ull);
    vlSelf->tb_uart_tx__DOT__cfg00__DOT__tx_valid = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15335327122931062134ull);
    vlSelf->tb_uart_tx__DOT__cfg00__DOT__tx_testvec[0] = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 12111326205320654115ull);
    VL_UNPACKED_FILL(vlSelf->tb_uart_tx__DOT__cfg00__DOT__tx_testvec.data(), sizeof(vlSelf->tb_uart_tx__DOT__cfg00__DOT__tx_testvec[0]), 256);
    vlSelf->tb_uart_tx__DOT__cfg00__DOT__tx_testcnt = 0;
    vlSelf->tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__kill = 0;
    vlSelf->tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s2 = 0;
    vlSelf->tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s4 = 0;
    vlSelf->tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s6 = 0;
    vlSelf->tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s8 = 0;
    vlSelf->tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s10 = 0;
    vlSelf->tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s12 = 0;
    vlSelf->tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s14 = 0;
    vlSelf->tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s16 = 0;
    vlSelf->tb_uart_tx__DOT__cfg00__DOT____Vnfa___0__s18 = 0;
    vlSelf->tb_uart_tx__DOT__cfg00__DOT___Vpast_1_1 = 0;
    vlSelf->tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_ready = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6914390187083838760ull);
    vlSelf->tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5439580226191403539ull);
    vlSelf->tb_uart_tx__DOT__cfg00__DOT__dut__DOT__state = 0;
    vlSelf->tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_reg = VL_SCOPED_RAND_RESET_I(8, __VscopeHash, 10370227190322738933ull);
    vlSelf->tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_cnt = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 10313992648430211117ull);
    vlSelf->__Vsampled_tb_uart_tx__DOT__cfg11__DOT__dut__DOT__tx_0 = 0;
    vlSelf->__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_data_1 = 0;
    vlSelf->__Vsampled_tb_uart_tx__DOT__cfg11__DOT__tx_valid_2 = 0;
    vlSelf->__Vsampled_tb_uart_tx__DOT__cfg10__DOT__dut__DOT__tx_3 = 0;
    vlSelf->__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_data_4 = 0;
    vlSelf->__Vsampled_tb_uart_tx__DOT__cfg10__DOT__tx_valid_5 = 0;
    vlSelf->__Vsampled_tb_uart_tx__DOT__cfg00__DOT__dut__DOT__tx_6 = 0;
    vlSelf->__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_data_7 = 0;
    vlSelf->__Vsampled_tb_uart_tx__DOT__cfg00__DOT__tx_valid_8 = 0;
    vlSelf->__VstlTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VstlTriggered.data(), sizeof(vlSelf->__VstlTriggered[0]), 1);
    vlSelf->__VicoTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VicoTriggered.data(), sizeof(vlSelf->__VicoTriggered[0]), 1);
    vlSelf->__VactTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VactTriggered.data(), sizeof(vlSelf->__VactTriggered[0]), 1);
    vlSelf->__VactTriggeredAcc[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VactTriggeredAcc.data(), sizeof(vlSelf->__VactTriggeredAcc[0]), 1);
    vlSelf->__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg11__DOT__rst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg11__DOT__tx_clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg10__DOT__rst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg10__DOT__tx_clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg00__DOT__rst_n__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_uart_tx__DOT__cfg00__DOT__tx_clk__0 = 0;
    vlSelf->__Vtrigprevexpr_he2efe451__1 = 0;
    vlSelf->__VnbaTriggered[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VnbaTriggered.data(), sizeof(vlSelf->__VnbaTriggered[0]), 1);
    vlSelf->__Vi = 0;
    vlSelf->__VtraceActivity[0] = 0;
    VL_UNPACKED_FILL(vlSelf->__VtraceActivity.data(), sizeof(vlSelf->__VtraceActivity[0]), 4);
}
