#include <iostream>
#include <string>
#include <cmath>
#include <vector>

using namespace std;

string encrypt(string, string);
string decrypt(string, string);
string expand(string);
string XOR(string, string);
int binary_to_int(string);

string ecbEncryption(string, string);
string ecbDecryption(string, string);

string cbcEncryption(string, string, string);
string cbcDecryption(string, string, string);

void displayECB();
void displayCBC();
void displayAvalancheEffect();

const string S1_lookup[2][8] = {
	{"101", "010", "001", "110", "011", "100", "111", "000"},
	{"001", "100", "110", "010", "000", "111", "101", "011"}
};

const string S2_lookup[2][8] = {
	{"100", "000", "110", "101", "111", "001", "011", "010"},
	{"101", "011", "000", "111", "110", "010", "001", "100"}
};

const string P1_12 = "100010110101";
const string P2_12 = "011100100110";

const string P1_48 = "110011001100110011001100110011001100110011001100";
const string P2_48 = "110011001100100011001100110011001100110011001100";

int main() {
	displayECB();
	displayCBC();
	displayAvalancheEffect();

	return 0;
}

void displayAvalancheEffect() {
	string IV = "111000111000";
	string K = "010011001";

	cout << "=== Avalanche Effect ===" << endl;
	cout << "P1 = " << P1_48 << ", P2 = " << P2_48 << ", K = " << K << ", IV = " << IV << endl << endl;
	
	// sending in 12 bits in 4 batches to CBC for C1, C2
	string C1 = "";
	string C1_prev = "";
	string C2 = "";
	string C2_prev = "";

	int chunk = 12;
	for (int i = 0; i < 48; i += chunk) {
		if (i == 0) {
			C1 += cbcEncryption(P1_48.substr(i, chunk), IV, K);
			C1_prev = C1;
			C2 += cbcEncryption(P2_48.substr(i, chunk), IV, K);
			C2_prev = C2;
		} else {
			C1 += cbcEncryption(P1_48.substr(i, chunk), C1_prev, K);
			C1_prev = C1.substr(i, chunk);
			C2 += cbcEncryption(P2_48.substr(i, chunk), C2_prev, K);
			C2_prev = C2.substr(i, chunk);
		}
	}

	cout << "Encryption:" << endl;
	cout << "C1 = EK(P1 XOR IV) = EK(" << P1_48 << " XOR " << IV << ") = " << C1 << endl;
	cout << "C2 = EK(P2 XOR C1) = EK(" << P2_48 << " XOR " << C1 << ") = " << C2 << endl;
	cout << "(C1, C2) = (" << C1 << ", " << C2 << ")" << endl << endl;

	cout << "Comparison: C1 & C2" << endl;
	vector<int> diffIndices;
	for (int i = 0; i < 48; i++) {
		if (C1.substr(i, 1) != C2.substr(i, 1)) {
			diffIndices.push_back(i);
		}
	}

	cout << "Bits at following indices differ: ";
	for (int i = 0; i < diffIndices.size(); i++) {
		if (i == diffIndices.size() - 1) {
			cout << diffIndices[i] << endl << endl;
		} else {
			cout << diffIndices[i] << ", ";
		}
	}

	cout << "Analysis: " << endl;
	cout << "1 bit change in plaintext changed " << diffIndices.size() << " bits in ciphertext." << endl;
	cout << "The avalanche effect ensures that the two ciphertexts are significantly different, even if the change occurred early in the message due to the expansion function and the S-box substitution combined with Feistel rounds." << endl;
	cout << "Another reason for the avalanche effect is the chaining as each ciphertext block is fed into encryption of next block so a scrambled difference reaches every later block." << endl;
}

void displayCBC() {
	string IV = "111111111111";
	string K = "111000111";

	cout << "=== CBC Mode ===" << endl;
	cout << "P1 = " << P1_12 << ", P2 = " << P2_12 << ", K = " << K << ", IV = " << IV << endl << endl;

	string C1 = cbcEncryption(P1_12, IV, K);
	string C2 = cbcEncryption(P2_12, C1, K);

	cout << "C1 = EK(P1 XOR IV) = EK(" << P1_12 << " XOR " << IV << ") = " << C1 << endl;
	cout << "C2 = EK(P2 XOR C1) = EK(" << P2_12 << " XOR " << C1 << ") = " << C2 << endl;
	cout << "(C1, C2) = (" << C1 << ", " << C2 << ")" << endl << endl;

	string P1_CBC = cbcDecryption(C1, IV, K);
	string P2_CBC = cbcDecryption(C2, C1, K);

	cout << "P1 = DK(C1) XOR IV = DK(" << C1 << ") XOR " << IV << " = " << P1_CBC << endl;
	cout << "P2 = DK(C2) XOR C1 = DK(" << C2 << ") XOR " << C1 << " = " << P2_CBC << endl;
	cout << "(P1, P2) = (" << P1_CBC << ", " << P2_CBC << ")" << endl << endl;
}

