# Programming Assignment 1: Integer Sum and Average Calculation

## Team Information
1. Team members: Seth Breuer, Noah Turnquist
2. x500: Seth (5782839), Noah (6012920)
3. Division of tasks: Seth handling child.c file (Task 3), Noah handling calculator.c file (Task 1 and Task 2)
4. Lab machine used: csel-kh1250-10.cselabs.umn.edu

## Design Specifications

### Phase 1 Design
- Process creation strategy: iterate over each file in directory ending with ".txt" extension. Fork the process within loop. Check PID, if it is parent, save a reference to child PID, if it is child, exec() child executable and pass in filename. After loop, use saved references to child PIDS to wait until all processes are finished before continuing in parent process.
- File handling approach: Create separate function that checks if file matches expected extension (passed by argument) and is not a directory reference i.e. "." or "..".
- Results storage method: Read information from ".txt" files and write to ".results" files in same directory.

### Phase 2 Design
- Pipe communication strategy: Open pipes and store file descriptors in two-dimensional array, each row contains the read and write FDs for that child. Closed relevant end of pipes in calculator.c, then fork and exec child process, and pass to child process the needed FD number for that child.
- Data transmission format: In child.c receive file descriptor ID and then send integers over write end of pipe to parent via write() command.
- Synchronization approach: Created a struct for each child process, containing the filename, process ID, sum, number of ints, and whether that process is finished or not. Using this information, I set up a while loop that continously checks if there is info in the buffer for each child process. Once there is data in the buffer, that info is read into a string and then parsed into the relevant integers. That child process is then marked as closed. We continue this loop until we have received data from all of the child processes.

## Challenges Faced
- Had issue with writing results to the correct file type in child.c, impacted calculator.c ability to print sums in terminal
  took a while to figure out what was happening, rereading the instructions cleared things up
- Had some issues with handling extensions ".txt" and ".results". Ended up creating a separate function that returns a true value if extension matches expected or false otherwise.

## AI Tools Usage
- Used Claude AI to help me (Noah) identify a bug related to reading strings from a pipe.

## Additional Notes
- No additional notes
