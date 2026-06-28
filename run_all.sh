#!/bin/bash

echo "=========================================="
echo "   OS SIMULATOR — FULL PROJECT RUNNER"
echo "=========================================="

# Step 1 — Scheduling
echo ""
echo ">>> STEP 1: Running Scheduling Algorithms..."
cd ~/os_simulator/scheduling
gcc scheduler.c -o scheduler 2>/dev/null
./scheduler
echo ">>> Generating Gantt Charts..."
python3 gantt.py
echo "Scheduling done!"

# Step 2 — Deadlock
echo ""
echo ">>> STEP 2: Running Deadlock Simulator..."
cd ~/os_simulator/deadlock
gcc deadlock.c -o deadlock 2>/dev/null
./deadlock
echo "Deadlock done!"

# Step 3 — Synchronization
echo ""
echo ">>> STEP 3: Running Synchronization Demo..."
cd ~/os_simulator/synchronization
gcc sync.c -o sync -lpthread 2>/dev/null
timeout 5 ./sync
echo "Synchronization done!"

# Step 4 — RAG Visualization
echo ""
echo ">>> STEP 4: Generating Resource Allocation Graphs..."
cd ~/os_simulator/visualization
python3 rag.py
echo "RAG done!"

# Step 5 — strace summary
echo ""
echo ">>> STEP 5: System Call Trace Summary..."
cd ~/os_simulator/scheduling
strace -c ./scheduler 2>&1 | tail -15

echo ""
echo "=========================================="
echo "   ALL MODULES COMPLETE!"
echo "=========================================="
