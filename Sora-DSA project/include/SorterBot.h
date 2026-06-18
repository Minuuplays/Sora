#pragma once
#include <cstdio>
#include <cstring>
#include <cstdlib>   


static void sb_printArr(const int* a, int n) {
    printf("  [ ");
    for (int i = 0; i < n; i++) {
        printf("%d", a[i]);
        if (i < n - 1) printf(", ");
    }
    printf(" ]\n");
}

static void sb_line() {
    printf("  ----------------------------------------------------------\n");
}

static void sb_bubbleSort(int* a, int n) {
    printf("\n  [ Bubble Sort ]\n");
    printf("  Repeatedly swap adjacent elements that are out of order.\n");
    printf("  The largest unsorted element 'bubbles up' each pass.\n\n");
    printf("  Initial : "); sb_printArr(a, n);

    int comps = 0, swaps = 0;
    for (int pass = 1; pass <= n - 1; pass++) {
        bool swapped = false;
        for (int i = 0; i < n - pass; i++) {
            comps++;
            if (a[i] > a[i + 1]) {
                int t = a[i]; a[i] = a[i + 1]; a[i + 1] = t;
                swaps++;
                swapped = true;
            }
        }
        printf("  Pass %-3d : ", pass); sb_printArr(a, n);
        if (!swapped) {
            printf("  (No swaps -- sorted early.)\n");
            break;
        }
    }
    printf("\n  Comparisons : %d  |  Swaps : %d\n", comps, swaps);
}

static void sb_selectionSort(int* a, int n) {
    printf("\n  [ Selection Sort ]\n");
    printf("  Each pass finds the minimum of the unsorted portion\n");
    printf("  and moves it to the front of that portion.\n\n");
    printf("  Initial : "); sb_printArr(a, n);

    int comps = 0, swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            comps++;
            if (a[j] < a[minIdx]) minIdx = j;
        }
        if (minIdx != i) {
            int t = a[i]; a[i] = a[minIdx]; a[minIdx] = t;
            swaps++;
        }
        printf("  Pass %-3d : ", i + 1); sb_printArr(a, n);
        printf("  (placed %d at index %d)\n", a[i], i);
    }
    printf("\n  Comparisons : %d  |  Swaps : %d\n", comps, swaps);
}

static void sb_insertionSort(int* a, int n) {
    printf("\n  [ Insertion Sort ]\n");
    printf("  Build a sorted prefix by inserting each element\n");
    printf("  into its correct position via leftward shifting.\n\n");
    printf("  Initial : "); sb_printArr(a, n);

    int comps = 0, shifts = 0;
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0) {
            comps++;
            if (a[j] > key) { a[j + 1] = a[j]; shifts++; j--; }
            else break;
        }
        a[j + 1] = key;
        printf("  Insert %-4d : ", key); sb_printArr(a, n);
    }
    printf("\n  Comparisons : %d  |  Shifts : %d\n", comps, shifts);
}

static int sb_ms_comps = 0;
static int sb_ms_moves = 0;

static void sb_merge(int* a, int* tmp, int l, int m, int r) {
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) {
        sb_ms_comps++;
        if (a[i] <= a[j]) tmp[k++] = a[i++];
        else               { tmp[k++] = a[j++]; sb_ms_moves++; }
    }
    while (i <= m) tmp[k++] = a[i++];
    while (j <= r)  tmp[k++] = a[j++];
    for (int x = l; x <= r; x++) a[x] = tmp[x];
}

static void sb_mergeRec(int* a, int* tmp, int l, int r) {
    if (l >= r) return;
    int m = (l + r) / 2;
    sb_mergeRec(a, tmp, l,   m);
    sb_mergeRec(a, tmp, m+1, r);
    sb_merge(a, tmp, l, m, r);
}

static void sb_mergeSort(int* a, int n) {
    printf("\n  [ Merge Sort ]\n");
    printf("  Divide the array in half recursively until single elements,\n");
    printf("  then merge adjacent sorted halves back together.\n\n");
    printf("  Initial : "); sb_printArr(a, n);

    sb_ms_comps = 0; sb_ms_moves = 0;
    int* tmp = new int[n];
    sb_mergeRec(a, tmp, 0, n - 1);
    delete[] tmp;

    printf("  Sorted  : "); sb_printArr(a, n);
    printf("  (Merge Sort is recursive; sub-divisions happen internally.)\n");
    printf("\n  Comparisons : %d  |  Merge-moves : %d\n", sb_ms_comps, sb_ms_moves);
}


