#include "calculator.h"

#define MAX_PATH_LENGTH 1024
#define MAX_EXTENSION_LENGTH 16
#define BUFFER_SIZE 65536 // 16 bits

typedef struct {
    char filename[MAX_PATH_LENGTH + 1];
    int pid;
    int num_ints; // Num integers in file
    int sum; // Sum of integers in file
    int open; // True
} FILE_INFO;

/* Function prototypes */
/* Feel free to add your own helper functions */
void process_directory(const char *dir_path);
int count_files_in_directory(const char *dir_path);
int file_matches_extension(struct dirent *entry, const char *extension);
void create_pipes_and_execute_children_processes(const char *dir_path, int num_files, FILE_INFO* file_info);
void calculate_and_print_final_results(FILE_INFO* file_info, int num_files);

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

    // Check directory exists
    DIR *tempdir = opendir(dir_path);
    if (tempdir == NULL) {
        fprintf(stderr, "Error opening specified directory: %s. Dir does not exist.\n", dir_path);
        exit(EXIT_FAILURE);
    }
    closedir(tempdir);

    /* Count files first to allocate memory */
    int num_files = count_files_in_directory(dir_path);

    /* TODO: Allocate memory for results */
    FILE_INFO file_info[num_files];

    create_pipes_and_execute_children_processes(dir_path, num_files, file_info);

    /* Phase 2: Create pipes for communication */
    /* TODO: Task 4 - Create pipes here */

    calculate_and_print_final_results(file_info, num_files);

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

void create_pipes_and_execute_children_processes(const char *dir_path, int num_files, FILE_INFO* file_info) {
    /* Open directory */
    DIR *dir_ptr = opendir(dir_path);
    if (dir_ptr == NULL) {
        fprintf(stderr, "Error: issue opening directory.\n");
        exit(EXIT_FAILURE);
    }


    /* Read directory entries */
    // Fork child processes
    int fds[num_files][2]; // Two dimensional array to hold file descriptors for each pipe
    int current_child = 0;
    // int child_pids[num_files];
    // int* child_pids_ptr = child_pids;
    struct dirent *entry;
    while ((entry = readdir(dir_ptr)) != NULL) {
        if (file_matches_extension(entry, "txt")) {
            // Read files and create full path that can be passed to child process
            char filepath[MAX_PATH_LENGTH];
            sprintf(filepath, "%s/%s", dir_path, entry->d_name);

            if (pipe(fds[current_child]) != 0) {
                fprintf(stderr, "Error creating pipe.\n");
                closedir(dir_ptr);
                exit(EXIT_FAILURE);
            }
            int pid = fork();
            if (pid == 0) { // Child process
                close(fds[current_child][0]); // Close read end of pipe in child
                char write_fd[MAX_PATH_LENGTH];
                sprintf(write_fd, "%d", fds[current_child][1]);
                execl("child", "child", filepath, write_fd, NULL);
            } else if (pid == -1) { // Failure
                fprintf(stderr, "Error: forking child process.\n");
                closedir(dir_ptr);
                exit(EXIT_FAILURE);
            } else { // Parent process
                close(fds[current_child][1]); // Close write end of pipe in parent

                FILE_INFO new_file = { .pid = pid, .open = 1};
                strncpy(new_file.filename, entry->d_name, MAX_PATH_LENGTH);
                file_info[current_child] = new_file;
            }

            current_child++;
        }
    }

    // Read info from child processes
    int open_children = num_files;
    while (open_children > 0) { // If we haven't received all of the info yet, keep looping over all children pipes checking for info
        for (int i = 0; i < num_files; i++) {
            if (file_info[i].open) { // Still more to read
                char buffer[BUFFER_SIZE];
                int bytes_read = read(fds[i][0], buffer, sizeof(buffer) - 1);
                if (bytes_read > 0) { // We received info from child pipe
                    buffer[bytes_read] = '\0';
                    // Parse info into ints
                    if (sscanf(buffer, " %d %d", &(file_info[i].num_ints), &(file_info[i].sum)) != 2) {
                        fprintf(stderr, "Error: Unable to read values from buffer\n");
                        closedir(dir_ptr);
                        exit(EXIT_FAILURE);
                    } else {
                        open_children--;
                        file_info[i].open = 0; // Mark this file as closed so we don't keep trying to read from it
                        close(fds[i][0]); // Close read end of pipe now that we have received desired info
                    }
                }
            }
        }
    }

    closedir(dir_ptr);
}

void calculate_and_print_final_results(FILE_INFO* file_info, int num_files) {
    /* Calculate and print final results */

    /* PHASE 1: during this phase we look for .results files in the same directory,
    * this will be removed later and pipes will be used instead. */

    int total_sum = 0;
    int total_ints = 0;
    for (int i = 0; i < num_files; i++) {
        total_ints += file_info[i].num_ints;
        total_sum += file_info[i].sum;

        printf("%s: %d %d\n", file_info[i].filename, file_info[i].num_ints, file_info[i].sum);
    }

    total_ints = total_ints > 0 ? total_ints : 1; // Handle the case of an empty directory so we don't divide by 0
    printf("SUM: %5d\n", total_sum);
    printf("AVERAGE: %.3f\n", (double) total_sum / total_ints);
}
