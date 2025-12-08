# Makefile for Makerspace Class unit tests.
CXX=C:/msys64/mingw64/bin/g++
CXXFLAGS=-Wall -IC:/msys64/mingw64/include
SRCS=main.cpp ../../../../src/view/Makerspace.cpp makerspace_unit_tests.cpp \
	../../../../src/view/view/userView.cpp ../../../../src/view/view/adminView.cpp \
	../../../../src/model/lib/authSession.cpp ../../../../src/model/lib/database.cpp \
	../../../../src/model/lib/user.cpp ../../../../src/view/authWidget.cpp \
	../../../../src/view/registrationWidget.cpp ../../../../src/view/userDetailsModel.cpp \
	../../../../src/model/lib/certification.cpp
OBJS=${SRCS:.cpp=.o}
LDFLAGS=-LC:/msys64/mingw64/lib -lwt -lwthttp -lwtdbosqlite3 -lwtdbo -lwttest \
	-lboost_thread-mt -lboost_filesystem-mt -lboost_program_options-mt \
	-lboost_date_time-mt -lsqlite3 -ld2d1 -ldwrite -lwindowscodecs -lshlwapi \
	-lws2_32 -lole32 -lgtest -lgtest_main

.PHONY: all clean

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS}  ${LDFLAGS}

Makerspace.o: ../../../../src/view/Makerspace.h ../../../../src/view/Makerspace.cpp
userView.o: ../../../../src/view/view/userView.h ../../../../src/view/view/userView.cpp
adminView.o: ../../../../src/view/view/adminView.h ../../../../src/view/view/adminView.cpp
authSession.o: ../../../../src/model/include/authSession.h ../../../../src/model/lib/authSession.cpp
database.o: ../../../../src/model/include/database.h ../../../../src/model/lib/database.cpp
user.o: ../../../../src/model/include/user.h ../../../../src/model/lib/user.cpp
authWidget.o: ../../../../src/view/authWidget.h ../../../../src/view/authWidget.cpp
registrationWidget.o: ../../../../src/view/registrationWidget.h ../../../../src/view/registrationWidget.cpp
userDetailsModel.o: ../../../../src/view/userDetailsModel.h ../../../../src/view/userDetailsModel.cpp
certification.o: ../../../../src/model/include/certification.h ../../../../src/model/lib/certification.cpp
makerspace_unit_tests.o: makerspace_unit_tests.h makerspace_unit_tests.cpp

clean: 
	@rm -f utest ${OBJS} *.core makerspace.db makerspace.db-shm makerspace.db-wal
