#include "auto.h"

//*************************************** QUEUE **************************************************

StringQueue::StringQueue() //constructor for queue
{ 
    front = 0;
    rear = 0;
    count = 0;
}

void StringQueue::enqueue(const string& s) 
{
    if (count == MAX) //we have reach maximum capacity of queue
        return;  
    data[rear] = s;
    rear = (rear + 1) % MAX; //circular queue
    count++;
}

void StringQueue::dequeue() 
{
    if (count == 0) //if queue is empty
        return;
        
    front = (front + 1) % MAX;
    count--;
}

int StringQueue::size() //return the number of items in queue
{ 
    return count; 
}

void StringQueue::peekLast3() 
{
    if (count == 0) 
    {
        cout << "No recent searches.\n";
        return;
    }

    cout << "Recently Searched Prefixes:\n";

    int items = min(count, 3); //get up to 3 prefixes
    for (int i = 0; i < items; i++) 
    {
        int idx = (rear - 1 - i + MAX) % MAX; //calculate index from most recent
        cout << i + 1 << ". " << data[idx] << "\n";
    }
}

//*************************************** HASH MAP **************************************************

int HashMap::hash(string s) 
{
    unsigned long h = 0;
    for (char c : s) //loop through every character in the string
        h = (h * 31 + c) % SIZE;
    return h;
}

HashMap::HashMap()
{
    memset(table, 0, sizeof(table)); //create a an array of pointers called 'table', and fill with 0s
}

void HashMap::frequency(const string& s)
{ 
    int h = hash(s); //get the index in the hash map for the word
    HashNode* node = table[h]; //walker to walk through items in table[h]

        while (node) { 
            if (node->key == s) //if we have found the word in the hash map
            { 
                node->value++; //increment the frequency of the word
                return;
            }
            node = node->next;
        }

        //if word is not in the hash map
        HashNode* newNode = new HashNode(s, 1); //create a hash node for new word and set its frequency to 1
        newNode->next = table[h]; //new word is the new head of the bucket
        table[h] = newNode; 
}

int HashMap::lookUp(const string& s) 
{
    int h = hash(s);
    HashNode* node = table[h]; 

    while (node) 
    {
        if (node->key == s)
            return node->value; //return frequency
        node = node->next;
    }
        
    return 0;
}


//*************************************** HEAP **************************************************

MaxHeap::MaxHeap() 
{
    size = 0;
}

void MaxHeap::heapifyUp(int index) 
{
    while (index > 0) 
    {
        int parent = (index - 1) / 2;
        if (arr[index].freq <= arr[parent].freq) //if the frequency of a word <= frequency of parent
            break; //leave early

        swap(arr[index], arr[parent]); 
        index = parent;
    }
}

void MaxHeap::heapifyDown(int index) 
{
    while (true) 
    {
        int left = index * 2 + 1;
        int right = index * 2 + 2;
        int largest = index;

        if (left < size && arr[left].freq > arr[largest].freq)
            largest = left;

        if (right < size && arr[right].freq > arr[largest].freq)
            largest = right;

        if (largest == index) //max heap property is fully restored
            break;

        swap(arr[index], arr[largest]);
        index = largest;
    }
}

void MaxHeap::insert(const string& word, int freq) 
{
    arr[size] = {word, freq}; //put new word in last spot in max heap array
    heapifyUp(size); //fix heap
    size++;
}

bool MaxHeap::empty() 
{ 
    return size == 0; 
}

HeapItem MaxHeap::pop() 
{
    HeapItem top = arr[0]; //top = root of heap
    arr[0] = arr[size - 1]; //replace root with a leaf 
    size--;
    heapifyDown(0); //fix heap
    return top;
}

//*************************************** TRIE **************************************************

void Trie::insert(const string& word) 
{
    TrieNode* node = root; 
    for (char c : word) 
    {
        int idx = c - 'a'; //index position of each character
        if (!node->next[idx]) //new character, so new word overall
            node->next[idx] = new TrieNode(); //create node for new char

        node = node->next[idx]; //move to next character

        if (node->wordCount < 200) 
        {
            node->words[node->wordCount++] = word; //store full word
        }
    }
        node->end = true; //mark the end of the word
}

TrieNode* Trie::find(const string& prefix) 
{
    TrieNode* node = root;
    for (char c : prefix) //for each character in the prefix
    {
        int idx = c - 'a';
        if (!node->next[idx]) //if a letter in prefix does not exist
            return nullptr; //prefix is not in trie
        node = node->next[idx]; //move to the next letter in prefix
    }
    return node;
}

//************************************* AUTOCOMPLETE SYSTEM ***************************************
void AutocompleteSystem::addWord(const string& word) 
{
    if (htable.lookUp(word) > 0) //prevent duplicate words from being added
    {
        cout << "Word already in system. Frequency incremented.\n";
        htable.frequency(word);
        return;
    }

    trie.insert(word);
    htable.frequency(word);   
    cout << "Word added successfully.\n";
}

void AutocompleteSystem::search(const string& prefix) 
{
    recent.enqueue(prefix); 

    if (recent.size() > 10) //only care about more recent 10 prefixes
        recent.dequeue(); 

    TrieNode* node = trie.find(prefix);
    if (!node) 
    {
        cout << "No matches.\n";
        return;
    }

    MaxHeap heap;

    for (int i = 0; i < node->wordCount; i++) //for all the words a prefix has
    {
        string w = node->words[i]; //store current word
        heap.insert(w, htable.lookUp(w)); //insert word and its frequency
    }

   cout << "Suggestions (most frequent to least frequent):\n";

    int rank = 1;
    while (!heap.empty()) 
    {
        auto item = heap.pop();
        cout << rank << ". " << item.word << " (entered: " << item.freq << " times)\n";
        rank++;
    }
}
void AutocompleteSystem::showRecentPrefixes() 
{
    recent.peekLast3(); // just call the queue’s function
}
