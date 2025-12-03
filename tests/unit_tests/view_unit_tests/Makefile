# Makefile for AdminView unit tests

CXX      = clang++
CXXFLAGS = -Wall -Wextra -g -std=c++17 \
           -I/usr/local/include \
           -I../../../src/libs/witty/include \
           -I../../../src/view/view \
           -I../../../src/model/include

LDFLAGS  = -L/usr/local/lib -lgtest -pthread \
           -L../../../src/libs/witty/lib -lwt -lwtdbo -lwtdbosqlite3 -lwttest

# Source files
SRCS_TEST   = main.cpp adminView_unit_tests.cpp
SRCS_APP    = ../../../src/view/view/adminView.cpp \
              ../../../src/model/lib/database.cpp \
              ../../../src/model/lib/user.cpp \
              ../../../src/model/lib/certification.cpp

OBJS = main.o adminView_unit_tests.o adminView.o database.o user.o certification.o

.PHONY: all clean run

all: adminview_tests

adminview_tests: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(LDFLAGS)

# Compile test sources (local)
main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

adminView_unit_tests.o: adminView_unit_tests.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile application sources (from src tree) into local .o files
adminView.o: ../../../src/view/view/adminView.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

database.o: ../../../src/model/lib/database.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

user.o: ../../../src/model/lib/user.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

certification.o: ../../../src/model/lib/certification.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o adminview_tests

run: adminview_tests
	./adminview_tests



