#include"comm.hpp"

int main()
{
    //建立命名管道
    //creatFifo(FIFOPATH);

    //先获取key，用于唯一标识共享内存
    key_t k = getKey();
    printf("key: 0x%x\n",k);
    //用户创建共享内存
    int shmid = getShm(k);
    printf("shmid: %d\n", shmid);
    //进程与共享内存关联
    char* start = (char*)attachShm(shmid);
    printf("attach success, address start: %p\n", start);

    //进程通信
    const char* meassage = "hello server, 我是另一个进程，正在和你通信";
    pid_t id = getpid();

    //向命名管道写入数据r
   // int wfd = open(FIFOPATH, O_WRONLY, 0666);
    int cnt = 1;
    while(true)
    {
        //sleep(5);
        //char sig = 'r';
        //ssize_t s = write(wfd,&sig, sizeof(sig));
        //assert(s == sizeof(char));
        //(void)s;
        snprintf(start, MAX_SIZE,"%s[pid:%d] [消息编号：%d]",meassage, id, cnt++);
        
    }

    detachShm(start);
    //close(wfd);



    return 0;
}