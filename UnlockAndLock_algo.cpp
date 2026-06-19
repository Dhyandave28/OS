boolean lock;
Individual key;
Individual waiting[i];

while(1){
    waiting[i]=true;
    key=true;
    while(waiting[i]&&key){
        key=TestandSet(lock);
    }
    waiting[i]=false;
    //critical section
    j=(i+1)%n;
    while(j!=i && !waiting[j]){
        j=(j+1)%n;
    }
    if(j==i){
        lock=false;
    }
    else{
        waiting[j]=false;
    }
    //reaminder section
}