#include "task.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void safe_copy(char *dest, size_t size, const char *src)
{
    if (size == 0) {
        return;
    }

    if (src == NULL) {
        dest[0] = '\0';
        return;
    }

    strncpy(dest, src, size - 1);
    dest[size - 1] = '\0';
}

static int (*g_task_compare)(const Task *, const Task *) = NULL;

static int compare_wrapper(const void *a, const void *b)
{
    const Task *const *first = a;
    const Task *const *second = b;

    if (g_task_compare == NULL) {
        return 0;
    }

    return g_task_compare(*first, *second);
}

static bool string_contains_case_insensitive(const char *haystack, const char *needle)
{
    if (haystack == NULL || needle == NULL || *needle == '\0') {
        return false;
    }

    for (; *haystack; ++haystack) {
        if (strncasecmp(haystack, needle, strlen(needle)) == 0) {
            return true;
        }
    }

    return false;
}

TaskList *task_list_create(void)
{
    TaskList *list = malloc(sizeof(*list));
    if (list == NULL) {
        return NULL;
    }

    list->head = NULL;
    list->tail = NULL;
    list->count = 0;
    list->next_id = 1;
    return list;
}

void task_list_destroy(TaskList *list)
{
    if (list == NULL) {
        return;
    }

    Task *current = list->head;
    while (current != NULL) {
        Task *next = current->next;
        free(current);
        current = next;
    }

    free(list);
}

Task *task_create(uint32_t id, const char *title, const char *description, TaskPriority priority)
{
    Task *task = malloc(sizeof(*task));
    if (task == NULL) {
        return NULL;
    }

    task->id = id;
    safe_copy(task->title, TASK_TITLE_MAX, title);
    safe_copy(task->description, TASK_DESC_MAX, description);
    task->priority = priority;
    task->status = TASK_STATUS_TODO;
    task->created_at = time(NULL);
    task->updated_at = task->created_at;
    task->next = NULL;
    return task;
}

bool task_list_add(TaskList *list, Task *task)
{
    if (list == NULL || task == NULL) {
        return false;
    }

    if (list->tail == NULL) {
        list->head = task;
        list->tail = task;
    } else {
        list->tail->next = task;
        list->tail = task;
    }

    task->next = NULL;
    list->count += 1;

    if (task->id >= list->next_id) {
        list->next_id = task->id + 1;
    }

    return true;
}

Task *task_list_find(const TaskList *list, uint32_t id)
{
    if (list == NULL) {
        return NULL;
    }

    Task *current = list->head;
    while (current != NULL) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }

    return NULL;
}

