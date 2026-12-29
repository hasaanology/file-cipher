// File Cipher: password-based file scrambling (Vigenere cipher on bytes).
// For learning only. It is not secure encryption.
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

bool fileExists(const string& name)
{
    ifstream file(name, ios::binary);
    return file.good();
}

// Shifts every byte of the input by the matching password character.
// direction is +1 to encrypt and -1 to decrypt.
bool processFile(const string& inputName, const string& outputName,
                 const string& password, int direction)
{
    ifstream input(inputName, ios::binary);
    if (!input) {
        cout << "Error: cannot open '" << inputName << "'.\n";
        return false;
    }
    if (fileExists(outputName)) {
        cout << "Error: '" << outputName << "' already exists. Choose another name.\n";
        return false;
    }
    ofstream output(outputName, ios::binary);
    if (!output) {
        cout << "Error: cannot create '" << outputName << "'.\n";
        return false;
    }

    char ch;
    size_t position = 0;
    while (input.get(ch)) {
        int byte = static_cast<unsigned char>(ch);
        int shift = static_cast<unsigned char>(password[position % password.length()]);
        int result = (byte + direction * shift + 256) % 256;
        output.put(static_cast<char>(result));
        position++;
    }

    output.close();
    if (input.bad() || !output) {
        cout << "Error: the file could not be processed completely.\n";
        return false;
    }
    return true;
}

// Returns false if there is no more input.
bool ask(const string& question, string& answer)
{
    do {
        cout << question;
        if (!getline(cin, answer))
            return false;
    } while (answer.empty());
    return true;
}

int main()
{
    string choice;
    while (true) {
        cout << "\n=== File Cipher ===\n1. Encrypt\n2. Decrypt\n3. Exit\n";
        if (!ask("Choose an option: ", choice) || choice == "3")
            break;
        if (choice != "1" && choice != "2") {
            cout << "Invalid option. Enter 1, 2 or 3.\n";
            continue;
        }

        string inputName, outputName, password;
        if (!ask("Input file: ", inputName) ||
            !ask("Output file: ", outputName) ||
            !ask("Password: ", password))
            break;

        int direction = (choice == "1") ? 1 : -1;
        if (processFile(inputName, outputName, password, direction))
            cout << "Done. Saved to '" << outputName << "'.\n";
    }
    cout << "Goodbye.\n";
    return 0;
}
