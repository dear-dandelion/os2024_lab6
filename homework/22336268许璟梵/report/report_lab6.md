**操作系统原理 实验六**

## 个人信息

【院系】计算机学院

【专业】计算机科学与技术

【学号】22336268

【姓名】许璟梵

## 实验题目

并发与锁机制

## 实验目的

1. 学习自旋锁以及使用自旋锁实现信号量，并在原子指令层面理解其实现过程。
2. 实现自定义的锁机制。
3. 学习使用信号量机制解决同步互斥问题。
4. 学习死锁的解决方法。

## 实验要求

1. 复现自旋锁和信号量机制。
2. 实现自定义的锁机制。
3. 掌握几种经典的同步互斥问题解决方法。
4. 撰写实验报告。

## 实验方案

（此部分需补充完整）

1. Assignment 1

   1. 复现自旋锁和信号量机制，解决消失的芝士汉堡问题。

      * 自旋锁的基本思想是定义一个共享变量 `bolt`，`bolt`会被初始化为0。在线程进入临界区之前，都需要去检查 `bolt`是否为0。如果 `bolt`为0，那么这个线程就会将 `bolt`设置为1，然后进入临界区。待线程离开临界区后，线程会将 `bolt`设置为0。如果线程在检查 `bolt`时，发现 `bolt`为1，那么这个线程就会一直在循环检查 `bolt`的值，直到 `bolt`为0，然后进入临界区。
      * 信号量机制：定义一个非负整数counter表示临界资源的个数。当线程需要申请临界资源时，线程需要执行P操作。P操作会检查counter的数量，如果counter大于0，表示临界资源有剩余，那么就将一个临界资源分配给请求的线程；如果counter等于0，表示没有临界资源剩余，那么这个线程会被阻塞，然后挂载到信号量的阻塞队列当中。当线程释放临界资源时，线程需要执行V操作。V操作会使counter的数量递增1，然后V操作会检查信号量内部的阻塞队列是否有线程，如果有，那么就将其唤醒。counter和阻塞队列是共享变量，需要实现互斥访问，我们使用SpinLock来实现信号量。
   2. 使用原子指令 `bts`和 `lock`前缀，替代 `xchg`指令实现锁机制。 `lock bts` 指令用于在多线程环境中以原子方式设置指定位的值。它的语法如下：

      ```
      lock bts [destination], bit_offset
      ```

      * `lock`: 表示使用原子锁定操作。
      * `bts`: 表示执行位测试并设置操作。
      * `[destination]`: 是要操作的内存地址，可以是寄存器指向的内存地址或内存变量的地址。
      * `bit_offset`: 是要设置的位的偏移量，可以是 0 到 31 之间的值，表示从低位到高位的偏移量。

      `lock bts` 指令执行的操作是：

      1. 首先，它检查 `[destination]` 内存地址中偏移量为 `bit_offset` 的位是否为 0。
      2. 如果这个位是 0，则将它设置为 1，并且设置进位标志（CF）为 0。
      3. 如果这个位已经是 1，则不做任何更改，并且设置进位标志（CF）为 1。
2. Assignment 2 生产者消费者问题

   1. 实现生产者消费者问题，且不采用同步互斥工具，呈现线程冲突效果。生产者消费者问题也称有限缓冲问题。是一个多线程同步问题的经典案例。该问题描述了共享固定大小缓冲区的两个线程——即所谓的“生产者”和“消费者”——在实际运行时会发生的问题。生产者的主要作用是生成一定量的数据放到缓冲区中，然后重复此过程。与此同时，消费者也在缓冲区消耗这些数据。该问题的关键就是要保证生产者不会在缓冲区满时加入数据，消费者也不会在缓冲区中空时消耗数据。
   2. 使用信号量解决上述生产者消费者问题。
3. Assignment 3 哲学家就餐问题

   1. 创建多个线程模拟哲学家就餐的场景，使用信号量实现。
   2. 演示死锁的情况并找到方法解决。

包括：硬件或虚拟机配置方法、软件工具与作用、方案的思想、相关原理、程序流程、算法和数据结构、程序关键模块，结合代码与程序中的位置位置进行解释。不得抄袭，否则按作弊处理。

## 实验过程

（此部分需补充完整）

