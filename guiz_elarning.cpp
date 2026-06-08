#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>

using namespace std;

// Base Class
class User
{
private:
    string ownerName;
    string email;
    string phone;

public:
    User() {}

    User(string n, string e, string p)
    {
        ownerName = n;
        email = e;
        phone = p;
    }

    string getName()
    {
        return ownerName;
    }

    string getEmail()
    {
        return email;
    }

    string getPhone()
    {
        return phone;
    }
};

// Derived Class
class VehicleOwner : public User
{
private:
    string plateNumber;
    string vehicleType;
    int year;

public:
    VehicleOwner() {}

    VehicleOwner(string pNum, string vType, int y,
                 string name, string email, string phone)
        : User(name, email, phone)
    {
        plateNumber = pNum;
        vehicleType = vType;
        year = y;
    }

    string getPlate()
    {
        return plateNumber;
    }

    string getVehicleType()
    {
        return vehicleType;
    }

    int getYear()
    {
        return year;
    }
};

// Validation Functions
bool validateEmail(string email)
{
    return email.find('@') != string::npos &&
           email.find('.') != string::npos;
}

bool validatePhone(string phone)
{
    return phone.length() == 13 &&
           phone.substr(0, 4) == "+250";
}

bool validatePlate(string plate)
{
    return plate.length() == 7;
}

// Add Record
void addRecord()
{
    string plate, type, name, email, phone;
    int year;

    cout << "Enter Plate Number: ";
    cin >> plate;

    while (!validatePlate(plate))
    {
        cout << "Invalid Plate Number! Enter Again: ";
        cin >> plate;
    }

    cout << "Enter Vehicle Type: ";
    cin >> type;

    cout << "Enter Year: ";
    cin >> year;

    cin.ignore();

    cout << "Enter Owner Name: ";
    getline(cin, name);

    cout << "Enter Email: ";
    getline(cin, email);

    while (!validateEmail(email))
    {
        cout << "Invalid Email! Enter Again: ";
        getline(cin, email);
    }

    cout << "Enter Phone Number: ";
    getline(cin, phone);

    while (!validatePhone(phone))
    {
        cout << "Invalid Phone! Enter Again: ";
        getline(cin, phone);
    }

    VehicleOwner owner(
        plate,
        type,
        year,
        name,
        email,
        phone);

    ofstream file("records.txt", ios::app);

    file << owner.getPlate() << ","
         << owner.getVehicleType() << ","
         << owner.getYear() << ","
         << owner.getName() << ","
         << owner.getEmail() << ","
         << owner.getPhone()
         << endl;

    file.close();

    cout << "\nRecord Saved Successfully!\n";
}

// Display Records
void displayRecords()
{
    ifstream file("records.txt");

    string line;

    cout << "\n==============================================================\n";

    cout << left
         << setw(12) << "Plate"
         << setw(12) << "Type"
         << setw(8) << "Year"
         << setw(20) << "Owner"
         << setw(25) << "Email"
         << setw(15) << "Phone"
         << endl;

    cout << "==============================================================\n";

    while (getline(file, line))
    {
        stringstream ss(line);

        string plate, type, year, name, email, phone;

        getline(ss, plate, ',');
        getline(ss, type, ',');
        getline(ss, year, ',');
        getline(ss, name, ',');
        getline(ss, email, ',');
        getline(ss, phone, ',');

        cout << left
             << setw(12) << plate
             << setw(12) << type
             << setw(8) << year
             << setw(20) << name
             << setw(25) << email
             << setw(15) << phone
             << endl;
    }

    file.close();
}

// Search Record
void searchVehicle()
{
    string targetPlate;

    cout << "Enter Plate Number To Search: ";
    cin >> targetPlate;

    ifstream file("records.txt");

    string line;
    bool found = false;

    while (getline(file, line))
    {
        stringstream ss(line);

        string plate, type, year, name, email, phone;

        getline(ss, plate, ',');
        getline(ss, type, ',');
        getline(ss, year, ',');
        getline(ss, name, ',');
        getline(ss, email, ',');
        getline(ss, phone, ',');

        if (plate == targetPlate)
        {
            cout << "\nVehicle Found!\n";

            cout << "Plate Number : " << plate << endl;
            cout << "Vehicle Type : " << type << endl;
            cout << "Year         : " << year << endl;
            cout << "Owner Name   : " << name << endl;
            cout << "Email        : " << email << endl;
            cout << "Phone        : " << phone << endl;

            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "\nVehicle Not Found!\n";
    }

    file.close();
}

// Main Function
int main()
{
    int choice;

    do
    {
        cout << "\n===== VEHICLE REGISTRATION SYSTEM =====\n";
        cout << "1. Add Vehicle\n";
        cout << "2. Display Vehicles\n";
        cout << "3. Search Vehicle\n";
        cout << "4. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addRecord();
            break;

        case 2:
            displayRecords();
            break;

        case 3:
            searchVehicle();
            break;

        case 4:
            cout << "Program Closed.\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 4);

    return 0;
}