#include <stdio.h>
#define MAX 50

int n, target;
int set[MAX];
int solution[MAX];

void printSolution() {
    printf("{ ");
    for (int i = 0; i < n; i++) {
        if (solution[i] == 1) {
            printf("%d ", set[i]);
        }
    }
    printf("}\n");
}

void sumOfSubsets(int index, int currentSum) {
    if (currentSum == target) {
        printSolution();
        return;
    }

    if (index >= n || currentSum > target) {
        return;
    }

    solution[index] = 1;
    sumOfSubsets(index + 1, currentSum + set[index]);

    solution[index] = 0;
    sumOfSubsets(index + 1, currentSum);
}

int main() {
    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &set[i]);
    }

    printf("Enter target sum: ");
    scanf("%d", &target);

    for (int i = 0; i < n; i++) {
        solution[i] = 0;
    }

    printf("\nSubsets with sum %d are:\n", target);
    sumOfSubsets(0, 0);

    return 0;
}
