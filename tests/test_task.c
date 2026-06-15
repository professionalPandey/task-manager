#include "file.h"
#include "task.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    TaskList *list = task_list_create();
    assert(list != NULL);
    assert(task_list_count(list) == 0);

    Task *task = task_create(list->next_id, "Test task", "This is a test.", TASK_PRIORITY_MEDIUM);
    assert(task != NULL);
    assert(task_list_add(list, task));
    assert(task_list_count(list) == 1);

    Task *found = task_list_find(list, task->id);
    assert(found != NULL);
    assert(found->id == task->id);

    task_list_mark_complete(list, task->id, true);
    assert(task_list_count_completed(list) == 1);

    task_list_update(list, task->id, "Updated title", "Updated description.", TASK_PRIORITY_HIGH);
    found = task_list_find(list, task->id);
    assert(found != NULL);
    assert(found->priority == TASK_PRIORITY_HIGH);

    const char *path = "data/test_tasks.dat";
    assert(save_tasks(list, path));
    assert(task_list_count(list) == 1);

    task_list_destroy(list);

    TaskList *loaded = task_list_create();
    assert(loaded != NULL);
    assert(load_tasks(loaded, path));
    assert(task_list_count(loaded) == 1);
    assert(task_list_find(loaded, task->id) != NULL);

    assert(task_list_remove(loaded, task->id));
    assert(task_list_count(loaded) == 0);

    task_list_destroy(loaded);
    remove(path);

    printf("All tests passed.\n");
    return EXIT_SUCCESS;
}
