#include <stdio.h>

void merge(int A[], int p, int q, int r)
{
    int i=p, j=q+1, k=p;
    int temp[50];

    while(i<=q && j<=r)
    {
        if(A[i] <= A[j])
            temp[k++] = A[i++];
        else
            temp[k++] = A[j++];
    }

    while(i<=q)
        temp[k++] = A[i++];

    while(j<=r)
        temp[k++] = A[j++];

    for(i=p;i<=r;i++)
        A[i] = temp[i];
}

void mergesort(int A[], int p, int r)
{
    int q;

    if(p < r)
    {
        q = (p+r)/2;

        mergesort(A,p,q);
        mergesort(A,q+1,r);
        merge(A,p,q,r);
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

    mergesort(A,0,n-1);

    printf("Sorted array:\n");

    for(i=0;i<n;i++)
        printf("%d ",A[i]);

    return 0;
}
