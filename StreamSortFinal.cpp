#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// 01 | Streaming Record Structure
struct MediaItem {
    string title;
    string genre;
    int runtime; // whole minutes
};

// Helper: Validate non-empty text input
string readNonEmptyString(const string& prompt, const string& fieldName) {
    cout << prompt;
    string input;
    getline(cin, input);

    if (input.find_first_not_of(" \t\r\n") == string::npos) {
        throw invalid_argument(fieldName + " cannot be blank.");
    }

    // Trim leading and trailing whitespace
    size_t first = input.find_first_not_of(" \t\r\n");
    size_t last = input.find_last_not_of(" \t\r\n");
    return input.substr(first, last - first + 1);
}

// 08 | Exception Handling & Input Validation
int readMenuChoice() {
    string input;
    getline(cin, input);

    istringstream parser(input);
    int choice;
    char extra;

    if (!(parser >> choice) || (parser >> extra)) {
        throw invalid_argument("Invalid input. Enter a whole number from 0 to 9.");
    }

    if (choice < 0 || choice > 9) {
        throw out_of_range("Menu choice must be between 0 and 9.");
    }

    return choice;
}

int readPositiveInt(const string& prompt, const string& fieldName) {
    cout << prompt;
    string input;
    getline(cin, input);

    istringstream parser(input);
    int value;
    char extra;

    if (!(parser >> value) || (parser >> extra)) {
        throw invalid_argument(fieldName + " must be a valid whole number.");
    }

    if (value <= 0) {
        throw out_of_range(fieldName + " must be greater than 0.");
    }

    return value;
}

// 04 | Adding Records
void addTitle(vector<MediaItem>& catalog) {
    string title = readNonEmptyString("Enter title: ", "Title");
    string genre = readNonEmptyString("Enter genre: ", "Genre");
    int runtime = readPositiveInt("Enter runtime (in whole minutes): ", "Runtime");

    catalog.push_back({title, genre, runtime});
    cout << "Added: \"" << title << "\" [" << genre << "] (" << runtime << " minutes)\n";
}

// 02 & 10 | Displaying Records
void displayQueue(const vector<MediaItem>& catalog) {
    if (catalog.empty()) {
        cout << "Your streaming queue is currently empty.\n";
        return;
    }

    cout << "\nSTREAMSORT++ | CURRENT STREAMING QUEUE\n";
    cout << left << setw(5) << "#"
         << setw(28) << "Title"
         << setw(20) << "Genre"
         << "Runtime\n";
    cout << string(65, '-') << '\n';

    for (size_t i = 0; i < catalog.size(); ++i) {
        cout << left << setw(5) << (i + 1)
             << setw(28) << catalog[i].title
             << setw(20) << catalog[i].genre
             << catalog[i].runtime << " minutes\n";
    }
}