static int sb_qs_comps = 0;
static int sb_qs_swaps = 0;

static int sb_partition(int* a, int lo, int hi) {
    int pivot = a[hi], i = lo - 1;
    for (int j = lo; j < hi; j++) {
        sb_qs_comps++;
        if (a[j] <= pivot) {
            i++;
            int t = a[i]; a[i] = a[j]; a[j] = t;
            sb_qs_swaps++;
        }
    }
    int t = a[i+1]; a[i+1] = a[hi]; a[hi] = t;
    sb_qs_swaps++;
    return i + 1;
}

static void sb_quickRec(int* a, int lo, int hi) {
    if (lo >= hi) return;
    int p = sb_partition(a, lo, hi);
    sb_quickRec(a, lo,  p - 1);
    sb_quickRec(a, p + 1, hi);
}

static void sb_quickSort(int* a, int n) {
    printf("\n  [ Quick Sort ]\n");
    printf("  Pick a pivot (last element, Lomuto scheme), partition so\n");
    printf("  all elements <= pivot are left of it, then recurse.\n\n");
    printf("  Initial : "); sb_printArr(a, n);

    sb_qs_comps = 0; sb_qs_swaps = 0;
    sb_quickRec(a, 0, n - 1);

    printf("  Sorted  : "); sb_printArr(a, n);
    printf("  (Quick Sort is recursive; partitions happen internally.)\n");
    printf("\n  Comparisons : %d  |  Swaps : %d\n", sb_qs_comps, sb_qs_swaps);
}



static void runSorterBot() {
    char buf[1024];

    while (true) {
        printf("\n");
        sb_line();
        printf("  SORTER BOT\n");
        sb_line();
        printf("  Choose a sorting algorithm:\n\n");
        printf("    1) Bubble Sort     -- O(n^2)       adjacent-swap passes\n");
        printf("    2) Selection Sort  -- O(n^2)       find minimum each pass\n");
        printf("    3) Insertion Sort  -- O(n^2)       build sorted prefix\n");
        printf("    4) Merge Sort      -- O(n log n)   divide and conquer\n");
        printf("    5) Quick Sort      -- O(n log n)   pivot partitioning\n");
        printf("    0) Back to main menu\n\n");
        sb_line();
        printf("  Choice: ");
        fflush(stdout);

        if (!fgets(buf, sizeof(buf), stdin)) return;
        int bl = (int)strlen(buf);
        while (bl > 0 && (buf[bl-1] == '\n' || buf[bl-1] == '\r')) buf[--bl] = '\0';

        int choice = atoi(buf);

        if (choice == 0) {
            printf("\n  Returning to main menu...\n\n");
            return;
        }
        if (choice < 1 || choice > 5) {
            printf("\n  Invalid choice. Please enter 1-5 (or 0 to go back).\n");
            continue;
        }

        
        int n = 0;
        while (true) {
            printf("\n  How many numbers to sort? (2 - 1024): ");
            fflush(stdout);
            if (!fgets(buf, sizeof(buf), stdin)) return;
            n = atoi(buf);
            if (n >= 2 && n <= 1024) break;
            printf("  Please enter a value between 2 and 1024.\n");
        }

        
        int* arr = new int[n];
        printf("\n  Enter %d integers (space/comma separated, multi-line ok):\n  > ", n);
        fflush(stdout);

        int filled = 0;
        while (filled < n) {
            if (!fgets(buf, sizeof(buf), stdin)) break;
            char* tok = strtok(buf, " ,\t\r\n");
            while (tok && filled < n) {
                arr[filled++] = atoi(tok);
                tok = strtok(nullptr, " ,\t\r\n");
            }
            if (filled < n) {
                printf("  (%d/%d) continue: ", filled, n);
                fflush(stdout);
            }
        }

       
        printf("\n");
        sb_line();
        switch (choice) {
            case 1: sb_bubbleSort   (arr, n); break;
            case 2: sb_selectionSort(arr, n); break;
            case 3: sb_insertionSort(arr, n); break;
            case 4: sb_mergeSort    (arr, n); break;
            case 5: sb_quickSort    (arr, n); break;
        }
        sb_line();

        delete[] arr;

        
        printf("\n  Sort again? (y/n): ");
        fflush(stdout);
        if (!fgets(buf, sizeof(buf), stdin)) return;
        if (buf[0] != 'y' && buf[0] != 'Y') {
            printf("\n  Returning to main menu...\n\n");
            return;
        }
    }
}