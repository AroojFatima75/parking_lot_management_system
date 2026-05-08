#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <cmath>
using namespace std;

struct Car {
    string number;
    string owner;
    string model;
    time_t entryTime;
    int slot;
    Car* next;
    Car(const string& num, const string& own, const string& mod, time_t t, int s)
        : number(num), owner(own), model(mod), entryTime(t), slot(s), next(NULL) {}
};

class ParkingLot {
private:
    Car* front;    // queue front (oldest car)
    Car* rear;     // queue rear (newest car)
    const int totalSlots;
    bool slotOccupied[16]; // 1-based index; slotOccupied[i] = true if occupied
    // For simplicity use fixed-size array sized totalSlots+1 (index 1..totalSlots)
    double ratePerHour;

public:
    ParkingLot(int slots, double rate = 20.0)
        : front(NULL), rear(NULL), totalSlots(slots), ratePerHour(rate) {
        for (int i = 1; i <= totalSlots; ++i) slotOccupied[i] = false;
    }

    ~ParkingLot() {
        while (!isEmpty()) dequeue(false); // cleanup nodes without printing billing
    }

    bool isFull() const {
        int used = 0;
        for (int i = 1; i <= totalSlots; ++i) if (slotOccupied[i]) ++used;
        return used == totalSlots;
    }

    bool isEmpty() const {
        return front == NULL;
    }

    // Helper: find first available slot (lowest number)
    int findFirstFreeSlot() const {
        for (int i = 1; i <= totalSlots; ++i) {
            if (!slotOccupied[i]) return i;
        }
        return -1; // no slot
    }

    // Helper: check duplicate car number
    bool existsCarNumber(const string& num) const {
        Car* temp = front;
        while (temp) {
            if (temp->number == num) return true;
            temp = temp->next;
        }
        return false;
    }

    // Enqueue: add car to queue and assign first free slot
    void enqueue(const string& num, const string& owner, const string& model) {
        if (isFull()) {
            cout << "\nParking is Full! Cannot add car " << num << ".\n";
            return;
        }
        if (existsCarNumber(num)) {
            cout << "\nCar with number '" << num << "' already parked. Duplicate not allowed.\n";
            return;
        }

        int slot = findFirstFreeSlot();
        if (slot == -1) {
            cout << "\nNo free slot found (unexpected). Try again.\n";
            return;
        }

        time_t now = time(NULL);
        Car* newCar = new Car(num, owner, model, now, slot);

        // mark slot occupied
        slotOccupied[slot] = true;

        // add to queue
        if (rear == NULL) {
            front = rear = newCar;
        } else {
            rear->next = newCar;
            rear = newCar;
        }

        cout << "\nCar added successfully! Assigned Slot: " << slot << endl;
        cout << "Entry Time: " << ctime(&newCar->entryTime);
    }

    // Dequeue: remove the car at the front of the queue (FIFO)
    // showBilling: if true prints billing details; set false when called from destructor
    void dequeue(bool showBilling = true) {
        if (isEmpty()) {
            cout << "\nParking is Empty! No car to remove.\n";
            return;
        }
        Car* temp = front;
        front = front->next;
        if (front == NULL) rear = NULL;

        // free the slot
        slotOccupied[temp->slot] = false;

        // compute duration and billing
        time_t exitTime = time(NULL);
        double secondsParked = difftime(exitTime, temp->entryTime);
        int minutesParked = secondsParked / 60;
        if (minutesParked < 0) minutesParked = 0;

        int hours = minutesParked / 60;
        int minutes = minutesParked % 60;
        double bill = (minutesParked / 60.0) * ratePerHour;

        if (showBilling) {
            cout << "\n---- Car Exit (FIFO) ----\n";
            cout << "Car Number : " << temp->number << "\n";
            cout << "Owner      : " << temp->owner << "\n";
            cout << "Model      : " << temp->model << "\n";
            cout << "Slot       : " << temp->slot << "\n";
            cout << "Entry Time : " << ctime(&temp->entryTime);
            cout << "Exit Time  : " << ctime(&exitTime);
            cout << "Duration   : " << hours << " hour(s) and " << minutes << " minute(s)\n";
            cout << fixed << setprecision(2);
            cout << "Rate       : " << ratePerHour << " per hour\n";
            cout << "Parking Fee: " << bill << "\n";
            cout << "-------------------------\n";
        }

        delete temp;
    }

    // Search car by number and print details (if parked)
    void searchCar(const string& num) const {
        if (isEmpty()) {
            cout << "\nParking is Empty!\n";
            return;
        }
        Car* temp = front;
        while (temp) {
            if (temp->number == num) {
                cout << "\nCar Found!\n";
                cout << "Car Number : " << temp->number << "\n";
                cout << "Owner      : " << temp->owner << "\n";
                cout << "Model      : " << temp->model << "\n";
                cout << "Slot       : " << temp->slot << "\n";
                cout << "Entry Time : " << ctime(&temp->entryTime);
                return;
            }
            temp = temp->next;
        }
        cout << "\nCar with number '" << num << "' not found in parking.\n";
    }

