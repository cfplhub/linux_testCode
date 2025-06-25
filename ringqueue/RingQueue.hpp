#pragma once

#include<iostream>
#include<vector>
#include<semaphore.h>
#include<pthread.h>
#include<cassert>

static const int gcap = 5;

template<class T>
class RingQueue
{
private:
    void P(sem_t &sem)
    {
        int n = sem_wait(&sem);
        assert(n == 0);
        (void)n;
    }
    void V(sem_t &sem)
    {
        int n = sem_post(&sem);
        assert(n == 0);
        (void)n;
    }

public:
    RingQueue(const int &cap = gcap):_cap(cap),_queue(cap)
    {
        int n = sem_init(&_spaceSem,0,_cap);
        assert(n == 0);
        n = sem_init(&_dataSem,0,0);
        (void)n;

        _productorStep = _consumerStep = 0;

        pthread_mutex_init(&_pmutex, nullptr);
        pthread_mutex_init(&_cmutex, nullptr);
    }
// 生产者
    void Push(const T& in)
    {
        P(_spaceSem);
        pthread_mutex_lock(&_pmutex);

        _queue[_productorStep++] = in;
        _productorStep %= _cap;

        pthread_mutex_unlock(&_pmutex);

        V(_dataSem);
    }

    // 消费者
    void Pop(T* out)
    {
        P(_dataSem);
        pthread_mutex_lock(&_cmutex);

        *out = _queue[_consumerStep++];
        _consumerStep %= _cap;

        pthread_mutex_unlock(&_cmutex);

        V(_spaceSem);
    }


    ~RingQueue()
    {
        sem_destroy(&_spaceSem);
        sem_destroy(&_dataSem);

        pthread_mutex_destroy(&_pmutex);
        pthread_mutex_destroy(&_cmutex);
    }



private:
    std::vector<T> _queue;
    int _cap;
    sem_t _spaceSem;    // 生产者 想生产，看中的是什么资源呢? 空间资源
    sem_t _dataSem;     // 消费者 想消费，看中的是什么资源呢? 数据资源

    int _productorStep;
    int _consumerStep;
    pthread_mutex_t _pmutex;
    pthread_mutex_t _cmutex;

};