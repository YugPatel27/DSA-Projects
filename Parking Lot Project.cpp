#include <iostream>
using namespace std;

const int MAX_SLOTS = 10;

struct Vehicle {
    string number;
    int entryTime;
    int slot;
    Vehicle* next;
};

struct ExitVehicle {
    string number;
    int exitTime;
};

class ParkingLot {
private:
    Vehicle* head;
    bool occupied[MAX_SLOTS];
    ExitVehicle exitStack[MAX_SLOTS];
    int stackTop;

public:
    ParkingLot() {
        head = NULL;
        for (int i = 0; i < MAX_SLOTS; i++) occupied[i] = false;
        stackTop = -1;
    }

    int findNearestSlot() {
        for (int i = 0; i < MAX_SLOTS; i++)
            if (!occupied[i]) return i;
        return -1;
    }

    void parkVehicle(string number, int time) {
        int slot = findNearestSlot();
        if (slot == -1) {
            cout << "Parking Full!\n";
            return;
        }

        Vehicle* newNode = new Vehicle;
        newNode->number = number;
        newNode->entryTime = time;
        newNode->slot = slot;
        newNode->next = head;
        head = newNode;

        occupied[slot] = true;

        cout << "Vehicle " << number << " parked at slot " << slot << " at time " << formatTime(time) << endl;
    }

    void removeVehicle(string number, int exitTime) {
        Vehicle* prev = NULL;
        Vehicle* curr = head;

        while (curr != NULL && curr->number != number) {
            prev = curr;
            curr = curr->next;
        }

        if (curr == NULL) {
            cout << "Vehicle not found!\n";
            return;
        }

        int bill = calculateBill(curr->entryTime, exitTime);
        cout << "Vehicle " << number << " removed from slot " << curr->slot
             << ". Bill: Rs " << bill << " for parking from " << formatTime(curr->entryTime)
             << " to " << formatTime(exitTime) << endl;

        occupied[curr->slot] = false;
        pushExitHistory(number, exitTime);

        if (prev == NULL) head = curr->next;
        else prev->next = curr->next;

        delete curr;
    }

    void searchVehicle(string number) {
        Vehicle* temp = head;
        while (temp != NULL) {
            if (temp->number == number) {
                cout << "Vehicle " << number << " is at slot " << temp->slot
                     << ", entered at " << formatTime(temp->entryTime) << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Vehicle not found!\n";
    }

    void showExitHistory() {
        if (stackTop == -1) {
            cout << "No exits yet.\n";
            return;
        }
        cout << "Recent exits:\n";
        for (int i = stackTop; i >= 0; i--) {
            cout << exitStack[i].number << " exited at " << formatTime(exitStack[i].exitTime) << endl;
        }
    }

private:
    int calculateBill(int entry, int exit) {
        int duration = exit - entry;
        if (duration <= 0) duration = 1;
        return duration * 2; // Rs 2 per minute
    }

    void pushExitHistory(string number, int time) {
        if (stackTop < MAX_SLOTS - 1) {
            stackTop++;
            exitStack[stackTop].number = number;
            exitStack[stackTop].exitTime = time;
        }
    }

    string formatTime(int totalMinutes) {
        int h = totalMinutes / 60;
        int m = totalMinutes % 60;
        char str[6];
        sprintf(str, "%02d:%02d", h, m);
        return string(str);
    }
};

int timeToMinutes(string timeStr) {
    int hour = (timeStr[0] - '0') * 10 + (timeStr[1] - '0');
    int minute = (timeStr[3] - '0') * 10 + (timeStr[4] - '0');
    return hour * 60 + minute;
}


int main() {
    ParkingLot lot;
    int choice;
    string number, timeStr;

    do {
        cout << "\n--- Parking Lot Menu ---\n";
        cout << "1. Park Vehicle\n2. Remove Vehicle\n3. Search Vehicle\n4. Show Exit History\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter vehicle number (e.g., GJ01FF0245): ";
                cin >> number;
                cout << "Enter entry time (HH:MM): ";
                cin >> timeStr;
                lot.parkVehicle(number, timeToMinutes(timeStr));
                break;

            case 2:
                cout << "Enter vehicle number (e.g., GJ01FF0245): ";
                cin >> number;
                cout << "Enter exit time (HH:MM): ";
                cin >> timeStr;
                lot.removeVehicle(number, timeToMinutes(timeStr));
                break;

            case 3:
                cout << "Enter vehicle number to search: ";
                cin >> number;
                lot.searchVehicle(number);
                break;

            case 4:
                lot.showExitHistory();
                break;

            case 5:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 5);
    return 0;
}
