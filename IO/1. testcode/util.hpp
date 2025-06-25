#pragma once
#include<iostream>
#include<unistd.h>
#include<fcntl.h>
#include<cstring>
#include<cerrno>

void setNonBlock(int fd)
{
    //获取文件描述符当前标记位(属性)
    int fl = fcntl(fd, F_GETFL);
    if(fl < 0)
    {
        std::cerr << "fcntl: " << strerror(errno) << std::endl;
        return;
    }
    //标记位加上非阻塞，然后设置到文件描述符，这个文件描述符就变成了非阻塞
    fcntl(fd, F_SETFL, fl | O_NONBLOCK);
    //fcntl(fd, F_SETFL, fl | O_RDWR); //默认阻塞式等待
}

void printLog()
{
    std::cout << "this is a log" << std::endl;
}

void download()
{
    std::cout << "this is a download" << std::endl;
}

void executeSql()
{
    std::cout << "this is a executeSql" << std::endl;
}
