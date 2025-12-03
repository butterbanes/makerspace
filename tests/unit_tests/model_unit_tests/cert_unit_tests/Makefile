# Makefile for Certification Class unit tests.
CXX=clang++
CXXFLAGS=-Wall -Wextra -g -std=c++17
SRCS=main.cpp ../../../../src/model/lib/certification.cpp cert_unit_tests.cpp \
	../../../../src/model/lib/database.cpp \
	../../../../src/model/lib/user.cpp
OBJS=${SRCS:.cpp=.o}
GTEST_DIR = C:/Users/danie/vcpkg/installed/x64-windows
WT_DIR = ../../../../src/libs/witty
CXXFLAGS+= -I${GTEST_DIR}/include -I${WT_DIR}/include -I../../../../src/model/include
LDFLAGS=-L${GTEST_DIR}/lib -lgtest -L${WT_DIR}/lib -lwt -lwtdbo -lwtdbosqlite3 -lwthttp -lws2_32 -lwinmm

.PHONY: all clean

all: utest.exe

utest.exe: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

run: utest.exe
	@echo "Running tests with Wt DLLs..."
	@SET PATH=${WT_DIR}/bin;C:/Users/danie/vcpkg/installed/x64-windows/bin;%PATH% && .\\utest.exe

certification.o: ../../../src/model/lib/certification.cpp ../../../src/model/include/certification.h

clean:
	@if exist utest.exe del utest.exe
	@if exist *.o del *.o
