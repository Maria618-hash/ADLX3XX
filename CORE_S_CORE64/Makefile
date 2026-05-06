TOP              ?= s_delta_flatten_wrapper
BUILD_DIR        ?= build
SIM_SRC          ?= sim/s_delta_renode.cpp
WRAPPER_SRC      ?= rtl/s_delta_flatten_wrapper.sv
VERILATOR        ?= verilator

# Point this to Renode sources if not exported.
RENODE_DIR       ?= $(HOME)/renode
RENODE_INT_LIB   ?= $(RENODE_DIR)/src/Plugins/CoSimulationPlugin/IntegrationLibrary

CXXFLAGS         ?= -O2 -std=c++17
VL_FLAGS         ?= -Wall -Wno-fatal --trace

.PHONY: all clean run

all: $(BUILD_DIR)/V$(TOP)

$(BUILD_DIR)/V$(TOP): $(SIM_SRC) $(WRAPPER_SRC)
	@mkdir -p $(BUILD_DIR)
	$(VERILATOR) \
		--cc $(WRAPPER_SRC) \
		--exe $(SIM_SRC) \
		--top-module $(TOP) \
		--Mdir $(BUILD_DIR) \
		-CFLAGS "-I$(RENODE_INT_LIB) $(CXXFLAGS)" \
		-LDFLAGS "-pthread" \
		$(VL_FLAGS)
	$(MAKE) -C $(BUILD_DIR) -f V$(TOP).mk V$(TOP)

run: $(BUILD_DIR)/V$(TOP)
	@echo "Usage:"
	@echo "  $(BUILD_DIR)/V$(TOP) <receiverPort> <senderPort> [address]"

clean:
	rm -rf $(BUILD_DIR)
