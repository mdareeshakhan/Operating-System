#include <iostream>
#include <queue>
using namespace std;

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
        {1, 0, 5, 5, 0,0,0},
        {2, 1, 3, 3, 0,0,0},
        {3, 2, 4, 4, 0,0,0},
        {4, 3, 2, 2, 0,0,0},
    };
    int n = sizeof(p) / sizeof(p[0]);
    int TQ = 2;                 // time quantum

    queue<int> q;
    bool pushed[10] = {false};
    int time = 0, done = 0;
    q.push(0); pushed[0] = true;             // P1 arrives at 0

    cout << "Gantt:";
    while (done < n) {
        if (q.empty()) { time++;
            for (int i = 0; i < n; i++) if (!pushed[i] && p[i].at <= time){ q.push(i); pushed[i]=true; }
            continue;
        }
        int j = q.front(); q.pop();
        int run = min(TQ, p[j].rem);
        cout << " P" << p[j].pid << "(" << time << "-" << time+run << ")";
        time += run;
        p[j].rem -= run;
        // enqueue any process that has arrived by now (first come)
        for (int i = 0; i < n; i++)
            if (!pushed[i] && p[i].at <= time) { q.push(i); pushed[i] = true; }
        // re-queue the preempted process AFTER the new arrivals
        if (p[j].rem > 0) q.push(j);
        else { p[j].ct = time; p[j].tat = p[j].ct - p[j].at; p[j].wt = p[j].tat - p[j].bt; done++; }
    }
    cout << "\n\nPID  AT  BT  CT  TAT  WT\n";
    float totalTAT = 0, totalWT = 0;
    for (int i = 0; i < n; i++) {
        totalTAT += p[i].tat; totalWT += p[i].wt;
        cout << " P" << p[i].pid << "   " << p[i].at << "   " << p[i].bt
             << "   " << p[i].ct << "   " << p[i].tat << "   " << p[i].wt << "\n";
    }
    cout << "\nAverage Turnaround Time = " << totalTAT / n << "\n";
    cout << "Average Waiting Time    = " << totalWT  / n << "\n";
    return 0;
}
