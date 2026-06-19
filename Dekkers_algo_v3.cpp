// To re-ensure mutual exclusion, it sets the flags before the entry section itself.

Main(){
    boolean thread1enter=false;
    boolean thread2enter=false;
    startThreads();
}

Thread1(){
    do{
        thread1enter=true;
        while(thread2enter==true);
        thread1enter=false;
    } while(completed==false)
}

Thread2(){
    do{
        thread2enter=true;
        while(thread1enter==true);
        thread2enter=false;
    } while(completed==false)
}