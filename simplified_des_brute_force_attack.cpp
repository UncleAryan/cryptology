#include <iostream>
#include <string>
#include <cmath>
#include <bitset>
#include <chrono> // for measuring time

using namespace std;
using namespace std::chrono;

string encrypt(string, string);
string decrypt(string, string);
string expand(string);
string XOR(string, string);
int binary_to_int(string);
void displayKnownPair();
void searchAllPossibleKeys();
string twoRoundEncryption(string, string);

const string S1_lookup[2][8] = {
	{"101", "010", "001", "110", "011", "100", "111", "000"},
	{"001", "100", "110", "010", "000", "111", "101", "011"}
};

const string S2_lookup[2][8] = {
	{"100", "000", "110", "101", "111", "001", "011", "010"},
	{"101", "011", "000", "111", "110", "010", "001", "100"}
};

const string K = "111000111";
const string K1 = K.substr(0, 8);
const string K2 = K.substr(1, 8);
const string plaintext = "100010110101";
const string ciphertext = "001101001010"; // obtained from running 2-round S-DES encryption

int main() {
	displayKnownPair();

	auto start = high_resolution_clock::now();
	searchAllPossibleKeys();
	auto stop = high_resolution_clock::now();

	auto duration = duration_cast<milliseconds>(stop - start);

	cout << endl << "Time taken to test all keys: " << duration.count() << " milliseconds" << endl;

	return 0;
}

/*
	Searches 2^9 = 512 possibe keys using 9-bit key length until a key encrypts plaintext to match known ciphertext
*/
void searchAllPossibleKeys() {
	string recoveredKey = "";

	for (int key = 0; key < 512; key++) {
		string binaryString = bitset<9>(key).to_string();
		cout << "Encrypting 2-rounds with key = " << binaryString << endl;
		string generatedCiphertext = twoRoundEncryption(plaintext, binaryString);
		cout << "Ciphertext = " << generatedCiphertext << endl << endl;
		if (generatedCiphertext == ciphertext) {
			recoveredKey = binaryString;
			cout << "=====================================" << endl;
			cout << "CIPHERTEXT MATCHES PAIR. KEY FOUND." << endl << endl;
			cout << "=====================================" << endl;
		}
	}

	cout << "Recovered key = " << recoveredKey << endl;	
}

void displayKnownPair() {
	string L1R1 = encrypt(plaintext, K1);
	string L2R2 = encrypt(L1R1, K2);
	
	cout << "Round 1 Encryption: " << L1R1 << endl;
	cout << "Round 2 Encryption: " << L2R2 << endl;

	string R2L2 = L2R2.substr(6, 6) + L2R2.substr(0, 6);

	cout << "Ciphertext: " << R2L2 << endl << endl;

	string R1L1 = decrypt(R2L2, K2);
	string R0L0 = decrypt(R1L1, K1);

	cout << "Round 2 Decryption: " << R1L1 << endl;
	cout << "Round 1 Decryption: " << R0L0 << endl;

	string L0R0 = R0L0.substr(6, 6) + R0L0.substr(0, 6);

	cout << "Plaintext: " << L0R0 << endl << endl;

	cout << "Known pair -> (P, C) = (" << L0R0 << ", " << R2L2 << ")" << endl;   
}

/*
	Runs 2-rounds of S-DES encryption on given plaintext and a provided key, returns ciphertext.
*/
string twoRoundEncryption(string plaintext, string key) {
	string K1 = key.substr(0, 8);
	string K2 = key.substr(1, 8);

	string L1R1 = encrypt(plaintext, K1);
	string L2R2 = encrypt(L1R1, K2);
	
	string R2L2 = L2R2.substr(6, 6) + L2R2.substr(0, 6);

	return R2L2;
}

/*
	encrypt plaintext to obtain ciphertext C using round key with S-DES
	L0, R0 are old left and right. L1, R1 are new left and right
*/
string encrypt(string plaintext, string roundKey) {
	string L0 = plaintext.substr(0, 6);
	string R0 = plaintext.substr(6, 6);

	string E_R0 = expand(R0);
	string E_R0_XOR_K = XOR(E_R0, roundKey);

	string first_half = E_R0_XOR_K.substr(0, 4);
	string second_half = E_R0_XOR_K.substr(4, 4);

	int first_half_row = binary_to_int(first_half.substr(0, 1));
	int first_half_col = binary_to_int(first_half.substr(1, 3));
	int second_half_row = binary_to_int(second_half.substr(0, 1));
	int second_half_col = binary_to_int(second_half.substr(1, 3));

	string f_R0_K = S1_lookup[first_half_row][first_half_col] + S2_lookup[second_half_row][second_half_col];
	
	string L1 = R0;
	string R1 = XOR(L0, f_R0_K);

	string ciphertext = L1 + R1;

	return ciphertext;
}

/*
	decrypt ciphertext to obtain plaintext P using round key with S-DES
*/
string decrypt(string ciphertext, string roundKey) {
	string L1 = ciphertext.substr(6, 6);
	string R1 = ciphertext.substr(0, 6);

	string R0 = L1;
	string E_R0 = expand(R0);
	string E_R0_XOR_K = XOR(E_R0, roundKey);

	string first_half = E_R0_XOR_K.substr(0, 4);
	string second_half = E_R0_XOR_K.substr(4, 4);

	int first_half_row = binary_to_int(first_half.substr(0, 1));
	int first_half_col = binary_to_int(first_half.substr(1, 3));
	int second_half_row = binary_to_int(second_half.substr(0, 1));
	int second_half_col = binary_to_int(second_half.substr(1, 3));

	string f_R0_K = S1_lookup[first_half_row][first_half_col] + S2_lookup[second_half_row][second_half_col];

	string L0 = XOR(R1, f_R0_K);

	string plaintext = R0 + L0;

	return plaintext;
}
	

/*
	Didn't know if there was an easier way to convert binary to int
	so wrote a simple method (my binary is handled as a string for simplicity). 
	The power is length of binary as it will range from [0, binary.length() - 1]
*/
int binary_to_int(string binary) {
	int power = 0;
	int output = 0;

	for (int i = binary.length() - 1; i >= 0; i--) {
		if (binary[i] == '1') {
			output += (int)pow(2, power);
		}
		power++;
	}

	return output;
}

/*
	Runs the exclusive OR operation on E(R0) and K1.
	My alorithm is just run a for loop since var1 
	and var 2 length is always same.
*/
string XOR(string var1, string var2) {
	string output = "";

	for (int i = 0; i < var1.length(); i++) {
		if (var1[i] == var2[i]) {
			output += "0";
		} else {
			output += "1";
		}
	}

	return output;
}

string expand(string input) {
	string output = input.substr(0, 2); // take first 2 bits
	output += input[3]; // put fourth bit in third pos
	output += input[2]; // put third bit in fourth pos
	output += input[3]; // put fourth bit in fifth pos
	output += input[2]; // put third bit in sixth pos
	output += input.substr(4, 6); // add on the last 2 bits
	return output;
}