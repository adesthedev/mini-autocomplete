#include "auto.h"

int main() 
{
    AutocompleteSystem ac;

    string user;
    int choice;

    while (true) 
    {
        cout << "\nChoose an option:\n";
        cout << "1. Add a word\n";
        cout << "2. Search prefix\n";
        cout << "3. Show recently searched prefixes\n";
        cout << "4. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) 
        {
            cout << "Enter a word to add to the system (enter): ";
            cin >> user;
            ac.addWord(user);
        }

        else if (choice == 2) 
        {
            cout << "Enter a prefix to generate word suggestions: ";
            cin >> user;
            ac.search(user);
        }
        else if (choice == 3) 
        {
            ac.showRecentPrefixes();
        }
        else if (choice == 4) 
        {
            cout << "Exiting program..." << endl;
            break;
        }        
        else 
        {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}