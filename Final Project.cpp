#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

using namespace std;

class ArrayManipulator {
private:
    static const int MAX_SIZE = 20;
    int arr[MAX_SIZE];
    int currentSize;

public:
    ArrayManipulator() {
        currentSize = 10;
        for (int i = 0; i < currentSize; i++) {
            arr[i] = i + 1;
        }
        for (int i = currentSize; i < MAX_SIZE; i++) {
            arr[i] = 0;
        }
    }

    // --- NEW HELPER METHOD ---
    bool isEmpty() const {
        return currentSize == 0;
    }

    void display() {
        if (currentSize == 0) {
            cout << "\n[Status] The array is empty.\n";
            return;
        }
        cout << "\n--- Current Array Contents ---\n[ ";
        for (int i = 0; i < currentSize; i++) {
            cout << arr[i] << " ";
        }
        cout << "]\n";
    }

    void insertElement(int value, int index) {
        if (currentSize >= MAX_SIZE) {
            cout << "\n[Error] Array is full.\n";
            return;
        }
        if (index < 0 || index > currentSize) {
            cout << "\n[Error] Invalid index. Must be between 0 and " << currentSize << ".\n";
            return;
        }

        // Shift elements to the right
        for (int i = currentSize; i > index; i--) {
            arr[i] = arr[i - 1];
        }
        arr[index] = value;
        currentSize++;
        cout << "\n[Success] Inserted " << value << " at index " << index << ".\n";
    }

    void deleteElement(int index) {
        if (currentSize == 0) {
            cout << "\n[Error] Array is empty.\n";
            return;
        }
        if (index < 0 || index >= currentSize) {
            cout << "\n[Error] Invalid index.\n";
            return;
        }

        int deletedValue = arr[index];
        // Shift elements to the left
        for (int i = index; i < currentSize - 1; i++) {
            arr[i] = arr[i + 1];
        }
        currentSize--;
        cout << "\n[Success] Deleted " << deletedValue << " from index " << index << ".\n";
    }

    void swapElements(int index1, int index2) {
        if (index1 < 0 || index1 >= currentSize || index2 < 0 || index2 >= currentSize) {
            cout << "\n[Error] Invalid indices.\n";
            return;
        }
        int temp = arr[index1];
        arr[index1] = arr[index2];
        arr[index2] = temp;
        cout << "\n[Success] Elements swapped.\n";
    }

    void reverseArray() {
        int start = 0;
        int end = currentSize - 1;
        while (start < end) {
            int temp = arr[start];
            arr[start] = arr[end];
            arr[end] = temp;
            start++;
            end--;
        }
        cout << "\n[Success] Array reversed.\n";
    }

    int findElement(int value) {
        for (int i = 0; i < currentSize; i++) {
            if (arr[i] == value) return i;
        }
        return -1;
    }

    void printToFile() {
        ofstream outFile("ArrayOutput.txt");
        if (outFile.is_open()) {
            outFile << "--- FINAL ARRAY DATA ---\n\n";
            outFile << "Contents: [ ";
            for (int i = 0; i < currentSize; i++) {
                outFile << arr[i] << " ";
            }
            outFile << "]\n";
            outFile.close();
            cout << "\n[Success] Saved to 'ArrayOutput.txt'.\n";
        } else {
            cout << "\n[Error] Could not create file.\n";
        }
    }
};

// --- GETLINE INPUT HANDLER ---
int getValidInt(string prompt) {
    string input;
    int validInt;

    while (true) {
        cout << prompt;
        getline(cin, input);

        try {
            size_t pos;
            validInt = stoi(input, &pos);

            // Checks if there are leftover letters after the number
            if (pos < input.length()) {
                cout << "[Input Error] Please enter numbers only.\n";
                continue;
            }
            return validInt;

        } catch (...) {
            cout << "[Input Error] That is not a valid number. Please try again.\n";
        }
    }
}

int main() {
    ArrayManipulator myArray;
    bool running = true;

    while (running) {
        cout << "\n--- Main Menu ---\n";
        cout << "1. Display Array\n2. Insert Element\n3. Delete Element\n";
        cout << "4. Swap Elements\n5. Reverse Array\n6. Find Element\n";
        cout << "7. Print File\n8. Exit\n";

        int choice = getValidInt("Choice (1-8): ");
        int val, idx1, idx2;

        switch (choice) {
            case 1: 
                myArray.display(); 
                break;
            case 2:
                val = getValidInt("Value to insert: ");
                idx1 = getValidInt("Index to insert at: ");
                myArray.insertElement(val, idx1);
                break;
            case 3:
                if (myArray.isEmpty()) {
                    cout << "\n[Error] Array is empty. Cannot delete elements.\n";
                    break;
                }
                idx1 = getValidInt("Index to delete: ");
                myArray.deleteElement(idx1);
                break;
            case 4:
                if (myArray.isEmpty()) {
                    cout << "\n[Error] Array is empty. Cannot swap elements.\n";
                    break;
                }
                idx1 = getValidInt("First index: ");
                idx2 = getValidInt("Second index: ");
                myArray.swapElements(idx1, idx2);
                break;
            case 5: 
                if (myArray.isEmpty()) {
                    cout << "\n[Error] Array is empty. Cannot reverse.\n";
                    break;
                }
                myArray.reverseArray(); 
                break;
            case 6:
                if (myArray.isEmpty()) {
                    cout << "\n[Error] Array is empty. Cannot search.\n";
                    break;
                }
                val = getValidInt("Value to find: ");
                idx1 = myArray.findElement(val);
                if (idx1 != -1) cout << "\n[Result] Found at index: " << idx1 << "\n";
                else cout << "\n[Result] Element not found (-1).\n";
                break;
            case 7: 
                myArray.printToFile(); 
                break;
            case 8:
                cout << "\nExiting. Goodbye!\n";
                running = false;
                break;
            default: 
                cout << "\n[Error] Invalid choice.\n";
        }
    }
    return 0;
}