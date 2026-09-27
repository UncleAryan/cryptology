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
string format(string);

string affineCipherEncrypt(string, int, int);
string affineCipherDecrypt(string, int, int);
void affineCipherDecrypt(string, int);
void affineCipherDecrypt(string, string);
void displayAffineCipherSection();

string vigenereCipherDecrypt(string);
string doubleRowTranspositionEncrypt(string, vector<int>);
string doubleRowTranspositionDecrypt(string, vector<int>);
vector<vector<char>> initGridByRow(string, vector<int>);
string readColByCol(vector<vector<char>>, vector<int>);
string readRowByRow(vector<vector<char>>);
vector<vector<char>> initGridByCol(string, vector<int>);
unordered_map<int, int> keyToColIndex(vector<int>);
void displayVigenereAndTranspositionCipherSection();

string hillCipherEncryption(string, vector<vector<int>>);
vector<int> blockToKeyMultiplication(string, vector<vector<int>>);
string hillCipherDecryption(string, vector<vector<int>>);
int det(vector<vector<int>>);
vector<vector<int>> getAdjugateMatrix(vector<vector<int>>);
vector<vector<int>> getInverse(int, vector<vector<int>>);
vector<vector<int>> knownPlaintextAttackHillCipher(string, string);
unordered_map<string, string> plainToCipherPair(string, string);
vector<vector<int>> multiply2x2(vector<vector<int>>, vector<vector<int>>);
int gcd26(int);
void displayHillCiphersSection();

unordered_map<char, int> alphabet_to_num;
unordered_map<int, char> num_to_alphabet;
unordered_map<int, int> inverse_table;

int main()
{
	buildLookUpTables();

	displayAffineCipherSection();
	displayVigenereAndTranspositionCipherSection();
	displayHillCiphersSection();

	return 0;
}

/*
	Displays the Hill Cipher's section.
	Used for abstraction and keeping main() cleaned.
*/
void displayHillCiphersSection()
{
	cout << "Hill Ciphers----------------" << endl;
	cout << "3.a" << endl;
	cout << "Ciphertext: " << hillCipherEncryption("Meet me at the usual place at ten rather than eight oclock", {{9, 4}, {5, 7}}) << endl
		 << endl;
	cout << "3.b" << endl;
	cout << "Plaintext: " << hillCipherDecryption("YIFZMA", {{9, 13}, {2, 3}}) << endl
		 << endl;
	cout << "4." << endl;
	cout << "Key: " << endl;
	vector<vector<int>> key = knownPlaintextAttackHillCipher("how are you today", "ZWSENIUSPLJVEU");
	cout << "[" << key[0][0] << ", " << key[0][1] << "]" << endl;
	cout << "[" << key[1][0] << ", " << key[1][1] << "]" << endl;
}

/*
	Finds key using known plaintext attack for a Hill Cipher
*/
vector<vector<int>> knownPlaintextAttackHillCipher(string plaintext, string ciphertext)
{
	vector<vector<int>> key = {};
	string new_plaintext = format(plaintext);
	string new_ciphertext = format(ciphertext);

	unordered_map<string, string> pairs = plainToCipherPair(new_plaintext, new_ciphertext);

	// search through pairs to find 2 pairs that the satisfy gcd(det, 26) = 1
	for (auto pair1 = pairs.begin(); pair1 != pairs.end(); pair1++)
	{
		for (auto pair2 = next(pair1); pair2 != pairs.end(); pair2++)
		{
			vector<vector<int>> plaintext_matrix = {
				{alphabet_to_num[pair1->first[0]], alphabet_to_num[pair1->first[1]]},
				{alphabet_to_num[pair2->first[0]], alphabet_to_num[pair2->first[1]]}};

			int det_plaintext_matrix = det(plaintext_matrix);

			if (gcd26(det_plaintext_matrix) == 1)
			{
				// now I can map the invertable plaintext matrix to its respective ciphertext pairs
				vector<vector<int>> ciphertext_matrix = {
					{alphabet_to_num[pair1->second[0]], alphabet_to_num[pair1->second[1]]},
					{alphabet_to_num[pair2->second[0]], alphabet_to_num[pair2->second[1]]}};

				vector<vector<int>> plaintext_inverse_matrix = getInverse(inverse_table[det_plaintext_matrix], getAdjugateMatrix(plaintext_matrix));

				key = multiply2x2(plaintext_inverse_matrix, ciphertext_matrix);

				return key;
			}
		}
	}

	return key;
}

