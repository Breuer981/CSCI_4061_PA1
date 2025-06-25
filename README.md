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
- Pipe communication strategy:
- Data transmission format:
- Synchronization approach:

## Challenges Faced
- Had issue with writing results to the correct file type in child.c, impacted calculator.c ability to print sums in terminal
  took a while to figure out what was happening, rereading the instructions cleared things up
- Had some issues with handling extensions ".txt" and ".results". Ended up creating a separate function that returns a true value if extension matches expected or false otherwise.

## AI Tools Usage
- No AI tool usage

## Additional Notes
- No additional notes