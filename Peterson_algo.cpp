//classic software-based solution for the critical section problem in OS. 

#include<iostream>
#include<thread>
#include<vector>
#include<atomic>

const int N=2;
const int LOOP=5;

std::vector<std::atomic<bool>>flag(N);
std::atomic<int>turn;


void process(int id){
    int other = 1-id;

    for(int i=0;i<LOOP;i++){
        flag[id].store(true); //process show intent to enter the critical section
        turn.store(other); //give priority to other process in case both want to enter

        while(flag[other].load()&&turn.load()==other){ //other process want to enter and its their turn, wait

        }

        std::cout<<"Process "<<id<<" is in critical section\n";//one process at a time
        flag[id].store(false);//on exit process reset its intent allowing the other to enter.
        std::cout<<"Process "<<id<<" is in remainder section\n";
    }
}

int main(){
    flag[0].store(false);
    flag[1].store(false);
    turn.store(0);

    std::thread t1(process,0);
    std::thread t2(process,1);

    t1.join();
    t2.join();

    return 0;
}