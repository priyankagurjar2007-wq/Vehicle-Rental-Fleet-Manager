#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
using namespace std;

// INPUT FUNCTIONS

string inputString(string msg)
{
    string s;
    cout << msg;
    getline(cin, s);
    return s;
}

int inputInt(string msg)
{
    string s;
    int n;
    while (true)
    {
        cout << msg;
        getline(cin, s);
        stringstream ss(s);

        if (ss >> n && !(ss >> s))
            return n;

        cout << "Invalid input! Try again.\n";
    }
}

double inputDouble(string msg)
{
    string s;
    double n;

    while (true)
    {
        cout << msg;
        getline(cin, s);
        stringstream ss(s);

        if (ss >> n && !(ss >> s) && n >= 0)
            return n;

        cout << "Enter a valid positive number.\n";
    }
}

// CUSTOMER CLASS

class Customer
{
public:
    string name, phone;

    Customer()
    {
        name = "";
        phone = "";
    }

    Customer(string n, string p)
    {
        name = n;
        phone = p;
    }

    void display()
    {
        cout << "Customer: " << name << endl;
        cout << "Phone: " << phone << endl;
    }
};

// BASE CLASS

class Vehicle
{
protected:
    const string registration;
    string model;
    bool available;

    Customer customer;

    int rentedDays;
    double rentPaid, deposit;

    static int rentedCount;

public:
    Vehicle(string r, string m) : registration(r)
    {
        model = m;
        available = true;
        rentedDays = 0;
        rentPaid = 0;
        deposit = 0;
    }

    virtual ~Vehicle() {}

    virtual double rentalCost(int days) = 0;
    virtual double lateFee(int days) = 0;
    virtual double depositAmount() = 0;
    virtual double fuelRate() = 0;
    virtual string getType() = 0;

    string getRegistration()
    {
        return registration;
    }

    bool isAvailable()
    {
        return available;
    }

    static int getRentedCount()
    {
        return rentedCount;
    }

    void display()
    {
        cout << left << setw(12) << registration
             << setw(12) << getType()
             << setw(15) << model
             << setw(12)
             << (available ? "Available" : "Rented")
             << endl;
    }

    // RENT VEHICLE

    void rentVehicle(Customer c, int days)
    {
        if (!available)
            throw runtime_error("Vehicle is already rented!");

        if (days <= 0)
            throw runtime_error("Invalid rental days!");

        customer = c;
        rentedDays = days;
        rentPaid = rentalCost(days);
        deposit = depositAmount();

        available = false;
        rentedCount++;
    }

    // RETURN VEHICLE

    void returnVehicle(int lateDays, double fuelLitres)
    {
        if (available)
            throw runtime_error("Vehicle is not rented!");

        double late = lateFee(lateDays);
        double fuel = fuelLitres * fuelRate();

        double deduction = late + fuel;
        double refund = deposit - deduction;
        double extra = 0;

        if (refund < 0)
        {
            extra = -refund;
            refund = 0;
        }

        cout << fixed << setprecision(2);

        cout << "\n========== RETURN BILL ==========\n";
        cout << "Registration: " << registration << endl;
        cout << "Vehicle Type: " << getType() << endl;
        customer.display();

        cout << "Rental Days: " << rentedDays << endl;
        cout << "Rental Amount Paid: Rs. " << rentPaid << endl;
        cout << "Security Deposit: Rs. " << deposit << endl;
        cout << "Late Days: " << lateDays << endl;
        cout << "Late Fee: Rs. " << late << endl;
        cout << "Fuel Used: " << fuelLitres << " litres\n";
        cout << "Fuel Adjustment: Rs. " << fuel << endl;
        cout << "Total Deduction: Rs. " << deduction << endl;
        cout << "Deposit Refund: Rs. " << refund << endl;
        cout << "Extra Amount Due: Rs. " << extra << endl;
        cout << "=================================\n";

        saveHistory(late, fuel, refund, extra);

        available = true;
        rentedCount--;

        rentedDays = 0;
        rentPaid = 0;
        deposit = 0;
        customer = Customer();
    }

    // RENTAL INFORMATION

    void rentalInfo()
    {
        if (!available)
        {
            cout << "\nRegistration: " << registration << endl;
            cout << "Vehicle: " << getType() << endl;
            customer.display();
            cout << "Rental Days: " << rentedDays << endl;
            cout << "Rental Amount: Rs. " << rentPaid << endl;
            cout << "Deposit: Rs. " << deposit << endl;
        }
    }

    // FILE HANDLING

