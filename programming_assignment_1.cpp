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
	cout << "Plaintext 'cleopatra' encrypted using affine function 7x + 8 gives " << affineCipherEncrypt("cleopatra", 7, 8);

	return 0;
}

string affineCipherDecrypt(string ciphertext, string knowntext) {
	return "";
}

string affineCipherDecrypt(string ciphertext, int alpha) {
	return "";
}

string affineCipherDecrypt(string ciphertext, int alpha, int beta) {
	return "";
}

/*
	C = ((alpha)(x)) + beta
	I will interate through each character in plaintext,
	encrypt it, and add it into a string that will be returned.
*/
string affineCipherEncrypt(string plaintext, int alpha, int beta) {
	string ciphertext = "";

	for (char c : plaintext) {
		c = toupper(c);
		int c_num = alphabet_to_num[c];
		int c_current_cipher = ((alpha * c_num) + beta) % 26;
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