#include <iostream>
#include <vector>
#include <random>

using namespace std;

const int TABLE_ROW = 15;
const int TABLE_COL = 8;

// program requirement methods:
int getPrime();
int GCD(int, int, vector<int>&);
int GCD(int, int);
void extendedEuclid(int, int, vector<int>, int&, int&);
int fastExpo(int, int, int);

// helper methods:
void printTable(int[TABLE_ROW][TABLE_COL]);
int getPhi(int, int);
int getD(int, int);
int mod(long long, int);
int chooseE(int phi);
int getRandomNumber(int, int);
int getMessage();
int encrypt(int, int, int);
int decrypt(int, int, int);

random_device rd; // random number engine in C++11
mt19937 gen(rd()); // generates pseudo-random values

int main() {   
    bool loop = true;

    while (loop) {
        int M = getMessage();
        int p = getPrime();
        int q = getPrime();
        int n = p * q;
        int phi = getPhi(p, q);
        int e = chooseE(phi);
        vector<int> multipliers;
        int gcd = GCD(e, phi, multipliers);
        int x;
        int y;
        extendedEuclid(e, phi, multipliers, x, y);
        int d = getD(x, phi);
        int C = encrypt(M, e, n);
        int M_recovered = decrypt(C, d, n);

        cout << endl << "p = " << p << endl;
        cout << "q = " << q << endl;
        cout << "n = " << n << endl;
        cout << "phi = " << phi << endl;
        cout << "e = " << e << endl;
        cout << "d = " << d << endl;
        cout << "Encrypted = " << C << endl;
        cout << "Decrypted = " << M_recovered << endl;

        cout << "Would you like to encrypt/decrypt again?" << endl;
        cout << "Y/y for yes, N/n for no: ";

        char response;
        cin >> response;
        if (response == 'N' || response == 'n') {
            loop = false;
        } 
    }

    return 0;
}

/*
    Performs RSA decryption
    Returns M = (C^d) mod n
*/
int decrypt(int C, int d, int n) {
    int M = fastExpo(C, d, n);

    return M;
}

/*
    Performs RSA encryption 
    Returns C = (M^e) mod n
*/
int encrypt(int M, int e, int n) {
    int C = fastExpo(M, e, n);

    return C;
}

int getMessage() {
    cout << "Please enter a positive integer value < 1000 to encrypt/decrypt using RSA: ";
    int M;
    cin >> M; 

    return M;
}

/*
    Returns t^b (mod n)
    Approach: Fast exponentiation algorithm that breaks exponent into binary
*/
int fastExpo(int t, int b, int n) {
    if (b == 0) {
        // base case
        return 1;
    } 

    int half = fastExpo(t, b / 2, n);
    int halfSquared = mod((long long) half * half, n);

    if (b % 2 == 0) {
        // b > 0 even
        return halfSquared;
    } else {
        // b > 0 odd
        return mod((long long) t * halfSquared, n);
    }
}

/*
    Returns an e value such that 1 < e < phi and gcd(e, phi) = 1
    Method: Keep randomly picking values between 1 and phi to find one that satisfies gcd = 1
*/
int chooseE(int phi) {
    int e = getRandomNumber(2, phi - 1);
    
    while (GCD(e, phi) != 1) {
        e = getRandomNumber(2, phi - 1);
    }

    return e;
}

/*
    Returns x mod phi
*/
int getD(int x, int phi) {
    int d = mod(x, phi);

    return d;
}

/*
    Helper method to abstract moding
*/
int mod(long long valueBeingModded, int mod) {
    long long remainder = valueBeingModded % mod;

    if (remainder < 0) {
        remainder += mod;
    }

    return (int) remainder;
}

/*
    Given integers e, f finds x, y so that e*x + f*y = gcd(e, f)
    "f" represents phi. Then d = x mod phi (d is positive) 
    Goal: Find x, y to calculate d = x mod f
*/
void extendedEuclid(int e, int f, vector<int> multipliers, int& x, int& y) {
    int old_a = 1;
    int old_b = 0;
    int new_a = 0;
    int new_b = 0;

    for (int i = multipliers.size() - 1; i > -1; i--) {
        int multiplierUsed = multipliers[i];
        new_a = old_b;
        new_b = (old_a - (multiplierUsed * old_b));
        old_b = new_b;
        old_a = new_a;
    }

    // 1 = (old_a * phi) + (old_b * e)

    x = old_b;
    y = old_a;
}

/*
	Returns gcd(e, phi) using Euclid's Algorithm
    Will keep track of an array for ExtendedEuclid
*/
int GCD(int e, int phi, vector<int>& multipliers) {
    int product = phi;
    int remainder = e;

    while (remainder != 0) {
        multipliers.push_back(product / remainder);
        int next = product % remainder;
        product = remainder; 
        remainder = next;
    }

    return product;
}

/*
    Returns GCD(e, phi) but does not care about keeping track of multipliers
*/
int GCD(int e, int phi) {
    vector<int> multipliers;

    return GCD(e, phi, multipliers);
}

/*
    Returns phi using primes p and q that form n
*/
int getPhi(int p, int q) {
    return ((p - 1)*(q - 1));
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
                if (table[j][col] % k[i] == 0) {
                    table[j][col] = -1;
                    break;
                }
            }

            // if its a prime over 100, adding it to my list of primes over 100
            if (table[j][col] != -1 && table[j][col] > 100) {
                primesOver100.push_back(table[j][col]);
            }
        }
    }

    int randomIndex = getRandomNumber(0, primesOver100.size() - 1); // getting element at random index
    int randomPrime = primesOver100[randomIndex];

    return randomPrime;
}

int getRandomNumber(int min, int max) {
    uniform_int_distribution<int> dist(min, max); // defining range
    int randomNumber = dist(gen); // generating random index

    return randomNumber;
}

void printTable(int table[TABLE_ROW][TABLE_COL]) {
    for (int row = 0; row < TABLE_ROW; row++) {
        for (int col = 0; col < TABLE_COL; col++) {
            cout << table[row][col] << "   ";
        }
        cout << endl;
    }
}