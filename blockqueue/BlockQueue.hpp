#pragma once
#include<iostream>
#include<queue>
#include<pthread.h>
using namespace std;
const int maxcapacity = 5;

template<class T>
class BlockQueue
{
public:
    BlockQueue(const int& capacity = maxcapacity):_capacity(capacity)
    {
        pthread_mutex_init(&_mutex, nullptr);
        pthread_cond_init(&_ccond, nullptr);
        pthread_cond_init(&_pcond, nullptr);

    }

    ~BlockQueue()
    {
        pthread_mutex_destroy(&_mutex);
        pthread_cond_destroy(&_ccond);
        pthread_cond_destroy(&_pcond);

    }

    void push(const T& in)
    {
        pthread_mutex_lock(&_mutex);

        while(_is_full())
        {
            pthread_cond_wait(&_pcond,&_mutex);
        }
        _q.push(in);

        pthread_cond_signal(&_ccond);

        pthread_mutex_unlock(&_mutex);

    }

    void pop(T* out)
    {
        pthread_mutex_lock(&_mutex);

        while(_is_empty())
        {
            pthread_cond_wait(&_ccond,&_mutex);
        }
        *out= _q.front();
        _q.pop();

        pthread_cond_signal(&_pcond);

        pthread_mutex_unlock(&_mutex);
    }

private:
    bool _is_empty()
    {
        return _q.empty();
    }

    bool _is_full()
    {
        return _q.size() == _capacity;
    }

private:
    pthread_cond_t _pcond; // 生产者对应的条件变量
    pthread_cond_t _ccond; // 消费者对应的条件变量

    pthread_mutex_t _mutex;
    queue<T> _q;
    int _capacity;
};