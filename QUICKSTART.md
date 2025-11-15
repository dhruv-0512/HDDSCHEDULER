# Quick Start Guide

## For Windows Users (WSL Recommended)

### Step 1: Install WSL (if not already installed)
```powershell
wsl --install
```
Or open PowerShell as Administrator and run:
```powershell
dism.exe /online /enable-feature /featurename:Microsoft-Windows-Subsystem-Linux /all /norestart
```

### Step 2: Open WSL Terminal
- Open Ubuntu (or your Linux distribution) from Start Menu
- Or type `wsl` in PowerShell/Command Prompt

### Step 3: Navigate to Project
```bash
cd /mnt/c/Users/dhruv/Desktop/UNIX
```

### Step 4: Install GCC and Make (if needed)
```bash
sudo apt update
sudo apt install gcc make
```

### Step 5: Build the Project
```bash
make
```

### Step 6: Run the Program
```bash
# Default run (head at 100, 100 requests)
./hdd_scheduler

# Custom head position and request count
./hdd_scheduler 500 200

# Use file-based requests
./hdd_scheduler 100 50 -f
```

## For Linux/macOS Users

### Step 1: Install GCC and Make (if needed)
**Linux (Ubuntu/Debian):**
```bash
sudo apt update
sudo apt install gcc make
```

**macOS:**
```bash
xcode-select --install
```

### Step 2: Navigate to Project Directory
```bash
cd /path/to/UNIX
```

### Step 3: Build
```bash
make
```

### Step 4: Run
```bash
./hdd_scheduler
```

## Alternative: Manual Compilation (Without Make)

If you don't have Make installed:

```bash
# Create object directory
mkdir -p obj

# Compile
gcc -Wall -Wextra -std=c11 -O2 -Iinclude -c src/main.c -o obj/main.o
gcc -Wall -Wextra -std=c11 -O2 -Iinclude -c src/scheduler.c -o obj/scheduler.o

# Link
gcc obj/main.o obj/scheduler.o -o hdd_scheduler

# Run
./hdd_scheduler
```

## Troubleshooting

**"make: command not found"**
- Install make: `sudo apt install make` (Linux) or use manual compilation above

**"gcc: command not found"**
- Install GCC: `sudo apt install gcc` (Linux) or `xcode-select --install` (macOS)

**Permission denied when running**
- Make executable: `chmod +x hdd_scheduler`

**Windows: "The system cannot find the path specified"**
- Make sure you're in WSL, not Windows PowerShell
- Use forward slashes in WSL: `/mnt/c/Users/dhruv/Desktop/UNIX`

