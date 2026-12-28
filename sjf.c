#include <stdio.h>
#include <limits.h>

int main()
{
    int i, n;
    printf("Enter number of processes (n): ");
    scanf("%d", &n);

    int at[n], bt[n], ct[n], tat[n], wt[n], rt[n], st[n], done[n];

    for(i = 0; i < n; i++)
    {
        printf("Enter Arrival Time and Burst Time for Process P%d: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
        done[i] = 0;
    }

    int time = 0, completed = 0;
    float avgwt = 0, avgtat = 0;

    while(completed < n)
    {
        int min = INT_MAX;
        int pos = -1;

        for(i = 0; i < n; i++)
        {
            if(at[i] <= time && done[i] == 0)
            {
                if(bt[i] < min || (bt[i] == min && at[i] < at[pos]))
                {
                    min = bt[i];
                    pos = i;
                }
            }
        }

        if(pos == -1)
        {
            time++;
        }
        else
        {
            st[pos] = time;
            ct[pos] = st[pos] + bt[pos];
            tat[pos] = ct[pos] - at[pos];
            wt[pos] = tat[pos] - bt[pos];
            rt[pos] = st[pos] - at[pos];

            time = ct[pos];
            done[pos] = 1;
            completed++;

            avgwt += wt[pos];
            avgtat += tat[pos];
        }
    }

    printf("\nProcess\tAT\tBT\tCT\tTAT\tWT\tRT\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               i + 1, at[i], bt[i], ct[i], tat[i], wt[i], rt[i]);
    }

    printf("\nAverage Waiting Time = %.2f", avgwt / n);
    printf("\nAverage Turnaround Time = %.2f\n", avgtat / n);

    return 0;
}

