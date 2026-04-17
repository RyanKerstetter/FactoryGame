

SRC_DIR   := src
BUILD_DIR := build
CXX      := g++
CXXFLAGS := -Wall -Wextra -std=c++20 -MMD -MP -I$(SRC_DIR)

CLIENT_LIBS := -lraylib
SERVER_LIBS := -lraylib

SHARED_SRCS := $(shell find $(SRC_DIR) -name "*.cpp" ! -path "*/server/*" ! -path "*/client/*")
SHARED_OBJS := $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SHARED_SRCS))

SERVER_SRCS := $(shell find $(SRC_DIR)/server -name "*.cpp")
SERVER_OBJS := $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SERVER_SRCS))

CLIENT_SRCS := $(shell find $(SRC_DIR)/client -name "*.cpp")
CLIENT_OBJS := $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(CLIENT_SRCS))

DEPS := $(SHARED_OBJS:.o=.d) $(SERVER_OBJS:.o=.d) $(CLIENT_OBJS:.o=.d)

.PHONY: all server client clean

all: server client

server: $(SERVER_OBJS) $(SHARED_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o server $(SERVER_LIBS)

client: $(CLIENT_OBJS) $(SHARED_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o client $(CLIENT_LIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -g -c $< -o $@

-include $(DEPS)

clean:
	rm -rf $(BUILD_DIR)