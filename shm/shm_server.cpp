#include"comm.hpp"

int main()
{
    key_t k = getKey();
    printf("key: 0x%x\n",k);
    int shmid = creatShm(k);
    printf("shmid: %d\n", shmid);

    char* start = (char*)attachShm(shmid);
    printf("attach success, address start: %p\n", start);

    //int rfd = open(FIFOPATH,O_RDONLY, 0666);
    while(true)
    {
        // char sig;
        // ssize_t s = read(rfd, &sig, sizeof(sig));
        // if(s == 0)
        // {
        //     printf("red:%d\n",s);
        //     break;
        // }
        // if(sig == 'r' && s > 0)
        // {
        //     struct shmid_ds ds;
        //     shmctl(shmid, IPC_STAT, &ds);
        //     printf("client say: %s,cpid[%d], key[0x%x]\n",\
        //             start,ds.shm_cpid,ds.shm_perm.__key);
        // }
        printf("client->server #say:%s\n",start);
        struct shmid_ds ds;
        shmctl(shmid, IPC_STAT, &ds);
        printf("获取属性：size: %d, pid: %d, myself: %d, key: 0x%x\n",\
                        ds.shm_segsz,ds.shm_cpid, getpid(), ds.shm_perm.__key);
        sleep(10);
    }

    //去关联
    detachShm(start);
    sleep(5);

    //删除共享内存
    delshm(shmid);

   // close(rfd);
    //removeFifo(FIFOPATH);

    return 0;
}