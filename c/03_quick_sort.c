#include <stdio.h>

void quicksort(int A[], int p, int r);
int partition(int A[], int p, int r);

int partition(int A[], int p, int r)
{
    int x = A[r];
    int i = p - 1;
    int j, temp;

    for(j=p;j<=r-1;j++)
    {
        if(A[j] <= x)
        {
            i++;
            temp = A[i];
            A[i] = A[j];
            A[j] = temp;
        }
    }

    temp = A[i+1];
    A[i+1] = A[r];
    A[r] = temp;

    return i+1;
}

void quicksort(int A[], int p, int r)
{
    int q;

    if(p < r)
    {
        q = partition(A,p,r);

        quicksort(A,p,q-1);
        quicksort(A,q+1,r);
    }
}

int main()
{
    int A[50], n, i;

    printf("Enter number of elements: ");
    scanf("%d",&n);

    printf("Enter elements:\n");

    for(i=0;i<n;i++)
        scanf("%d",&A[i]);

    quicksort(A,0,n-1);

    printf("Sorted array:\n");

    for(i=0;i<n;i++)
        printf("%d ",A[i]);

    return 0;
}