1. Assignment 1

   1. 复现自旋锁和信号量机制，解决消失的芝士汉堡问题。首先创建两个线程 `a_mother`和 `a_naughty_boy`对共享变量 `cheese_burger`进行操作。

      ```
      int cheese_burger;

      void a_mother(void *arg)
      {
          int delay = 0;

          printf("mother: start to make cheese burger, there are %d cheese burger now\n", cheese_burger);
          // make 10 cheese_burger
          cheese_burger += 10;

          printf("mother: oh, I have to hang clothes out.\n");
          // hanging clothes out
          delay = 0xfffffff;
          while (delay)
              --delay;
          // done

          printf("mother: Oh, Jesus! There are %d cheese burgers\n", cheese_burger);
      }
      ```

      `a_mother`做了十个芝士汉堡，中途去晾衣服，然后再回来查看她的芝士汉堡

      ```
      void a_naughty_boy(void *arg)
      {
          printf("boy   : Look what I found!\n");
          // eat all cheese_burgers out secretly
          cheese_burger -= 10;
          // run away as fast as possible
      }
      ```

      淘气男孩发现汉堡并吃了十个

      ```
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

          programManager.executeThread(a_mother, nullptr, "second thread", 1);
          programManager.executeThread(a_naughty_boy, nullptr, "third thread", 1);

          asm_halt();
      }
      ```

      分别创建两个线程。运行结果如下，原因是在 `a_mother`线程delay的过程中发生了线程切换，`a_naughty_boy`线程被替换上来对 `cheese_burger`进行了操作。![1717322380118](image/report_lab6/1717322380118.png)使用自旋锁解决：在 `include/sync.h`下定义自旋锁类 `SpinLock`

      ```
      #ifndef SYNC_H
      #define SYNC_H

      #include "os_type.h"

      class SpinLock
      {
      private:
          // 共享变量
          uint32 bolt;
      public:
          SpinLock();
          void initialize();
          // 请求进入临界区
          void lock();
          // 离开临界区
          void unlock();
      };
      #endif
      ```

      在 `src/kernel/sync.cpp`中实现

      ```
      SpinLock::SpinLock()
      {
          initialize();
      }

      void SpinLock::initialize()
      {
          bolt = 0; //初始化bolt为0
      }
      void SpinLock::lock()
      {
          uint32 key = 1;

          do
          {
              asm_atomic_exchange(&key, &bolt);
          } while (key);
      }
      ```

      `lock`函数在 `bolt` 为1时会不断进行交换操作，直到 `bolt`为0才会成功加锁进入临界区。

      ```
      ; void asm_atomic_exchange(uint32 *register, uint32 *memeory);
      asm_atomic_exchange:
          push ebp
          mov ebp, esp
          pushad

          mov ebx, [ebp + 4 * 2] ; register
          mov eax, [ebx]      ; 取出register指向的变量的值
          mov ebx, [ebp + 4 * 3] ; memory
          xchg [ebx], eax      ; 原子交换指令
          mov ebx, [ebp + 4 * 2] ; memory
          mov [ebx], eax      ; 将memory指向的值赋值给register指向的变量

          popad
          pop ebp
          ret
      ```

      `bolt`和 `key`交换的指令 `asm_atomic_exchange`是一个“原子”指令

      ```
      void SpinLock::unlock()
      {
          bolt = 0;
      }
      ```

      离开临界区时，只要简单将 `bolt`置0。使用自旋锁解决芝士汉堡问题，只需初始化一个自旋锁对象，并在线程 `a_mother`和 `a_naughty_boy`进入临界区前后分别加锁解锁即可。

      ```
      void a_mother(void *arg)
      {
          aLock.lock();

          int delay = 0;

          printf("mother: start to make cheese burger, there are %d cheese burger now\n", cheese_burger);
      	 ...
          printf("mother: Oh, Jesus! There are %d cheese burgers\n", cheese_burger);

          aLock.unlock();
      }
      void a_naughty_boy(void *arg)
      {
          aLock.lock();
          printf("boy   : Look what I found!\n");
          // eat all cheese_burgers out secretly
          cheese_burger -= 10;
          // run away as fast as possible
          aLock.unlock();
      }
      void first_thread(void *arg)
      {
          // 第1个线程不可以返回
      	...
          aLock.initialize();
      	...
      }
      ```

      使用自旋锁之后，`a_naughty_boy`无法在 `a_mother`离开临界区之前进入临界区，所以母亲晾完衣服回来查看的芝士汉堡数量没有改变，母亲完成后淘气男孩才可以发现芝士汉堡。![1717324603231](image/report_lab6/1717324603231.png)使用信号量机制：在 `include/sync.h`下定义信号量 `Semaphore`

      ```
      class Semaphore
      {
      private:
          uint32 counter;
          List waiting;
          SpinLock semLock;

      public:
          Semaphore();
          void initialize(uint32 counter);
          void P();
          void V();
      };
      ```

      `Semaphore`的实现放置在 `src/kernel/sync.cpp`下

      ```
      Semaphore::Semaphore()
      {
          initialize(0);
      }

      void Semaphore::initialize(uint32 counter)
      {
          this->counter = counter;
          semLock.initialize();
          waiting.initialize();
      }
      ```

      P操作会检查counter的数量，如果counter大于0，表示临界资源有剩余，那么就将一个临界资源分配给请求的线程；如果counter等于0，表示没有临界资源剩余，那么这个线程会被阻塞，然后挂载到信号量的阻塞队列当中。

      ```
      void Semaphore::P()
      {
          PCB *cur = nullptr;

          while (true)
          {
              semLock.lock();
              if (counter > 0)
              {
                  --counter;
                  semLock.unlock();
                  return;
              }

              cur = programManager.running;
              waiting.push_back(&(cur->tagInGeneralList));
              cur->status = ProgramStatus::BLOCKED;

              semLock.unlock();
              programManager.schedule();
          }
      }
      ```

      V操作会使counter的数量递增1，然后V操作会检查信号量内部的阻塞队列是否有线程，如果有，那么就将其唤醒。

      ```
      void Semaphore::V()
      {
          semLock.lock();
          ++counter;
          if (waiting.size())
          {
              PCB *program = ListItem2PCB(waiting.front(), tagInGeneralList);
              waiting.pop_front();
              semLock.unlock();
              programManager.MESA_WakeUp(program);
          }
          else
          {
              semLock.unlock();
          }
      }
      ```

      调用 `ProgramManager::MESA_WakeUp`来唤醒线程，实现在 `src/kernel/program.cpp`下

      ```
      void ProgramManager::MESA_WakeUp(PCB *program) {
          program->status = ProgramStatus::READY;
          readyPrograms.push_front(&(program->tagInGeneralList));
      }
      ```

      同理使用信号量机制在线程临界区前后进行加锁解锁

      ```
      void a_mother(void *arg)
      {
          semaphore.P();
          int delay = 0;

      	 ...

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
      ```

      初始化资源数为1

      ```
      void first_thread(void *arg)
      {
          // 第1个线程不可以返回
      	...
          semaphore.initialize(1);
      	...
      }
      ```

      运行结果和自旋锁相同。
   2. 使用原子指令 `bts`和 `lock`前缀，替代 `xchg`指令实现锁机制。已知，`key`初始值为1，`lock`函数在 `bolt` 为1时会不断进行交换操作，直到 `bolt`为0才会成功加锁进入临界区。所以原子交换指令要做的事就是，无论 `bolt`值为多少都置1，然后若 `bolt`为1，`key`置1不变，`bolt`为0，`key`置0。

      ```
      ; void asm_atomic_exchange(uint32 *register, uint32 *memeory);
      asm_atomic_exchange:
          push ebp
          mov ebp, esp
          pushad

          ;register中存放的是key，memory中存放的是bolt
          mov ebx, [ebp + 4 * 3] ; memory
          lock bts dword [ebx], 0      ; bolt置1
          mov ebx, [ebp + 4 * 2] ; register
          lahf          ;lahf 指令将标志寄存器的低字节加载到 AH 寄存器中
          and eax, 1    ;eax寄存器的值与 1 进行按位与操作，提取 CF 位
          mov [ebx], eax     ; 将CF赋值给register指向的变量

          popad
          pop ebp
          ret
      ```

      由于 `lock bts`指令会判断内存地址偏移量对应的位是否为零，并记录在进位标志CF中，然后将该位置1，所以直接将 `bolt`用 `lock bts`置1，然后再将CF的值存入 `key`中。运行结果如下。![1717328812002](image/report_lab6/1717328812002.png)