/*
	Returns gcd of n and 26
*/
int gcd26(int n)
{
	int a = mod26(n);
	int b = 26;

	// this is the Euclidean method learned when writing gcd in MASM x86 Assembly in Dr. Marm's Comp Org & Arch
	while (a != 0)
	{
		int remainder = b % a;
		b = a;
		a = remainder;
	}

	return b;
}

/*
	Multiplies 2 2x2 matrices together and returns result
*/
vector<vector<int>> multiply2x2(vector<vector<int>> m1, vector<vector<int>> m2)
{
	vector<vector<int>> result;
	vector<int> row;

	for (int r = 0; r < m1.size(); r++)
	{
		for (int c = 0; c < m1[r].size(); c++)
		{
			int sum = 0;
			for (int k = 0; k < m2.size(); k++)
			{
				sum += m1[r][k] * m2[k][c];
			}
			row.push_back(mod26(sum));
		}
		result.push_back(row);
		row.clear();
	}

	return result;
}

/*
	Maps 2 plaintext alphabets to their respective 2 ciphertext alphabets.
*/
unordered_map<string, string> plainToCipherPair(string plaintext, string ciphertext)
{
	unordered_map<string, string> pairs;

	for (int i = 0; i < plaintext.length(); i += 2)
	{
		string plaintext_block = plaintext.substr(i, 2);
		string ciphertext_block = ciphertext.substr(i, 2);
		pairs[plaintext_block] = ciphertext_block;
	}

	return pairs;
}

/*
   Performs decryption with 2x2 Hill Cipher
*/
string hillCipherDecryption(string ciphertext, vector<vector<int>> key)
{
	string new_ciphertext = format(ciphertext);
	string plaintext = "";

	int det_K = det(key);
	int modular_inverse = inverse_table[det_K];
	vector<vector<int>> adjugate_matrix = getAdjugateMatrix(key);
	vector<vector<int>> inverse_K = getInverse(modular_inverse, adjugate_matrix);

	// now I can start splitting up the ciphertext into blocks
	// send these blocks into my matrix multiplication method used for encryption
	string block;
	vector<int> plaintext_vector;

	for (int i = 0; i < new_ciphertext.length(); i += 2)
	{
		block = new_ciphertext.substr(i, 2);
		plaintext_vector = blockToKeyMultiplication(block, inverse_K);
		for (int p : plaintext_vector)
		{
			plaintext += num_to_alphabet[mod26(p)];
		}
	}

	return plaintext;
}

/*
	Multiplies the already computed modular inverse of det(K) and adjugate matrix.
*/
vector<vector<int>> getInverse(int det, vector<vector<int>> adjugate_matrix)
{
	vector<vector<int>> inverse_K;
	vector<int> row;

	for (int r = 0; r < adjugate_matrix.size(); r++)
	{
		for (int c = 0; c < adjugate_matrix[r].size(); c++)
		{
			row.push_back(mod26(det * adjugate_matrix[r][c]));
		}
		inverse_K.push_back(row);
		row.clear();
	}

	return inverse_K;
}

/*
	Finds and returns the adjugate matrix for a 2x2 matrix
*/
vector<vector<int>> getAdjugateMatrix(vector<vector<int>> K)
{
	vector<vector<int>> result;
	vector<int> row;

	row.push_back(K[1][1]);
	row.push_back(mod26(K[0][1] * -1));

	result.push_back(row);

	row.clear();

	row.push_back(mod26(K[1][0] * -1));
	row.push_back(K[0][0]);

	result.push_back(row);

	return result;
}

