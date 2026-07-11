# OS Scheduling Algorithms

C++ implementations of CPU scheduling algorithms, used in my **Operating System** YouTube playlist.
Each file is self-contained and prints a result table with **Completion (CT)**, **Turnaround (TAT)** and **Waiting (WT)** times, plus the averages.

## Algorithms

| File | Algorithm | Idea | Note |
|------|-----------|------|------|
| [`fcfs.cpp`](fcfs.cpp) | **First Come First Serve** | Run processes in order of arrival time | Simple; suffers from the *convoy effect* |
| [`sjf.cpp`](sjf.cpp) | **Shortest Job First** (non-preemptive) | Among arrived processes, run the one with the smallest burst | Lowest average waiting time; risk of *starvation* |

## Build & run

```bash
g++ -std=c++17 fcfs.cpp -o fcfs && ./fcfs
g++ -std=c++17 sjf.cpp  -o sjf  && ./sjf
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

## Roadmap
- [x] FCFS
- [x] SJF (non-preemptive)
- [ ] SJF preemptive (SRTF)
- [ ] Round Robin
- [ ] Priority Scheduling