bool task_list_remove(TaskList *list, uint32_t id)
{
    if (list == NULL || list->head == NULL) {
        return false;
    }

    Task *previous = NULL;
    Task *current = list->head;
    while (current != NULL) {
        if (current->id == id) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }

            if (list->tail == current) {
                list->tail = previous;
            }

            free(current);
            list->count -= 1;
            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

void task_display(const Task *task)
{
    if (task == NULL) {
        return;
    }

    char created[TASK_TITLE_MAX];
    char updated[TASK_TITLE_MAX];
    struct tm created_tm;
    struct tm updated_tm;

    localtime_r(&task->created_at, &created_tm);
    localtime_r(&task->updated_at, &updated_tm);
    strftime(created, sizeof(created), "%Y-%m-%d %H:%M:%S", &created_tm);
    strftime(updated, sizeof(updated), "%Y-%m-%d %H:%M:%S", &updated_tm);

    printf("ID: %u\n", task->id);
    printf("Title: %s\n", task->title);
    printf("Description: %s\n", task->description);
    printf("Priority: %s\n", priority_to_string(task->priority));
    printf("Status: %s\n", status_to_string(task->status));
    printf("Created: %s\n", created);
    printf("Updated: %s\n", updated);
    puts("----------------------------------------");
}

void task_list_display(const TaskList *list)
{
    if (list == NULL || list->head == NULL) {
        puts("No tasks available.");
        return;
    }

    Task *current = list->head;
    while (current != NULL) {
        task_display(current);
        current = current->next;
    }
}

void task_list_search(const TaskList *list, const char *query)
{
    if (list == NULL || list->head == NULL || query == NULL || *query == '\0') {
        puts("No search query or tasks available.");
        return;
    }

    size_t matches = 0;
    Task *current = list->head;
    while (current != NULL) {
        if (string_contains_case_insensitive(current->title, query) ||
            string_contains_case_insensitive(current->description, query)) {
            task_display(current);
            matches += 1;
        }
        current = current->next;
    }

    if (matches == 0) {
        puts("No matching tasks found.");
    }
}

void task_list_mark_complete(TaskList *list, uint32_t id, bool completed)
{
    Task *task = task_list_find(list, id);
    if (task == NULL) {
        return;
    }

    task->status = completed ? TASK_STATUS_DONE : TASK_STATUS_TODO;
    task->updated_at = time(NULL);
}

void task_list_update(TaskList *list, uint32_t id, const char *title, const char *description, TaskPriority priority)
{
    Task *task = task_list_find(list, id);
    if (task == NULL) {
        return;
    }

    if (title != NULL && title[0] != '\0') {
        safe_copy(task->title, TASK_TITLE_MAX, title);
    }

    if (description != NULL && description[0] != '\0') {
        safe_copy(task->description, TASK_DESC_MAX, description);
    }

    task->priority = priority;
    task->updated_at = time(NULL);
}

void task_list_sort(TaskList *list, int (*compare)(const Task *, const Task *))
{
    if (list == NULL || list->count < 2 || compare == NULL) {
        return;
    }

    Task **items = malloc(list->count * sizeof(*items));
    if (items == NULL) {
        return;
    }

    Task *current = list->head;
    size_t index = 0;
    while (current != NULL) {
        items[index++] = current;
        current = current->next;
    }

    g_task_compare = compare;
    qsort(items, list->count, sizeof(*items), compare_wrapper);
    g_task_compare = NULL;

    list->head = items[0];
    for (size_t i = 0; i + 1 < list->count; ++i) {
        items[i]->next = items[i + 1];
    }

    list->tail = items[list->count - 1];
    list->tail->next = NULL;

    free(items);
}

size_t task_list_count(const TaskList *list)
{
    if (list == NULL) {
        return 0;
    }

    return list->count;
}

size_t task_list_count_completed(const TaskList *list)
{
    if (list == NULL) {
        return 0;
    }

    size_t count = 0;
    Task *current = list->head;
    while (current != NULL) {
        if (current->status == TASK_STATUS_DONE) {
            count += 1;
        }
        current = current->next;
    }

    return count;
}

size_t task_list_count_priority(const TaskList *list, TaskPriority priority)
{
    if (list == NULL) {
        return 0;
    }

    size_t count = 0;
    Task *current = list->head;
    while (current != NULL) {
        if (current->priority == priority) {
            count += 1;
        }
        current = current->next;
    }

    return count;
}

int compare_tasks_by_id(const Task *a, const Task *b)
{
    if (a == NULL || b == NULL) {
        return 0;
    }
    return (int)a->id - (int)b->id;
}

int compare_tasks_by_priority(const Task *a, const Task *b)
{
    if (a == NULL || b == NULL) {
        return 0;
    }
    return (int)a->priority - (int)b->priority;
}

int compare_tasks_by_title(const Task *a, const Task *b)
{
    if (a == NULL || b == NULL) {
        return 0;
    }
    return strcasecmp(a->title, b->title);
}

const char *priority_to_string(TaskPriority priority)
{
    switch (priority) {
        case TASK_PRIORITY_LOW:
            return "Low";
        case TASK_PRIORITY_MEDIUM:
            return "Medium";
        case TASK_PRIORITY_HIGH:
            return "High";
        default:
            return "Unknown";
    }
}

const char *status_to_string(TaskStatus status)
{
    switch (status) {
        case TASK_STATUS_DONE:
            return "Done";
        case TASK_STATUS_TODO:
            return "Pending";
        default:
            return "Unknown";
    }
}