    void saveHistory(double late, double fuel,
                     double refund, double extra)
    {
        ofstream file("rental_history.txt", ios::app);

        if (file.is_open())
        {
            file << "\nRETURN RECORD\n";
            file << "Registration: " << registration << endl;
            file << "Vehicle: " << getType() << endl;
            file << "Customer: " << customer.name << endl;
            file << "Phone: " << customer.phone << endl;
            file << "Rental Amount: " << rentPaid << endl;
            file << "Late Fee: " << late << endl;
            file << "Fuel Adjustment: " << fuel << endl;
            file << "Refund: " << refund << endl;
            file << "Extra Payment: " << extra << endl;
            file << "--------------------------\n";
            file.close();
        }
    }
};

int Vehicle::rentedCount = 0;

// BIKE CLASS

class Bike : public Vehicle
{
public:
    Bike(string r, string m) : Vehicle(r, m) {}

    double rentalCost(int days) override
    {
        return days * 500;
    }

    double lateFee(int days) override
    {
        return days * 150;
    }

    double depositAmount() override
    {
        return 1500;
    }

    double fuelRate() override
    {
        return 110;
    }

    string getType() override
    {
        return "Bike";
    }
};

// CAR CLASS

class Car : public Vehicle
{
public:
    Car(string r, string m) : Vehicle(r, m) {}

    double rentalCost(int days) override
    {
        return days * 1500;
    }

    double lateFee(int days) override
    {
        return days * 400;
    }

    double depositAmount() override
    {
        return 5000;
    }

    double fuelRate() override
    {
        return 110;
    }

    string getType() override
    {
        return "Car";
    }
};

// TRUCK CLASS

class Truck : public Vehicle
{
public:
    Truck(string r, string m) : Vehicle(r, m) {}

    double rentalCost(int days) override
    {
        return days * 2500;
    }

    double lateFee(int days) override
    {
        return days * 700;
    }

    double depositAmount() override
    {
        return 10000;
    }

    double fuelRate() override
    {
        return 100;
    }

    string getType() override
    {
        return "Truck";
    }
};

// RENTAL DESK CLASS

class RentalDesk
{
private:
    Vehicle* fleet[9];
    int totalVehicles;

public:

    // CONSTRUCTOR

    RentalDesk()
    {
        totalVehicles = 9;

        fleet[0] = new Bike("B101", "Honda");
        fleet[1] = new Bike("B102", "Bajaj");
        fleet[2] = new Bike("B103", "TVS");

        fleet[3] = new Car("C101", "Swift");
        fleet[4] = new Car("C102", "Honda");
        fleet[5] = new Car("C103", "Baleno");

        fleet[6] = new Truck("T101", "Tata");
        fleet[7] = new Truck("T102", "Ashok");
        fleet[8] = new Truck("T103", "Eicher");
    }

    // DESTRUCTOR

    ~RentalDesk()
    {
        for (int i = 0; i < totalVehicles; i++)
            delete fleet[i];
    }

    // SEARCH VEHICLE

    Vehicle* searchVehicle(string reg)
    {
        for (int i = 0; i < totalVehicles; i++)
        {
            if (fleet[i]->getRegistration() == reg)
                return fleet[i];
        }

        return nullptr;
    }

    // DISPLAY ALL VEHICLES

    void displayFleet()
    {
        cout << "\n========== FLEET STATUS ==========\n";

        cout << left << setw(12) << "Reg. No."
             << setw(12) << "Type"
             << setw(15) << "Model"
             << setw(12) << "Status" << endl;

        for (int i = 0; i < totalVehicles; i++)
            fleet[i]->display();

        cout << "\nTotal Vehicles: " << totalVehicles << endl;
        cout << "Rented Vehicles: "
             << Vehicle::getRentedCount() << endl;

        cout << "Available Vehicles: "
             << totalVehicles - Vehicle::getRentedCount()
             << endl;
    }

    // DISPLAY AVAILABLE VEHICLES

    void displayAvailable()
    {
        cout << "\n========== AVAILABLE VEHICLES ==========\n";

        for (int i = 0; i < totalVehicles; i++)
        {
            if (fleet[i]->isAvailable())
                fleet[i]->display();
        }
    }

    // RENT VEHICLE

