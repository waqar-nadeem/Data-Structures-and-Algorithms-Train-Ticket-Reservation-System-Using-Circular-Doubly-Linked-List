#include <iostream>
#include <string>
using namespace std;

struct Seat {
    int seatNumber;
    string coachType;
    bool isAvailable; 
    string passengerName;
    Seat* next;
    Seat* prev;

    Seat(int num, string coach, bool available) 
        : seatNumber(num), coachType(coach), isAvailable(available), passengerName(""), next(nullptr), prev(nullptr) {}
};

class TrainReservationSystem {
private:
    Seat* head;
public:
    TrainReservationSystem() : head(nullptr) {}

    void addSeat(int seatNumber, string coachType) {
        Seat* newSeat = new Seat(seatNumber, coachType, true);
        if (!head) {
            head = newSeat;
            head->next = head;
            head->prev = head;
        } else {
            Seat* tail = head->prev;
            tail->next = newSeat;
            newSeat->prev = tail;
            newSeat->next = head;
            head->prev = newSeat;
        }
        cout << "Seat " << seatNumber << " added to the " << coachType << " coach.\n";
    }

    void bookSeat(int seatNumber, string passengerName) {
        Seat* temp = head;
        do {
            if (temp->seatNumber == seatNumber && temp->isAvailable) {
                temp->isAvailable = false;
                temp->passengerName = passengerName;
                cout << "Seat " << seatNumber << " successfully booked for " << passengerName << ".\n";
                return;
            }
            temp = temp->next;
        } while (temp != head);
        cout << "Seat " << seatNumber << " is either already booked or does not exist.\n";
    }
    void cancelBooking(int seatNumber) {
        Seat* temp = head;
        do {
            if (temp->seatNumber == seatNumber && !temp->isAvailable) {
                temp->isAvailable = true;
                temp->passengerName = "";
                cout << "Booking for seat " << seatNumber << " has been cancelled.\n";
                return;
            }
            temp = temp->next;
        } while (temp != head);
        cout << "Seat " << seatNumber << " is either not booked or does not exist.\n";
    }
    void checkSeatAvailability(int seatNumber) {
        Seat* temp = head;
        do {
            if (temp->seatNumber == seatNumber) {
                if (temp->isAvailable)
                    cout << "Seat " << seatNumber << " is available.\n";
                else
                    cout << "Seat " << seatNumber << " is booked by " << temp->passengerName << ".\n";
                return;
            }
            temp = temp->next;
        } while (temp != head);
        cout << "Seat " << seatNumber << " does not exist.\n";
    }
    void displaySeats() {
        if (!head) {
            cout << "No seats in the train.\n";
            return;
        }
        Seat* temp = head;
        cout << "Train seat layout:\n";
        do {
            cout << "Seat " << temp->seatNumber << " (" << temp->coachType << ") - ";
            if (temp->isAvailable)
                cout << "Available\n";
            else
                cout << "Booked by " << temp->passengerName << "\n";
            temp = temp->next;
        } while (temp != head);
    }
};
int main() {
    TrainReservationSystem train;
    int choice;
    while (true) {
        cout << "\nTrain Ticket Reservation System Menu:\n";
        cout << "1. Add Seat\n";
        cout << "2. Book Seat\n";
        cout << "3. Cancel Booking\n";
        cout << "4. Check Seat Availability\n";
        cout << "5. Display Seat Layout\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        int seatNumber;
        string passengerName, coachType;
        switch (choice) {
            case 1:
                cout << "Enter seat number: ";
                cin >> seatNumber;
                cout << "Enter coach type (AC/Sleeper): ";
                cin >> coachType;
                train.addSeat(seatNumber, coachType);
                break;
            case 2:
                cout << "Enter seat number: ";
                cin >> seatNumber;
                cout << "Enter passenger name: ";
                cin.ignore();
                getline(cin, passengerName);
                train.bookSeat(seatNumber, passengerName);
                break;
            case 3:
                cout << "Enter seat number to cancel booking: ";
                cin >> seatNumber;
                train.cancelBooking(seatNumber);
                break;
            case 4:
                cout << "Enter seat number to check availability: ";
                cin >> seatNumber;
                train.checkSeatAvailability(seatNumber);
                break;
            case 5:
                train.displaySeats();
                break;
            case 6:
                cout << "Exiting Train Ticket Reservation System.\n";
                return 0;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }
    return 0;
}
