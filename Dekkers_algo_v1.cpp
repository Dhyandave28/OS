/*use a common or shared thread number between processes 
and stop the other process from entering its critical section 
if the shared thread indicates the former one already running */

volatile int turn=1;
volatile bool keep_running=true;

void Thread1(){
    while(keep_running){
        while(turn!=1){
        }

        cout<<"Thread 1 in critical condition";

        turn=2;
        if(){
            keep_running=false;
        }
    }
}

void Thread2(){
    while(thread2_running){
        while(turn!=2){
        }

        cout<<"Thread 2 in critical condition\n";

        turn=1;
        if(){
            keep_running=false;
        }
    }
}

