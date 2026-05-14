// Q5 - SET A: FCFS Scheduling With Gantt Chart

#include <stdio.h>

#define N 5   // number of processes

int main_setA_Q5() {    // rename to main() when running

    // process name, arrival time, burst time
    char name[N][3]   = {"P1","P2","P3","P4","P5"};
    int  arrival[N]   = { 0,   1,   2,   3,   4 };
    int  burst[N]     = { 6,   4,   2,   3,   1 };

    int wait[N], turnaround[N];
    int finish_time = 0;             // tracks current time

    printf("Gantt Chart:\n|");

    for (int i = 0; i < N; i++) {
        // FCFS: process runs in arrival order
        if (finish_time < arrival[i])
            finish_time = arrival[i];   // CPU idle until process arrives

        wait[i]       = finish_time - arrival[i];        // waiting time
        finish_time  += burst[i];                        // process finishes
        turnaround[i] = finish_time - arrival[i];        // turnaround time

        printf(" %s |", name[i]);    // gantt chart bar
    }
    printf("\n");

    // print time markers under gantt
    finish_time = 0;
    printf("0");
    for (int i = 0; i < N; i++) {
        if (finish_time < arrival[i]) finish_time = arrival[i];
        finish_time += burst[i];
        printf("    %d", finish_time);   // print end times
    }
    printf("\n\n");

    // print table
    printf("%-4s %-8s %-8s %-8s %-12s\n",
           "Proc","Arrival","Burst","Wait","Turnaround");
    float avg_wait = 0;
    for (int i = 0; i < N; i++) {
        printf("%-4s %-8d %-8d %-8d %-12d\n",
               name[i], arrival[i], burst[i], wait[i], turnaround[i]);
        avg_wait += wait[i];             // accumulate wait
    }

    printf("\nAverage Waiting Time: %.2f\n", avg_wait / N);
    return 0;
}


































































// =============================================================
// Q5 - SET B: Priority Scheduling (Non-Preemptive, All Arrive at t=0)
// =============================================================

#include <stdio.h>

#define N 5

int main_setB_Q5() {    // rename to main() when running

    char name[N][3] = {"P1","P2","P3","P4","P5"};
    int  burst[N]   = { 4,   3,   5,   1,   2 };
    int  prio[N]    = { 2,   1,   3,   1,   4 };  // lower = higher priority

    int wait[N], turnaround[N];
    int done[N];                             // track which are scheduled
    for (int i = 0; i < N; i++) done[i] = 0;

    int time = 0;
    printf("%-4s %-8s %-8s %-8s %-12s\n",
           "Proc","Burst","Priority","Wait","Turnaround");

    for (int s = 0; s < N; s++) {
        // find highest priority undone process (lowest prio number)
        int sel = -1;
        for (int i = 0; i < N; i++) {
            if (!done[i]) {
                if (sel == -1 || prio[i] < prio[sel])
                    sel = i;                // select higher priority
            }
        }

        wait[sel]       = time;            // waiting = current time
        time           += burst[sel];      // advance time by burst
        turnaround[sel] = time;            // turnaround = finish time

        printf("%-4s %-8d %-8d %-8d %-12d\n",
               name[sel], burst[sel], prio[sel], wait[sel], turnaround[sel]);
        done[sel] = 1;                     // mark as done
    }

    float avg_w = 0, avg_t = 0;
    for (int i = 0; i < N; i++) { avg_w += wait[i]; avg_t += turnaround[i]; }

    printf("\nAverage Waiting Time:    %.2f\n", avg_w / N);
    printf("Average Turnaround Time: %.2f\n", avg_t / N);
    return 0;
}




// =============================================================
// Q5 - SET C: Round Robin Scheduling (Quantum = 3)
// =============================================================

#include <stdio.h>

#define N  4    // number of jobs
#define Q  3    // time quantum

int main_setC_Q5() {    // rename to main() when running

    char name[N][3]     = {"J1","J2","J3","J4"};
    int  burst[N]       = { 10,  4,   6,   3 };  // original burst times
    int  remaining[N]   = { 10,  4,   6,   3 };  // remaining burst (modified)
    int  finish[N]      = {  0 };                 // finish times
    int  turnaround[N]  = {  0 };

    int time = 0;        // current time
    int done = 0;        // count of finished processes

    printf("Round Robin (Quantum=%d):\n", Q);

    while (done < N) {
        for (int i = 0; i < N; i++) {
            if (remaining[i] <= 0) continue;    // already done

            if (remaining[i] <= Q) {
                // process finishes in this quantum
                time         += remaining[i];   // advance time
                remaining[i]  = 0;              // mark done
                finish[i]     = time;           // record finish
                turnaround[i] = finish[i];      // arrived at 0
                done++;
                printf("%s finishes at t=%d\n", name[i], time);
            } else {
                // process runs for one full quantum
                time         += Q;              // advance by quantum
                remaining[i] -= Q;              // reduce remaining burst
                printf("%s runs: t=%d, remaining=%d\n",
                       name[i], time, remaining[i]);
            }
        }
    }

    float avg_t = 0;
    printf("\n%-4s %-12s %-12s\n", "Job", "Finish Time", "Turnaround");
    for (int i = 0; i < N; i++) {
        printf("%-4s %-12d %-12d\n", name[i], finish[i], turnaround[i]);
        avg_t += turnaround[i];              // sum turnarounds
    }
    printf("\nAverage Turnaround Time: %.2f\n", avg_t / N);
    return 0;
}
































































































// =============================================================
// EXPLANATION
// =============================================================
/*
SET A - FCFS (First Come First Served):
  Processes run in arrival order, no interruption.
  Waiting time = time process starts - arrival time.
  If CPU finishes a process before next arrives, it stays idle.
  Turnaround = finish time - arrival time.
  Gantt chart shows process name | followed by end time markers.

SET B - Priority Scheduling (Non-Preemptive):
  All processes arrive at t=0, so pure priority order.
  We loop N times, each time picking the undone process with lowest priority number.
  Waiting time = when it starts = sum of burst times of all higher-priority processes.
  Turnaround = waiting + burst = finish time (since arrival = 0).

SET C - Round Robin:
  Each process gets at most Q=3ms of CPU per cycle.
  We loop over all processes repeatedly; if remaining <= Q, it finishes.
  Otherwise we subtract Q and move to the next.
  All arrive at t=0, so turnaround = finish time directly.
  Round Robin is fair — no process waits too long — but has more context switches.
*/
