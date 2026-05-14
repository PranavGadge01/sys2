// Q9 - SET A: SSTF Disk Scheduling (Head starts at 53)

#include <stdio.h>
#include <stdlib.h>   // abs()

#define N 8   // number of requests

int main_setA_Q9() {    // rename to main() when running

    int req[N]  = {98, 183, 37, 122, 14, 124, 65, 67};  // disk requests
    int done[N] = {0};       // track serviced requests
    int head     = 53;       // starting head position
    int total    = 0;        // total head movement

    printf("SSTF Order: %d", head);

    for (int s = 0; s < N; s++) {
        // find closest unserviced request
        int min_dist = -1, sel = -1;
        for (int i = 0; i < N; i++) {
            if (done[i]) continue;            // skip already done
            int dist = abs(req[i] - head);    // distance to this request
            if (min_dist == -1 || dist < min_dist) {
                min_dist = dist;              // found closer request
                sel      = i;
            }
        }

        total   += min_dist;                  // add movement
        head     = req[sel];                  // move head there
        done[sel] = 1;                        // mark serviced
        printf(" -> %d", head);               // print track
    }

    printf("\nTotal Head Movement: %d\n", total);
    return 0;
}







































































































// =============================================================
// Q9 - SET B: SCAN (Elevator) Disk Scheduling (Head at 50, Moving Up)
//             Also compares with FCFS movement
// =============================================================

#include <stdio.h>
#include <stdlib.h>

#define N 8

// compare function for qsort
int cmp(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);             // ascending sort
}

int main_setB_Q9() {    // rename to main() when running

    int req[N]  = {176, 79, 34, 60, 92, 11, 41, 114};
    int head    = 50;
    int total   = 0;

    // --- SCAN ---
    int sorted[N];
    for (int i = 0; i < N; i++) sorted[i] = req[i];
    qsort(sorted, N, sizeof(int), cmp);       // sort requests

    // find insertion position of head
    int pos = 0;
    while (pos < N && sorted[pos] < head) pos++;  // split point

    printf("SCAN Order: %d", head);

    // move right first (toward higher tracks)
    for (int i = pos; i < N; i++) {
        total += abs(sorted[i] - head);       // add distance
        head   = sorted[i];                   // move head
        printf(" -> %d", head);
    }

    // reverse: move left
    for (int i = pos - 1; i >= 0; i--) {
        total += abs(sorted[i] - head);
        head   = sorted[i];
        printf(" -> %d", head);
    }

    printf("\nSCAN Total Movement: %d\n\n", total);

    // --- FCFS for comparison ---
    head  = 50; total = 0;
    printf("FCFS Order: %d", head);
    for (int i = 0; i < N; i++) {
        total += abs(req[i] - head);
        head   = req[i];
        printf(" -> %d", head);
    }
    printf("\nFCFS Total Movement: %d\n", total);

    return 0;
}




// =============================================================
// Q9 - SET C: C-SCAN Disk Scheduling (Head at 100, Moving Down)
// =============================================================

#include <stdio.h>
#include <stdlib.h>

#define N        9
#define MAX_TRACK 200   // disk size (track 0 to 199)

int cmp2(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

int main_setC_Q9() {    // rename to main() when running

    int req[N] = {55, 58, 39, 18, 90, 160, 150, 38, 184};
    int head   = 100;
    int total  = 0;

    int sorted[N];
    for (int i = 0; i < N; i++) sorted[i] = req[i];
    qsort(sorted, N, sizeof(int), cmp2);      // sort ascending

    // find where head sits in sorted array
    int pos = 0;
    while (pos < N && sorted[pos] < head) pos++;

    printf("C-SCAN Order (head starts at %d, moving DOWN):\n%d", head, head);

    // C-SCAN: move toward LOWER tracks first (toward 0)
    for (int i = pos - 1; i >= 0; i--) {
        total += abs(sorted[i] - head);       // service on the way down
        head   = sorted[i];
        printf(" -> %d", head);
    }

    // jump to highest track (wrap around)
    printf(" -> [jump to %d]", MAX_TRACK - 1);
    total += head + (MAX_TRACK - 1);          // jump distance counted
    head   = MAX_TRACK - 1;

    // now service upper requests (right side of original head)
    for (int i = N - 1; i >= pos; i--) {
        total += abs(sorted[i] - head);       // service from top down
        head   = sorted[i];
        printf(" -> %d", head);
    }

    printf("\nTotal Head Movement (including jump): %d\n", total);
    return 0;
}








































































// =============================================================
// EXPLANATION
// =============================================================
/*
SET A - SSTF (Shortest Seek Time First):
  At each step, pick the unserviced request CLOSEST to current head position.
  abs(req[i] - head) = seek distance for request i.
  We loop N times, each time selecting the minimum-distance unvisited track.
  Greedy — reduces total movement but can starve far-away requests.

SET B - SCAN (Elevator Algorithm):
  Sort all requests. Find where head is in the sorted list.
  Move in one direction (right/up) servicing all requests until end.
  Then reverse direction and service remaining requests.
  Compared with FCFS which just services in arrival order (usually much worse).

SET C - C-SCAN (Circular SCAN):
  Like SCAN but after reaching one end, jumps to the other end and moves same direction.
  Head moves DOWN (toward track 0), services requests, then jumps to track 199.
  From track 199, continues down through the remaining upper requests.
  The jump distance (head position + MAX_TRACK - 1) is counted in total movement.
  C-SCAN gives more uniform wait times compared to regular SCAN.
*/
