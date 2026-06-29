#include <stdio.h>
#include <stdlib.h>

// Comparison function for qsort to sort in ascending order  
int compare(const void* a, const void* b){
    return (*(int*)a - *(int*)b);
}

// Function to find two numbers in array that sum to "k" using two-pointer technique 
void findTwoNums(int arr[], int num, int k){
    
    // Sort the array given by user
    qsort(arr, num, sizeof(int), compare);
    
    // Pointers: left (at start), right (at end)
    int left=0;
    int right= num-1;
    
    // Loop until pointers met
    while(left<right){
        int sum = arr[left] +arr[right];
        // If some matches "k", print the numbers
        if(sum==k){
            printf("Success!\n");
            printf("arr[%d] = %d \n", left, arr[left]);
            printf("arr[%d] = %d \n", right, arr[right]);
            printf("Sum = %d", sum);
            return;
        }
        // If some is < k, move the left pointer to the right
        else if(sum<k){
            left++;
        }
        // If some is > k, move the right pointer to the left
        else{
            right--;
        }
    }
    // If no pair is found
    printf("Fail");
}
// Function to find subsets that add to "k"
void findSubsets(int arr[], int num, int index, int subset[], int subsetSize, int sum, int k, int *found){
    // If the subset with required sum is found
    if(sum==k){
        printf("Success\n");
        
        for(int i=0; i<subsetSize; i++){
            printf("arr[%d] = %d \n", i, subset[i]);
        }
        
        printf("Sum = %d\n\n", k);
        // At least one subset has been found
        *found =1;
        return;
    }
    // If sum > k or all elements have been considered
    if(sum>k || index >= num){
        return;
    }
    // Include the current element in the subset
    subset[subsetSize] = arr[index];
    
    // Recursion
    findSubsets(arr, num, index + 1, subset, subsetSize + 1, sum+arr[index], k, found );
    
    // Recursion
    findSubsets(arr, num, index + 1, subset, subsetSize,sum, k, found );
}
// Function to find any number of numbers that adds to "k"
void findAnyNums(int arr[], int num, int k){
    
    // Sorting
    qsort(arr, num, sizeof(int), compare);
    
    int subset[100];
    int found = 0;
    
    findSubsets(arr, num, 0, subset, 0, 0, k, &found);
    // If no subset is found
    if(!found){
        printf("\nFail\n\n");
    }
}

int main() {
    int num,k,choice;
    
    // Length of the array
    printf("Enter the number of elements to store in array: ");
    scanf("%d", &num);
    
    int arr[num];
    printf("Enter the array elements: ");
    for(int i=0; i<num; i++){
        scanf("%d", &arr[i]);
    }
    
    printf("Enter the target sum k: ");
    scanf("%d", &k);
    
    while(1){
    // Menu with switch statement
    printf("\nChoose a method\n");
    printf("1. Find Two Numbers\n");
    printf("2. Find any number of Numbers\n");
    printf("3. Exit the program\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    
    switch(choice) {
        case 1:
            findTwoNums(arr, num, k);
            printf("\n");
            break;
        case 2:
            findAnyNums(arr, num, k);
            printf("\n");
            break;
        case 3:
            return 0;
        default:
            printf("Invalid choice. Please enter 1 or 2.\n");
            break;
    }
    }
    return 0;
}