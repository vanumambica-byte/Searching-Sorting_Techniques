#include <stdio.h>
#include <stdlib.h>


/* ---------- Utility Functions ---------- */
void displayArray(int arr[], int n) {
	int i;
    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

/* ---------- Search Algorithms ---------- */
int linearSearch(int arr[], int n, int key) {
	int i;
    for (i = 0; i < n; i++)
        if (arr[i] == key)
            return i;
    return -1;
}

int binarySearch(int arr[], int n, int key) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid] == key)
            return mid;
        else if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

/* ---------- Sorting Algorithms ---------- */
void bubbleSort(int arr[], int n) {
	int i,j;
    for ( i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
}

void insertionSort(int arr[], int n) {
	int i;
    for (i = 1; i < n; i++) {
        int key = arr[i], j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void selectionSort(int arr[], int n) {
	int i,j;
    for (i = 0; i < n - 1; i++) {
        int min = i;
        for (j = i + 1; j < n; j++)
            if (arr[j] < arr[min])
                min = j;
        int temp = arr[min];
        arr[min] = arr[i];
        arr[i] = temp;
    }
}

/* Quick Sort */
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    int j;
    for ( j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            int t = arr[i];
            arr[i] = arr[j];
            arr[j] = t;
        }
    }
    int t = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = t;
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

/* Merge Sort */
void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    int L[n1], R[n2];
int i = 0, j = 0, k = l;
    for ( i = 0; i < n1; i++) L[i] = arr[l + i];
    for ( j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    
    while (i < n1 && j < n2)
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

/* Radix Sort */
int getMax(int arr[], int n) {
    int max = arr[0];
    int i;
    for ( i = 1; i < n; i++)
        if (arr[i] > max)
            max = arr[i];
    return max;
}

void countingSort(int arr[], int n, int exp) {
    int output[n], count[10] = {0};
    int i;

    for ( i = 0; i < n; i++)
        count[(arr[i] / exp) % 10]++;

    for ( i = 1; i < 10; i++)
        count[i] += count[i - 1];

    for ( i = n - 1; i >= 0; i--) {
        int idx = (arr[i] / exp) % 10;
        output[count[idx] - 1] = arr[i];
        count[idx]--;
    }

    for ( i = 0; i < n; i++)
        arr[i] = output[i];
}

void radixSort(int arr[], int n) {
    int max = getMax(arr, n);
    int exp;
    for ( exp = 1; max / exp > 0; exp *= 10)
        countingSort(arr, n, exp);
}

/* ---------- Main Program ---------- */
int main() {
	int i,n, searchChoice, sortChoice, key, index;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid array size.\n");
        return 1;
    }

    int arr[n];

    printf("Enter %d elements:\n", n);
    for ( i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    printf("\nInitial Array:\n");
    displayArray(arr, n);

    printf("\nChoose Search Method:\n");
    printf("1. Linear Search\n");
    printf("2. Binary Search\n");
    printf("Enter choice: ");
    scanf("%d", &searchChoice);

    if (searchChoice < 1 || searchChoice > 2) {
        printf("Invalid search choice.\n");
        return 1;
    }

    if (searchChoice == 2) {
        printf("\nChoose Sorting Algorithm:\n");
        printf("1. Bubble Sort\n");
        printf("2. Insertion Sort\n");
        printf("3. Selection Sort\n");
        printf("4. Quick Sort\n");
        printf("5. Radix Sort\n");
        printf("6. Merge Sort\n");
        printf("Enter choice: ");
        scanf("%d", &sortChoice);

        switch (sortChoice) {
    case 1: bubbleSort(arr, n); break;
    case 2: insertionSort(arr, n); break;
    case 3: selectionSort(arr, n); break;
    case 4: quickSort(arr, 0, n - 1); break;
    case 5: radixSort(arr, n); break;
    case 6: mergeSort(arr, 0, n - 1); break;
    default:
        printf("Invalid sorting choice.\n");
        return 1;


        }

        printf("\nArray After Sorting:\n");
        displayArray(arr, n);
    }

    printf("\nEnter element to search: ");
    scanf("%d", &key);

    if (searchChoice == 1)
        index = linearSearch(arr, n, key);
    else
        index = binarySearch(arr, n, key);

    if (index != -1)
        printf("Element found at index %d.\n", index);
    else
        printf("Element not found.\n");

    return 0;
}

