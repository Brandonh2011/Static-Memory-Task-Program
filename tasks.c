#include <stdio.h>
#include <stdbool.h>
#include <string.h>

typedef struct
{
	char task[64];
	bool is_used;
} TaskBlock;

#define POOL_SIZE 10

static TaskBlock task_pool[POOL_SIZE];

TaskBlock* allocate_block()
{
	for (int i=0; i<POOL_SIZE; i++)
	{
		if (!task_pool[i].is_used)
		{
			task_pool[i].is_used = true;
			return &task_pool[i];
		}
	}
	return NULL;
}

void deallocate_block(int idx)
{
	if (task_pool[idx].is_used)
	{
		task_pool[idx].is_used = false;
		task_pool[idx].task[0] = 0;
		return;
	}
	printf("Task %d is already free.\n", idx+1);
}

void create_task(char task[64])
{
	TaskBlock* newTask = allocate_block();
	if (!newTask)
	{
		printf("ERROR: Task list is full.\n");
		return;
	}
	strncpy(newTask->task, task, 64);
}

void remove_task(int idx)
{
	deallocate_block(idx);
}

void clear_tasks()
{
	for (int i=0; i<POOL_SIZE; i++)
	{
		deallocate_block(i);
	}
}
void print_tasks()
{
	printf("\n-----TASKS-----\n");
	for (int i=0; i<POOL_SIZE; i++)
	{
		if (!task_pool[i].is_used) printf("Task %d) EMPTY\n", i+1);
		else
		{
			printf("Task %d) %s\n", i+1, task_pool[i].task);
		}
	}
	printf("\n");
}

void menu()
{
	printf("1) Print task list\n");
	printf("2) Add a task\n");
	printf("3) Remove a task\n");
	printf("4) Clear all tasks\n");
	printf("5) Quit\n");
}

int main(void)
{
	int option = 0;
	while (option != 5)
	{
		menu();
		printf("Choice: ");
		scanf("%d", &option);
		getchar();
		if (option<1 || option>5)
		{
			printf("Invalid option.\n");
			continue;
		}
		char taskdata[64];
		int index;
		switch (option)
		{
			case 1:
				print_tasks();
				break;
			case 2:
				/* TODO: Fix overflow on task entries > 64 characters */
				printf("Task: ");
				fgets(taskdata, sizeof(taskdata), stdin);
				taskdata[strcspn(taskdata, "\n")] = '\0';
				create_task(taskdata);
				break;
			case 3:
				printf("Task number to remove: ");
				scanf("%d", &index);
				index--;
				remove_task(index);
				break;
			case 4:
				clear_tasks();
				break;
		}
	}
	return 0;
}
