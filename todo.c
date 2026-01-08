#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100

typedef struct {
    int id;
    char description[100];
    int is_done;
} task;

Task tasks[MAX_TASKS];
int task_count = 0;

// Function to load tasks from file
void load_tasks() {
    FILE *file = fopen("tasks.dat", "rb");
    if (file != NULL) {
        fread(&task_count, sizeof(int), 1, file);
        fread(tasks, sizeof(Task), task_count, file);
        fclose(file);
    }
}

// Function to save tasks to file
void save_tasks() {
    FILE *file = fopen("tasks.dat", "wb");
    if (file != NULL) {
        fwrite(&task_count, sizeof(int), 1, file);
        fwrite(tasks, sizeof(Task), task_count, file);
        fclose(file);
    }
}

// Add a new task
void add_task() {
    if (task_count >= MAX_TASKS) {
        printf("Task list is full!\n");
        return;
    }
    getchar(); // clear newline
    printf("Enter task description: ");
    fgets(tasks[task_count].description, 100, stdin);
    tasks[task_count].description[strcspn(tasks[task_count].description, "\n")] = 0; // remove newline
    tasks[task_count].id = task_count + 1;
    tasks[task_count].is_done = 0;
    task_count++;
    printf("Task added successfully!\n");
}

// View all tasks
void view_tasks() {
    if (task_count == 0) {
        printf("No tasks available.\n");
        return;
    }
    for (int i = 0; i < task_count; i++) {
        printf("%d. %s [%s]\n", tasks[i].id, tasks[i].description, tasks[i].is_done ? "Done" : "Pending");
    }
}

// Mark a task as done
void mark_done() {
    int id;
    printf("Enter task ID to mark as done: ");
    scanf("%d", &id);
    for (int i = 0; i < task_count; i++) {
        if (tasks[i].id == id) {
            tasks[i].is_done = 1;
            printf("Task marked as done.\n");
            return;
        }
    }
    printf("Task not found.\n");
}

// Delete a task
void delete_task() {
    int id;
    printf("Enter task ID to delete: ");
    scanf("%d", &id);
    int found = 0;
    for (int i = 0; i < task_count; i++) {
        if (tasks[i].id == id) {
            found = 1;
        }
        if (found && i < task_count - 1) {
            tasks[i] = tasks[i + 1];
            tasks[i].id = i + 1;
        }
    }
    if (found) { 
        task_count--;
        printf("Task deleted.\n");
    } else {
        printf("Task not found.\n");
    }
}

// Main menu
int main() {
    int choice;
    load_tasks();
    do {
        printf("\n--- To-Do List Menu ---\n");
        printf("1. Add Task\n");
        printf("2. View Tasks\n");
        printf("3. Mark Task as Done\n");
        printf("4. Delete Task\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: add_task(); break;
            case 2: view_tasks(); break;
            case 3: mark_done(); break;
            case 4: delete_task(); break;
            case 5: save_tasks(); printf("Goodbye!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);
    return 0;
}
