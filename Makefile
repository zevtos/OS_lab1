# Собираем по умолчанию всё
.DEFAULT_GOAL := all

CXX := g++
CXXFLAGS := -std=gnu++20 -Wall -Wextra -Wpedantic -O0
LDFLAGS :=
BIN := bin
SRC := src

.PHONY: all clean opt

PROGS := minishell load_cpu load_io load_mixed load_threads
BINS  := $(addprefix $(BIN)/,$(PROGS))

all: $(BINS)

$(BIN):
	mkdir -p $(BIN)

$(BIN)/minishell: $(SRC)/minishell.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

$(BIN)/load_cpu: $(SRC)/load_cpu.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

$(BIN)/load_io: $(SRC)/load_io.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

$(BIN)/load_mixed: $(SRC)/load_mixed.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

$(BIN)/load_threads: $(SRC)/load_threads.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS) -lpthread

opt:
	$(MAKE) CXXFLAGS='-std=gnu++20 -Wall -Wextra -Wpedantic -O3 -march=native' all

clean:
	rm -rf $(BIN)
