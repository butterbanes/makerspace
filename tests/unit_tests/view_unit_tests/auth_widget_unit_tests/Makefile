# Makefile for AuthWidget Class unit tests.
CXX=clang++
CXXFLAGS=-Wall -Wextra -g -std=c++17
SRCS=main.cpp auth_widget_unit_tests.cpp \
	../../../../src/view/authWidget.cpp \
	../../../../src/view/registrationWidget.cpp \
	../../../../src/view/userDetailsModel.cpp \
	../../../../src/view/Makerspace.cpp \
	../../../../src/view/view/adminView.cpp \
	../../../../src/view/view/userView.cpp \
	../../../../src/model/lib/authSession.cpp \
	../../../../src/model/lib/admin.cpp \
	../../../../src/model/lib/certification.cpp \
	../../../../src/model/lib/user.cpp \
	../../../../src/model/lib/database.cpp
OBJS=${SRCS:.cpp=.o}
GTEST_DIR = C:/Users/danie/vcpkg/installed/x64-windows
WT_DIR = ../../../../src/libs/witty
CXXFLAGS+= -I${GTEST_DIR}/include -I${WT_DIR}/include \
	-I../../../../src/model/include \
	-I../../../../src/view \
	-I../../../../src/view/view	
LDFLAGS=-L${GTEST_DIR}/lib -lgtest \
	-L${WT_DIR}/lib -lwt -lwtdbo -lwtdbosqlite3 -lwthttp -lwttest \
	-lws2_32 -lwinmm

.PHONY: all clean

all: utest.exe

utest.exe: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

run: utest.exe
	@echo "Running AuthWidget tests with Wt DLLs..."
	@SET PATH=${WT_DIR}/bin;C:/Users/danie/vcpkg/installed/x64-windows/bin;%PATH% && .\\utest.exe

auth_widget_unit_tests.o: auth_widget_unit_tests.h auth_widget_unit_tests.cpp

clean:
	@if exist utest.exe del utest.exe
	@if exist *.o del *.o
	@if exist ../../../../src/view/*.o del ../../../../src/view/*.o
	@if exist ../../../../src/view/view/*.o del ../../../../src/view/view/*.o
	@if exist ../../../../src/model/lib/*.o del ../../../../src/model/lib/*.o

