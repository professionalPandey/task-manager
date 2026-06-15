#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#include "task.h"

void clear_screen(void);
void pause_screen(void);
bool prompt_string(char *buffer, size_t size, const char *prompt);
bool prompt_uint32(uint32_t *value, const char *prompt);
TaskPriority prompt_priority(void);
void format_date(char *buffer, size_t size, time_t when);
void print_task_summary(const TaskList *list);

#endif