2. Assignment 2 生产者-消费者问题

   1. 首先不使用任何同步互斥工具。假设一个生产者工作一次可以生产一件产品，每次生产要消耗一定时间，缓冲区大小设为10，缓冲区满后生产者无法再生产。

      ```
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
      ```

      一个消费者每次可以使用一个产品，无需时延，若缓冲区为空，消费者无法使用产品。

      ```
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
      ```

      生产者消费者分别工作10次。

      ```
      void producer(void *arg)
      {
          //semaphore.P();
          //设定缓冲区大小为10
          int r = 10;
          while(r){
          	producer_work();
          	r--;
          }
          //semaphore.V();
      }

      void consumer(void *arg)
      {
          //semaphore.P();
          int r = 10;
          while(r){
          	consumer_work();
          	r--;
          }
          //semaphore.V();
      }
      ```

      创建两个线程 `producer`和 `consumer`，为了让消费者能有足够的产品使用，先让生产者进行生产。

      ```
      void first_thread(void *arg)
      {
          // 第1个线程不可以返回
          stdio.moveCursor(0);
          for (int i = 0; i < 25 * 80; ++i)
          {
              stdio.print(' ');
          }

          stdio.moveCursor(0);

          semaphore.initialize(1);

          programManager.executeThread(producer, nullptr, "second thread", 1);
          programManager.executeThread(consumer, nullptr, "third thread", 1);

          asm_halt();
      }
      ```

      在没有同步互斥的情况下运行结果。因为发生了线程切换，在生产者线程还没完成生产的时候就换上了消费者线程，于是消费者发现产品不足。![1717341515608](image/report_lab6/1717341515608.png)
   2. 信号量解决方法。在 `producer`和 `consumer`线程进入临界区之前进行P操作，离开临界区后V操作。

      ```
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
      ```

      运行结果，生产者先生产完10件产品后消费者才开始使用。![1717341880958](image/report_lab6/1717341880958.png)
