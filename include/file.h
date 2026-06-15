#ifndef FILE_H
#define FILE_H

#include <stdbool.h>

#include "task.h"

bool save_tasks(const TaskList *list, const char *path);
bool load_tasks(TaskList *list, const char *path);

#endif
