#include <iostream>
#include <vector>
#include <random>
#include <chrono>

using namespace std;

const int TABLE_ROW = 15;
const int TABLE_COL = 8;

int getPrime();
void printTable(int[TABLE_ROW][TABLE_COL]);


int main() {                                    
    int p = getPrime();
    int q = getPrime();

    cout << "p = " << p << ", q = " << q << endl;

    return 0;
}

/*
    Generates list of primes up to 450 with 8 by 15 array.
    Uses Prime Number Sieve algorithm.
    Returns one of the generated primes randomly over 100 under 450.
*/
int getPrime() {
    int k[TABLE_COL] = {1, 7, 11, 13, 17, 19, 23, 29};
    int table[TABLE_ROW][TABLE_COL];
    vector<int> primesOver100;

    // write possible primes in 2D array
    for (int j = 0; j < TABLE_ROW; j++) {
        for (int col = 0; col < TABLE_COL; col++) {
            table[j][col] = (30 * j) + k[col];
        }
    }

    // delete with Eratosthenes method
    // i will mark a deleted value cell -1
    for (int j = 1; j < TABLE_ROW; j++) {
        for (int col = 0; col < TABLE_COL; col++) {
            for (int i = 1; i < 8; i++) {
                int p = table[j][col];
                if (p % k[i] == 0) {
                    table[j][col] = -1;
                }

                // if its a prime over 100, adding it to my list of primes over 100
                if (p != -1 && p > 100) {
                    primesOver100.push_back(p);
                }
            }
        }
    }

    random_device rd; // random number engine in C++11
    mt19937 gen(rd()); // generates pseudo-random values
    uniform_int_distribution<int> dist(0, primesOver100.size() - 1); // defining range
    int randomIndex = dist(gen); // generating random index
    int randomPrime = primesOver100[randomIndex]; // getting element at random index

    return randomPrime;
}

void printTable(int table[TABLE_ROW][TABLE_COL]) {
    for (int row = 0; row < TABLE_ROW; row++) {
        for (int col = 0; col < TABLE_COL; col++) {
            cout << table[row][col] << "   ";
        }
        cout << endl;
    }
}