#include<bits/stdc++.h>
using namespace std;

int CoinChange(int size, vector<char> &items, vector<int> &coins, int amount)
{
    vector<vector<int>> table(size+1, vector<int>(amount+1, INT_MAX-1));

    for(int i=1; i<=size; i++)
    {
        table[i][0] = 0;   // zero coins needed to make amount 0
    }

    for(int i=1; i<=size; i++)
    {
        for(int j=1; j<=amount; j++)
        {
            if(j >= coins[i-1])
            {
                table[i][j] = min(table[i-1][j], 1 + table[i][j - coins[i-1]]);
            }
            else
            {
                table[i][j] = table[i-1][j];
            }
        }
    }

    int remaining = amount;
    cout << "Chosen coins: ";

    for(int i = size; i > 0 && remaining > 0; )
    {
        if(table[i][remaining] == table[i-1][remaining])
        {
            i--;   // this coin denomination wasn't used at this step
        }
        else
        {
            cout << coins[i-1] << " ";
            remaining -= coins[i-1];
        }
    }
    cout << endl;

    return table[size][amount];
}

int main()
{
    int size;
    cout << "Enter the size: ";
    cin >> size;

    vector<char> items(size);
    vector<int> coins(size);
    for(int i=0; i<size; i++)
    {
        cout << "Enter the item number-" << i+1 << ":";
        cin >> items[i];

        cout << "Enter the coins of-" << i+1 << ":";
        cin >> coins[i];
    }

    int amount;
    cout << "Enter the amount: ";
    cin >> amount;

    int result = CoinChange(size, items, coins, amount);
    cout << "Minimum coins needed: " << result << endl;

    return 0;
}