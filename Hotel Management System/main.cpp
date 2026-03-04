#include <iostream>
#include <vector>

using namespace std;

class Room{
public:
    int roomNumber;
    string type;
    float price;
    bool isBooked;

    Room(int r, string t, float p){
        roomNumber = r;
        type = t;
        price - p;
        isBooked = false;
    }

    void displayRoom(){
        cout << "Room No: "<< roomNumber
             << " | Type: "<< type
             << " | Price: "<<price
             << " | Status: "<< (isBooked ? "Booked" : "Available") <<endl;
    }
};

class Customer{
public:
    string name;
    string phone;
    int bookedRoom;
    int stayDays;
    float totalBill;

    Customer(string n, string p, int r, int d, float bill){
        name = n;
        phone = p;
        bookedRoom = r;
        stayDays = d;
        totalBill = bill;
    }

    void displayCustomer(){
        cout << "Name: "<< name
             << " | Phone: "<< phone
             << " | Room No: "<< bookedRoom
             << " | Stay: "<< stayDays << "days"
             << " | Bill: "<< totalBill<< endl;
    }
};

class Hotel{
private:
    vector<Room> rooms;
    vector<Customer> customers;

public:
    void addRoom(){
        int no;
        string type;
        float price;
        cout << "\nEnter Room Number: ";
        cin >> no;
        cout << "Enter Room Type (Single/Double/Deluxe):  ";
        cin >> type;
        cout << "Enter Price per Night: ";
        cin >> price;

        //check for duplicate
        for(int i = 0; i < rooms.size(); i++){
            if (rooms[i].roomNumber == no){
                cout << "Room number already exists!\n";
                return;
            }
        }

        rooms.push_back(Room(no, type, price));
        cout << "Room Added Sucessfully!\n";
    }

    void showAllRooms(){
        if(rooms.empty()){
            cout << "\n No rooms available.\n";
            return;
        }
        cout << "\n    Room List    \n";
        for (int i = 0; i < rooms.size(); i++){
            rooms[i].displayRoom();
        }
    }

    void bookRoom() {
        int roomNo;
        cout << "\n Enter Room Number to Book: ";
        cin >> roomNo;

        int index = -1;
        for(int i = 0; i < rooms.size(); i++){
            if(rooms[i].roomNumber == roomNo && rooms[i].isBooked == false){
                index = i;
                break;
            }
        }

        if (index == -1){
            cout << "Room not available or already booked\n";
            return;
        }

        string name, phone;
        int days;
        cout<< "Enter Customer Name: ";
        cin >> name;
        cout << "Enter Phone: ";
        cin >> phone;
        cout << "Enter Number of Days to Stay: ";
        cin>> days;

        float bill = rooms[index].price * days;
        rooms[index].isBooked = true;
        customers.push_back(Customer(name, phone, roomNo, days, bill));
        cout << "\nRoom " << roomNo << " Booked Sucessfully!\n";
        cout << "Estimated Bill: Rs. " << bill << endl;

    }

    void checkOut(){
        int roomNo;
        cout << "\n Enter Room Number to Checkout: ";
        cin >> roomNo;

        int roomIndex = -1;
        for (int i = 0; i < rooms.size(); i++){
            if (rooms[i].roomNumber == roomNo){
                roomIndex = i;
                break;
            }
        }

        if (roomIndex == -1 || !rooms[roomIndex].isBooked){
            cout << "\nInvalid Room Number or Room not booked\n";
            return;
        }

        //find customer
        int custIndex = -1;
        for (int i = 0; i < customers.size(); i++){
            if (customers[i].bookedRoom == roomNo) {
                custIndex = i;
                break;
            }
        }

        if (custIndex == -1){
            cout << "Customer not found \n";
            return;
        }

        cout << "\n      BILL SUMMARY      \n\n";
        cout << "Customer: "<< customers[custIndex].name << endl;
        cout << "Phone: " << customers[custIndex].phone << endl;
        cout << "Room No: " << roomNo << endl;
        cout << "Stay Days: "<< customers[custIndex].stayDays << endl;
        cout << "Room Type: "<< rooms[roomIndex].type << endl;
        cout << "Rate perr Night: Rs. "<< rooms[roomIndex].price << endl;
        cout << "Total BIll: Rs. "<< customers[custIndex].totalBill << endl;

        //make  room available again
        rooms[roomIndex].isBooked = false;
        customers.erase(customers.begin() + custIndex);

        cout << "Checkout Complete. Thank you for staying\n";
    }

    void showCustomers() {
        if (customers.empty()){
            cout << "\n No customers currently.\n";
            return;
        }
        cout << "\n       Current Customers      \n";
        for (int i = 0; i < customers.size(); i++){
            customers[i].displayCustomer();
        }
    }


};

int main(){
    Hotel h;
    int choice;

    cout << "       HOTEL MANAGEMENT SYSTEM       \n";

    do{
        cout << "\n1. Add Room";
        cout << "\n2. Show All Rooms";
        cout << "\n3. Book Room";
        cout << "\n4. CheckoutRoom";
        cout << "\n5. Show Customers";
        cout << "\n6. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice){
            case  1 : h.addRoom(); break;
            case  2 : h.showAllRooms(); break;
            case  3 : h.bookRoom(); break;
            case  4 : h.checkOut(); break;
            case  5 : h.showCustomers(); break;
            case  6 : cout << "Exiting.. \n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}