    // Display the parking as realistic Parking Lines Style (vertical list)
    void displayParkingLines() const {
        cout << "\n=== Parking Layout (Realistic Lines Style) ===\n";
        for (int i = 1; i <= totalSlots; ++i) {
            cout << "| " << setw(2) << i << " | ";
            if (slotOccupied[i]) {
                // find which car is in this slot
                Car* temp = front;
                while (temp && temp->slot != i) temp = temp->next;
                if (temp) {
                    // show car number truncated/padded for neatness
                    string carNum = temp->number;
                    string status = carNum;
                    if (status.size() > 12) status = status.substr(0, 12);
                    cout << left << setw(12) << status << " | Occupied\n";
                } else {
                    // inconsistent state (shouldn't happen)
                    cout << left << setw(12) << "UNKNOWN" << " | Occupied\n";
                }
            } else {
                cout << left << setw(12) << "Empty" << " | Empty\n";
            }
            cout << "|---|------------|--------|\n";
        }
        cout << "Total slots: " << totalSlots << "\n";
        int occ = 0;
        for (int i = 1; i <= totalSlots; ++i) if (slotOccupied[i]) ++occ;
        cout << "Occupied    : " << occ << "\n";
        cout << "Available   : " << (totalSlots - occ) << "\n";
    }

    // Display detailed queue order (front -> rear) with full details
    void displayDetailedQueue() const {
        if (isEmpty()) {
            cout << "\nParking is Empty!\n";
            return;
        }
        cout << "\n--- Parked Cars FIFO Order (Front -> Rear) ---\n";
        Car* temp = front;
        int idx = 1;
        while (temp) {
            cout << idx++ << ". Slot " << setw(2) << temp->slot
                 << " | Number: " << temp->number
                 << " | Owner: " << temp->owner
                 << " | Model: " << temp->model
                 << " | Entry: " << ctime(&temp->entryTime);
            temp = temp->next;
        }
        cout << "----------------------------------------------\n";
    }

    // Check availability summary
    void checkAvailability() const {
        int occ = 0;
        for (int i = 1; i <= totalSlots; ++i) if (slotOccupied[i]) ++occ;
        cout << "\nTotal Slots: " << totalSlots << "\n";
        cout << "Occupied   : " << occ << "\n";
        cout << "Available  : " << (totalSlots - occ) << "\n";
    }

    // Optional: remove specific car by number (not FIFO) - useful for real life if needed
    // This function will remove a car from middle of queue and maintain queue order.
    void removeSpecificCar(const string& num) {
        if (isEmpty()) {
            cout << "\nParking is Empty! No car to remove.\n";
            return;
        }

        Car* curr = front;
        Car* prev = NULL;
        while (curr && curr->number != num) {
            prev = curr;
            curr = curr->next;
        }
        if (!curr) {
            cout << "\nCar '" << num << "' not found.\n";
            return;
        }

        // unlink node
        if (curr == front) {
            // removing front -> behave like dequeue
            dequeue();
            return;
        } else {
            prev->next = curr->next;
            if (curr == rear) rear = prev;
            // free slot
            slotOccupied[curr->slot] = false;

            // billing
            time_t exitTime = time(NULL);
            double secondsParked = difftime(exitTime, curr->entryTime);
            int minutesParked = secondsParked / 60;
            if (minutesParked < 0) minutesParked = 0;
            int hours = minutesParked / 60;
            int minutes = minutesParked % 60;
            double bill = (minutesParked / 60.0) * ratePerHour;

            cout << "\n---- Car Exit (Removed Specifically) ----\n";
            cout << "Car Number : " << curr->number << "\n";
            cout << "Owner      : " << curr->owner << "\n";
            cout << "Model      : " << curr->model << "\n";
            cout << "Slot       : " << curr->slot << "\n";
            cout << "Entry Time : " << ctime(&curr->entryTime);
            cout << "Exit Time  : " << ctime(&exitTime);
            cout << "Duration   : " << hours << " hour(s) and " << minutes << " minute(s)\n";
            cout << fixed << setprecision(2);
            cout << "Rate       : " << ratePerHour << " per hour\n";
            cout << "Parking Fee: " << bill << "\n";
            cout << "-----------------------------------------\n";

            delete curr;
        }
    }
};

int main() {
    const int SLOTS = 15;
    const double RATE = 20.0; // set your rate per hour here
    
    ParkingLot lot(SLOTS, RATE);

    int choice;
    do {
        cout << "\n========== Parking Lot Management (15 slots) ==========\n";
        cout << "1. Add Car (Enter Parking)\n";
        cout << "2. Remove Car (Exit - FIFO)\n";
        cout << "3. Remove Specific Car (Exit - by Number)\n";
        cout << "4. Display Parking (Realistic Lines Style)\n";
        cout << "5. Display Detailed Queue (Front -> Rear)\n";
        cout << "6. Search Car by Number\n";
        cout << "7. Check Availability Summary\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter a number between 1 and 8.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                string num, owner, model;
                cout << "Enter Car Number (no spaces): ";
                cin >> num;
                cin.ignore(); // consume newline before getline
                cout << "Enter Owner Name: ";
                getline(cin, owner);
                cout << "Enter Car Model: ";
                getline(cin, model);
                lot.enqueue(num, owner, model);
                break;
            }
            case 2:
                lot.dequeue(true);
                break;
            case 3: {
                string num;
                cout << "Enter Car Number to remove: ";
                cin >> num;
                lot.removeSpecificCar(num);
                break;
            }
            case 4:
                lot.displayParkingLines();
                break;
            case 5:
                lot.displayDetailedQueue();
                break;
            case 6: {
                string num;
                cout << "Enter Car Number to search: ";
                cin >> num;
                lot.searchCar(num);
                break;
            }
            case 7:
                lot.checkAvailability();
                break;
            case 8:
                cout << "Exiting. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 8);

    return 0;
}

