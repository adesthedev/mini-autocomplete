#include <iostream>
#include <string>
#include <cstring>
using namespace std;

//*************************************** QUEUE **************************************************
//store recently searched prefixes

class StringQueue 
{
private:
    static const int MAX = 20; //static means every queue object will share this max variable (they don't get their own max var)
    string data[MAX];
    int front, rear, count;

public:
    StringQueue();
    void enqueue(const string& s);
    void dequeue();
    int size();
    void peekLast3();
};

//*************************************** HASH MAP **************************************************
//track frequency of each word

struct HashNode 
{
    string key; //word itself 
    int value; //frequency of the word
    HashNode* next; //pointer to next word

    HashNode(string k, int v) //constructor
    {
        key = k;
        value = v;
        next = nullptr;
    }
};

class HashMap 
{
private:
    static const int SIZE = 101;
    HashNode* table[SIZE];

    int hash(string s); //calculate the index of the word in hash map

public:
    HashMap(); //constructor

    void frequency(const string& s); //calculates of frequency of a word
    int lookUp(const string& s); //look up word and returns its frequency from hash map
};

//*************************************** HEAP **************************************************
//suggest most frequent words

struct HeapItem 
{
    string word;
    int freq;
};

class MaxHeap 
{
private:
    HeapItem arr[200];
    int size;

    //restore max heap property
    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    MaxHeap(); //constructor

    void insert(const string& word, int freq); //add word and its frequency

    bool empty();

    HeapItem pop(); //return heap item (root) that was removed
};

//*************************************** TRIE **************************************************

struct TrieNode //represents each letter
{
    bool end; //end of word marker 
    TrieNode* next[26]; //what letter comes next? 
    string words[200]; //words that have this prefix
    int wordCount; //number of words currently stored 

    TrieNode() //constructor
    {
        end = false;
        memset(next, 0, sizeof(next));
        wordCount = 0;
    }
};

class Trie 
{
public:
    TrieNode* root;

    Trie() //constructor
    {
        root = new TrieNode();
    }

    void insert(const string& word); //add a new word to the trie
    TrieNode* find(const string& prefix); //find a prefix in the trie
};

//************************************* AUTOCOMPLETE SYSTEM ***************************************

class AutocompleteSystem {
private:
    Trie trie; //stores words and prefixes
    HashMap htable; //keep track of frequency of each word
    StringQueue recent; //stores recently searched prefixes

public:
    void addWord(const string& word);
    void search(const string& prefix);
    void showRecentPrefixes();
};
