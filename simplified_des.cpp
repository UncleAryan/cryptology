#include <iostream>
#include <string>

using namespace std;

string encrypt(string, string);
string decrypt(string, string);
string expand(string);
string XOR(string, string);

/*
	Main will test Simplified DES alogrithm implementation
	with plaintext: L0R0 = 100010110101 and key: K = 111000111
*/
int main() {
	string plaintext = "100010110101";
	string key = "111000111";

	string encrypted = encrypt(plaintext, key);
	

	return 0;
}

/*
	encrypt plaintext to obtain ciphertext C = R1L1 using S-DES
	so it will only run 1 round
*/
string encrypt(string plaintext, string K) {
	cout << "Part 1: Encryption" << endl;
	cout << "Plaintext, L0R0, is " << plaintext << endl;

	string L0 = plaintext.substr(0, 6);
	string R0 = plaintext.substr(6, 12);
	string K1 = K.substr(0, 8); // since its only 1 round, I hardcoded key (first 8 bits out of 9)

	cout << "L0 is " << L0 << endl;
	cout << "R0 is " << R0 << endl;
	cout << "K1 is " << K1 << endl << endl;

	string E_R0 = expand(R0);
	string E_R0_XOR_K1 = XOR(E_R0, K1);

	cout << "E(R0) is " << E_R0 << endl;
	cout << "E(R0) XOR K1 is " << E_R0_XOR_K1 << endl;

	return "";
}

/*
	decrypt ciphertext to obtain plaintext L0R0 back using S-DES
*/
string decrypt(string ciphertext, string K1) {
	return "";
}

/*
	Runs the exclusive OR operation on E(R0) and K1
	My alorithm is just run a for loop since they are both 8 bits
*/
string XOR(string expanded_R, string key) {
	string output = "";

	for (int i = 0; i < 8; i++) {
		if (expanded_R[i] == key[i]) {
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