# Makefile for UserDetailsModel Class unit tests.
CXX=C:/msys64/mingw64/bin/g++
CXXFLAGS=-Wall -IC:/msys64/mingw64/include
SRCS=main.cpp ../../../../src/view/userDetailsModel.cpp userDetailsModel_unit_tests.cpp \
	../../../../src/model/lib/authSession.cpp ../../../../src/model/lib/user.cpp \
	../../../../src/model/lib/database.cpp ../../../../src/model/lib/certification.cpp
OBJS=${SRCS:.cpp=.o}
LDFLAGS=-LC:/msys64/mingw64/lib -lwt -lwthttp -lwtdbosqlite3 -lwtdbo -lwttest \
	-lboost_thread-mt -lboost_filesystem-mt -lboost_program_options-mt \
	-lboost_date_time-mt -lsqlite3 -ld2d1 -ldwrite -lwindowscodecs -lshlwapi \
	-lws2_32 -lole32 -lgtest -lgtest_main

.PHONY: all clean

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS}  ${LDFLAGS}

userDetailsModel_unit_tests.o: userDetailsModel_unit_tests.h userDetailsModel_unit_tests.cpp
userDetailsModel.o: ../../../../src/view/userDetailsModel.h ../../../../src/view/userDetailsModel.cpp
user.o: ../../../../src/model/include/user.h ../../../../src/model/lib/user.cpp
authSession.o: ../../../../src/model/include/authSession.h ../../../../src/model/lib/authSession.cpp
database.o: ../../../../src/model/include/database.h ../../../../src/model/lib/database.cpp
certification.o: ../../../../src/model/include/certification.h ../../../../src/model/lib/certification.cpp

clean: 
	@rm -f utest ${OBJS} *.core