/*
	Finds the determinant of a 2x2 matrix and mods it with 26 then returns the result
*/
int det(vector<vector<int>> key)
{
	return mod26((key[0][0] * key[1][1]) - (key[0][1] * key[1][0]));
}

/*
   Performs encryption with 2x2 Hill Cipher
*/
string hillCipherEncryption(string plaintext, vector<vector<int>> key)
{
	string new_plaintext = format(plaintext);
	int rows = key.size();
	string ciphertext = "";

	// send blocks of size row into matrix multiplying function
	for (int i = 0; i < new_plaintext.length(); i += rows)
	{
		string block = new_plaintext.substr(i, rows);
		if (block.length() < rows)
		{
			while (block.length() < rows)
			{
				block += 'X';
			}
		}

		vector<int> block_to_key_multiplication = blockToKeyMultiplication(block, key);
		for (int cipher : block_to_key_multiplication)
		{
			ciphertext += num_to_alphabet[mod26(cipher)];
		}
	}

	return ciphertext;
}

/*
	Turns the block coming in as a string to a vector that can be multiplied into key
	Returns the resulting matrix
*/
vector<int> blockToKeyMultiplication(string block_string, vector<vector<int>> key)
{
	vector<int> product;
	vector<int> block_vector;

	for (char c : block_string)
	{
		block_vector.push_back(alphabet_to_num[c]);
	}

	// multiplying begins here
	for (int col = 0; col < key[0].size(); col++)
	{
		int p = 0;
		for (int row = 0; row < key.size(); row++)
		{
			p += block_vector[row] * key[row][col];
		}
		product.push_back(p);
	}

	return product;
}

void displayVigenereAndTranspositionCipherSection()
{
	cout << "Vigenere & Transposition Ciphers----------------" << endl;
	cout << vigenereCipherDecrypt("LCLLEWLJAZLNNZMVYIYLHRMHZA") << endl
		 << endl;
	cout << "2.a" << endl;
	cout << "The message was encrypted to: " << doubleRowTranspositionEncrypt("attack postponed until two am", {4, 3, 1, 2, 5, 6, 7}) << endl
		 << endl;
	cout << "2.b" << endl;
	cout << "The message was decrypted to: " << doubleRowTranspositionDecrypt("AMRT MOEP EAEG RTFY TZTY XAWE", {3, 5, 1, 6, 2, 4}) << endl
		 << endl
		 << endl;
}

/*
	Decrypts the ciphertext using double transposition with a given key
	Returns the final string after the second pass
*/
string doubleRowTranspositionDecrypt(string ciphertext, vector<int> key)
{
	string new_ciphertext = format(ciphertext);

	vector<vector<char>> grid_1 = initGridByCol(new_ciphertext, key);
	string grid_1_string = readRowByRow(grid_1);

	vector<vector<char>> grid_2 = initGridByCol(grid_1_string, key);
	string grid_2_string = readRowByRow(grid_2);

	return grid_2_string;
}

/*
	Reads grid in order of row
*/
string readRowByRow(vector<vector<char>> grid)
{
	string pass = "";

	for (int r = 0; r < grid.size(); r++)
	{
		for (int c = 0; c < grid[r].size(); c++)
		{
			pass += grid[r][c];
		}
	}

	return pass;
}