    void rent()
    {
        displayAvailable();

        string reg = inputString("\nEnter Registration Number: ");

        Vehicle* v = searchVehicle(reg);

        if (v == nullptr)
        {
            cout << "Vehicle not found!\n";
            return;
        }

        try
        {
            if (!v->isAvailable())
                throw runtime_error("Vehicle is unavailable!");

            string name = inputString("Enter Customer Name: ");
            string phone = inputString("Enter Phone Number: ");

            if (name.empty() || phone.empty())
            {
                cout << "Details cannot be empty!\n";
                return;
            }

            int days = inputInt("Enter Rental Days: ");

            if (days <= 0)
            {
                cout << "Days must be greater than zero!\n";
                return;
            }

            Customer c(name, phone);

            v->rentVehicle(c, days);

            double rentAmount = v->rentalCost(days);
            double dep = v->depositAmount();

            cout << fixed << setprecision(2);

            cout << "\n========== RENTAL BILL ==========\n";
            cout << "Registration: " << reg << endl;
            cout << "Customer: " << name << endl;
            cout << "Rental Days: " << days << endl;
            cout << "Rental Amount: Rs. " << rentAmount << endl;
            cout << "Security Deposit: Rs. " << dep << endl;
            cout << "Total Collected: Rs. "
                 << rentAmount + dep << endl;
            cout << "=================================\n";

            saveBooking(reg, name, phone, days);
        }
        catch (exception &e)
        {
            cout << "Error: " << e.what() << endl;
        }
    }

    // SAVE BOOKING

    void saveBooking(string reg, string name,
                     string phone, int days)
    {
        ofstream file("rental_history.txt", ios::app);

        if (file.is_open())
        {
            file << "\nNEW RENTAL BOOKING\n";
            file << "Registration: " << reg << endl;
            file << "Customer: " << name << endl;
            file << "Phone: " << phone << endl;
            file << "Rental Days: " << days << endl;
            file << "Status: Vehicle Rented\n";
            file << "--------------------------\n";
            file.close();
        }
    }

    // RETURN VEHICLE

    void returnVehicle()
    {
        string reg = inputString("\nEnter Registration Number: ");

        Vehicle* v = searchVehicle(reg);

        if (v == nullptr)
        {
            cout << "Vehicle not found!\n";
            return;
        }

        try
        {
            if (v->isAvailable())
                throw runtime_error("Vehicle is not rented!");

            int late = inputInt("Enter Late Days: ");

            double fuel = inputDouble(
                "Enter Fuel Adjustment in Litres: ");

            v->returnVehicle(late, fuel);

            cout << "Vehicle returned successfully!\n";
        }
        catch (exception &e)
        {
            cout << "Error: " << e.what() << endl;
        }
    }

    // SEARCH VEHICLE

    void search()
    {
        string reg = inputString("\nEnter Registration Number: ");

        Vehicle* v = searchVehicle(reg);

        if (v == nullptr)
        {
            cout << "Vehicle not found!\n";
            return;
        }

        cout << "\nVehicle Found:\n";
        v->display();

        if (!v->isAvailable())
            v->rentalInfo();
    }

    // DISPLAY RENTED VEHICLES

    void displayRented()
    {
        bool found = false;

        cout << "\n========== RENTED VEHICLES ==========\n";

        for (int i = 0; i < totalVehicles; i++)
        {
            if (!fleet[i]->isAvailable())
            {
                fleet[i]->rentalInfo();
                cout << "--------------------------\n";
                found = true;
            }
        }

        if (!found)
            cout << "No vehicles are currently rented.\n";
    }

    // DISPLAY RENTAL HISTORY

    void showHistory()
    {
        ifstream file("rental_history.txt");

        if (!file.is_open())
        {
            cout << "No rental history available.\n";
            return;
        }

        string line;

        cout << "\n========== RENTAL HISTORY ==========\n";

        while (getline(file, line))
            cout << line << endl;

        file.close();
    }
};

// MAIN FUNCTION

int main()
{
    RentalDesk desk;
    int choice;

    cout << "\n====================================\n";
    cout << "   VEHICLE RENTAL MANAGEMENT SYSTEM\n";
    cout << "====================================\n";

    do
    {
        cout << "\n\n============== MAIN MENU ==============\n";

        cout << "1. Display All Vehicles\n";
        cout << "2. Display Available Vehicles\n";
        cout << "3. Rent a Vehicle\n";
        cout << "4. Return a Vehicle\n";
        cout << "5. Search Vehicle\n";
        cout << "6. Display Rented Vehicles\n";
        cout << "7. Display Rental History\n";
        cout << "8. Show Rental Counter\n";
        cout << "9. Exit\n";

        cout << "=======================================\n";

        choice = inputInt("Enter Your Choice: ");

        switch (choice)
        {
            case 1:
                desk.displayFleet();
                break;

            case 2:
                desk.displayAvailable();
                break;

            case 3:
                desk.rent();
                break;

            case 4:
                desk.returnVehicle();
                break;

            case 5:
                desk.search();
                break;

            case 6:
                desk.displayRented();
                break;

            case 7:
                desk.showHistory();
                break;

            case 8:
                cout << "Currently Rented Vehicles: "
                     << Vehicle::getRentedCount() << endl;
                break;

            case 9:
                cout << "Thank you for using our system!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 9);

    return 0;
}