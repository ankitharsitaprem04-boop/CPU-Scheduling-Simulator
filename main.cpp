#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Process {
    int pid;
    int arrivalTime;
    int burstTime;
    int priority;
    int waitingTime = 0;
    int turnaroundTime = 0;
};

void inputProcesses(vector<Process>& processes, int n) {
    for(int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        cout << "\nProcess " << i+1 << endl;
        cout << "Arrival Time: ";
        cin >> processes[i].arrivalTime;
        cout << "Burst Time: ";
        cin >> processes[i].burstTime;
        cout << "Priority (lower number = higher priority): ";
        cin >> processes[i].priority;
    }
}

void displayResults(vector<Process>& processes) {
    float totalWT = 0, totalTAT = 0;

    cout << "\nPID\tAT\tBT\tWT\tTAT\n";

    for(auto &p : processes) {
        totalWT += p.waitingTime;
        totalTAT += p.turnaroundTime;

        cout << p.pid << "\t"
             << p.arrivalTime << "\t"
             << p.burstTime << "\t"
             << p.waitingTime << "\t"
             << p.turnaroundTime << endl;
    }

    cout << "\nAverage Waiting Time: " << totalWT / processes.size();
    cout << "\nAverage Turnaround Time: " << totalTAT / processes.size() << endl;
}

void fcfs(vector<Process> processes) {
    sort(processes.begin(), processes.end(),
         [](Process a, Process b) {
             return a.arrivalTime < b.arrivalTime;
         });

    int currentTime = 0;

    for(auto &p : processes) {
        if(currentTime < p.arrivalTime)
            currentTime = p.arrivalTime;

        p.waitingTime = currentTime - p.arrivalTime;
        currentTime += p.burstTime;
        p.turnaroundTime = p.waitingTime + p.burstTime;
    }

    cout << "\n--- FCFS Scheduling ---\n";
    displayResults(processes);
}

void sjf(vector<Process> processes) {
    sort(processes.begin(), processes.end(),
         [](Process a, Process b) {
             return a.burstTime < b.burstTime;
         });

    int currentTime = 0;

    for(auto &p : processes) {
        if(currentTime < p.arrivalTime)
            currentTime = p.arrivalTime;

        p.waitingTime = currentTime - p.arrivalTime;
        currentTime += p.burstTime;
        p.turnaroundTime = p.waitingTime + p.burstTime;
    }

    cout << "\n--- SJF Scheduling ---\n";
    displayResults(processes);
}

void priorityScheduling(vector<Process> processes) {
    sort(processes.begin(), processes.end(),
         [](Process a, Process b) {
             return a.priority < b.priority;
         });

    int currentTime = 0;

    for(auto &p : processes) {
        if(currentTime < p.arrivalTime)
            currentTime = p.arrivalTime;

        p.waitingTime = currentTime - p.arrivalTime;
        currentTime += p.burstTime;
        p.turnaroundTime = p.waitingTime + p.burstTime;
    }

    cout << "\n--- Priority Scheduling ---\n";
    displayResults(processes);
}

void roundRobin(vector<Process> processes, int quantum) {
    int n = processes.size();
    vector<int> remainingTime(n);
    int currentTime = 0;

    for(int i = 0; i < n; i++)
        remainingTime[i] = processes[i].burstTime;

    bool done;

    do {
        done = true;
        for(int i = 0; i < n; i++) {
            if(remainingTime[i] > 0) {
                done = false;

                if(remainingTime[i] > quantum) {
                    currentTime += quantum;
                    remainingTime[i] -= quantum;
                } else {
                    currentTime += remainingTime[i];
                    processes[i].waitingTime =
                        currentTime - processes[i].arrivalTime - processes[i].burstTime;
                    processes[i].turnaroundTime =
                        currentTime - processes[i].arrivalTime;
                    remainingTime[i] = 0;
                }
            }
        }
    } while(!done);

    cout << "\n--- Round Robin Scheduling ---\n";
    displayResults(processes);
}

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> processes(n);
    inputProcesses(processes, n);

    int choice;
    cout << "\nSelect Scheduling Algorithm:\n";
    cout << "1. FCFS\n2. SJF\n3. Priority\n4. Round Robin\n";
    cin >> choice;

    switch(choice) {
        case 1:
            fcfs(processes);
            break;
        case 2:
            sjf(processes);
            break;
        case 3:
            priorityScheduling(processes);
            break;
        case 4: {
            int quantum;
            cout << "Enter Time Quantum: ";
            cin >> quantum;
            roundRobin(processes, quantum);
            break;
        }
        default:
            cout << "Invalid choice!";
    }

    return 0;
}