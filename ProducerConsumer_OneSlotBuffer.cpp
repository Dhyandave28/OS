#include<iostream>
#include<mutex>
#include<thread>
#include<chrono>
#include<condition_variable>
using namespace std;


class coffeemachine{
    // if false cup empty, if true cup full
    bool iscoffeeready=false;
    mutex mtx;
    condition_variable cv;

public:
  void makecoffee(){
    unique_lock<mutex>lock(mtx);

    // if coffee already ready, producer wait before buffer is full
    while(iscoffeeready){
        cv.wait(lock);
    }

    // coffee prep
    cout<<"Brewing coffee..."<<endl;
    lock.unlock();
    this_thread::sleep_for(chrono::milliseconds(1000));
    lock.lock();

    // buffer full means coffee ready
    iscoffeeready=true;
    cout<<"Coffee ready!"<<endl;

    // notify consumer thread
    cv.notify_one();
  }

  void drinkcoffee(){
    unique_lock<mutex> lock(mtx);

    // if no coffee available consumer wait
    while(!iscoffeeready){
        cv.wait(lock);
    }

    // simulate coffee drinking
    cout<<"Drinking coffee..."<<endl;
    lock.unlock();
    this_thread::sleep_for(chrono::milliseconds(1000));
    lock.lock();

    // set emtpy buffer means coffee consumed
    iscoffeeready=false;
    cout<<"Cup empty - brew next!"<<endl;

    // notify producer thread to brew again
    cv.notify_one();
  }

};

int main(){
    coffeemachine machine;

    // thread that make coffee - producer
    thread producer([&](){
        while(true){
            machine.makecoffee();
         }
    });

    // thread that drinks coffee - consumer
thread consumer([&](){
    while(true){
        machine.drinkcoffee();
    }
});

// start both thread
producer.join();
consumer.join();

return 0;

}