/*
	Creates a grid from text and key with column in original key position
	The text is broken up in chucks of how many rows form
	Formula for calculating rows is (text length) / (key length)
*/
vector<vector<char>> initGridByCol(string ciphertext, vector<int> key)
{
	vector<vector<char>> grid = {};
	vector<char> row;

	int rows = ciphertext.length() / key.size();

	vector<string> chunks;
	for (int i = 0; i < ciphertext.length(); i += rows)
	{
		string chunk = ciphertext.substr(i, rows);
		chunks.push_back(chunk);
	}

	unordered_map<int, int> key_to_col_index = keyToColIndex(key);

	for (int r = 0; r < rows; r++)
	{
		for (int k = 1; k <= key.size(); k++)
		{
			row.push_back(chunks[key_to_col_index[k]].at(r));
		}
		grid.push_back(row);
		row.clear();
	}

	return grid;
}

/*
	Encrypts the plaintext using double transposition with a given key
	Returns the final string after the second pass
*/
string doubleRowTranspositionEncrypt(string plaintext, vector<int> key)
{
	string new_plaintext = format(plaintext);

	vector<vector<char>> inital_grid = initGridByRow(new_plaintext, key);
	string pass_1_string = readColByCol(inital_grid, key);

	vector<vector<char>> pass_1_grid = initGridByRow(pass_1_string, key);
	string pass_2_string = readColByCol(pass_1_grid, key);

	return pass_2_string;
}

/*
	Gets the text without spaces and all capital
*/
string format(string text)
{
	string new_text = "";

	for (char c : text)
	{
		if (c != ' ')
		{
			new_text += toupper(c);
		}
	}

	return new_text;
}

/*
	Maps keys to their respective column index
*/
unordered_map<int, int> keyToColIndex(vector<int> key)
{
	unordered_map<int, int> key_to_col_index;

	for (int i = 0; i < key.size(); i++)
	{
		key_to_col_index[key[i]] = i;
	}

	return key_to_col_index;
}

/*
	Reads grid in order of column designated to that key starting from 1 to key.size()
	Puts it into a single string and returns that string
*/
string readColByCol(vector<vector<char>> grid, vector<int> key)
{
	string pass = "";
	unordered_map<int, int> key_to_col_index = keyToColIndex(key);

	for (int k = 1; k <= key.size(); k++)
	{
		for (int r = 0; r < grid.size(); r++)
		{
			pass += grid[r][key_to_col_index[k]];
		}
	}

	return pass;
}

/*
	Writes plaintext row by row under key.
	Returns the resulting matrix.
*/
vector<vector<char>> initGridByRow(string plaintext, vector<int> key)
{
	vector<vector<char>> grid;
	vector<char> row;

	for (char c : plaintext)
	{
		row.push_back(c);
		if (row.size() == key.size())
		{
			grid.push_back(row);
			row.clear();
		}
	}

	if (!row.empty())
	{
		while (row.size() < key.size())
		{
			row.push_back('X');
		}
		grid.push_back(row);
	}

	return grid;
}

/*
	Will perform frequency count to guess key used in cipher.
	Returns the decrypted cipher text
*/
string vigenereCipherDecrypt(string ciphertext)
{
	unordered_map<char, int> alphabet_freq_count;

	for (char alphabet : ciphertext)
	{
		if (alphabet_freq_count.find(alphabet) == alphabet_freq_count.end())
		{
			// find() returns end() if key wasn't found
			alphabet_freq_count[alphabet] = 1;
		}
		else
		{
			// if key already exists, just add to it
			alphabet_freq_count[alphabet] += 1;
		}
	}

	// finding most repeated alphabet
	int repeatedCount = 0;
	char mostRepeated = 'A';
	for (auto i : alphabet_freq_count)
	{
		if (i.second > repeatedCount)
		{
			repeatedCount = i.second;
			mostRepeated = i.first;
		}
	}

	// mapping most repeated in cipher text to 'e' (most frequent in English)
	int shift = mod26(alphabet_to_num[mostRepeated] - alphabet_to_num['E']);
	cout << "1. Using a frequency count the key was found to be " << shift << endl;

	// shifting each letter back by the shift to find plaintext
	string plaintext = "";

	for (char alphabet : ciphertext)
	{
		int newAlphabetPosition = mod26(alphabet_to_num[alphabet] - shift);
		plaintext += num_to_alphabet[newAlphabetPosition];
	}

	cout << "The message was decrypted to: ";

	return plaintext;
}

