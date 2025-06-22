#include "calculator.h"

#define MAX_PATH_LENGTH 1024
#define MAX_EXTENSION_LENGTH 16

/* Function prototypes */
/* Feel free to add your own helper functions */
void process_directory(const char *dir_path);
int count_files_in_directory(const char *dir_path);
int file_matches_extension(struct dirent *entry, const char *extension);
void fork_files_and_wait_for_child(const char *dir_path, int num_files);
void calculate_and_print_final_results(const char *dir_path);

int main(int argc, char *argv[]) {
    /* TODO: Task 1 - Argument parsing */
    if (argc != 2) {
        fprintf(stderr, "Usage: %s PATH_TO_DIR\n", argv[0]);
        exit(1);
    }

    /* Get path to directory */
    const char *dir_path;
    dir_path = argv[1];

    process_directory(dir_path);

    return 0;
}

void process_directory(const char *dir_path) {
    /* TODO: Task 1 - Directory handling */

    /* Count files first to allocate memory */
    int num_files = count_files_in_directory(dir_path);

    fork_files_and_wait_for_child(dir_path, num_files);

    /* TODO: Allocate memory for results */

    /* Phase 2: Create pipes for communication */
    /* TODO: Task 4 - Create pipes here */

    calculate_and_print_final_results(dir_path);

    /* TODO: Remember to deallocate any memory */
}

int count_files_in_directory(const char *dir_path) {
    int count = 0;

    DIR *dir_ptr = opendir(dir_path);

    struct dirent *entry;
    while ((entry = readdir(dir_ptr)) != NULL) {
        if (file_matches_extension(entry, "txt"))
            count++;
    }

    closedir(dir_ptr);

    return count;
}

int file_matches_extension(struct dirent *entry, const char *extension) {
    /*
    Returns 1 if file matches and 0 if not.
    */
    if (strncmp(entry->d_name, ".", MAX_PATH_LENGTH) != 0 &&
        strncmp(entry->d_name, "..", MAX_PATH_LENGTH) != 0) {
        // Ensure the file ends with extension
        char filename[MAX_PATH_LENGTH + 1];
        strncpy(filename, entry->d_name, MAX_PATH_LENGTH);
        char* delimeter = ".";
        strtok(filename, delimeter);
        char *file_extension = strtok(NULL, delimeter);
        if (strncmp(file_extension, extension, MAX_EXTENSION_LENGTH) == 0) {
            return 1;
        }
    }
    return 0;
}

void fork_files_and_wait_for_child(const char *dir_path, int num_files) {
    /* Open directory */
    DIR *dir_ptr = opendir(dir_path);
    if (dir_ptr == NULL) {
        fprintf(stderr, "Error: issue opening directory.\n");
        return;
    }

    /* Read directory entries */
    // Fork child processes
    int child_pids[num_files];
    int* child_pids_ptr = child_pids;
    struct dirent *entry;
    while ((entry = readdir(dir_ptr)) != NULL) {
        if (file_matches_extension(entry, "txt")) {
            // Read files and create full path that can be passed to child process
            char filepath[MAX_PATH_LENGTH];
            sprintf(filepath, "%s/%s", dir_path, entry->d_name);

            int pid = fork();
            if (pid == 0) { // Child process
                execl("child", "child", filepath, NULL);
            } else if (pid == -1) { // Failure
                fprintf(stderr, "Error: forking child process.\n");
                return;
            } else { // Parent process
                *child_pids_ptr = pid;
                child_pids_ptr++;
            }
        }
    }

    // Wait for all child processes to finish
    for (int i = 0; i < num_files; i++) {
        int returnStatus;
        waitpid(child_pids[i], &returnStatus, 0);
    }

    closedir(dir_ptr);
}

void calculate_and_print_final_results(const char *dir_path) {
    /* Calculate and print final results */

    /* PHASE 1: during this phase we look for .results files in the same directory,
    * this will be removed later and pipes will be used instead. */

    DIR *result_ptr = opendir(dir_path);
    if (result_ptr == NULL) {
        fprintf(stderr, "Error: issue opening directory.\n");
        return;
    }

    struct dirent *entry;
    int sum = 0;
    int total_ints = 0;
    while ((entry = readdir(result_ptr)) != NULL) {
        if (file_matches_extension(entry, "results")) {
            // Read files and create full path
            char filepath[MAX_PATH_LENGTH];
            sprintf(filepath, "%s/%s", dir_path, entry->d_name);

            FILE *results_file = fopen(filepath, "r");
            if (results_file) {
                int sum_this_file;
                int ints_this_file;

                fscanf(results_file, " %d", &ints_this_file);
                fscanf(results_file, " %d", &sum_this_file);

                sum += sum_this_file;
                total_ints += ints_this_file;

                printf("%s: %d %d\n", entry->d_name, ints_this_file, sum_this_file);
            } else {
                fprintf(stderr, "Error: Opening results file failed.\n");
                return;
            }

            fclose(results_file);
        }
    }

    closedir(result_ptr);

    printf("SUM: %5d\n", sum);
    printf("AVERAGE: %g\n", (double) sum / total_ints);
}
