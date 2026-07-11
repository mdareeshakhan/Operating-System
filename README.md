# OS Scheduling Algorithms

C++ implementations of CPU scheduling algorithms, used in my **Operating System** YouTube playlist.
Each file is self-contained and prints a result table with **Completion (CT)**, **Turnaround (TAT)** and **Waiting (WT)** times, plus the averages.

## Algorithms

| File | Algorithm | Idea | Note |
|------|-----------|------|------|
| [`first_come_first_serve.cpp`](first_come_first_serve.cpp) | **First Come First Serve** | Run processes in order of arrival time | Simple; suffers from the *convoy effect* |
| [`shortest_job_first.cpp`](shortest_job_first.cpp) | **Shortest Job First** (non-preemptive) | Among arrived processes, run the one with the smallest burst | Lowest average waiting time; risk of *starvation* |
| [`round_robin.cpp`](round_robin.cpp) | **Round Robin** (preemptive) | Each process gets a fixed time quantum, then goes to the back of the queue | Fair, no starvation, good response time; context-switch overhead |
| [`priority_scheduling.cpp`](priority_scheduling.cpp) | **Priority Scheduling** (non-preemptive) | Run the highest-priority arrived process (smaller number = higher priority) | Important jobs first; risk of *starvation*, fixed by *aging* |
| [`shortest_remaining_time_first.cpp`](shortest_remaining_time_first.cpp) | **SRTF** (preemptive SJF) | At every unit, run the process with the smallest *remaining* time | Optimal average waiting time; overhead + starvation |

## Build & run

```bash
g++ -std=c++17 first_come_first_serve.cpp -o fcfs && ./fcfs
g++ -std=c++17 shortest_job_first.cpp -o sjf && ./sjf
g++ -std=c++17 round_robin.cpp -o rr && ./rr
```

## Example & expected output

**FCFS** — `AT = {0,1,2,3}`, `BT = {5,3,8,6}`
```
PID  AT  BT  CT  TAT  WT
 P1   0   5   5   5   0
 P2   1   3   8   7   4
 P3   2   8   16   14   6
 P4   3   6   22   19   13
Average Turnaround Time = 11.25
Average Waiting Time    = 5.75
```

**SJF** — `AT = {0,1,2,3}`, `BT = {6,8,4,2}`
```
PID  AT  BT  CT  TAT  WT
 P1   0   6   6   6   0
 P2   1   8   20   19   11
 P3   2   4   12   10   6
 P4   3   2   8   5   3
Average Turnaround Time = 10
Average Waiting Time    = 5
```
> Same-style comparison: on SJF's dataset, FCFS would give an average waiting time of **8** vs SJF's **5** — SJF minimizes average waiting time.

**Round Robin** — `AT = {0,1,2,3}`, `BT = {5,3,4,2}`, **Time Quantum = 2**
```
Gantt: P1(0-2) P2(2-4) P3(4-6) P1(6-8) P4(8-10) P2(10-11) P3(11-13) P1(13-14)

PID  AT  BT  CT  TAT  WT
 P1   0   5   14   14   9
 P2   1   3   11   10   7
 P3   2   4   13   11   7
 P4   3   2   10   7   5
Average Turnaround Time = 10.5
Average Waiting Time    = 7
```

**Priority Scheduling** — `AT = {0,1,2,3}`, `BT = {5,3,4,2}`, `Priority = {3,1,4,2}` (lower = higher)
```
PID  AT  BT  PR  CT  TAT  WT
 P1   0   5   3   5   5   0
 P2   1   3   1   8   7   4
 P3   2   4   4   14   12   8
 P4   3   2   2   10   7   5
Average Turnaround Time = 7.75
Average Waiting Time    = 4.25
```
> P3 has the lowest priority and waits the longest — the classic *starvation* problem, solved in practice with *aging*.

**SRTF** — `AT = {0,2,4,5}`, `BT = {7,4,1,4}` (preemptive)
```
Gantt: P1@0 P2@2 P3@4 P2@5 P4@7 P1@11 (end@16)

PID  AT  BT  CT  TAT  WT
 P1   0   7   16   16   9
 P2   2   4   7   5   1
 P3   4   1   5   1   0
 P4   5   4   11   6   2
Average Turnaround Time = 7
Average Waiting Time    = 3
```
> SRTF gives the theoretically **minimum average waiting time** — but re-decides at every time unit (overhead) and can starve long jobs.

## Roadmap
- [x] FCFS
- [x] SJF (non-preemptive)
- [x] Round Robin
- [x] Priority Scheduling (non-preemptive)
- [x] SJF preemptive (SRTF)
