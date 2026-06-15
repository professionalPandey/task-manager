#ifndef TASK_H
#define TASK_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <time.h>

#define TASK_TITLE_MAX 100
#define TASK_DESC_MAX 256

typedef enum {
    TASK_PRIORITY_LOW = 1,
    TASK_PRIORITY_MEDIUM,
    TASK_PRIORITY_HIGH
} TaskPriority;

typedef enum {
    TASK_STATUS_TODO = 0,
    TASK_STATUS_DONE = 1
} TaskStatus;

typedef struct Task {
    uint32_t id;
    char title[TASK_TITLE_MAX];
    char description[TASK_DESC_MAX];
    TaskPriority priority;
    TaskStatus status;
    time_t created_at;
    time_t updated_at;
    struct Task *next;
} Task;

typedef struct {
    Task *head;
    Task *tail;
    size_t count;
    uint32_t next_id;
} TaskList;

TaskList *task_list_create(void);
void task_list_destroy(TaskList *list);

Task *task_create(uint32_t id, const char *title, const char *description, TaskPriority priority);
bool task_list_add(TaskList *list, Task *task);
Task *task_list_find(const TaskList *list, uint32_t id);
bool task_list_remove(TaskList *list, uint32_t id);
void task_list_display(const TaskList *list);
void task_display(const Task *task);
void task_list_search(const TaskList *list, const char *query);
void task_list_mark_complete(TaskList *list, uint32_t id, bool completed);
void task_list_update(TaskList *list, uint32_t id, const char *title, const char *description, TaskPriority priority);

void task_list_sort(TaskList *list, int (*compare)(const Task *, const Task *));
size_t task_list_count(const TaskList *list);
size_t task_list_count_completed(const TaskList *list);
size_t task_list_count_priority(const TaskList *list, TaskPriority priority);

int compare_tasks_by_id(const Task *a, const Task *b);
int compare_tasks_by_priority(const Task *a, const Task *b);
int compare_tasks_by_title(const Task *a, const Task *b);
const char *priority_to_string(TaskPriority priority);
const char *status_to_string(TaskStatus status);

#endif
