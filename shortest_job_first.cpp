#include <iostream>
using namespace std;

struct Process {
    int pid;    // process id
    int at;     // arrival time
    int bt;     // burst time
    int ct;     // completion time
    int tat;    // turnaround time = ct - at
    int wt;     // waiting time     = tat - bt
    bool done;  // finished?
};

int main() {
    Process p[] = {
        {1, 0, 6, 0,0,0, false},
        {2, 1, 8, 0,0,0, false},
        {3, 2, 4, 0,0,0, false},
        {4, 3, 2, 0,0,0, false},
    };
    int n = sizeof(p) / sizeof(p[0]);

    int time = 0, finished = 0;
    float totalTAT = 0, totalWT = 0;

    // Non-preemptive SJF: at each step, among the ARRIVED & unfinished
    // processes, pick the one with the smallest burst time.
    while (finished < n) {
        int idx = -1;
        for (int i = 0; i < n; i++)
            if (!p[i].done && p[i].at <= time)
                if (idx == -1 || p[i].bt < p[idx].bt)
                    idx = i;

        if (idx == -1) { time++; continue; }   // no process arrived yet -> CPU idle

        time += p[idx].bt;                      // run it to completion
        p[idx].ct  = time;
        p[idx].tat = p[idx].ct  - p[idx].at;
        p[idx].wt  = p[idx].tat - p[idx].bt;
        p[idx].done = true;
        finished++;
        totalTAT += p[idx].tat;
        totalWT  += p[idx].wt;
    }

    cout << "PID  AT  BT  CT  TAT  WT\n";
    for (int i = 0; i < n; i++)
        cout << " P" << p[i].pid << "   " << p[i].at << "   " << p[i].bt
             << "   " << p[i].ct << "   " << p[i].tat << "   " << p[i].wt << "\n";

    cout << "\nAverage Turnaround Time = " << totalTAT / n << "\n";
    cout << "Average Waiting Time    = " << totalWT  / n << "\n";
    return 0;
}
