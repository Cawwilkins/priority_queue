CXX = g++
CXXFLAGS = -Wall

driver: squeue.o driver.cpp
	$(CXX) $(CXXFLAGS) squeue.o driver.cpp -o driver

test: squeue.o mytest.cpp
	$(CXX) $(CXXFLAGS) squeue.o mytest.cpp -o test

squeue.o: squeue.h squeue.cpp
	$(CXX) $(CXXFLAGS) -c squeue.cpp

runt:
	./test

rund:
	./driver

valt:
	valgrind ./test

vald:
	valgrind ./driver

clean:
	rm *~
	rm *.o
