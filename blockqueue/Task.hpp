#pragma once
#include<functional>
#include<cstdio>
#include<iostream>

class CalTask
{
public:
   // using func_t = std::function<int(int,int)>;
   typedef std::function<int(int,int,char)> func_t ;
   CalTask(){}

   CalTask(int x, int y, char op, func_t func):_x(x), _y(y), _op(op),  _func(func)
   {

   }
   std::string operator()()
   {
        int result = _func(_x, _y, _op);
        char buffer[1024];
        snprintf(buffer, sizeof buffer, "%d %c %d = %d",_x, _op, _y, result);
        //fflush(stdout);
        return buffer;
   }

   std::string TasktoString()
   {
        
        char buffer[1024];
        snprintf(buffer, sizeof buffer, "%d %c %d = ?",_x, _op, _y);
       // fflush(stdout);
        return buffer;
   }

   ~CalTask(){}


private:
    int _x;
    int _y;
    char _op;
    func_t _func;

};

const std::string oper = "+-*/%";

int mymath(int x, int y, char op)
{
    int result = 0;
    switch (op)
    {
    case '+':
        result = x + y;
        break;
    case '-':
        result = x - y;
        break;
    case '*':
        result = x * y;
        break;
    case '/':
    {
        if (y == 0)
        {
            std::cerr << "div zero error!" << std::endl;
            result = -1;
        }
        else
            result = x / y;
    }
        break;
    case '%':
    {
        if (y == 0)
        {
            std::cerr << "mod zero error!" << std::endl;
            result = -1;
        }
        else
            result = x % y;
    }
        break;
    default:
        // do nothing
        break;
    }

    return result;
}

class SaveTask
{
    typedef std::function<void(const std::string&)> func_t;
public:
    SaveTask()
    {}
    SaveTask(const std::string &message, func_t func)
    : _message(message), _func(func)
    {}
    void operator()()
    {
        _func(_message);
    }
private:
    std::string _message;
    func_t _func;
};

void Save(const std::string &message)
{
    const std::string target = "./log.txt";
    FILE *fp = fopen(target.c_str(), "a+");
    if(!fp)
    {
        std::cerr << "fopen error" << std::endl;
        return;
    }
    fputs(message.c_str(), fp);
    fputs("\n", fp);
    fclose(fp);
}