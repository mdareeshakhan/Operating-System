#include <iostream>
using namespace std;

// Non-preemptive Priority Scheduling.
// Convention: a SMALLER priority number means a HIGHER priority.
struct Process {
    int pid;    // process id
    int at;     // arrival time
    int bt;     // burst time
    int pr;     // priority (lower number = higher priority)
    int ct;     // completion time
    int tat;    // turnaround time = ct - at
    int wt;     // waiting time     = tat - bt
    bool done;
};

int main() {
    Process p[] = {
        {1, 0, 5, 3, 0,0,0, false},
        {2, 1, 3, 1, 0,0,0, false},
        {3, 2, 4, 4, 0,0,0, false},
        {4, 3, 2, 2, 0,0,0, false},
    };
    int n = sizeof(p) / sizeof(p[0]);

    int time = 0, finished = 0;
    float totalTAT = 0, totalWT = 0;

    // At each step, among the ARRIVED & unfinished processes,
    // pick the one with the highest priority (smallest pr number).
    while (finished < n) {
        int idx = -1;
        for (int i = 0; i < n; i++)
            if (!p[i].done && p[i].at <= time)
                if (idx == -1 || p[i].pr < p[idx].pr)
                    idx = i;

        if (idx == -1) { time++; continue; }    // no process arrived -> CPU idle

        time += p[idx].bt;                       // run it to completion
        p[idx].ct  = time;
        p[idx].tat = p[idx].ct  - p[idx].at;
        p[idx].wt  = p[idx].tat - p[idx].bt;
        p[idx].done = true;
        finished++;
        totalTAT += p[idx].tat;
        totalWT  += p[idx].wt;
    }

    cout << "PID  AT  BT  PR  CT  TAT  WT\n";
    for (int i = 0; i < n; i++)
        cout << " P" << p[i].pid << "   " << p[i].at << "   " << p[i].bt << "   " << p[i].pr
             << "   " << p[i].ct << "   " << p[i].tat << "   " << p[i].wt << "\n";

    cout << "\nAverage Turnaround Time = " << totalTAT / n << "\n";
    cout << "Average Waiting Time    = " << totalWT  / n << "\n";
    return 0;
}