3. Assignment 3 哲学家就餐问题

   1. 创建多个线程使用信号量模拟多个哲学家就餐的场景。假设围着桌子有五个哲学家，每两人中间有一根筷子，一个哲学家没有吃饭时就在思考，当他先后拿到两根筷子时就开始吃饭，吃完饭后再分别放下两根筷子。其中吃饭的过程和吃饭后思考再变饥饿的过程需要消耗一定的时间。

      ```
      Semaphore chop[5];

      void philosopher0(void *arg)
      {   
          int delay = 0;
          while(true){
          printf("philosopher0 is thinking\n");
          chop[1].P();
          chop[0].P();

          printf("philosopher0 is eating,using 0 and 1\n");
          delay = 0x0ffffff;
          while(delay){
          	delay--;
          }
          chop[0].V();
          chop[1].V();
          printf("philosopher0 finishs eating,put down 0 and 1\n");
          delay = 0x0ffffff;
          while(delay){
          	delay--;
          }
          }
      }
      ```

      创建五个信号量分别表示五根筷子，当哲学家拿起筷子时，对该筷子进行P操作，表明该筷子正在使用中。当哲学家放下筷子时，对筷子V操作，表示该筷子可以使用。

      ```
      void first_thread(void *arg)
      {
          // 第1个线程不可以返回
          stdio.moveCursor(0);
          for (int i = 0; i < 25 * 80; ++i)
          {
              stdio.print(' ');
          }
          stdio.moveCursor(0);

          for(int i = 0;i < 5;i++){
          	chop[i].initialize(1);
          }

          programManager.executeThread(philosopher0, nullptr, "thread0", 1);
          programManager.executeThread(philosopher1, nullptr, "thread1", 1);
          programManager.executeThread(philosopher2, nullptr, "thread2", 1);
          programManager.executeThread(philosopher3, nullptr, "thread3", 1);
          programManager.executeThread(philosopher4, nullptr, "thread4", 1);

          asm_halt();
      }
      ```

      对5根筷子的信号量分别初始化，创建5个哲学家线程，运行结果如下。![1717346455110](image/report_lab6/1717346455110.png)
   2. 死锁解决方法。当每个哲学家都同时拿起自己右手或左手边的筷子时，由于无法拿到另一根筷子无法完成吃饭动作即无法放下手中的筷子，于是互相僵持，就会出现死锁的情况。

      ```
      void philosopher0(void *arg)
      {   
          int delay = 0;
          while(true){
          printf("philosopher0 is thinking\n");

          chop[0].P();
          printf("philosopher0 picked up 0\n");
          delay = 0xfffffff;
          while(delay){
          	delay--;
          }
          chop[1].P();
          printf("philosopher0 picked up 1\n");

          printf("philosopher0 is eating,using 0 and 1\n");
          delay = 0x00fffff;
          while(delay){
          	delay--;
          }
          chop[1].V();
          chop[0].V();
          printf("philosopher0 finished eating,put down 0 and 1\n");
          delay = 0x0ffffff;
          while(delay){
          	delay--;
          }
          }
      }
      ```

      延长哲学家分别拿起两根筷子之间的时间间隔，并且让所有哲学家分别拿起两根筷子的顺序相同，方便演示死锁的情况。以下出现死锁。![1717348406125](image/report_lab6/1717348406125.png)解决方法是将其中一个哲学家拿起筷子的顺序调换与其他哲学家不同，即不会出现以上死锁情况。
   3. ```
      void philosopher0(void *arg)
      {   
         ...
          chop[1].P();
          printf("philosopher0 picked up 1\n");
          delay = 0x0ffffff;
          while(delay){
          	delay--;
          }
          chop[0].P();
          printf("philosopher0 picked up 0\n");

          ...
          chop[0].V();
          chop[1].V();

          ...
      }

      void philosopher1(void *arg)
      {  
          ...

          chop[1].P();

          ...
          chop[2].P();
          ...

      }

      void philosopher2(void *arg)
      {
          ...
          chop[2].P();
          ...
          chop[3].P();
          ...
      }

          ...
      ```

      运行结果如下，不再出现死锁。![1717349431231](image/report_lab6/1717349431231.png)

   包括：主要工具安装使用过程及截图结果、程序过程中的操作步骤、测试数据、输入及输出说明、遇到的问题及解决情况、关键功能或操作的截图结果。不得抄袭，否则按作弊处理。

