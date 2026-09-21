#include <iostream>
#include <string>
#include <cmath>

using namespace std;

string encrypt(string);
string decrypt(string);
string expand(string);
string XOR(string, string);
int binary_to_int(string);

const string S1_lookup[2][8] = {
	{"101", "010", "001", "110", "011", "100", "111", "000"},
	{"001", "100", "110", "010", "000", "111", "101", "011"}
};

const string S2_lookup[2][8] = {
	{"100", "000", "110", "101", "111", "001", "011", "010"},
	{"101", "011", "000", "111", "110", "010", "001", "000"}
};

const string key = "111000111";
const string K1 = key.substr(0, 8);

/*
	Main will test Simplified DES alogrithm implementation
	with plaintext: L0R0 = 100010110101 and key: K = 111000111
*/
int main() {
	const string plaintext = "100010110101";
	cout << "Part 1: Encryption" << endl;
	cout << "Plaintext, L0R0, is " << plaintext << endl;
	string encrypted = encrypt(plaintext);
	cout << "ciphertext, R1L1, is " << encrypted << endl << endl;

	cout << "----------------------------------" << endl;

	cout << "ciphertext, R1L1, is " << encrypted << endl << endl;
	string decrypted = decrypt(encrypted);
	cout << "Plaintext, L0R0, is " << decrypted << endl << endl;

	return 0;
}

/*
	encrypt plaintext to obtain ciphertext C = R1L1 using S-DES
	so it will only run 1 round
*/
string encrypt(string plaintext) {
	string L0 = plaintext.substr(0, 6);
	string R0 = plaintext.substr(6, 12);

	cout << "L0 is " << L0 << endl;
	cout << "R0 is " << R0 << endl;
	cout << "K1 is " << K1 << endl << endl;

	string E_R0 = expand(R0);
	string E_R0_XOR_K1 = XOR(E_R0, K1);

	cout << "E(R0) is " << E_R0 << endl;
	cout << "E(R0) XOR K1 is " << E_R0_XOR_K1 << endl;

	string first_half = E_R0_XOR_K1.substr(0, 4);
	string second_half = E_R0_XOR_K1.substr(4, 8);

	int first_half_row = binary_to_int(first_half.substr(0, 1));
	int first_half_col = binary_to_int(first_half.substr(1, 4));
	int second_half_row = binary_to_int(second_half.substr(0, 1));
	int second_half_col = binary_to_int(second_half.substr(1, 4));

	cout << "S1 box returns " << S1_lookup[first_half_row][first_half_col] << ", and S2 box returns " << S2_lookup[second_half_row][second_half_col] << endl << endl;

	string f_R0_K1 = S1_lookup[first_half_row][first_half_col] + S2_lookup[second_half_row][second_half_col];

	cout << "f(R0, K1) is " << f_R0_K1 << endl;
	
	string L1 = R0;
	string R1 = XOR(L0, f_R0_K1);
	
	cout << "L1 is " << L1 << ", and R1 is " << R1 << endl;

	string ciphertext = R1 + L1;

	return ciphertext;
}

/*
	decrypt ciphertext to obtain plaintext L0R0 back using S-DES
*/
string decrypt(string ciphertext) {
	string L1 = ciphertext.substr(6, 12);
	string R1 = ciphertext.substr(0, 6);

	cout << "L1 is " << L1 << endl;
	cout << "R1 is " << R1 << endl;
	cout << "K1 is " << K1 << endl << endl;

	string R0 = L1;
	string E_R0 = expand(R0);
	string E_R0_XOR_K1 = XOR(E_R0, K1);
	cout << "E(R0) XOR K1 is " << E_R0_XOR_K1 << endl;

	string first_half = E_R0_XOR_K1.substr(0, 4);
	string second_half = E_R0_XOR_K1.substr(4, 8);

	int first_half_row = binary_to_int(first_half.substr(0, 1));
	int first_half_col = binary_to_int(first_half.substr(1, 4));
	int second_half_row = binary_to_int(second_half.substr(0, 1));
	int second_half_col = binary_to_int(second_half.substr(1, 4));

	cout << "S1 box returns " << S1_lookup[first_half_row][first_half_col] << ", and S2 box returns " << S2_lookup[second_half_row][second_half_col] << endl << endl;

	string f_R0_K1 = S1_lookup[first_half_row][first_half_col] + S2_lookup[second_half_row][second_half_col];

	cout << "f(R0, K1) is " << f_R0_K1 << endl;

	string L0 = XOR(R1, f_R0_K1);

	cout << "L0 is " << L0 << ", and R0 is " << R0 << endl;

	string plaintext = L0 + R0;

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