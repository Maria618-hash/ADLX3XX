//
// Stage 2 bridge: flattened s_delta AXI -> Renode AxiSlave
//
// This wrapper follows Renode's CoSimulationPlugin integration API.
// It assumes Stage 0/1 already provide a flattened Verilator top module:
//   - top module name: s_delta_flatten_wrapper
//   - flat AXI master port prefix: m_axi_*
//
// If your Stage 0 wrapper uses different names, only the signal mapping
// in initAgent() should need updates.
//
#include <cstdlib>
#include <cstdint>
#include <cstdio>

#include <verilated.h>
#include "Vs_delta_flatten_wrapper.h"

#include "src/renode.h"
#include "src/buses/axi-slave.h"

#if VM_TRACE
#include <verilated_vcd_c.h>
#endif

namespace {

RenodeAgent* agent = new RenodeAgent;
Vs_delta_flatten_wrapper* top = new Vs_delta_flatten_wrapper;

#if VM_TRACE
VerilatedVcdC* trace_file = nullptr;
vluint64_t main_time = 0;
#endif

// Keep eval in one place so all buses share identical timing.
void evaluateModel()
{
#if VM_TRACE
    ++main_time;
    trace_file->dump(main_time);
    trace_file->flush();
#endif
    top->eval();
}

void initAgent(RenodeAgent* renode_agent)
{
    // NOTE: The current Renode AxiSlave helper operates on 32-bit data words.
    // If your core exports wider beats, keep this at 32-bit on the bridge side
    // and adapt/serialize in the flattened wrapper.
    AxiSlave* axi = new AxiSlave(32, 32);

    // Global
    axi->aclk = &top->clk_i;
    axi->aresetn = &top->rst_ni;

    // Write address channel
    axi->awid = &top->m_axi_awid;
    axi->awaddr = reinterpret_cast<uint32_t*>(&top->m_axi_awaddr);
    axi->awlen = &top->m_axi_awlen;
    axi->awsize = &top->m_axi_awsize;
    axi->awburst = &top->m_axi_awburst;
    axi->awlock = &top->m_axi_awlock;
    axi->awcache = &top->m_axi_awcache;
    axi->awprot = &top->m_axi_awprot;
    axi->awqos = &top->m_axi_awqos;
    axi->awvalid = &top->m_axi_awvalid;
    axi->awready = &top->m_axi_awready;

    // Write data channel
    axi->wdata = reinterpret_cast<uint32_t*>(&top->m_axi_wdata);
    axi->wstrb = &top->m_axi_wstrb;
    axi->wlast = &top->m_axi_wlast;
    axi->wvalid = &top->m_axi_wvalid;
    axi->wready = &top->m_axi_wready;

    // Write response channel
    axi->bid = &top->m_axi_bid;
    axi->bresp = &top->m_axi_bresp;
    axi->bvalid = &top->m_axi_bvalid;
    axi->bready = &top->m_axi_bready;

    // Read address channel
    axi->arid = &top->m_axi_arid;
    axi->araddr = reinterpret_cast<uint32_t*>(&top->m_axi_araddr);
    axi->arlen = &top->m_axi_arlen;
    axi->arsize = &top->m_axi_arsize;
    axi->arburst = &top->m_axi_arburst;
    axi->arlock = &top->m_axi_arlock;
    axi->arcache = &top->m_axi_arcache;
    axi->arprot = &top->m_axi_arprot;
    axi->arqos = &top->m_axi_arqos;
    axi->arvalid = &top->m_axi_arvalid;
    axi->arready = &top->m_axi_arready;

    // Read data channel
    axi->rid = &top->m_axi_rid;
    axi->rdata = reinterpret_cast<uint32_t*>(&top->m_axi_rdata);
    axi->rresp = &top->m_axi_rresp;
    axi->rlast = &top->m_axi_rlast;
    axi->rvalid = &top->m_axi_rvalid;
    axi->rready = &top->m_axi_rready;

    axi->evaluateModel = &evaluateModel;
    renode_agent->addBus(axi);
}

} // namespace

RenodeAgent* Init()
{
    agent->connectNative();
    initAgent(agent);
    return agent;
}

int main(int argc, char** argv, char** env)
{
    if(argc < 3) {
        std::printf("Usage: %s {receiverPort} {senderPort} [{address}]\n", argv[0]);
        return -1;
    }
    const char* address = argc < 4 ? "127.0.0.1" : argv[3];

    Verilated::commandArgs(argc, argv);

#if VM_TRACE
    Verilated::traceEverOn(true);
    trace_file = new VerilatedVcdC;
    top->trace(trace_file, 99);
    trace_file->open("s_delta_renode.vcd");
#endif

    agent->connect(std::atoi(argv[1]), std::atoi(argv[2]), address);
    initAgent(agent);
    agent->simulate();
    agent->reset();

    top->final();
    return 0;
}
