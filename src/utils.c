#include "utils.h"

#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void clear_screen(void)
{
    printf("\033[2J\033[H");
}

void pause_screen(void)
{
    char buffer[16];
    printf("Press Enter to continue...");
    fflush(stdout);
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return;
    }
}

bool prompt_string(char *buffer, size_t size, const char *prompt)
{
    if (buffer == NULL || size == 0 || prompt == NULL) {
        return false;
    }

    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        return false;
    }

    size_t length = strcspn(buffer, "\r\n");
    buffer[length] = '\0';
    return true;
}

bool prompt_uint32(uint32_t *value, const char *prompt)
{
    char buffer[64];
    if (!prompt_string(buffer, sizeof(buffer), prompt)) {
        return false;
    }

    char *end = NULL;
    unsigned long result = strtoul(buffer, &end, 10);
    if (end == buffer || *end != '\0') {
        return false;
    }

    *value = (uint32_t)result;
    return true;
}

TaskPriority prompt_priority(void)
{
    while (true) {
        printf("Select priority:\n");
        printf("  1) Low\n");
        printf("  2) Medium\n");
        printf("  3) High\n");
        printf("Choice: ");

        char buffer[16];
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return TASK_PRIORITY_LOW;
        }

        switch (buffer[0]) {
            case '1':
                return TASK_PRIORITY_LOW;
            case '2':
                return TASK_PRIORITY_MEDIUM;
            case '3':
                return TASK_PRIORITY_HIGH;
            default:
                puts("Invalid selection, please choose 1, 2, or 3.");
        }
    }
}

void format_date(char *buffer, size_t size, time_t when)
{
    if (buffer == NULL || size == 0) {
        return;
    }

    struct tm temp;
    localtime_r(&when, &temp);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", &temp);
}

void print_task_summary(const TaskList *list)
{
    if (list == NULL) {
        puts("No task list available.");
        return;
    }

    size_t total = task_list_count(list);
    size_t completed = task_list_count_completed(list);
    size_t low = task_list_count_priority(list, TASK_PRIORITY_LOW);
    size_t medium = task_list_count_priority(list, TASK_PRIORITY_MEDIUM);
    size_t high = task_list_count_priority(list, TASK_PRIORITY_HIGH);

    printf("Task Summary:\n");
    printf("  Total tasks: %zu\n", total);
    printf("  Completed: %zu\n", completed);
    printf("  Pending: %zu\n", total - completed);
    printf("  Priority high: %zu\n", high);
    printf("  Priority medium: %zu\n", medium);
    printf("  Priority low: %zu\n", low);
}
