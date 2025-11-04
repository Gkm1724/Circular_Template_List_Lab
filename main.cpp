#include <iostream>
#include <string>
#include <limits>
#include "Media.h"
#include "Podcast.h"
#include "Song.h"
#include "LinkedList.h"

// Utility function to safely get string input
std::string getLineInput(const std::string& prompt) {
    std::string input;
    std::cout << prompt;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, input);
    return input;
}

// Utility function to safely get integer input
int getIntInput(const std::string& prompt) {
    int value;
    std::cout << prompt;
    while (!(std::cin >> value)) {
        std::cout << "Invalid input. Please enter an integer: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return value;
}

// === Main Program Loop ===
int main() {
    LinkedList<Media*> myPlaylist;
    int choice = 0;

    std::cout << "Welcome to the Playlist Manager (Templated + Circular Edition)!" << std::endl;

    // Demonstration of mixed media insertions
    myPlaylist.insert(new Song("Bohemian Rhapsody", "Queen", 355));
    myPlaylist.insert(new Podcast("The Daily: AI Ethics", "Michael Barbiero", 145));
    myPlaylist.insert(new Song("Stairway to Heaven", "Led Zeppelin", 482));

    do {
        std::cout << "\n--- Menu ---" << std::endl;
        std::cout << "1. Add a new Song" << std::endl;
        std::cout << "2. Add a new Podcast" << std::endl;
        std::cout << "3. Display Playlist" << std::endl;
        std::cout << "4. Play Current Media Item" << std::endl;
        std::cout << "5. Play Next (Circular)" << std::endl;
        std::cout << "6. Exit" << std::endl;
        std::cout << "Enter your choice: ";

        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Exiting." << std::endl;
            break;
        }

        switch (choice) {
            case 1: {
                std::string title = getLineInput("Enter Song Title: ");
                std::string artist = getLineInput("Enter Artist Name: ");
                int duration = getIntInput("Enter duration in seconds: ");
                myPlaylist.insert(new Song(title, artist, duration));
                std::cout << "[Song added successfully!]" << std::endl;
                break;
            }
            case 2: {
                std::string title = getLineInput("Enter Podcast Episode Title: ");
                std::string host = getLineInput("Enter Host Name: ");
                int episodeNum = getIntInput("Enter Episode Number: ");
                myPlaylist.insert(new Podcast(title, host, episodeNum));
                std::cout << "[Podcast added successfully!]" << std::endl;
                break;
            }
            case 3:
                myPlaylist.displayList();
                break;
            case 4:
                myPlaylist.playCurrent();
                break;
            case 5:
                myPlaylist.playNext();
                break;
            case 6:
                std::cout << "Exiting Playlist Manager..." << std::endl;
                break;
            default:
                std::cout << "Invalid menu choice. Please try again." << std::endl;
                break;
        }
    } while (choice != 6);

    // Destructor cleans up automatically.
    return 0;
}
