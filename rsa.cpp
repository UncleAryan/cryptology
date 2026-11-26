#include <iostream>
#include <vector>

using namespace std;

int getPrime();
void printTable(int[15][8]);


int main() {
    int prime = getPrime();

    return 0;
}

/*
    Generates list of primes up to 450 with 8 by 15 array.
    Uses Prime Number Sieve algorithm.
    Returns one of the generated primes randomly over 100 under 450.
*/
int getPrime() {
    int k[8] = {1, 7, 11, 13, 17, 19, 23, 29};
    int table[15][8];

    // write possible primes in 2D array
    for (int j = 0; j < 15; j++) {
        for (int col = 0; col < 8; col++) {
            table[j][col] = (30 * j) + k[col];
        }
    }

    // delete with Eratosthenes method
    // i will mark a deleted value cell -1
    for (int j = 1; j < 15; j++) {
        for (int col = 0; col < 8; col++) {
            for (int i = 1; i < 8; i++) {
                if (table[j][col] % k[i] == 0) {
                    table[j][col] = -1;
                }
            }
        }
    }

    

    printTable(table);

    return 0;
}

void printTable(int table[15][8]) {
    for (int row = 0; row < 15; row++) {
        for (int col = 0; col < 8; col++) {
            cout << table[row][col] << "   ";
        }
        cout << endl;
    }
}