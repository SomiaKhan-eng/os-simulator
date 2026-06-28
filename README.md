<div align="center">

# OS Simulator

### CPU scheduling, deadlock detection, synchronization, and resource allocation graph visualisation — implemented from scratch in C and Python

![C](https://img.shields.io/badge/C-6E40C9?style=for-the-badge&logo=c&logoColor=white)
![Python](https://img.shields.io/badge/Python-6E40C9?style=for-the-badge&logo=python&logoColor=white)

</div>

---

## About

A modular operating systems simulator covering four core OS concepts: CPU process scheduling, deadlock detection and avoidance via the Banker's Algorithm, thread synchronization using mutexes and semaphores, and Resource Allocation Graph (RAG) visualization. Each module is self-contained and can be run independently or all at once via the provided shell script.

Built as an Operating Systems course project (6th semester, University of Lahore).

---

## Modules

### 1. CPU Scheduling (`scheduling/`)

Implements and compares 7 scheduling algorithms in C:

| Algorithm | Type |
|---|---|
| FCFS | Non-preemptive |
| SJF | Non-preemptive |
| SRTN | Preemptive (Shortest Remaining Time) |
| Round Robin | Preemptive |
| Priority (NP) | Non-preemptive |
| Priority (Preemptive) | Preemptive |

Each algorithm outputs waiting time, turnaround time, and averages per process. Results are exported to `results.csv` and Gantt charts are generated via `gantt.py` using matplotlib.

---

### 2. Deadlock Detection and Avoidance (`deadlock/`)

Implements the Banker's Algorithm in C for a system of up to 5 processes and 3 resource types. Given the allocation, maximum, and available resource matrices, it:

- Calculates the need matrix
- Runs the safety algorithm to find a safe execution sequence
- Reports whether the system is in a safe or deadlock state

---

### 3. Thread Synchronization (`synchronization/`)

Demonstrates four classic synchronization scenarios in C using pthreads:

- Race condition — no protection, shows the problem
- Mutex protection — safe counter increment across 4 threads
- Semaphore limiting — max 2 threads in the critical section simultaneously
- Deadlock with mutex — demonstrates circular lock dependency

---

### 4. Resource Allocation Graph Visualization (`visualization/`)

Generates two RAG diagrams using Python and NetworkX:

- Safe state graph — processes and resources with no circular wait
- Deadlock state graph — circular dependency between processes and resources

Output saved as PNG images.

---

## Getting Started

**Prerequisites**

```
gcc
python3
pip install matplotlib networkx pandas
```

**Run all modules at once**

```bash
chmod +x run_all.sh
./run_all.sh
```

**Run individual modules**

```bash
# Scheduling
cd scheduling
gcc scheduler.c -o scheduler
./scheduler
python3 gantt.py

# Deadlock
cd deadlock
gcc deadlock.c -o deadlock
./deadlock

# Synchronization
cd synchronization
gcc sync.c -o sync -lpthread
./sync

# RAG Visualization
cd visualization
python3 rag.py
```

> Compiled binaries are excluded via `.gitignore` — compile locally before running.

---

## Project Structure

```
os_simulator/
├── scheduling/
│   ├── scheduler.c              # 7 scheduling algorithms
│   ├── gantt.py                 # Gantt chart generator
│   ├── results.csv              # Scheduling output data
│   └── *.png                    # Generated Gantt chart images
├── deadlock/
│   └── deadlock.c               # Banker's Algorithm
├── synchronization/
│   └── sync.c                   # Mutex, semaphore, race condition demos
├── visualization/
│   ├── rag.py                   # Resource Allocation Graph generator
│   └── *.png                    # Generated RAG images
├── run_all.sh                   # Runs all four modules in sequence
└── .gitignore
```

---

## Sample Output

**Scheduling results (excerpt)**

```
--- FCFS Results ---
PID   Arrival    Burst      Priority   Waiting      Turnaround
1     0          6          2          0            6
2     1          4          1          5            9
Average Waiting Time: 2.50
Average Turnaround Time: 7.50
```

**Deadlock detection**

```
System is in a SAFE state.
Safe sequence: P1 -> P3 -> P0 -> P2 -> P4
```

---

## Author

**Somia Khan** — [GitHub](https://github.com/SomiaKhan-eng)
