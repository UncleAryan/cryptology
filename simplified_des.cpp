#include <iostream>
#include <string>

using namespace std;

string encrypt(string, string);
string decrypt(string, string);
string expand(string);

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
	string L0 = plaintext.substr(0, 6);
	string R0 = plaintext.substr(6, 12);

	cout << "L0: " << L0 << endl;
	cout << "R0: " << R0 << endl;

	string K1 = K.substr(0, 8); // since I am only encrypting 1 round, I will hardcode the key

	string L1 = R0;
	
	cout << "E(R0): " << expand(R0) << endl;
	
	return "";
}

/*
	decrypt ciphertext to obtain plaintext L0R0 back using S-DES
*/
string decrypt(string ciphertext, string K1) {
	return "";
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