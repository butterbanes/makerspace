# Makefile for PF-3 User Types and Permissions Integration Tests
CXX=clang++
CXXFLAGS=-Wall -Wextra -g -std=c++17
SRCS=main.cpp user_types_permissions_integration_tests.cpp \
	../../../src/model/lib/admin.cpp \
	../../../src/model/lib/authSession.cpp \
	../../../src/model/lib/database.cpp \
	../../../src/model/lib/user.cpp \
	../../../src/model/lib/certification.cpp
OBJS=${SRCS:.cpp=.o}
GTEST_DIR = C:/Users/danie/vcpkg/installed/x64-windows
WT_DIR = ../../../src/libs/witty
CXXFLAGS+= -I${GTEST_DIR}/include -I${WT_DIR}/include -I../../../src/model/include
LDFLAGS=-L${GTEST_DIR}/lib -lgtest -L${WT_DIR}/lib -lwt -lwtdbo -lwtdbosqlite3 -lwthttp -lws2_32 -lwinmm

.PHONY: all clean

all: integration_test.exe

integration_test.exe: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

run: integration_test.exe
	@echo "Running PF-3 User Types and Permissions Integration Tests..."
	@SET PATH=${WT_DIR}/bin;C:/Users/danie/vcpkg/installed/x64-windows/bin;%PATH% && .\\integration_test.exe

clean:
	@if exist integration_test.exe del integration_test.exe
	@if exist *.o del *.o

