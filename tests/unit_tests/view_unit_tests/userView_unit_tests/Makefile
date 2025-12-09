# Makefile for UserView Class unit tests.
CXX=clang++
CXXFLAGS=-Wall -Wextra -g -std=c++17
SRCS=main.cpp ../../../../src/view/view/userView.cpp userView_unit_tests.cpp \
	../../../../src/model/lib/certification.cpp ../../../../src/model/lib/user.cpp \
	../../../../src/model/lib/database.cpp
OBJS=main.o userView.o userView_unit_tests.o certification.o user.o database.o
GTEST_DIR=/usr/local
WT_DIR=../../../../src/libs/witty
CXXFLAGS+= -I${GTEST_DIR}/include -I${WT_DIR}/include \
           -I../../../../src/model/include \
           -I../../../../src/view \
           -I../../../../src/view/view	

LDFLAGS=-L${GTEST_DIR}/lib -lgtest \
        -L${WT_DIR}/lib -lwt -lwtdbo -lwtdbosqlite3 -lwttest

.PHONY: all clean

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS}  ${LDFLAGS}

user_unit_tests.o: userView_unit_tests.h userView_unit_tests.cpp
userView.o: ../../../../src/view/view/userView.h ../../../../src/view/view/userView.cpp
certification.o: ../../../../src/model/include/certification.h ../../../../src/model/lib/certification.cpp
user.o: ../../../../src/model/include/user.h ../../../../src/model/lib/user.cpp
database.o: ../../../../src/model/include/database.h ../../../../src/model/lib/database.cpp

clean: 
	@rm -f utest ${OBJS} *.core
