# Makefile for Database Class unit tests.
CXX=clang++
CXXFLAGS=-Wall -Wextra -g -std=c++17
SRCS=main.cpp ../../../../src/model/lib/database.cpp database_unit_tests.cpp \
	../../../../src/model/lib/user.cpp \
	../../../../src/model/lib/certification.cpp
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
	@echo "Running database tests with Wt DLLs..."
	@SET PATH=${WT_DIR}/bin;C:/Users/danie/vcpkg/installed/x64-windows/bin;%PATH% && .\\utest.exe

database.o: ../../../src/model/lib/database.cpp ../../../src/model/include/database.h

clean:
	@if exist utest.exe del utest.exe
	@if exist *.o del *.o
	@if exist test_database.db del test_database.db
	@if exist test_database.db-wal del test_database.db-wal
	@if exist test_database.db-shm del test_database.db-shm

