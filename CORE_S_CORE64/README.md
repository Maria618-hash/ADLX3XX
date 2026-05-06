# CORE_S_CORE64 (Path A) scaffold

This folder contains a practical Stage 0-2 baseline for running `s_delta`
(`s_core64` inside) under Renode using Verilator co-simulation.

## What this includes now

- `rtl/s_delta_flatten_wrapper.sv`
  - Flat AXI wrapper template with `m_axi_*` signals.
  - Replace tie-offs with your real `s_delta` instance wiring.
- `sim/s_delta_renode.cpp`
  - Verilator + Renode bridge using `AxiSlave`.
  - Connects core AXI master traffic into Renode `sysbus`.
- `renode/strive_delta_renode.repl`
  - Minimal Renode platform map (ROM/SRAM/CLINT/PLIC/UART + silence ranges for
    unmodeled peripherals).
- `renode/strive_delta_renode.resc`
  - Runtime script to spawn the verilated binary and load firmware.
  - Uses relative paths rooted in `CORE_S_CORE64/renode`.
- `Makefile`
  - Verilates and builds a socket-mode executable.
- `.gitignore`
  - Keeps local build artifacts (`build/`, traces) out of git.

## Stage 2 checklist

1. Map real `s_delta` ports in `rtl/s_delta_flatten_wrapper.sv`.
2. Confirm AXI widths:
   - Current bridge is configured as 32-bit (`AxiSlave(32, 32)`).
   - If your core uses wider beats, adapt wrapper packing or update bridge logic.
3. Build:
   - `make -C CORE_S_CORE64 RENODE_DIR=/path/to/renode`
4. Run in Renode:
   - `renode CORE_S_CORE64/renode/strive_delta_renode.resc`
   - override firmware if needed:
     `renode 'include @CORE_S_CORE64/renode/strive_delta_renode.resc; $firmware?=@/abs/path/fw.bin'`
5. Verify instruction fetch/data traffic appears on `sysbus`.

## Notes

- This is intentionally Path A: CPU core + caches/FPU/branch frontend stay in RTL;
  memory/peripherals stay in Renode models.
- Stage 3 should replace the temporary CPU endpoint with your
  `CoSimulatedRiscV64` implementation for proper 64-bit register/GDB flow.
