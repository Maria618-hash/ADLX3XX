// Stage 0/1 flatten wrapper used by Stage 2 Renode bridge.
//
// This file intentionally exposes a flat AXI master interface with the
// `m_axi_*` naming expected by sim/s_delta_renode.cpp.
//
// Update the internal s_delta instance mapping to match your actual RTL.
module s_delta_flatten_wrapper
(
    input  logic        clk_i,
    input  logic        rst_ni,

    // AXI4 master write address
    output logic [3:0]  m_axi_awid,
    output logic [31:0] m_axi_awaddr,
    output logic [7:0]  m_axi_awlen,
    output logic [2:0]  m_axi_awsize,
    output logic [1:0]  m_axi_awburst,
    output logic        m_axi_awlock,
    output logic [3:0]  m_axi_awcache,
    output logic [2:0]  m_axi_awprot,
    output logic [3:0]  m_axi_awqos,
    output logic        m_axi_awvalid,
    input  logic        m_axi_awready,

    // AXI4 master write data
    output logic [31:0] m_axi_wdata,
    output logic [3:0]  m_axi_wstrb,
    output logic        m_axi_wlast,
    output logic        m_axi_wvalid,
    input  logic        m_axi_wready,

    // AXI4 master write response
    input  logic [3:0]  m_axi_bid,
    input  logic [1:0]  m_axi_bresp,
    input  logic        m_axi_bvalid,
    output logic        m_axi_bready,

    // AXI4 master read address
    output logic [3:0]  m_axi_arid,
    output logic [31:0] m_axi_araddr,
    output logic [7:0]  m_axi_arlen,
    output logic [2:0]  m_axi_arsize,
    output logic [1:0]  m_axi_arburst,
    output logic        m_axi_arlock,
    output logic [3:0]  m_axi_arcache,
    output logic [2:0]  m_axi_arprot,
    output logic [3:0]  m_axi_arqos,
    output logic        m_axi_arvalid,
    input  logic        m_axi_arready,

    // AXI4 master read data
    input  logic [3:0]  m_axi_rid,
    input  logic [31:0] m_axi_rdata,
    input  logic [1:0]  m_axi_rresp,
    input  logic        m_axi_rlast,
    input  logic        m_axi_rvalid,
    output logic        m_axi_rready
);

    // ---------------------------------------------------------------------
    // TODO: Replace this tie-off section with your real s_delta instance.
    // ---------------------------------------------------------------------
    //
    // Expected direction:
    //   - core drives AW/AR/W
    //   - Renode drives AWREADY/ARREADY/WREADY and returns B/R channels
    //
    // Example sketch:
    //   s_delta u_core (
    //       .clk_i(clk_i),
    //       .rst_ni(rst_ni),
    //       .axi_aw_addr_o(m_axi_awaddr),
    //       ...
    //   );
    //
    // This placeholder keeps lint/synthesis deterministic for scaffolding.
    assign m_axi_awid    = '0;
    assign m_axi_awaddr  = '0;
    assign m_axi_awlen   = '0;
    assign m_axi_awsize  = 3'd2; // 4-byte beat default
    assign m_axi_awburst = 2'b01; // INCR
    assign m_axi_awlock  = 1'b0;
    assign m_axi_awcache = '0;
    assign m_axi_awprot  = '0;
    assign m_axi_awqos   = '0;
    assign m_axi_awvalid = 1'b0;

    assign m_axi_wdata   = '0;
    assign m_axi_wstrb   = 4'h0;
    assign m_axi_wlast   = 1'b0;
    assign m_axi_wvalid  = 1'b0;

    assign m_axi_bready  = 1'b1;

    assign m_axi_arid    = '0;
    assign m_axi_araddr  = '0;
    assign m_axi_arlen   = '0;
    assign m_axi_arsize  = 3'd2; // 4-byte beat default
    assign m_axi_arburst = 2'b01; // INCR
    assign m_axi_arlock  = 1'b0;
    assign m_axi_arcache = '0;
    assign m_axi_arprot  = '0;
    assign m_axi_arqos   = '0;
    assign m_axi_arvalid = 1'b0;

    assign m_axi_rready  = 1'b1;

endmodule
