#include <iostream>
using namespace std;

// SRTF = Shortest Remaining Time First (preemptive version of SJF).
// At every time unit, run the arrived process with the smallest REMAINING burst.
struct Process {
    int pid;    // process id
    int at;     // arrival time
    int bt;     // burst time
    int rem;    // remaining burst
    int ct;     // completion time
    int tat;    // turnaround time = ct - at
    int wt;     // waiting time     = tat - bt
};

int main() {
    Process p[] = {
        {1, 0, 7, 7, 0,0,0},
        {2, 2, 4, 4, 0,0,0},
        {3, 4, 1, 1, 0,0,0},
        {4, 5, 4, 4, 0,0,0},
    };
    int n = sizeof(p) / sizeof(p[0]);

    int time = 0, finished = 0, last = -1;
    float totalTAT = 0, totalWT = 0;

    cout << "Gantt:";
    while (finished < n) {
        // pick arrived, unfinished process with the smallest remaining time
        int idx = -1;
        for (int i = 0; i < n; i++)
            if (p[i].rem > 0 && p[i].at <= time)
                if (idx == -1 || p[i].rem < p[idx].rem)
                    idx = i;

        if (idx == -1) { time++; continue; }        // nothing arrived -> CPU idle

        if (idx != last) cout << " P" << p[idx].pid << "@" << time; // context switch
        last = idx;

        p[idx].rem--;                                // run for ONE time unit
        time++;

        if (p[idx].rem == 0) {                       // just finished
            p[idx].ct  = time;
            p[idx].tat = p[idx].ct  - p[idx].at;
            p[idx].wt  = p[idx].tat - p[idx].bt;
            finished++;
            totalTAT += p[idx].tat;
            totalWT  += p[idx].wt;
        }
    }
    cout << " (end@" << time << ")\n\n";

    cout << "PID  AT  BT  CT  TAT  WT\n";
    for (int i = 0; i < n; i++)
        cout << " P" << p[i].pid << "   " << p[i].at << "   " << p[i].bt
             << "   " << p[i].ct << "   " << p[i].tat << "   " << p[i].wt << "\n";

    cout << "\nAverage Turnaround Time = " << totalTAT / n << "\n";
    cout << "Average Waiting Time    = " << totalWT  / n << "\n";
    return 0;
}
