#include <iostream>
#include <algorithm>
using namespace std;

struct Process {
    int pid;    // process id
    int at;     // arrival time
    int bt;     // burst time
    int ct;     // completion time
    int tat;    // turnaround time = ct - at
    int wt;     // waiting time     = tat - bt
};

int main() {
    Process p[] = {
        {1, 0, 5, 0, 0, 0},
        {2, 1, 3, 0, 0, 0},
        {3, 2, 8, 0, 0, 0},
        {4, 3, 6, 0, 0, 0},
    };
    int n = sizeof(p) / sizeof(p[0]);

    // FCFS: sort processes by arrival time (first come, first served)
    sort(p, p + n, [](Process a, Process b) {
        return a.at < b.at;
    });

    int time = 0;
    float totalTAT = 0, totalWT = 0;

    for (int i = 0; i < n; i++) {
        if (time < p[i].at)          // CPU idle until the process arrives
            time = p[i].at;
        time += p[i].bt;             // run the process to completion
        p[i].ct  = time;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt  = p[i].tat - p[i].bt;
        totalTAT += p[i].tat;
        totalWT  += p[i].wt;
    }

    cout << "PID  AT  BT  CT  TAT  WT\n";
    for (int i = 0; i < n; i++)
        cout << " P" << p[i].pid << "   " << p[i].at << "   " << p[i].bt
             << "   " << p[i].ct << "   " << p[i].tat << "   " << p[i].wt << "\n";

    cout << "\nAverage Turnaround Time = " << totalTAT / n << "\n";
    cout << "Average Waiting Time    = " << totalWT  / n << "\n";
    return 0;
}
