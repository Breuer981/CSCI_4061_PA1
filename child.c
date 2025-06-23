#include "calculator.h"

/* Function prototypes */
/* Feel free to add your own helper functions */
void process_file(const char *file_path, int pipe_fd);
void write_results_to_file(const char *original_path, int count, long sum);
void send_results_via_pipe(int pipe_fd, int count, long sum);

int main(int argc, char *argv[]) {
    /* TODO: Task 3 - Receive file path from command line */
    /* Phase 1: Only file path is needed */
    /* Phase 2: Both file path and pipe fd are needed */
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Usage: %s FILE_PATH [PIPE_FD]\n", argv[0]);
        exit(1);
    }
   
    const char *file_path;
    int pipe_fd = -1;

    /* TODO: Get path to the file */ 
    file_path = argv[1];

    /* TODO: Get the file descriptor from the command line in Phase 2 */

    /* Process the file */
    process_file(file_path, pipe_fd);
    
    return 0;
}

void process_file(const char *file_path, int pipe_fd){
    int count = 0;
    long sum = 0;
    /* TODO: Task 3 - Open file and extract numbers */
    FILE *fp = fopen(file_path, "r");

    if(fp == NULL) {
       fprintf(stderr,"error opening file.\n");
       exit(1);
    }
    /* Read integers from file, one per line */
    int integer;
    while(1) {
        int result = fscanf(fp, "%d", &integer);
        if(result ==1){
            count++;
            sum+= integer;
        } else if(result == EOF) {
            break;
        } else {
            fprintf(stderr,"Non-integer line.\n");
            break;
        }
    }
    
    /* Remember to close the file */
    fclose(fp);
    /* Phase 1: Write results to .results file */
    write_results_to_file(file_path, count, sum);
    
    /* Phase 2: Send results via pipe */
    /* TODO: Task 4 - Implement pipe communication */
    /* send_results_via_pipe(pipe_fd, count, sum); */
}

void write_results_to_file(const char *original_path, int count, long sum) {
    /* TODO: Create .results filename */
    char filename[1024];
    
    strncpy(filename, original_path, sizeof(filename));
    filename[sizeof(filename) - 1] = '\0';

    char *file_extension = strrchr(filename , '.');
    if(file_extension != NULL) {
        *file_extension = '\0';
    }
 
    strncat(filename, ".results", sizeof(filename) - strlen(filename) -1);

    FILE *fp = fopen(filename, "w");
    if(fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    /* TODO: Write count and sum to results file */
    char filename[1024];
    
    strncpy(filename, original_path, sizeof(filename));
    filename[sizeof(filename) - 1] = '\0';

    char *file_extension = strrchr(filename , '.');
    if(file_extension != NULL) {
        *file_extension = '\0';
    }
 
    strncat(filename, ".results", sizeof(filename) - strlen(filename) -1);

    FILE *fp = fopen(filename, "w");
    if(fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    /* TODO: Write count and sum to results file */
    fprintf(fp, "%d\n%ld\n", count, sum);
    /* Remember to close files and release resources */
    fclose(fp);
}

void send_results_via_pipe(int pipe_fd, int count, long sum){
    /* TODO: Task 4 - Send PipeMessage through pipe */
    /* This function will be implemented in Phase 2 */
    /* TODO: Write message to pipe */
    /* Hint: The pipe file descriptor should be passed somehow */
}
