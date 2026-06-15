#include "file.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void escape_field(const char *source, char *destination, size_t size)
{
    size_t out_index = 0;
    for (size_t in_index = 0; source[in_index] != '\0' && out_index + 1 < size; ++in_index) {
        char ch = source[in_index];
        if (ch == '\\') {
            if (out_index + 2 < size) {
                destination[out_index++] = '\\';
                destination[out_index++] = '\\';
            }
        } else if (ch == '\t') {
            if (out_index + 2 < size) {
                destination[out_index++] = '\\';
                destination[out_index++] = 't';
            }
        } else if (ch == '\n') {
            if (out_index + 2 < size) {
                destination[out_index++] = '\\';
                destination[out_index++] = 'n';
            }
        } else {
            destination[out_index++] = ch;
        }
    }
    destination[out_index] = '\0';
}

static void unescape_field(char *text)
{
    char *writer = text;
    for (char *reader = text; *reader != '\0'; ++reader) {
        if (*reader == '\\' && *(reader + 1) != '\0') {
            switch (*(reader + 1)) {
                case 't':
                    *writer++ = '\t';
                    reader++;
                    break;
                case 'n':
                    *writer++ = '\n';
                    reader++;
                    break;
                case '\\':
                    *writer++ = '\\';
                    reader++;
                    break;
                default:
                    *writer++ = *reader;
                    break;
            }
        } else {
            *writer++ = *reader;
        }
    }
    *writer = '\0';
}

static bool parse_uint32(const char *token, uint32_t *value)
{
    if (token == NULL || *token == '\0') {
        return false;
    }

    char *end = NULL;
    unsigned long result = strtoul(token, &end, 10);
    if (end == token || *end != '\0' || result > UINT32_MAX) {
        return false;
    }

    *value = (uint32_t)result;
    return true;
}

static bool parse_time(const char *token, time_t *value)
{
    if (token == NULL || *token == '\0') {
        return false;
    }

    char *end = NULL;
    long long seconds = strtoll(token, &end, 10);
    if (end == token || *end != '\0') {
        return false;
    }

    *value = (time_t)seconds;
    return true;
}

bool save_tasks(const TaskList *list, const char *path)
{
    if (list == NULL || path == NULL) {
        return false;
    }

    char temp_path[PATH_MAX];
    if (snprintf(temp_path, sizeof(temp_path), "%s.tmp", path) >= (int)sizeof(temp_path)) {
        return false;
    }

    FILE *file = fopen(temp_path, "w");
    if (file == NULL) {
        return false;
    }

    fprintf(file, "TASKMGR\t1\n");

    Task *current = list->head;
    while (current != NULL) {
        char title[TASK_TITLE_MAX * 2];
        char description[TASK_DESC_MAX * 2];
        escape_field(current->title, title, sizeof(title));
        escape_field(current->description, description, sizeof(description));

        fprintf(file,
                "%u\t%u\t%u\t%lld\t%lld\t%s\t%s\n",
                current->id,
                (unsigned)current->priority,
                (unsigned)current->status,
                (long long)current->created_at,
                (long long)current->updated_at,
                title,
                description);

        current = current->next;
    }

    if (fflush(file) != 0 || fclose(file) != 0) {
        remove(temp_path);
        return false;
    }

    if (rename(temp_path, path) != 0) {
        remove(temp_path);
        return false;
    }

    return true;
}

bool load_tasks(TaskList *list, const char *path)
{
    if (list == NULL || path == NULL) {
        return false;
    }

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        if (errno == ENOENT) {
            return true;
        }
        return false;
    }

    char line[2048];
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return true;
    }

    if (strncmp(line, "TASKMGR\t1\n", 11) != 0 && strncmp(line, "TASKMGR\t1\r\n", 12) != 0) {
        fclose(file);
        return false;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        char *saveptr = NULL;
        char *fields[7] = {0};
        char *token = strtok_r(line, "\t\n\r", &saveptr);
        size_t index = 0;
        while (token != NULL && index < 7) {
            fields[index++] = token;
            token = strtok_r(NULL, "\t\n\r", &saveptr);
        }

        if (index != 7) {
            continue;
        }

        uint32_t id;
        uint32_t priority_value;
        uint32_t status_value;
        time_t created_at;
        time_t updated_at;
        if (!parse_uint32(fields[0], &id) ||
            !parse_uint32(fields[1], &priority_value) ||
            !parse_uint32(fields[2], &status_value) ||
            !parse_time(fields[3], &created_at) ||
            !parse_time(fields[4], &updated_at)) {
            continue;
        }

        Task *task = malloc(sizeof(*task));
        if (task == NULL) {
            continue;
        }

        task->id = id;
        task->priority = (TaskPriority)priority_value;
        task->status = (TaskStatus)status_value;
        task->created_at = created_at;
        task->updated_at = updated_at;
        task->next = NULL;

        escape_field(fields[5], task->title, sizeof(task->title));
        escape_field(fields[6], task->description, sizeof(task->description));
        unescape_field(task->title);
        unescape_field(task->description);

        task_list_add(list, task);
    }

    fclose(file);
    return true;
}
