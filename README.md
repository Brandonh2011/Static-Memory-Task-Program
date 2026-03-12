# Task Program with static memory allocation
## Purpose
I created this simple task list application as a way to experiment with allocating static memory buffers instead of using malloc/free.

## Structure
The program utilizes a **static memory pool** to store tasks, avoiding dynamic memory allocation. Each task is represented by the TaskBlock struct:
```c
typedef struct
{
    char task[64]; // Task description (up to 63 characters)
    bool is_used; // Indicates whether this block is currently allocated
} TaskBlock

// Static pool of task blocks
static TaskBlock task_pool[POOL_SIZE];
```

### Known bugs (that i dont care enough to fix)
There is 1 known bug at the time of me writing this. However, the bug does not exist within the purpose i created this program for, and
- Tasks entered with more than 64 characters will overflow into the next stdin prompt. If the 64th character is a letter, it will allocate the next free block, if it is a number, it will be fed to the menu stdin prompt\
`i.e a task of 64 or more 'a's results in the allocating next free task block with th remainder of 'a's as the task data. Similary, a task entered where the 64th and final character entered is 4, will input 4 to the next menu prompt, which results in deallocating all task entries.`
