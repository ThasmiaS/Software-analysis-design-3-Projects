/* Name: Thasmia Showmir
Course: CS 335
Library catalog console menu using hashtable*/
#include "HashTable.h"
#include <iostream>
#include <string>
#include <fstream>
#include <climits>

int nextPrime(int x) {
    if (x < 2) return 2;

    while (true) {
        bool prime = true;

        for (int i = 2; i < x;i++) {
            if (x % i == 0) {
                prime = false;
                break;
            }
        }

        if (prime) return x;
        x++;
    }
}

int main(){
    HashTable* catalogue = nullptr;
    int choice;
    bool running = true;
    std::ifstream file;
    std::string fileName;
    std::string title, author, genre, line;

    while (running) {
    std::cout << "\nMENU:\n";
    std::cout << "1. Load books from a file\n";
    std::cout << "2. Search book\n";
    std::cout << "3. Display catalogue\n";
    std::cout << "4. Exit\n";
    std::cout << "Enter your choice: ";
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // flush newline

    switch (choice) {
        case 1: {
            //Load books from a file
            
            std::cout << "To load books from a file, enter file name: ";
            std::cin >> fileName;
            file.open(fileName); 
            if (file.fail()) {
                std::cerr << "Error: can not open file \n";
                exit(1);
            }
            
            
            int numKeys = 0;
            while (std::getline(file, line))
                numKeys++;
            
            int numBuckets = nextPrime(numKeys);
            std::cout << "Number of buckets: " << numBuckets << std::endl;
            //delete catalogue;
            catalogue = new HashTable(numBuckets);
            file.close();
            file.open(fileName); //to start from top

            while (std::getline(file, line)) { //can't use delimit bc some titles may have ','
                int first = line.find_last_of(',');
                int second = line.find_last_of(',', first - 1);

                genre = line.substr(first + 1);
                author = line.substr(second + 1, first - second - 1);
                title = line.substr(0, second);

                catalogue->insert(title, author + " - " + genre);

            }
            std::cin.ignore(INT_MAX, '\n');
            
            break;
        }
        case 2: {
            //Search for the book
            if (!catalogue) {
                std::cout << "Please load books first.\n";
                break;  
            }
            std::string book;
            std::cout << "Enter book title: ";
            std::getline(std::cin, book);
            std::string* searchResult = catalogue->search(book);

            if (searchResult) //true if not null ptr
                std::cout << "Book information: " << *searchResult << std::endl;  // Prints value = author + genre
            else 
                std::cout << "Book not found." << std::endl;
            break;
        }
        case 3: {
            //Display hash table
            if (!catalogue) {
                std::cout << "Please load books first.\n";
                break;  
            }
            std::cout << "Entire catalogue: "<< std::endl;
            catalogue->display();
            
            break;
        }
        case 4: {
            running = false;
            std::cout << "Exited \n";
            break;
        }
        default: {
            std::cout << "Invalid choice. Try again.\n";
        }
        }
    }
    delete catalogue;

}