#include "file.h"
#include "task.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void show_menu(void)
{
    puts("TASK MANAGER");
    puts("1) Add task");
    puts("2) View tasks");
    puts("3) Update task");
    puts("4) Delete task");
    puts("5) Search tasks");
    puts("6) Toggle completed");
    puts("7) Sort tasks");
    puts("8) Statistics");
    puts("9) Save tasks");
    puts("0) Exit");
}

static void add_task_flow(TaskList *list)
{
    char title[TASK_TITLE_MAX];
    char description[TASK_DESC_MAX];

    if (!prompt_string(title, sizeof(title), "Enter title: ") || title[0] == '\0') {
        puts("Title is required.");
        return;
    }

    if (!prompt_string(description, sizeof(description), "Enter description: ")) {
        description[0] = '\0';
    }

    TaskPriority priority = prompt_priority();

    Task *task = task_create(list->next_id, title, description, priority);
    if (task == NULL) {
        puts("Failed to allocate task.");
        return;
    }

    task_list_add(list, task);
    puts("Task added.");
}

static void update_task_flow(TaskList *list)
{
    uint32_t id;
    if (!prompt_uint32(&id, "Enter task ID to update: ")) {
        puts("Invalid ID.");
        return;
    }

    Task *task = task_list_find(list, id);
    if (task == NULL) {
        puts("Task not found.");
        return;
    }

    char title[TASK_TITLE_MAX];
    char description[TASK_DESC_MAX];

    printf("Current title: %s\n", task->title);
    if (!prompt_string(title, sizeof(title), "Enter new title (leave blank to keep): ")) {
        title[0] = '\0';
    }

    printf("Current description: %s\n", task->description);
    if (!prompt_string(description, sizeof(description), "Enter new description (leave blank to keep): ")) {
        description[0] = '\0';
    }

    puts("Choose new priority:");
    TaskPriority priority = prompt_priority();

    task_list_update(list, id, title, description, priority);
    puts("Task updated.");
}

static void delete_task_flow(TaskList *list)
{
    uint32_t id;
    if (!prompt_uint32(&id, "Enter task ID to delete: ")) {
        puts("Invalid ID.");
        return;
    }

    if (task_list_remove(list, id)) {
        puts("Task deleted.");
    } else {
        puts("Task not found.");
    }
}

static void search_task_flow(const TaskList *list)
{
    char query[TASK_TITLE_MAX];
    if (!prompt_string(query, sizeof(query), "Enter search query: ") || query[0] == '\0') {
        puts("Search query cannot be empty.");
        return;
    }

    task_list_search(list, query);
}

static void toggle_task_completion(TaskList *list)
{
    uint32_t id;
    if (!prompt_uint32(&id, "Enter task ID to toggle completed: ")) {
        puts("Invalid ID.");
        return;
    }

    Task *task = task_list_find(list, id);
    if (task == NULL) {
        puts("Task not found.");
        return;
    }

    task_list_mark_complete(list, id, task->status != TASK_STATUS_DONE);
    printf("Task %s.\n", task->status == TASK_STATUS_DONE ? "completed" : "marked pending");
}

static void sort_task_flow(TaskList *list)
{
    puts("Sort by:");
    puts("1) ID");
    puts("2) Priority");
    puts("3) Title");
    char buffer[16];
    if (!prompt_string(buffer, sizeof(buffer), "Choice: ")) {
        puts("Invalid selection.");
        return;
    }

    switch (buffer[0]) {
        case '1':
            task_list_sort(list, compare_tasks_by_id);
            puts("Sorted by ID.");
            break;
        case '2':
            task_list_sort(list, compare_tasks_by_priority);
            puts("Sorted by priority.");
            break;
        case '3':
            task_list_sort(list, compare_tasks_by_title);
            puts("Sorted by title.");
            break;
        default:
            puts("Invalid selection.");
            break;
    }
}

int main(void)
{
    const char *path = "data/tasks.dat";
    TaskList *tasks = task_list_create();
    if (tasks == NULL) {
        fprintf(stderr, "Unable to create task list.\n");
        return EXIT_FAILURE;
    }

    if (!load_tasks(tasks, path)) {
        fprintf(stderr, "Warning: failed to load tasks from '%s'. Starting empty.\n", path);
    }

    while (true) {
        show_menu();
        char selection[8];
        if (!prompt_string(selection, sizeof(selection), "Select option: ")) {
            continue;
        }

        switch (selection[0]) {
            case '1':
                add_task_flow(tasks);
                break;
            case '2':
                clear_screen();
                task_list_display(tasks);
                break;
            case '3':
                update_task_flow(tasks);
                break;
            case '4':
                delete_task_flow(tasks);
                break;
            case '5':
                search_task_flow(tasks);
                break;
            case '6':
                toggle_task_completion(tasks);
                break;
            case '7':
                sort_task_flow(tasks);
                break;
            case '8':
                print_task_summary(tasks);
                break;
            case '9':
                if (save_tasks(tasks, path)) {
                    puts("Tasks saved.");
                } else {
                    puts("Failed to save tasks.");
                }
                break;
            case '0':
                if (save_tasks(tasks, path)) {
                    puts("Tasks saved.");
                }
                task_list_destroy(tasks);
                return EXIT_SUCCESS;
            default:
                puts("Invalid menu option.");
                break;
        }

        pause_screen();
        clear_screen();
    }
}
