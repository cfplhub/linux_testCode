#include<iostream>
#include<pthread.h>
#include<string.h>
#include<unistd.h>

int tickets = 1000;
pthread_mutex_t mutex =  PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;


void* start_rountine(void* args)
{   
    std::string name = static_cast<const char*>(args);

    while(true)
    {
        pthread_mutex_lock(&mutex);

        pthread_cond_wait(&cond, &mutex);
        std::cout << name << "正在抢票~  " << tickets-- << std::endl;
    
        pthread_mutex_unlock(&mutex);
    }

}

int main()
{
    pthread_t t[5];
    for(int i = 0; i < 5; i++)
    {
        char* name = new char[64];
        snprintf(name, 64, "pthread->%d",i + 1);
        pthread_create(t + i,nullptr,start_rountine,(void*)name);
    } 
    // pthread_create(&t1,nullptr,start_rountine,(void*)"pthread 1");
    // pthread_create(&t2,nullptr,start_rountine,(void*)"pthread 2");

    while(true)
    {
        sleep(1);
        pthread_cond_broadcast(&cond);
        std::cout << "main pthread wakeup one pthead ~ " << std::endl;

    }

    for(int i = 0 ; i < 5 ; i++)
    {
        pthread_join(t[i],nullptr);

    }
    // pthread_join(t1,nullptr);
    // pthread_join(t2,nullptr);



    return 0;
}