## 实验总结

（此部分需补充完整）

这次的操作系统实验作业涵盖了多个经典的并发问题，包括自旋锁和信号量机制解决芝士汉堡问题，使用原子指令 `bts` 和 `lock` 前缀替代 `xchg` 指令实现锁机制，以及生产者消费者问题和哲学家就餐问题的解决。

在 Assignment 1 中，我首先复现了自旋锁和信号量机制，并使用这两种方法解决了消失的芝士汉堡问题。自旋锁的基本思想是通过一个共享变量来控制临界区的访问，如果共享变量为 0，则表示临界区空闲，线程可以进入；如果为 1，则表示临界区被占用，线程需要等待。信号量机制则是通过一个非负整数 counter 来表示临界资源的数量，线程需要执行 P 操作来申请资源，执行 V 操作来释放资源。我还自行实现了使用原子指令 `bts` 和 `lock` 前缀来实现锁机制，相比于 `xchg` 指令，`bts` 指令能够更加高效地设置指定位的值。

在 Assignment 2 中，我使用线程模拟了生产者消费者问题，并展示了线程冲突的效果。这个问题描述了生产者生成产品并放入固定大小的缓冲区，而消费者从缓冲区中取出产品的过程。我先复现了不采用同步互斥工具时可能出现的线程冲突情况，并通过信号量解决了这个问题，确保了生产者不会在缓冲区满时继续生产数据，消费者也不会在缓冲区空时继续消费数据。

在 Assignment 3 中，我创建了多个线程模拟了哲学家就餐的场景，并使用信号量来实现对共享资源的访问控制。我演示了可能出现的死锁情况，并提出了解决死锁的方法，让哲学家不是全部以相同方向拿起筷子。

通过这次的实验作业，我对操作系统中的并发问题有了更深入的理解，学会了使用不同的同步机制来解决这些问题，也提升了自己的编程能力和问题解决能力。

每人必需写一段，文字不少于500字，可以写心得体会、问题讨论与思考、新的设想、感言总结或提出建议等等。不得抄袭，否则按作弊处理。

## 参考文献

（如有要列出，包括网上资源）

[SYSU-2021-Spring-Operating-System: 中山大学2021学年春季操作系统课程 - Gitee.com](https://gitee.com/guifeng/sysu-2021-spring-operating-system/tree/main/lab6#%E4%BF%A1%E5%8F%B7%E9%87%8F)

[汇编BTS指令_lock bts-CSDN博客](https://blog.csdn.net/superchickenchicken/article/details/105144490?ops_request_misc=&request_id=&biz_id=102&utm_term=lock%20bts&utm_medium=distribute.pc_search_result.none-task-blog-2~all~sobaiduweb~default-0-105144490.142^v100^pc_search_result_base1&spm=1018.2226.3001.4187)

[【操作系统】生产者消费者问题-CSDN博客](https://blog.csdn.net/liushall/article/details/81569609?ops_request_misc=%257B%2522request%255Fid%2522%253A%2522171732935516800182770469%2522%252C%2522scm%2522%253A%252220140713.130102334..%2522%257D&request_id=171732935516800182770469&biz_id=0&utm_medium=distribute.pc_search_result.none-task-blog-2~all~top_positive~default-1-81569609-null-null.142^v100^pc_search_result_base1&utm_term=%E7%94%9F%E4%BA%A7%E8%80%85%E6%B6%88%E8%B4%B9%E8%80%85%E9%97%AE%E9%A2%98&spm=1018.2226.3001.4187)
