#include <stdio.h>

int main()
{
    int n,i,j;
    float W[20], V[20], cost[20];
    float M, SW=0, SP=0, frac;

    printf("Enter number of items: ");
    scanf("%d",&n);

    printf("Enter Profit and Weight:\n");

    for(i=0;i<n;i++)
    {
        scanf("%f %f",&V[i],&W[i]);
        cost[i] = V[i]/W[i];
    }

    for(i=0;i<n-1;i++)
    {
        for(j=i+1;j<n;j++)
        {
            if(cost[i] < cost[j])
            {
                float temp;

                temp=cost[i]; cost[i]=cost[j]; cost[j]=temp;
                temp=V[i]; V[i]=V[j]; V[j]=temp;
                temp=W[i]; W[i]=W[j]; W[j]=temp;
            }
        }
    }

    printf("Enter knapsack capacity: ");
    scanf("%f",&M);

    i=0;

    while(i<n)
    {
        if(SW + W[i] <= M)
        {
            SW += W[i];
            SP += V[i];
        }
        else
        {
            frac = (M-SW)/W[i];
            SW += W[i]*frac;
            SP += V[i]*frac;
            break;
        }

        i++;
    }

    printf("Maximum Profit = %.2f",SP);

    return 0;
}