/*
	C_i = E_K(P_i XOR C_i-1) with E_K = 2-rounds of S-DES encryption
*/
string cbcEncryption(string P, string prevCiphertext, string K) {
	string XORed = XOR(P, prevCiphertext);
	string ciphertext = ecbEncryption(XORed, K);

	return ciphertext;
}

/*
	P_i = D_K(C_i) XOR C_i-1 with D_K = 2-rounds of S-DES decryption 
*/
string cbcDecryption(string C, string prevCiphertext, string K) {
	string decryptedC = ecbDecryption(C, K);
	string plaintext = XOR(decryptedC, prevCiphertext);

	return plaintext;
}

void displayECB() {
	string K = "111000111";

	cout << "=== ECB Mode ===" << endl;
	cout << "P1 = " << P1_12 << ", P2 = " << P2_12 << ", K = " << K << endl << endl;

	string C1 = ecbEncryption(P1_12, K);
	string C2 = ecbEncryption(P2_12, K);

	cout << "C1 = EK(P1) = EK(" << P1_12 << ") = " << C1 << endl;
	cout << "C1 = EK(P2) = EK(" << P2_12 << ") = " << C2 << endl;
	cout << "(C1, C2) = (" << C1 << ", " << C2 << ")" << endl << endl;

	string P1_ECB = ecbDecryption(C1, K);
	string P2_ECB = ecbDecryption(C2, K);

	cout << "P1 = DK(C1) = DK(" << C1 << ") = " << P1_ECB << endl;
	cout << "P2 = DK(C2) = DK(" << C2 << ") = " << P2_ECB << endl;
	cout << "(P1, P2) = (" << P1_ECB << ", " << P2_ECB << ")" << endl << endl;
}

/*
	C_i = E_K(P_i) with E_K performing 2 rounds of S-DES encryption
*/
string ecbEncryption(string P, string K) {
	string K1 = K.substr(0, 8);
	string K2 = K.substr(1, 9);

	string roundOne = encrypt(P, K1);
	string roundTwo = encrypt(roundOne, K2);
	string ciphertext = roundTwo.substr(6, 12) + roundTwo.substr(0, 6);

	return ciphertext;
}

/*
	P_i = D_K(C_i) with D_K performing 2 rounds of S-DES decryption
*/
string ecbDecryption(string C, string K) {
	string K1 = K.substr(0, 8);
	string K2 = K.substr(1, 9);

	string roundOne = decrypt(C, K2);
	string roundTwo = decrypt(roundOne, K1);
	string plaintext = roundTwo.substr(6, 12) + roundTwo.substr(0, 6);

	return plaintext;
}

/*
	encrypt plaintext to obtain ciphertext using the K for that respective round using S-DES
*/
string encrypt(string plaintext, string K) {
	string L0 = plaintext.substr(0, 6);
	string R0 = plaintext.substr(6, 12);

	string E_R0 = expand(R0);
	string E_R0_XOR_K = XOR(E_R0, K);

	string first_half = E_R0_XOR_K.substr(0, 4);
	string second_half = E_R0_XOR_K.substr(4, 8);

	int first_half_row = binary_to_int(first_half.substr(0, 1));
	int first_half_col = binary_to_int(first_half.substr(1, 4));
	int second_half_row = binary_to_int(second_half.substr(0, 1));
	int second_half_col = binary_to_int(second_half.substr(1, 4));

	string f_R0_K = S1_lookup[first_half_row][first_half_col] + S2_lookup[second_half_row][second_half_col];
	
	string L1 = R0;
	string R1 = XOR(L0, f_R0_K);

	string ciphertext = L1 + R1;

	return ciphertext;
}

/*
	decrypt ciphertext to obtain plaintext using the K for that respective round using S-DES
*/
string decrypt(string ciphertext, string K) {
	string L1 = ciphertext.substr(6, 12);
	string R1 = ciphertext.substr(0, 6);

	string R0 = L1;
	string E_R0 = expand(R0);
	string E_R0_XOR_K = XOR(E_R0, K);
	
	string first_half = E_R0_XOR_K.substr(0, 4);
	string second_half = E_R0_XOR_K.substr(4, 8);

	int first_half_row = binary_to_int(first_half.substr(0, 1));
	int first_half_col = binary_to_int(first_half.substr(1, 4));
	int second_half_row = binary_to_int(second_half.substr(0, 1));
	int second_half_col = binary_to_int(second_half.substr(1, 4));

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
		}
		else {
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