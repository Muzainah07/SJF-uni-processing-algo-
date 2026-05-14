#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Process {
    int id;
    int arrivalTime;
    int burstTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
    bool completed;
};

void printGanttChart(int ganttProcess[], int ganttTime[], int ganttSize) {
    cout << "\n========================================\n";
    cout << "            GANTT CHART\n";
    cout << "========================================\n\n";

    cout << " ";
    for (int i = 0; i < ganttSize; i++) {
        cout << "+----------";
    }
    cout << "+" << endl;

    cout << " ";
    for (int i = 0; i < ganttSize; i++) {
        if (ganttProcess[i] == -1)
            cout << "|   IDLE   ";
        else
            cout << "|    P" << ganttProcess[i] << "    ";
    }
    cout << "|" << endl;

    cout << " ";
    for (int i = 0; i < ganttSize; i++) {
        cout << "+----------";
    }
    cout << "+" << endl;

    cout << " ";
    for (int i = 0; i <= ganttSize; i++) {
        cout << left << setw(11) << ganttTime[i];
    }
    cout << endl << endl;
}

void printTable(Process proc[], int n) {
    cout << "\n========================================================================\n";
    cout << "                     PROCESS SCHEDULING TABLE\n";
    cout << "========================================================================\n";
    cout << setw(8)  << "Process"
         << setw(14) << "Arrival Time"
         << setw(12) << "Burst Time"
         << setw(17) << "Completion Time"
         << setw(16) << "Turnaround Time"
         << setw(13) << "Waiting Time"
         << endl;
    cout << "------------------------------------------------------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << setw(6)  << "P" + to_string(proc[i].id)
             << setw(14) << proc[i].arrivalTime
             << setw(12) << proc[i].burstTime
             << setw(17) << proc[i].completionTime
             << setw(16) << proc[i].turnaroundTime
             << setw(13) << proc[i].waitingTime
             << endl;
    }
    cout << "========================================================================\n";
}

int main() {
    int n;

    cout << "============================================\n";
    cout << "   SJF (Non-Preemptive) CPU Scheduling\n";
    cout << "============================================\n\n";

    cout << "Enter the number of processes: ";
    cin >> n;

    Process proc[20];

    for (int i = 0; i < n; i++) {
        proc[i].id = i + 1;
        proc[i].completed = false;

        cout << "\nProcess P" << i + 1 << ":\n";
        cout << "  Arrival Time : ";
        cin >> proc[i].arrivalTime;
        cout << "  Burst Time   : ";
        cin >> proc[i].burstTime;
    }

    int ganttProcess[100];
    int ganttTime[101];
    int ganttSize = 0;

    int currentTime = 0;
    int completedCount = 0;

    while (completedCount < n) {
        int shortest = -1;

        for (int i = 0; i < n; i++) {
            if (!proc[i].completed && proc[i].arrivalTime <= currentTime) {
                if (shortest == -1 || proc[i].burstTime < proc[shortest].burstTime) {
                    shortest = i;
                }
            }
        }

        if (shortest == -1) {
            int nextArrival = -1;
            for (int i = 0; i < n; i++) {
                if (!proc[i].completed) {
                    if (nextArrival == -1 || proc[i].arrivalTime < nextArrival)
                        nextArrival = proc[i].arrivalTime;
                }
            }

            ganttProcess[ganttSize] = -1;
            ganttTime[ganttSize] = currentTime;
            ganttSize++;
            currentTime = nextArrival;
            ganttTime[ganttSize] = currentTime;
        } else {
            ganttProcess[ganttSize] = proc[shortest].id;
            ganttTime[ganttSize] = currentTime;
            ganttSize++;

            currentTime += proc[shortest].burstTime;

            proc[shortest].completionTime  = currentTime;
            proc[shortest].turnaroundTime  = proc[shortest].completionTime - proc[shortest].arrivalTime;
            proc[shortest].waitingTime     = proc[shortest].turnaroundTime - proc[shortest].burstTime;
            proc[shortest].completed       = true;
            completedCount++;

            ganttTime[ganttSize] = currentTime;
        }
    }

    printGanttChart(ganttProcess, ganttTime, ganttSize);

    int originalOrder[20];
    for (int i = 0; i < n; i++) originalOrder[i] = i;

    Process display[20];
    for (int i = 0; i < n; i++) display[i] = proc[i];

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (display[j].id > display[j + 1].id) {
                Process temp = display[j];
                display[j] = display[j + 1];
                display[j + 1] = temp;
            }
        }
    }

    printTable(display, n);

    float totalTAT = 0, totalWT = 0;
    for (int i = 0; i < n; i++) {
        totalTAT += display[i].turnaroundTime;
        totalWT  += display[i].waitingTime;
    }

    cout << fixed << setprecision(2);
    cout << "\n  Average Turnaround Time : " << totalTAT / n;
    cout << "\n  Average Waiting Time    : " << totalWT  / n;
    cout << "\n\n============================================\n";

    system("pause");
    return 0;
}