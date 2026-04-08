#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Process {
    int id;
    int at; // Arrival Time
    int bt; // Burst Time
    int pr; // Priority
    int ct; // Completion Time
    int tat; // Turnaround Time
    int wt; // Waiting Time
    bool done = false;
};

int main() {
    int n = 4;
    vector<Process> p(n);

    // Given data
    p[0] = {1, 3, 2, 1};
    p[1] = {2, 5, 1, 3};
    p[2] = {3, 6, 7, 4};
    p[3] = {4, 3, 3, 1};

    int completed = 0, time = 0;

    while (completed < n) {
        int idx = -1;

        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && !p[i].done) {
                if (idx == -1)
                    idx = i;
                else {
                    // Priority check
                    if (p[i].pr < p[idx].pr)
                        idx = i;
                    else if (p[i].pr == p[idx].pr) {
                        // FCFS
                        if (p[i].at < p[idx].at)
                            idx = i;
                        // If same AT → SJF
                        else if (p[i].at == p[idx].at && p[i].bt < p[idx].bt)
                            idx = i;
                    }
                }
            }
        }

        if (idx != -1) {
            time = max(time, p[idx].at);
            p[idx].ct = time + p[idx].bt;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;

            time = p[idx].ct;
            p[idx].done = true;
            completed++;
        } else {
            time++;
        }
    }

    float totalWT = 0, totalTAT = 0;

    cout << "PID\tAT\tBT\tPR\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << p[i].id << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].pr << "\t"
             << p[i].ct << "\t"
             << p[i].tat << "\t"
             << p[i].wt << endl;

        totalWT += p[i].wt;
        totalTAT += p[i].tat;
    }

    cout << "\nAverage Waiting Time = " << totalWT / n << endl;
    cout << "Average Turnaround Time = " << totalTAT / n << endl;

    return 0;
}
