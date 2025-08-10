#include<iostream>
#include <vector>   // For using vectors to store words
#include <cctype>   // For tolower function
using namespace std;

// Trie Node structure
struct TrieNode {
    TrieNode* children[26]; // Each node can have 26 children (for each letter a-z)
    bool isEndOfWord;       // To mark the end of a valid word

    // Constructor to initialize a new TrieNode
    TrieNode() {
        isEndOfWord = false;
        for (int i = 0; i < 26; i++) {
            children[i] = nullptr;        }
    }
};

// Trie class to handle insertion and search operations
class Trie {
private:
    TrieNode* root; // Root of the Trie

    // Helper function to delete nodes recursively
    void deleteTrie(TrieNode* node) {
      for (int i = 0; i < 26; i++) {
            if (node->children[i] != nullptr) {
                deleteTrie(node->children[i]);
            }
        }
        delete node;
    }

public:
    // Constructor to initialize the Trie
    Trie() {
        root = new TrieNode();
    }

    // Destructor to free memory
    ~Trie() {
        deleteTrie(root);
    }

    // Insert a word into the Trie
    void insert(string word) {
        TrieNode* node = root;
        for (char c : word) {
            int index = c - 'a'; // Map character to index (0 for 'a', 1 for 'b', etc.)
            if (node->children[index] == nullptr) {
                node->children[index] = new TrieNode();
            }
            node = node->children[index];
        }
        node->isEndOfWord = true; // Mark the end of the word
    }

    // Search for a word in the Trie
    bool search(string word) {
        TrieNode* node = root;
        for (char c : word) {
            int index = c - 'a';
            if (node->children[index] == nullptr) {
                return false; // Word not found
            }
            node = node->children[index];
        }
        return node->isEndOfWord; // Check if it's the end of a valid word
    }
};


// Function to check spelling of a word
void checkSpelling(Trie& dictionary, string word) {
    if (dictionary.search(word)) {
        cout << "The word '" << word << "' is spelled correctly!\n";
    } else {
        cout << "The word '" << word << "' is not found in the dictionary.\n";
    }
}

int main() {
    Trie dictionary; // Create a Trie to act as the dictionary

    // Insert some words into the dictionary
    dictionary.insert("apple");
    dictionary.insert("banana");
    dictionary.insert("grape");
    dictionary.insert("orange");
    dictionary.insert("mango");

    // Take input from the user
    string word;
    cout << "Enter a word to check its spelling: ";
    cin >> word;

    // Convert word to lowercase to ensure case-insensitive comparison
    for (char& c : word) {
        c = tolower(c);
    }

    // Check the spelling of the input word
    checkSpelling(dictionary, word);

    return 0;
}
