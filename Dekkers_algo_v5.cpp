/*  use favoured thread notion to determine entry to the critical section. 
Favoured thread alternates between the thread providing mutex, 
avoid deadlock, postponement, or lockstep sync */

Main(){
    int favouredthread=1;
    boolean thread1enter=false;
    boolean thread2enter=false;

    startThreads();
}

Thread1(){
    do
    {
        thread1enter=true;
        while (thread2enter == true)
        {
            if (favouredthread == 2)
            {
                thread1enter=false;

                while (favouredthread == 2);
                thread1enter=ture;
                
            }
        }
        favouredthread=2;
        thread1enter=false;
    }while(completed==false)
}

Thread2(){
    do
    {
        thread2enter=true;
        while (thread1enter == true)
        {
            if (favouredthread == 1)
            {
                thread2enter=false;

                while(favouredthread=1);
                thread2enter=true;
            }
        }
        favouredthread=1;
        thread2enter=false;
    }while(compelted==false)
}