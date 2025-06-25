#pragma once

#include<iostream>
#include<unistd.h>
#include<cstring>
#include<cassert>
#include<functional>
#include<pthread.h>
#include<string>
//lesson_31
class Thread;

//上下文,当成一个大号的结构体
class Context
{
public:
    Thread* this_;
    void* args_;
public:
    Context():this_(nullptr), args_(nullptr)
    {

    }
    ~Context()
    {}

};

class Thread
{

public:
    typedef std::function<void*(void*)> func_t;
    const int num = 1024;
public:
    Thread(func_t func, void* args = nullptr, int number = 0): func_(func), args_(args)
    {
        char buffer[num];
        snprintf(buffer, sizeof buffer, "thread-%d", number);
        name_ = buffer;

        Context *ctx = new Context();
        ctx->args_ = args_;
        ctx->this_ = this;

        int n = pthread_create(&tid_, nullptr, start_routine, ctx);
        assert(n == 0);
        (void)n;
    }

    static void* start_routine(void* args)
    {
        // 解决静态成员函数访问非静态成员的问题
        // start_routine 必须是静态函数
        // （因为 pthread_create 需要普通函数指针）
        // 静态函数不能直接访问类的非静态成员
        // 通过 Context 对象传递 this 指针，
        // 让静态函数能间接访问对象成员
        Context* ctx = static_cast<Context*>(args);
        void* ret = ctx->this_->run(ctx->args_);
        delete ctx;
        return ret;
    }

    void join()
    {
        int n = pthread_join(tid_, nullptr);
        assert(n == 0);
        (void)n;
    }

    void* run(void* args)
    {
        return func_(args);
    }

    ~Thread()
    {
        //do nothing
    }

private:
    std::string name_;
    func_t func_;
    void* args_;

    pthread_t tid_;
};
