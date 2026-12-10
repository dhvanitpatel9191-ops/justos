#include <bits/stdc++.h>
using namespace std;

struct process {
    int pid;
    int arrival;
    int cputimereq;
    int timeconsumed = 0;
    int firstresp = -1;
    int priority;
    int completion = 0;
    bool done = false;
};

void print_step(int t, int run_pid, const vector<process>& all, int run_idx) {
    cout << "t=" << t << ".." << (t + 1) << " | Running: ";
    if (run_pid == -1) cout << "IDLE";
    else cout << "P" << run_pid;

    cout << " | Queue: [";
    bool first = true;
    for (int i = 0; i < (int)all.size(); i++) {
        if (i == run_idx || all[i].done || all[i].arrival > t) continue;
        if (!first) cout << ", ";
        cout << "P" << all[i].pid << "(rem=" << (all[i].cputimereq - all[i].timeconsumed) << ")";
        first = false;
    }
    cout << "]\n";
}

void print_table(const string& title, const vector<process>& all) {
    cout << "\n--- " << title << " ---\n";
    cout << "PID\tAT\tBT\tPR\tFR\tCT\tTAT\tWT\n";
    double avg_tat = 0, avg_wt = 0;
    for (const auto& p : all) {
        int tat = p.completion - p.arrival;
        int wt = tat - p.cputimereq;
        avg_tat += tat;
        avg_wt += wt;
        cout << "P" << p.pid << "\t" << p.arrival << "\t" << p.cputimereq << "\t"
             << p.priority << "\t" << p.firstresp << "\t" << p.completion << "\t"
             << tat << "\t" << wt << "\n";
    }
    int n = max(1, (int)all.size());
    cout << fixed << setprecision(2);
    cout << "Avg TAT: " << (avg_tat / n) << " | Avg WT: " << (avg_wt / n) << "\n";
}

void run_fcfs(vector<process> p) {
    int n = p.size(), done_cnt = 0, t = 0, cur = -1;
    cout << "\n=== FCFS ===\n";
    while (done_cnt < n) {
        if (cur != -1 && p[cur].done) cur = -1;
        if (cur == -1) {
            for (int i = 0; i < n; i++) {
                if (!p[i].done && p[i].arrival <= t) {
                    if (cur == -1 || p[i].arrival < p[cur].arrival ||
                        (p[i].arrival == p[cur].arrival && p[i].pid < p[cur].pid)) {
                        cur = i;
                    }
                }
            }
        }
        if (cur == -1) {
            print_step(t++, -1, p, -1);
            continue;
        }
        if (p[cur].firstresp == -1) p[cur].firstresp = t;
        print_step(t, p[cur].pid, p, cur);
        p[cur].timeconsumed++;
        t++;
        if (p[cur].timeconsumed == p[cur].cputimereq) {
            p[cur].done = true;
            p[cur].completion = t;
            done_cnt++;
        }
    }
    print_table("FCFS", p);
}

void run_sjf(vector<process> p) {
    int n = p.size(), done_cnt = 0, t = 0, cur = -1;
    cout << "\n=== SJF (Non-Preemptive) ===\n";
    while (done_cnt < n) {
        if (cur != -1 && p[cur].done) cur = -1;
        if (cur == -1) {
            for (int i = 0; i < n; i++) {
                if (!p[i].done && p[i].arrival <= t) {
                    if (cur == -1 || p[i].cputimereq < p[cur].cputimereq ||
                        (p[i].cputimereq == p[cur].cputimereq && p[i].arrival < p[cur].arrival)) {
                        cur = i;
                    }
                }
            }
        }
        if (cur == -1) {
            print_step(t++, -1, p, -1);
            continue;
        }
        if (p[cur].firstresp == -1) p[cur].firstresp = t;
        print_step(t, p[cur].pid, p, cur);
        p[cur].timeconsumed++;
        t++;
        if (p[cur].timeconsumed == p[cur].cputimereq) {
            p[cur].done = true;
            p[cur].completion = t;
            done_cnt++;
        }
    }
    print_table("SJF", p);
}

void run_srtf(vector<process> p) {
    int n = p.size(), done_cnt = 0, t = 0;
    cout << "\n=== SRTF (Preemptive) ===\n";
    while (done_cnt < n) {
        int cur = -1;
        for (int i = 0; i < n; i++) {
            if (!p[i].done && p[i].arrival <= t) {
                int rem_i = p[i].cputimereq - p[i].timeconsumed;
                int rem_c = (cur == -1) ? INT_MAX : (p[cur].cputimereq - p[cur].timeconsumed);
                if (rem_i < rem_c || (rem_i == rem_c && cur != -1 && p[i].arrival < p[cur].arrival)) {
                    cur = i;
                }
            }
        }
        if (cur == -1) {
            print_step(t++, -1, p, -1);
            continue;
        }
        if (p[cur].firstresp == -1) p[cur].firstresp = t;
        print_step(t, p[cur].pid, p, cur);
        p[cur].timeconsumed++;
        t++;
        if (p[cur].timeconsumed == p[cur].cputimereq) {
            p[cur].done = true;
            p[cur].completion = t;
            done_cnt++;
        }
    }
    print_table("SRTF", p);
}

