#include <iostream>
#include <thread>
#include <mutex>
//Benjamin Lutter CSC450 Mod 7 Portfolio Milestone

std::mutex mutx; //Global mutex to protect int ctr global variable
int ctr = 0;

void increaseCount() { //Increase count method
	for (int i = 1; i <=20; i++) {
		mutx.lock(); //Lock the global mutex to prevent race condition
		ctr = ctr + 1; //Set ctr to index
		std::cout << "Thread 1 has counted up to: " << ctr << std::endl; //Print current count up
		mutx.unlock(); //Unlock the global mutex
	}
}

void decreaseCount() { //Decrease count method
	for(int i = ctr; i > 0; i--) {
		mutx.lock(); //Lock the global mutex
		ctr = ctr - 1; //Set ctr to index (decreasing)
		std::cout << "Thread 2 has counted down to: " << ctr << std::endl; //Print current count down
		mutx.unlock();
	}
}
int main() {
	std::thread thread1(increaseCount); //execute increaseCount method in thread 1
	thread1.join();
	std::thread thread2(decreaseCount); //execute decreaseCount method in thread 2
	thread2.join();



	return 0;
}
