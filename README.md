Problem

Sort a set of integer records with Merge Sort and Quick Sort and count the comparisons made by each. Then merge a new batch of already-sorted records into the sorted array without sorting everything again.

Approach
Merge Sort: split the array at the middle, sort both halves, merge them.
Quick Sort: last element as pivot.
Both count element comparisons.
The new sorted batch is merged with the sorted array in one pass

Sample Output
Merge Sort: 1 2 3 4 5 6 7 9
Quick Sort: 1 2 3 4 5 6 7 9
Merge Comparisons: 16
Quick Comparisons: 15
Updated Array: 0 1 2 2 3 4 5 6 7 8 9 10
