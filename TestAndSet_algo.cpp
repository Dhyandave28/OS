boolean lock;

boolean TestandSet(boolean &target){
    boolean rv=target;
    target=true;
    return rv;
}

while(1){
    while(TestandSet(lock));
    //critical section
    lock=false;
    //remainder section
}