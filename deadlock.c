// Q6 - SET A: Banker's Algorithm Safety Check (4 Processes, 2 Resources)

#include <stdio.h>

#define P 4   // number of processes
#define R 2   // number of resource types

int main_setA_Q6() {    // rename to main() when running

    // current allocation per process
    int alloc[P][R] = {
        {1, 0},   // P0 holds 1 printer, 0 scanners
        {2, 1},   // P1
        {3, 0},   // P2
        {2, 1}    // P3
    };

    // maximum demand per process
    int maxm[P][R] = {
        {3, 3},
        {2, 2},
        {9, 0},
        {2, 2}
    };

    int avail[R] = {3, 1};   // available: 3 printers, 1 scanner

    int need[P][R];          // need = max - alloc
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            need[i][j] = maxm[i][j] - alloc[i][j];   // compute need

    int finish[P];                // track finished processes
    int seq[P];                   // safe sequence result
    int work[R];                  // available copy for simulation

    for (int i = 0; i < P; i++) finish[i] = 0;    // none finished yet
    for (int j = 0; j < R; j++) work[j]   = avail[j];  // copy available

    int count = 0;               // how many processes placed in sequence

    while (count < P) {
        int found = 0;
        for (int i = 0; i < P; i++) {
            if (finish[i]) continue;     // already done

            // check if need[i] <= work (can this process finish?)
            int ok = 1;
            for (int j = 0; j < R; j++)
                if (need[i][j] > work[j]) { ok = 0; break; }

            if (ok) {
                // process can finish: release its resources
                for (int j = 0; j < R; j++)
                    work[j] += alloc[i][j];  // add back to work

                finish[i]      = 1;          // mark done
                seq[count++]   = i;          // add to sequence
                found          = 1;
            }
        }
        if (!found) break;               // no process could proceed = unsafe
    }

    if (count == P) {
        printf("Safe sequence: ");
        for (int i = 0; i < P; i++)
            printf("P%d ", seq[i]);      // print safe order
        printf("\n");
    } else {
        printf("System is in deadlock\n");
    }

    return 0;
}



























































































// =============================================================
// Q6 - SET B: Deadlock Detection (Resource Allocation Graph Approach)
// =============================================================

#include <stdio.h>

#define P 3   // processes
#define R 2   // resource types

int main_setB_Q6() {    // rename to main() when running

    // resources each process currently holds
    int alloc[P][R] = {
        {2, 1},   // Group 0 holds 2 projectors, 1 USB hub
        {0, 2},   // Group 1
        {1, 0}    // Group 2
    };

    // additional resources each process still needs
    int request[P][R] = {
        {0, 0},   // Group 0 needs nothing more (done)
        {2, 0},   // Group 1 still needs 2 projectors
        {0, 1}    // Group 2 still needs 1 USB hub
    };

    int avail[R] = {0, 0};   // currently available resources

    int finish[P];
    for (int i = 0; i < P; i++) finish[i] = 0;

    // processes that need nothing can be considered done
    for (int i = 0; i < P; i++) {
        int needs_nothing = 1;
        for (int j = 0; j < R; j++)
            if (request[i][j] != 0) { needs_nothing = 0; break; }
        if (needs_nothing) finish[i] = 1;   // mark as finishable
    }

    // try to find processes that CAN finish given available
    int changed = 1;
    while (changed) {
        changed = 0;
        for (int i = 0; i < P; i++) {
            if (finish[i]) continue;        // already done

            int ok = 1;
            for (int j = 0; j < R; j++)
                if (request[i][j] > avail[j]) { ok = 0; break; }

            if (ok) {
                for (int j = 0; j < R; j++)
                    avail[j] += alloc[i][j]; // release resources
                finish[i] = 1;              // mark done
                changed   = 1;              // loop again
            }
        }
    }

    // any unfinished process is deadlocked
    int deadlock = 0;
    printf("Deadlock detection result:\n");
    for (int i = 0; i < P; i++) {
        if (!finish[i]) {
            printf("Process %d is in deadlock\n", i);  // deadlocked
            deadlock = 1;
        }
    }
    if (!deadlock) printf("No deadlock detected\n");

    return 0;
}

























































