// 05A | Iterative Linear Search
int linearSearchByTitle(const vector<MediaItem>& catalog, const string& targetTitle) {
    for (size_t i = 0; i < catalog.size(); ++i) {
        if (catalog[i].title == targetTitle) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// 05B | Recursive Search (Retained from Part 2)
int findTitleRecursive(const vector<MediaItem>& catalog, const string& title, size_t index) {
    if (index >= catalog.size()) {
        return -1;
    }
    if (catalog[index].title == title) {
        return static_cast<int>(index);
    }
    return findTitleRecursive(catalog, title, index + 1);
}

// 06A | Sort by Title (Using std::sort as permitted for one sort criterion)
void sortByTitle(vector<MediaItem>& catalog) {
    sort(catalog.begin(), catalog.end(), [](const MediaItem& a, const MediaItem& b) {
        return a.title < b.title;
    });
}

// 06B | Sort by Runtime (Manual Selection Sort implementation)
void sortByRuntime(vector<MediaItem>& catalog) {
    size_t n = catalog.size();
    for (size_t i = 0; i + 1 < n; ++i) {
        size_t minIndex = i;
        for (size_t j = i + 1; j < n; ++j) {
            if (catalog[j].runtime < catalog[minIndex].runtime) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            MediaItem temp = catalog[i];
            catalog[i] = catalog[minIndex];
            catalog[minIndex] = temp;
        }
    }
}

// 05C | Binary Search (Requires collection sorted by title)
int binarySearchByTitle(const vector<MediaItem>& catalog, const string& targetTitle) {
    int low = 0;
    int high = static_cast<int>(catalog.size()) - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (catalog[mid].title == targetTitle) {
            return mid;
        } else if (catalog[mid].title < targetTitle) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

// 04 | Removing Records
void removeTitle(vector<MediaItem>& catalog) {
    if (catalog.empty()) {
        throw runtime_error("The streaming queue is empty. Nothing to remove.");
    }

    displayQueue(catalog);
    int position = readPositiveInt("\nEnter the record number (#) to remove: ", "Record number");

    if (static_cast<size_t>(position) > catalog.size()) {
        throw out_of_range("Invalid record number. Select a number between 1 and " +
                           to_string(catalog.size()) + ".");
    }

    MediaItem removed = catalog[position - 1];
    catalog.erase(catalog.begin() + (position - 1));
    cout << "Removed: \"" << removed.title << "\" from the queue.\n";
}

// 07 | Recursive Total Runtime (Retained from Part 2)
long long totalRuntimeRecursive(const vector<MediaItem>& catalog, size_t index) {
    if (index >= catalog.size()) {
        return 0;
    }
    return catalog[index].runtime + totalRuntimeRecursive(catalog, index + 1);
}

// 07 | Queue Statistics
void displayStatistics(const vector<MediaItem>& catalog) {
    if (catalog.empty()) {
        cout << "Your streaming queue is empty. Add titles to view statistics.\n";
        return;
    }

    long long totalMinutes = totalRuntimeRecursive(catalog, 0);
    long long hours = totalMinutes / 60;
    long long remainingMinutes = totalMinutes % 60;
    double averageRuntime = static_cast<double>(totalMinutes) / catalog.size();

    size_t shortestIdx = 0;
    size_t longestIdx = 0;

    for (size_t i = 1; i < catalog.size(); ++i) {
        if (catalog[i].runtime < catalog[shortestIdx].runtime) {
            shortestIdx = i;
        }
        if (catalog[i].runtime > catalog[longestIdx].runtime) {
            longestIdx = i;
        }
    }

    cout << "\nQUEUE STATISTICS\n";
    cout << "  * Total titles: " << catalog.size() << '\n';
    cout << "  * Combined runtime: " << totalMinutes << " minutes\n";
    cout << "  * Total viewing time: " << hours << " hours, " << remainingMinutes << " minutes\n";
    cout << fixed << setprecision(1);
    cout << "  * Average runtime: " << averageRuntime << " minutes\n";
    cout << "  * Shortest title: " << catalog[shortestIdx].title
         << " (" << catalog[shortestIdx].runtime << " minutes)\n";
    cout << "  * Longest title: " << catalog[longestIdx].title
         << " (" << catalog[longestIdx].runtime << " minutes)\n";
}

// Search Handlers
void handleLinearSearch(const vector<MediaItem>& catalog) {
    if (catalog.empty()) {
        cout << "Your streaming queue is empty.\n";
        return;
    }
    string target = readNonEmptyString("Enter exact title to search (Linear): ", "Search title");
    int idx = linearSearchByTitle(catalog, target);

    if (idx == -1) {
        cout << "Title \"" << target << "\" was not found.\n";
    } else {
        cout << "Found at position " << (idx + 1) << ": "
             << catalog[idx].title << " [" << catalog[idx].genre << "] ("
             << catalog[idx].runtime << " minutes)\n";
    }
}

void handleRecursiveSearch(const vector<MediaItem>& catalog) {
    if (catalog.empty()) {
        cout << "Your streaming queue is empty.\n";
        return;
    }
    string target = readNonEmptyString("Enter exact title to search (Recursive): ", "Search title");
    int idx = findTitleRecursive(catalog, target, 0);

    if (idx == -1) {
        cout << "Title \"" << target << "\" was not found.\n";
    } else {
        cout << "Found at position " << (idx + 1) << ": "
             << catalog[idx].title << " [" << catalog[idx].genre << "] ("
             << catalog[idx].runtime << " minutes)\n";
    }
}

void handleBinarySearch(vector<MediaItem>& catalog) {
    if (catalog.empty()) {
        cout << "Your streaming queue is empty.\n";
        return;
    }

    // Binary search requires the collection to be sorted by title first
    sortByTitle(catalog);
    cout << "(Collection sorted alphabetically by title for binary search)\n";

    string target = readNonEmptyString("Enter exact title to search (Binary): ", "Search title");
    int idx = binarySearchByTitle(catalog, target);

    if (idx == -1) {
        cout << "Title \"" << target << "\" was not found.\n";
    } else {
        cout << "Found at position " << (idx + 1) << ": "
             << catalog[idx].title << " [" << catalog[idx].genre << "] ("
             << catalog[idx].runtime << " minutes)\n";
    }
}

// 03 | Main Menu
int main() {
    vector<MediaItem> catalog;
    bool running = true;

    while (running) {
        cout << "\n========================================\n"
             << "STREAMSORT++\n"
             << "Your Personal Streaming Queue Manager\n"
             << "========================================\n"
             << "1. Add a streaming title\n"
             << "2. Display streaming queue\n"
             << "3. Remove a streaming title\n"
             << "4. Linear search by title\n"
             << "5. Recursive search by title\n"
             << "6. Binary search by title\n"
             << "7. Sort by title\n"
             << "8. Sort by runtime\n"
             << "9. Display queue statistics\n"
             << "0. Exit application\n"
            << "----------------------------------------\n"
            << "Enter your choice: ";
try {
int choice = readMenuChoice();
switch (choice) {
case 1:
addTitle(catalog);
break;
case 2:
displayQueue(catalog);
break;
case 3:
removeTitle(catalog);
break;
case 4:
handleLinearSearch(catalog);
break;
case 5:
handleRecursiveSearch(catalog);
break;
case 6:
handleBinarySearch(catalog);
break;
case 7:
    if (catalog.empty()) {
cout << "Your streaming queue is empty. Nothing to sort.\n";
    } else {
sortByTitle(catalog);
cout << "Queue sorted alphabetically by title.\n";
displayQueue(catalog);
}
break;
case 8:
    if (catalog.empty()) {
cout << "Your streaming queue is empty. Nothing to sort.\n";
    } else {
sortByRuntime(catalog);
cout << "Queue sorted by runtime (shortest to longest).\n";
displayQueue(catalog);
}
break;
case 9:
displayStatistics(catalog);
break;
case 0:
running = false;
cout << "Exiting StreamSort++. Goodbye!\n";
break;
}
} catch (const exception& error) {
cout << "Error: " << error.what() << '\n';
}
}
return 0;
}