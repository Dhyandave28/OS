boolean lock;
Individual key;

void swap(boolean &a, boolean &b){
    boolean temp=a;
    a=b;
    b=temp;
}

while(1){
    key=true;
    while(key){
        swap(lock,key);
    }
    //critical condition
    lock=false;
    //remainder section
}