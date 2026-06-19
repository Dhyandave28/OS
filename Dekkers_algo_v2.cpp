/* To remove lockstep synchronization, it uses two 
flags to indicate its current status and updates them 
accordingly at the entry and exit section */

Main(){
    boolean thread1=false;
    boolean thread2=false;

    startThreads();
}

Thread1(){
    do{
        while(thread2==true);
        thread1=true;
        thread1=false;
    }while(completed==false)
}

Thread2(){
    do{
        while(thread1==true);
        thread2=true;
        thread2=false;
    }while(completed==false)
}