/*
	To make main() cleaner and easier to read.
*/
void displayAffineCipherSection()
{
	cout << "Affine Ciphers----------------" << endl;
	cout << "1.) " << affineCipherEncrypt("cleopatra", 7, 8) << endl;
	cout << "2.) " << affineCipherDecrypt("MZDVEZC", 5, 12) << endl;
	cout << "3.) " << endl;
	affineCipherDecrypt("TCABTIQMFHEQQMRMVMTMAQ", 3);
	cout << endl
		 << "4.) ";
	affineCipherDecrypt("EDSGICKXHUKLZVEQZVKXWKZUKCVUH", "if");
	cout << endl;
}

/*
	I know plaintext "if" matches ciphertext "ED".
	i = 8 and E = 4 so thats 8a + b = 4
	f = 5 and D = 3 so thats 5a + b = 3
	when subtracted, it becomes 3a = 1 mod 26 -> a = (1)(3^-1) = (1)(9) mod 26 = 9
	C = E(p) = ((a)(p) + b) mod 26
	p = D(C) = ((a^-1)(C - b)) mod 26
*/
void affineCipherDecrypt(string ciphertext, string knowntext)
{
	string plaintext = "";
	vector<int> p_values, C_values;

	// building the equation to be subtracted
	for (int i = 0; i < knowntext.length(); i++)
	{
		int p = alphabet_to_num[toupper(knowntext[i])];
		int C = alphabet_to_num[toupper(ciphertext[i])];

		p_values.push_back(p);
		C_values.push_back(C);
	}

	// so now C_values[i] = (p_values[i])*(a) + b
	// subtract
	int final_p = p_values[0];
	int final_C = C_values[0];
	for (int i = 1; i < p_values.size(); i++)
	{
		final_p -= p_values[i];
		final_C -= C_values[i];
	}

	// now I got raid of b.
	// now I calculate a.
	final_C = mod26(final_C); // for any test case if its not in 26 or negatives
	// now dividing over
	int a = mod26(((final_C) * (inverse_table[final_p])));

	// a is calculated, now using it I can get b
	// I know 8a + b = 4 -> so b = 4 - 8a
	// that is b = (C_values[0] - (p_values[0])(a)) mod 26

	int b = mod26(C_values[0] - (p_values[0] * a));

	// now I can call the regular function since I have key
	cout << "Decrypted message: " << affineCipherDecrypt(ciphertext, a, b) << endl;
}

/*
	Known alpha, unknown beta. Have to find beta.
	Since I know alpha, there are 26 possible
	values of beta to search through. So I will call
	affineCipherDecrypt(string, int, int) with values
	from 0 to 25 for beta and check which output makes the most sense.
*/
void affineCipherDecrypt(string ciphertext, int alpha)
{
	for (int beta = 0; beta < 26; beta++)
	{
		cout << "b = " << beta << ": " << affineCipherDecrypt(ciphertext, alpha, beta) << endl;
	}
}

/*
	Known alpha and beta will just use p = (a^-1)(C - b) mod 26.
*/
string affineCipherDecrypt(string ciphertext, int alpha, int beta)
{
	string plaintext = "";

	for (char c : ciphertext)
	{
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
string affineCipherEncrypt(string plaintext, int alpha, int beta)
{
	string ciphertext = "";

	for (char c : plaintext)
	{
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
void buildLookUpTables()
{
	int count = 0;
	for (char c = 'A'; c <= 'Z'; c++)
	{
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
		{25, 25}};
}

/*
	Ran into issues when "% 26" returned negative values.
	So I wrote a helper method to handle negatives.
*/
int mod26(int num)
{
	if (num > 25)
	{
		return num % 26;
	}
	else
	{
		while (num < 0)
		{
			num += 26;
		}
	}

	return num;
}