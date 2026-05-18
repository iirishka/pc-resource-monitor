SHELL := /bin/bash

BACKEND_PORT := 8080
WEB_PORT := 5173

BUILD_DIR := build
WEB_DIR := web
STATIC_DIR := res/web

APP := ./$(BUILD_DIR)/pc_monitor

.PHONY: configure build npm-install web-build dev prod clean clean-repo

configure:
	cmake -S . -B $(BUILD_DIR)

build: configure
	cmake --build $(BUILD_DIR)

npm-install:
	cd $(WEB_DIR) && npm install

web-build: npm-install
	rm -rf $(STATIC_DIR)
	cd $(WEB_DIR) && npm run build
	test -f $(STATIC_DIR)/index.html

dev: build npm-install
	mkdir -p $(STATIC_DIR)
	@echo "Backend:  http://localhost:$(BACKEND_PORT)"
	@echo "Frontend: http://localhost:$(WEB_PORT)"
	@$(APP) $(BACKEND_PORT) ./$(STATIC_DIR) & \
	BACKEND_PID=$$!; \
	trap "kill $$BACKEND_PID 2>/dev/null || true" EXIT INT TERM; \
	cd $(WEB_DIR) && npm run dev -- --host 0.0.0.0

prod: build web-build
	@echo "Application: http://localhost:$(BACKEND_PORT)"
	$(APP) $(BACKEND_PORT) ./$(STATIC_DIR)

clean:
	rm -rf $(BUILD_DIR)
	rm -rf $(WEB_DIR)/node_modules
	rm -rf $(STATIC_DIR)
	rm -rf $(WEB_DIR)/dist
