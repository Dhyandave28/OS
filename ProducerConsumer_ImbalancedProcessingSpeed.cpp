#include<iostream>
#include<mutex>
#include<thread>
#include<queue>
#include<condition_variable>
using namespace std;

class submission{
    static int idcounter;
    int submissionid;
    string username;

public:
 submission(const string& username){
    this->username=username;
    this->submissionid=idcounter++;
 }

 int getsubmissionid() const{
    return submissionid;
 }

 string getusername() const{
    return username;
 }
};

int submission::idcounter=1;

class submissionqueue{
    queue<submission>queuedata;
    const int max_capacity=5;
    mutex mtx;
    condition_variable cv;

public:
 void submit(const submission& sub){
    unique_lock<mutex> lock(mtx);

    while((int)queuedata.size()==max_capacity){
        cout<<"Queue full."<<sub.getusername()<<"is waiting to submit"<<endl;
        cv.wait(lock);
    }

    queuedata.push(sub);
    cout<<sub.getusername()<<"submitted code: #"<<sub.getsubmissionid()<<endl;

    cv.notify_all();
 }

 submission consume(const string& judgename){
    unique_lock<mutex> lock(mtx);

    while(queuedata.empty()){
        cout<<judgename<<"waiting for confirmation..."<<endl;
        cv.wait(lock);
    }

    submission sub=queuedata.front();
    queuedata.pop();
 
    cout<<judgename<<"started evaluating submission #" <<sub.getsubmissionid()<<"from"<<sub.getusername()<<endl;

    cv.notify_all();
    return sub;
 }
};