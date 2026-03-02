# Parallel Sorting - Merge Sort Approach

## Program File
`sort.c`

## Concept
This program demonstrates **parallel sorting** using the **Merge Sort** algorithm. It implements a true merge sort where each process performs merge sort on its local data, and the final merge combines all sorted chunks.

## Algorithm Steps
1. **Data Distribution**:
   - Root reads CSV data into records
   - Data is manually distributed to all processes

2. **Local Merge Sort**:
   - Each process performs **merge sort** on its local chunk
   - Merge sort is a divide-and-conquer algorithm that divides the array, sorts halves, and merges them

3. **Gathering Sorted Chunks**:
   - Each process sends its sorted chunk to rank 0

4. **Final Global Merge Sort**:
   - Rank 0 performs merge sort on all collected records
   - Outputs the fully sorted data

## Merge Sort Implementation
```c
void merge(Record *arr, int left, int mid, int right)
void merge_sort(Record *arr, int left, int right)
```

The merge function combines two sorted halves into a single sorted array.

## Comparison with Sorting-1 (quicksort)
| Aspect | Sorting-1 | Sorting-2 |
|--------|-----------|-----------|
| Algorithm | Quicksort (qsort) | Merge Sort |
| Time Complexity | O(n log n) avg | O(n log n) |
| Space | In-place | Requires extra space |
| Stability | Not stable | Stable |

## Compilation & Execution
```bash
mpicc sort.c -o a.out
mpirun --allow-run-as-root -np 4 ./a.out
```

## Input File
Requires `club_events_2025.csv`

## Expected Output
Sorted CSV by participants count (ascending)

## Key Learning Points
- Merge sort guarantees O(n log n) worst-case complexity
- Merge operation requires extra memory
- Stable sorting preserves order of equal elements
- Shows implementation of classic merge sort in C
- Demonstrates distributed sorting with gathering to root
