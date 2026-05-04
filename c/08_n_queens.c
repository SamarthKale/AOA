#include <stdio.h>
#include <stdlib.h>

int x[50];
int count = 0;
int N, maxSolutions;

int isSafe(int k, int i) {
    for (int j = 0; j < k; j++) {
        if (x[j] == i || abs(x[j] - i) == abs(j - k))
            return 0;
    }
    return 1;
}

void nQueens(int k) {
    if (count >= maxSolutions) return;

    for (int i = 0; i < N; i++) {
        if (isSafe(k, i)) {
            x[k] = i;

            if (k == N - 1) {
                for (int j = 0; j < N; j++)
                    printf("%d ", x[j] + 1);
                printf("\n");

                count++;
                if (count >= maxSolutions) return;
            } else {
                nQueens(k + 1);
            }
        }
    }
}

int main() {
    printf("Enter number of queens: ");
    scanf("%d", &N);

    printf("Enter number of solutions to print: ");
    scanf("%d", &maxSolutions);

    nQueens(0);

    if (count == 0)
        printf("No solutions found.\n");

    return 0;
}
