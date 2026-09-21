// Name: Aryan Panchal
// Section: MW 2:20 PM - 4:00 PM
// Email: apanchal@live.esu.edu 
// Date: 09/27/2026
// Purpose: Implement encryption and decryption for Affine, Vigenere, Transposition, and Hill ciphers.

#include <iostream>
#include <unordered_map> // for storing alphabet to number and inverse table lookup
#include <string>

using namespace std;

void buildLookUpTables();
int mod26(int);
string affineCipherEncrypt(string, int, int);
string affineCipherDecrypt(string, int, int);
string affineCipherDecrypt(string, int);
string affineCipherDecrypt(string, string);

unordered_map<char, int> alphabet_to_num;
unordered_map<char, int> num_to_alphabet;
unordered_map<int, int> inverse_table;

int main() {
	buildLookUpTables();

	cout << "Affine Ciphers:" << endl;
	cout << "Plaintext 'cleopatra' encrypted using affine function 7x + 8 returns " << affineCipherEncrypt("cleopatra", 7, 8) << endl;
	cout << "Ciphertext 'MZDVEZC' encrypted using affine function 5x + 12 when decrypted returns " << affineCipherDecrypt("MZDVEZC", 5, 12) << endl;

	return 0;
}

string affineCipherDecrypt(string ciphertext, string knowntext) {
	return "";
}

string affineCipherDecrypt(string ciphertext, int alpha) {
	return "";
}

/*
	Known alpha and beta so will just use p = (a^-1)(C - b) mod 26
*/
string affineCipherDecrypt(string ciphertext, int alpha, int beta) {
	string plaintext = "";

	for (char c : ciphertext) {
		c = toupper(c);
		int c_num = alphabet_to_num[c];
		int c_current_plaintext = mod26(((inverse_table[alpha]) * (c_num - beta)));
		plaintext += num_to_alphabet[c_current_plaintext];
	}

	return plaintext;
}

/*
	C = (((alpha)(x)) + beta) mod 26
	I will interate through each character in plaintext,
	encrypt it, and add it into a string that will be returned.
*/
string affineCipherEncrypt(string plaintext, int alpha, int beta) {
	string ciphertext = "";

	for (char c : plaintext) {
		c = toupper(c);
		int c_num = alphabet_to_num[c];
		int c_current_cipher = mod26(((alpha * c_num) + beta));
		ciphertext += num_to_alphabet[c_current_cipher];
	}
	
	return ciphertext;
}

/*
	Made this into a method for abstraction.
	All alphabet lookups, I will standardize
	to be upper case regardless of what comes
	in from parameter.
*/
void buildLookUpTables() {
	int count = 0;
	for (char c = 'A'; c <= 'Z'; c++) {
		alphabet_to_num[c] = count;
		num_to_alphabet[count] = c;
		count++;
	}

	inverse_table = {
		{1, 1},
		{3, 9},
		{5, 21},
		{7, 15},
		{9, 3},
		{11, 19},
		{15, 7},
		{17, 23},
		{19, 11},
		{21, 5},
		{23, 17},
		{25, 25}
	};
}

int mod26(int num) {
	if (num > 25) {
		return num % 26;
	} else {
		while (num < 0) {
			num += 26;
		}
	}

	return num;
}