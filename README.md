# Task Manager (CLI)

A portfolio-quality command-line task manager written in ANSI C. The project demonstrates modern C practices, modular design, safe input handling, file persistence, and unit testing.

## Features

- Add, view, update, delete tasks
- Search tasks by title or description
- Mark tasks completed and toggle completion state
- Sort tasks by ID, priority, or title
- Persist tasks with a versioned text file
- Display summary statistics

## Project Structure

- `include/` — public headers
- `src/` — implementation files
- `data/` — persistent task storage
- `tests/` — unit test binaries and source
- `Makefile` — build targets

## Build

```sh
make
```

## Run

```sh
make run
```

## Test

```sh
make test
```

## File Persistence

Tasks are stored in `data/tasks.dat` using a simple text serialization format. The file format is versioned and includes escaped task fields for safe storage.

## Notes

- The CLI uses `fgets()` with validation to avoid common input bugs.
- The task list uses a linked list and supports sorting using `qsort_r`.
- The `Makefile` includes a separate unit test target.
