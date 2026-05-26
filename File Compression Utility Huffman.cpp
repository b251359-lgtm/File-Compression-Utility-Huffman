#include <iostream>
#include <fstream>
#include <queue>
#include <unordered_map>
#include <vector>
#include <string>
using namespace std;

// Node structure for Huffman Tree
struct Node {
    char ch;
    int freq;
    Node *left, *right;

    Node(char character, int frequency) {
        ch = character;
        freq = frequency;
        left = right = nullptr;
    }
};

// Comparator for priority queue
struct compare {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq;
    }
};

class HuffmanCoding {
private:
    unordered_map<char, string> huffmanCode;
    unordered_map<char, int> frequency;

public:
    // Build frequency table
    void buildFrequency(const string& text) {
        for (char ch : text) {
            frequency[ch]++;
        }
    }

    // Build Huffman Tree
    Node* buildTree() {
        priority_queue<Node*, vector<Node*>, compare> pq;

        for (auto pair : frequency) {
            pq.push(new Node(pair.first, pair.second));
        }

        while (pq.size() != 1) {
            Node* left = pq.top();
            pq.pop();

            Node* right = pq.top();
            pq.pop();

            Node* sum = new Node('\0', left->freq + right->freq);
            sum->left = left;
            sum->right = right;

            pq.push(sum);
        }

        return pq.top();
    }

    // Generate Huffman Codes
    void generateCodes(Node* root, string str) {
        if (!root)
            return;

        if (!root->left && !root->right) {
            huffmanCode[root->ch] = str;
        }

        generateCodes(root->left, str + "0");
        generateCodes(root->right, str + "1");
    }

    // Compress text
    string compress(const string& text) {
        buildFrequency(text);

        Node* root = buildTree();

        generateCodes(root, "");

        cout << "\nCharacter Codes:\n";
        for (auto pair : huffmanCode) {
            cout << pair.first << " : " << pair.second << endl;
        }

        string encodedText = "";

        for (char ch : text) {
            encodedText += huffmanCode[ch];
        }

        return encodedText;
    }

    // Decode compressed text
    string decompress(Node* root, const string& encodedText) {
        string decoded = "";

        Node* current = root;

        for (char bit : encodedText) {
            if (bit == '0')
                current = current->left;
            else
                current = current->right;

            if (!current->left && !current->right) {
                decoded += current->ch;
                current = root;
            }
        }

        return decoded;
    }

    // Save compressed data to file
    void saveCompressedFile(const string& filename, const string& data) {
        ofstream file(filename);

        if (!file) {
            cout << "Error creating file!" << endl;
            return;
        }

        file << data;
        file.close();

        cout << "Compressed data saved to " << filename << endl;
    }

    // Read file content
    string readFile(const string& filename) {
        ifstream file(filename);

        if (!file) {
            cout << "Error opening file!" << endl;
            return "";
        }

        string content((istreambuf_iterator<char>(file)),
                        istreambuf_iterator<char>());

        file.close();
        return content;
    }

    // Main compression workflow
    void startCompression() {
        string inputFile;

        cout << "Enter input text file name: ";
        cin >> inputFile;

        string text = readFile(inputFile);

        if (text.empty()) {
            cout << "File is empty or not found!" << endl;
            return;
        }

        cout << "\nOriginal Text:\n" << text << endl;

        string compressed = compress(text);

        cout << "\nCompressed Binary Data:\n" << compressed << endl;

        cout << "\nOriginal Size: " << text.size() * 8 << " bits" << endl;
        cout << "Compressed Size: " << compressed.size() << " bits" << endl;

        double ratio = ((double)compressed.size() / (text.size() * 8)) * 100;

        cout << "Compression Ratio: " << ratio << "%" << endl;

        saveCompressedFile("compressed.txt", compressed);
    }
};

int main() {
    HuffmanCoding hc;

    int choice;

    do {
        cout << "\n========== FILE COMPRESSION UTILITY ==========" << endl;
        cout << "1. Compress File" << endl;
        cout << "2. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                hc.startCompression();
                break;

            case 2:
                cout << "Exiting program..." << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (choice != 2);

    return 0;
}
