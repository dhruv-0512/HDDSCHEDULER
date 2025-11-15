# HDD Disk Scheduler

A comprehensive disk scheduling system implemented in C for UNIX environments. This project simulates and compares multiple disk scheduling algorithms to optimize read/write operations and minimize seek time.

## Features

- **FCFS (First-Come-First-Served)**: Processes requests in the order they arrive
- **SSTF (Shortest Seek Time First)**: Selects the request with minimum seek time from current head position
- **SCAN**: Moves the disk arm in one direction, servicing requests until the end, then reverses direction
- Performance metrics comparison across all algorithms
- File-based request loading and generation
- UNIX system calls for file I/O operations

## Requirements

- GCC compiler
- UNIX-like operating system (Linux, macOS, WSL)
- Make utility

## Quick Start

### Windows Users
1. Install WSL: `wsl --install` in PowerShell (as Administrator)
2. Open WSL terminal and navigate: `cd /mnt/c/Users/dhruv/Desktop/UNIX`
3. Install tools: `sudo apt update && sudo apt install gcc make`
4. Build: `make`
5. Run: `./hdd_scheduler`

### Linux/macOS Users
1. Install GCC and Make if needed
2. Navigate to project: `cd /path/to/UNIX`
3. Build: `make`
4. Run: `./hdd_scheduler`

See `QUICKSTART.md` for detailed instructions.

## Building

```bash
make
```

This will compile the project and create the `hdd_scheduler` executable.

## Usage

### Basic Usage

```bash
./hdd_scheduler [head_position] [num_requests] [-f]
```

**Parameters:**
- `head_position`: Initial position of the disk head (default: 100, range: 0-4999)
- `num_requests`: Number of disk requests to generate (default: 100, max: 1000)
- `-f`: Load requests from file if available, otherwise generate and save to file

### Examples

```bash
# Run with default settings (head at 100, 100 requests)
./hdd_scheduler

# Run with custom head position and request count
./hdd_scheduler 500 200

# Use file-based requests
./hdd_scheduler 100 50 -f

# Test with different configurations
make test
```

## Output

The program displays:
- Configuration information (head position, number of requests)
- Performance metrics for each algorithm:
  - Total seek time
  - Total operations
  - Average seek time
  - Maximum seek time
  - Minimum seek time
- Comparative analysis showing which algorithm performed best

## Project Structure

```
.
├── include/
│   └── scheduler.h          # Header file with data structures and function declarations
├── src/
│   ├── main.c              # Main program entry point
│   └── scheduler.c         # Implementation of scheduling algorithms
├── obj/                    # Object files (generated during build)
├── Makefile                # Build configuration
├── README.md               # This file
└── .gitignore             # Git ignore rules
```

## Algorithms Explained

### FCFS (First-Come-First-Served)
Simple and fair algorithm that processes requests in the order they arrive. No optimization, but ensures no request starves.

### SSTF (Shortest Seek Time First)
Greedy algorithm that always selects the request with the minimum seek time from the current head position. Can cause starvation of requests far from the current position.

### SCAN (Elevator Algorithm)
Moves the disk arm in one direction, servicing all requests in that direction until reaching the end, then reverses direction. Provides good performance and prevents starvation.

## Performance Considerations

- The scheduler simulates a disk with 5000 cylinders (0-4999)
- Seek time is calculated as the absolute difference between cylinder positions
- All algorithms are compared using the same request queue for fair evaluation

## Cleaning

```bash
make clean
```

This removes compiled objects, the executable, and generated request files.

## License

This project is open source and available for educational purposes.

