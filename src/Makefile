# src/Makefile

OUT_DIR := obj
BIN_DIR := ../bin
MODULES := ip_filter mac_filter port_filter  # Separate module names with spaces
EXTRA_CFLAGS := -I$(PWD)/include

obj-m := $(addsuffix .o, $(MODULES))

all:
	@mkdir -p $(OUT_DIR)
	@mkdir -p $(BIN_DIR)
	# Build kernel modules
	$(MAKE) -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules
	@mv *.o *.mod *.mod.c *.mod.o *.ko *.cmd modules.order Module.symvers $(OUT_DIR) 2>/dev/null || true
	# Copy .ko files to BIN_DIR
	@for mod in $(MODULES); do \
		cp $(OUT_DIR)/$$mod.ko $(BIN_DIR)/; \
	done

clean:
	@rm -f $(BIN_DIR)/*.ko
	@rm -rf $(OUT_DIR)/*

run:
	@echo "Use 'make run-ip MODULE=<module> [IP_FILE=path || IPS=\"ip1,ip2,...\"]'"
	@echo "or 'make run-mac MODULE=<module> [MAC_FILE=path || MACS=\"mac1,mac2,...\"]'"
	@echo "or 'make run-port MODULE=<module> [PORT_FILE=path || PORTS=\"port1,port2,...\"]'"

run-ip:
	@if [ -z "$(MODULE)" ]; then \
		echo "Usage: make run-ip MODULE=name [IP_FILE=path/to/ip_file.txt || IPS=\"ip1,ip2,...\"]"; \
		exit 1; \
	fi; \
	if [ -n "$(IP_FILE)" ]; then \
		IPS=$$(paste -sd, $(IP_FILE)); \
	elif [ -n "$(IPS)" ]; then \
		IPS="$(IPS)"; \
	else \
		echo "You must provide either IP_FILE=... or IPS=\"...\""; \
		exit 1; \
	fi; \
	echo "Loading module with IPs: $$IPS"; \
	sudo insmod $(BIN_DIR)/$(MODULE).ko block_ips="$$IPS"

run-mac:
	@if [ -z "$(MODULE)" ]; then \
		echo "Usage: make run-mac MODULE=name [MAC_FILE=path/to/mac_file.txt || MACS=\"mac1,mac2,...\"]"; \
		exit 1; \
	fi; \
	if [ -n "$(MAC_FILE)" ]; then \
		MACS=$$(paste -sd, $(MAC_FILE)); \
	elif [ -n "$(MACS)" ]; then \
		MACS="$(MACS)"; \
	else \
		echo "You must provide either MAC_FILE=... or MACS=\"...\""; \
		exit 1; \
	fi; \
	echo "$(MODULE)"; \
	echo "Loading module with MACs: $$MACS"; \
	sudo insmod $(BIN_DIR)/$(MODULE).ko block_macs="$$MACS"

run-port:
	@if [ -z "$(MODULE)" ]; then \
		echo "Usage: make run-port MODULE=name [PORT_FILE=path/to/port_file.txt || PORTS=\"port1,port2,...\"]"; \
		exit 1; \
	fi; \
	if [ -n "$(PORT_FILE)" ]; then \
		PORTS=$$(paste -sd, $(PORT_FILE)); \
	elif [ -n "$(PORTS)" ]; then \
		PORTS="$(PORTS)"; \
	else \
		echo "You must provide either PORT_FILE=... or PORTS=\"...\""; \
		exit 1; \
	fi; \
	echo "Loading module with PORTs: $$PORTS"; \
	sudo insmod $(BIN_DIR)/$(MODULE).ko block_ports="$$PORTS"

remove:
	@if [ -z "$(MODULE)" ]; then \
		echo "Usage: make remove MODULE=name"; \
		exit 1; \
	fi; \
	echo "Removing module $(MODULE)"; \
	sudo rmmod $(MODULE)
