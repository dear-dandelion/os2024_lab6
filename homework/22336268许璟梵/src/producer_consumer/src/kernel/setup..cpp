#include "asm_utils.h"
#include "interrupt.h"
#include "stdio.h"
#include "program.h"
#include "thread.h"
#include "sync.h"


// 屏幕IO处理器
STDIO stdio;
// 中断管理器
InterruptManager interruptManager;
// 程序管理器
ProgramManager programManager;

Semaphore semaphore;


int cheese_burger;
int product;

void producer_work()
{
    
    //设定缓冲区大小为10

    if(product < 10){
    	int delay = 0x00fffff;
    	while (delay)
        --delay;
    	product++;
    	printf("producer: I have made a product. There are %d products now.\n", product);
    }
    else{
    	printf("buffer is full!\n");
    }
   
}

void consumer_work()
{
    if(product > 0){
    	product--;
    	printf("consumer: I have used a product.\n", product);
    }
    else{
    	printf("buffer is empty!\n");
    }
    
}
void producer(void *arg)
{
    semaphore.P();
    //设定缓冲区大小为10
    int r = 10;
    while(r){
    	producer_work();
    	r--;
    }
    semaphore.V();
}

void consumer(void *arg)
{
    semaphore.P();
    int r = 10;
    while(r){
    	consumer_work();
    	r--;
    }
    semaphore.V();
}

void a_mother(void *arg)
{
    semaphore.P();
    int delay = 0;

    printf("mother: start to make cheese burger, there are %d cheese burger now\n", cheese_burger);
    // make 10 cheese_burger
    cheese_burger += 10;

    printf("mother: oh, I have to hang clothes out.\n");
    // hanging clothes out
    delay = 0x0ffffff; // 减少了一些delay时间
    while (delay)
        --delay;
    // done

    printf("mother: Oh, Jesus! There are %d cheese burgers\n", cheese_burger);
    semaphore.V();
}

void a_naughty_boy(void *arg)
{
    semaphore.P();
    printf("boy   : Look what I found!\n");
    // eat all cheese_burgers out secretly
    cheese_burger -= 10;
    // run away as fast as possible
    semaphore.V();
}

void first_thread(void *arg)
{
    // 第1个线程不可以返回
    stdio.moveCursor(0);
    for (int i = 0; i < 25 * 80; ++i)
    {
        stdio.print(' ');
    }
    stdio.moveCursor(0);

    cheese_burger = 0;
    semaphore.initialize(1);

    //programManager.executeThread(a_mother, nullptr, "second thread", 1);
    //programManager.executeThread(a_naughty_boy, nullptr, "third thread", 1);
    programManager.executeThread(producer, nullptr, "second thread", 1);
    programManager.executeThread(consumer, nullptr, "third thread", 1);

    asm_halt();
}

extern "C" void setup_kernel()
{

    // 中断管理器
    interruptManager.initialize();
    interruptManager.enableTimeInterrupt();
    interruptManager.setTimeInterrupt((void *)asm_time_interrupt_handler);

    // 输出管理器
    stdio.initialize();

    // 进程/线程管理器
    programManager.initialize();

    // 创建第一个线程
    int pid = programManager.executeThread(first_thread, nullptr, "first thread", 1);
    if (pid == -1)
    {
        printf("can not execute thread\n");
        asm_halt();
    }

    ListItem *item = programManager.readyPrograms.front();
    PCB *firstThread = ListItem2PCB(item, tagInGeneralList);
    firstThread->status = RUNNING;
    programManager.readyPrograms.pop_front();
    programManager.running = firstThread;
    asm_switch_thread(0, firstThread);

    asm_halt();
}