// =============================================================
// Q6 - SET C: Banker's Algorithm With New Request Validation (4P, 3R)
// =============================================================

#include <stdio.h>

#define P 4
#define R 3

// safety check function: returns 1 if safe, 0 if not
int is_safe(int alloc[P][R], int need[P][R], int avail[R]) {

    int work[R], finish[P], seq[P], count = 0;
    for (int i = 0; i < P; i++) finish[i] = 0;
    for (int j = 0; j < R; j++) work[j]   = avail[j];

    while (count < P) {
        int found = 0;
        for (int i = 0; i < P; i++) {
            if (finish[i]) continue;

            int ok = 1;
            for (int j = 0; j < R; j++)
                if (need[i][j] > work[j]) { ok = 0; break; }

            if (ok) {
                for (int j = 0; j < R; j++)
                    work[j] += alloc[i][j];   // release resources
                finish[i] = 1;
                seq[count++] = i;
                found = 1;
            }
        }
        if (!found) break;
    }

    if (count == P) {
        printf("Safe sequence: ");
        for (int i = 0; i < P; i++) printf("P%d ", seq[i]);
        printf("\n");
        return 1;
    }
    return 0;
}

int main_setC_Q6() {    // rename to main() when running

    int alloc[P][R] = {
        {0,1,0}, {2,0,0}, {3,0,2}, {2,1,1}   // current allocation
    };
    int maxm[P][R] = {
        {7,5,3}, {3,2,2}, {9,0,2}, {2,2,2}   // maximum demand
    };
    int avail[R] = {3, 3, 2};                 // available resources

    int need[P][R];
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            need[i][j] = maxm[i][j] - alloc[i][j];  // compute need

    // VM2 (index 1) requests {1, 0, 2}
    int req[R] = {1, 0, 2};
    int vm = 1;                               // process making request

    printf("VM%d requests: {%d,%d,%d}\n", vm, req[0], req[1], req[2]);

    // step 1: request must not exceed need
    for (int j = 0; j < R; j++) {
        if (req[j] > need[vm][j]) {
            printf("Request denied: exceeds declared maximum\n");
            return 0;
        }
    }

    // step 2: request must not exceed available
    for (int j = 0; j < R; j++) {
        if (req[j] > avail[j]) {
            printf("Request denied: resources not available (must wait)\n");
            return 0;
        }
    }

    // step 3: pretend to grant and check safety
    for (int j = 0; j < R; j++) {
        avail[vm]     -= 0;               // placeholder (avail is shared)
        avail[j]      -= req[j];          // reduce available
        alloc[vm][j]  += req[j];          // grant to process
        need[vm][j]   -= req[j];          // reduce its need
    }

    if (is_safe(alloc, need, avail))
        printf("Request granted: system remains safe\n");
    else {
        printf("Request denied: would cause unsafe state\n");
        // rollback
        for (int j = 0; j < R; j++) {
            avail[j]     += req[j];
            alloc[vm][j] -= req[j];
            need[vm][j]  += req[j];
        }
    }

    return 0;
}

















































































// =============================================================
// EXPLANATION
// =============================================================
/*
SET A - Banker's Safety Algorithm:
  need[i][j] = max[i][j] - alloc[i][j] : what process i still might need.
  work[] = copy of available, simulates freeing resources as processes finish.
  We loop: find any unfinished process whose need <= work, let it finish,
  add its allocation back to work, repeat.
  If all P processes finish → safe. Otherwise → deadlock risk.

SET B - Deadlock Detection:
  Similar to safety, but uses request[] (actual current requests, not max).
  Processes that request nothing are assumed able to finish immediately.
  We repeatedly find processes whose request <= available, let them finish
  and release their resources. Any process left unfinished = deadlocked.

SET C - Banker's Algorithm + Request Validation:
  Before granting a request, two checks:
    1. req <= need (don't exceed what you declared as max)
    2. req <= avail (resources must actually exist)
  If both pass, simulate granting by modifying alloc/need/avail,
  then run the safety algorithm. If safe → grant. If not → rollback.
  This is the full Banker's Algorithm as used in OS resource management.
*/
