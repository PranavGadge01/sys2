// Q10 - SET A: Paging — Virtual to Physical Address Translation
//              Page Size = 4KB, given page table mapping

#include <stdio.h>

#define PAGE_SIZE 4096   // 4KB = 2^12 bytes

int main_setA_Q10() {    // rename to main() when running

    // page table: index = page number, value = frame number
    int page_table[] = {3, 1, 4};    // page0->frame3, page1->frame1, page2->frame4

    int virtual_addrs[] = {0x1A3F, 0x2B10};   // two virtual addresses to translate
    int num_addrs = 2;

    for (int i = 0; i < num_addrs; i++) {
        int vaddr     = virtual_addrs[i];

        int page_num  = vaddr / PAGE_SIZE;      // extract page number
        int offset    = vaddr % PAGE_SIZE;      // extract offset within page

        if (page_num >= 3) {                    // page not in table
            printf("Virtual: 0x%04X -> Page fault (page %d not mapped)\n",
                   vaddr, page_num);
            continue;
        }

        int frame_num = page_table[page_num];   // look up frame
        int phys_addr = frame_num * PAGE_SIZE + offset;  // compute physical

        printf("Virtual: 0x%04X | Page: %d | Offset: %d | Frame: %d | Physical: 0x%04X\n",
               vaddr, page_num, offset, frame_num, phys_addr);
    }

    return 0;
}




















































































































// =============================================================
// Q10 - SET B: Segmentation — Virtual to Physical With Bounds Check
// =============================================================

#include <stdio.h>

#define SEGMENTS 3   // number of segments

int main_setB_Q10() {    // rename to main() when running

    // segment table: base address and limit for each segment
    int base[SEGMENTS]  = {1000, 2000, 3000};   // Code, Data, Stack
    int limit[SEGMENTS] = { 400,  500,  300};

    char *seg_name[] = {"Code", "Data", "Stack"};

    // access requests: (segment, offset)
    int seg_num[]  = {0, 1, 2};
    int offset[]   = {200, 600, 150};   // second one exceeds limit
    int num_req    = 3;

    for (int i = 0; i < num_req; i++) {
        int s = seg_num[i];
        int o = offset[i];

        printf("Segment: %s | Offset: %d | ", seg_name[s], o);

        if (o >= limit[s]) {
            // offset exceeds segment size = fault
            printf("Segmentation Fault! (offset %d >= limit %d)\n", o, limit[s]);
        } else {
            int phys = base[s] + o;    // physical = base + offset
            printf("Physical Address: %d\n", phys);
        }
    }

    return 0;
}




// =============================================================
// Q10 - SET C: Two-Level Paging — 32-bit Virtual Address Translation
// =============================================================

#include <stdio.h>

#define PAGE_SIZE   4096   // 4KB page
#define L1_BITS     10     // bits [31:22] for L1 index
#define L2_BITS     10     // bits [21:12] for L2 index
#define OFFSET_BITS 12     // bits [11:0]  for offset

int main_setC_Q10() {    // rename to main() when running

    // --- given virtual address ---
    unsigned int vaddr = 0x00403004;    // 32-bit virtual address

    // extract fields using bit masking and shifting
    unsigned int l1_index = (vaddr >> 22) & 0x3FF;    // top 10 bits
    unsigned int l2_index = (vaddr >> 12) & 0x3FF;    // middle 10 bits
    unsigned int offset   =  vaddr        & 0xFFF;    // bottom 12 bits

    printf("Virtual Address: 0x%08X\n", vaddr);
    printf("  L1 Index: %u\n",  l1_index);
    printf("  L2 Index: %u\n",  l2_index);
    printf("  Offset:   %u\n",  offset);

    // --- two-level page table ---
    // L1 table: L1[index] = base address of L2 table
    unsigned int L1_table[4];
    L1_table[0] = 1000;    // L1[0] -> L2 table at 1000
    L1_table[1] = 5000;    // L1[1] -> L2 table at 5000  <-- we need this
    L1_table[2] = 3000;
    L1_table[3] = 0;

    // L2 tables (simplified as arrays; in real OS these are in memory)
    // L2 table at base 5000: L2[index] = frame number
    unsigned int L2_at_5000[10];
    L2_at_5000[0] = 2;
    L2_at_5000[1] = 5;
    L2_at_5000[2] = 9;
    L2_at_5000[3] = 7;    // L2[3] = frame 7  <-- we need this
    L2_at_5000[4] = 0;

    // step 1: look up L1 to get L2 table base
    unsigned int l2_base = L1_table[l1_index];   // L1[1] = 5000
    printf("\n  L1[%u] -> L2 table base: %u\n", l1_index, l2_base);

    // step 2: look up L2 to get frame number
    unsigned int frame = L2_at_5000[l2_index];   // L2[3] = 7
    printf("  L2[%u] -> Frame number:  %u\n", l2_index, frame);

    // step 3: compute physical address
    unsigned int phys_addr = frame * PAGE_SIZE + offset;   // 7*4096 + 4 = 28676
    printf("  Frame %u * %d + %u = %u\n", frame, PAGE_SIZE, offset, phys_addr);
    printf("\nPhysical Address: 0x%08X (%u)\n", phys_addr, phys_addr);

    return 0;
}
































































































// =============================================================
// EXPLANATION
// =============================================================
/*
SET A - Single-Level Paging:
  Virtual address = page number + offset.
  page number = vaddr / PAGE_SIZE  (or vaddr >> 12 for 4KB pages).
  offset      = vaddr % PAGE_SIZE  (or vaddr & 0xFFF).
  page_table[page_number] gives the frame number in physical memory.
  Physical address = frame_number * PAGE_SIZE + offset.
  0x1A3F: page = 0x1A3F/4096 = 1, offset = 0x1A3F%4096 = 0xA3F=2623.
           frame = page_table[1] = 1. Physical = 1*4096+2623 = 6719 = 0x1A3F.

SET B - Segmentation:
  Each segment has a base (start in physical memory) and a limit (max size).
  Physical = base[segment] + offset, IF offset < limit.
  If offset >= limit → Segmentation Fault (out of bounds access).
  Segment 1 (Data): base=2000, limit=500. Offset=600 > 500 → fault.
  Segment 0 (Code): base=1000, offset=200 < 400 → physical = 1200.
  Segment 2 (Stack): base=3000, offset=150 < 300 → physical = 3150.

SET C - Two-Level Paging:
  32-bit address split: [L1:10 bits][L2:10 bits][offset:12 bits].
  Virtual 0x00403004:
    Binary: 0000 0000 01 | 00 0000 0011 | 0000 0000 0100
    L1 index = 1, L2 index = 3, offset = 4.
  L1 table gives base of L2 table: L1[1] = 5000.
  L2 table at 5000: L2[3] = frame 7.
  Physical = 7 * 4096 + 4 = 28676 = 0x7004.
  Two-level paging avoids storing a full page table for every process
  by only allocating L2 tables that are actually used.
*/