void run_rr(vector<process> p, int q) {
    int n = p.size(), done_cnt = 0, t = 0;
    vector<bool> added(n, false);
    queue<int> ready;

    auto push_new = [&](int now) {
        for (int i = 0; i < n; i++) {
            if (!p[i].done && !added[i] && p[i].arrival <= now) {
                ready.push(i);
                added[i] = true;
            }
        }
    };

    cout << "\n=== Round Robin (q=" << q << ") ===\n";
    push_new(0);

    while (done_cnt < n) {
        if (ready.empty()) {
            print_step(t++, -1, p, -1);
            push_new(t);
            continue;
        }
        int cur = ready.front();
        ready.pop();
        if (p[cur].firstresp == -1) p[cur].firstresp = t;

        int rem = p[cur].cputimereq - p[cur].timeconsumed;
        int slice = min(q, rem);
        for (int s = 0; s < slice; s++) {
            print_step(t, p[cur].pid, p, cur);
            p[cur].timeconsumed++;
            t++;
            push_new(t);
            if (p[cur].timeconsumed == p[cur].cputimereq) {
                p[cur].done = true;
                p[cur].completion = t;
                done_cnt++;
                break;
            }
        }
        if (!p[cur].done) ready.push(cur);
    }
    print_table("Round Robin", p);
}

void run_priority_np(vector<process> p) {
    int n = p.size(), done_cnt = 0, t = 0, cur = -1;
    cout << "\n=== Priority (Non-Preemptive, 1 = Highest) ===\n";
    while (done_cnt < n) {
        if (cur != -1 && p[cur].done) cur = -1;
        if (cur == -1) {
            for (int i = 0; i < n; i++) {
                if (!p[i].done && p[i].arrival <= t) {
                    if (cur == -1 || p[i].priority < p[cur].priority ||
                        (p[i].priority == p[cur].priority && p[i].arrival < p[cur].arrival)) {
                        cur = i;
                    }
                }
            }
        }
        if (cur == -1) {
            print_step(t++, -1, p, -1);
            continue;
        }
        if (p[cur].firstresp == -1) p[cur].firstresp = t;
        print_step(t, p[cur].pid, p, cur);
        p[cur].timeconsumed++;
        t++;
        if (p[cur].timeconsumed == p[cur].cputimereq) {
            p[cur].done = true;
            p[cur].completion = t;
            done_cnt++;
        }
    }
    print_table("Priority (Non-Preemptive)", p);
}

void run_priority_p(vector<process> p) {
    int n = p.size(), done_cnt = 0, t = 0;
    cout << "\n=== Priority (Preemptive, 1 = Highest) ===\n";
    while (done_cnt < n) {
        int cur = -1;
        for (int i = 0; i < n; i++) {
            if (!p[i].done && p[i].arrival <= t) {
                if (cur == -1 || p[i].priority < p[cur].priority ||
                    (p[i].priority == p[cur].priority && p[i].arrival < p[cur].arrival)) {
                    cur = i;
                }
            }
        }
        if (cur == -1) {
            print_step(t++, -1, p, -1);
            continue;
        }
        if (p[cur].firstresp == -1) p[cur].firstresp = t;
        print_step(t, p[cur].pid, p, cur);
        p[cur].timeconsumed++;
        t++;
        if (p[cur].timeconsumed == p[cur].cputimereq) {
            p[cur].done = true;
            p[cur].completion = t;
            done_cnt++;
        }
    }
    print_table("Priority (Preemptive)", p);
}

int main() {
    cout << "Enter number of processes: ";
    int n;
    cin >> n;

    vector<process> all(n);
    for (int i = 0; i < n; i++) {
        cout << "Process " << (i + 1) << " (pid arrival cputimereq priority): ";
        cin >> all[i].pid >> all[i].arrival >> all[i].cputimereq >> all[i].priority;
    }

    cout << "\n1. FCFS\n2. SJF\n3. SRTF\n4. Round Robin\n5. Priority (NP)\n6. Priority (P)\n7. All\nChoice: ";
    int opt;
    cin >> opt;

    int q = 2;
    if (opt == 4 || opt == 7) {
        cout << "Quantum: ";
        cin >> q;
    }

    if (opt == 1 || opt == 7) run_fcfs(all);
    if (opt == 2 || opt == 7) run_sjf(all);
    if (opt == 3 || opt == 7) run_srtf(all);
    if (opt == 4 || opt == 7) run_rr(all, q);
    if (opt == 5 || opt == 7) run_priority_np(all);
    if (opt == 6 || opt == 7) run_priority_p(all);

    return 0;
}