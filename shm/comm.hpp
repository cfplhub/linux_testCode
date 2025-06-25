#ifndef _COMM_HPP_
#define _COMM_HPP_

#include <iostream>
#include <cerrno>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <sys/ipc.h>
#include <sys/shm.h>
#include<unistd.h>
#include<fcntl.h>
#include<assert.h>
#include<cstring>

#include<sys/types.h>
#include<sys/stat.h>

#define FIFOPATH "mypipe"
#define PATHNAME "."
#define PROJ_ID  0x66
// 共享内存的大小，一般建议是4KB的整数倍
// 系统分配共享内存是以4KB为单位的！ --- 内存划分内存块的基本单位Page
#define MAX_SIZE 4096  // --- 内核给你的会向上取整， 内核给你的，和你能用的，是两码事

void creatFifo(const std::string& path)
{
    umask(0);
    int n = mkfifo(path.c_str(), 0666);
    if(n < 0)
    {
        std::cout<< "mkfifo:" << errno <<":" <<strerror(errno) <<std::endl;
        exit(-1);
    }
}

void removeFifo(const char* path)
{
   if(unlink(path) == -1)
   {
    std::cout<<"unlink:" << errno <<":" << strerror(errno) << std::endl;
    exit(-1);
   }
}

key_t getKey()
{
    key_t k = ftok(PATHNAME, PROJ_ID); //可以获取同样的一个Key！
    if(k < 0)
    {
        std::cerr<< errno << ":" << strerror(errno) << std::endl;
        exit(1);
    }
    return k;
}

int getShmHelper(key_t k, int flags)
{
    int shmid = shmget(k, MAX_SIZE, flags);
    if(shmid < 0)
    {
        std::cerr << errno <<":" << strerror(errno) << std::endl;
        exit(2);
    }
    return shmid;
}

int getShm(key_t k)
{
    return getShmHelper(k, IPC_CREAT);
}

int creatShm(key_t k)
{
    return getShmHelper(k, IPC_CREAT | IPC_EXCL | 0600);
}

void* attachShm(int shmid)
{
    void* mem = shmat(shmid, nullptr, 0);
    if((long long)mem == -1L)
    {
        std::cerr << errno <<":" << strerror(errno) << std::endl;
        exit(3);
    }
    return mem;
}

void detachShm(void* start)
{
    if(shmdt(start) == -1)
    {
        std::cerr << errno <<":" << strerror(errno) << std::endl;
    }
}
void delshm(int shmid)
{
    if(shmctl(shmid, IPC_RMID, nullptr) == -1)
    {
        std::cerr << errno <<":" << strerror(errno) << std::endl;
    }
}

#endif