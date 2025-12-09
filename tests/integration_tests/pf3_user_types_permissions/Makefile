# Makefile for PF-3 User Types and Permissions Integration Tests
CXX=clang++
CXXFLAGS=-Wall -Wextra -g -std=c++17
PROG=integration_test
SRCS=main.cpp user_types_permissions_integration_tests.cpp \
	../../../src/model/lib/admin.cpp \
	../../../src/model/lib/authSession.cpp \
	../../../src/model/lib/database.cpp \
	../../../src/model/lib/user.cpp \
	../../../src/model/lib/certification.cpp
OBJS=main.o user_types_permissions_integration_tests.o admin.o authSession.o database.o user.o certification.o
GTEST_DIR=/usr/local
WT_DIR = ../../../src/libs/witty
CXXFLAGS+= -I${GTEST_DIR}/include -I${WT_DIR}/include -I../../../src/model/include
LDFLAGS=-L${GTEST_DIR}/lib -lgtest -L${WT_DIR}/lib -lwt -lwtdbo -lwtdbosqlite3 -lwthttp  

# -------------------------------
# BSD-MAKE COMPATIBLE BUILD RULES
# -------------------------------

.SUFFIXES: .cpp .o

VPATH = ../../../src/model/lib

.cpp.o:
	$(CXX) $(CXXFLAGS) -Oz -Os -c $< -o $@

.PHONY: all clean

all: integration_test

integration_test: ${OBJS}
	${CXX} $(CXXFLAGS) -Oz -Os -o $@ ${OBJS} ${LDFLAGS}

run: integration_test
	echo "Running NFR-02 Data Inaccessibility Integration Tests..."
	PATH=${WT_DIR}/bin:$$PATH ./integration_test

clean:
	@rm -f *.o
	@rm -f ${PROG}

