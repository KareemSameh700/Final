// Final.cpp : This file contains the 'main' function. Program execution begins and ends there.
//


#include <iostream>
#include <string>
#include <vector>
#include <fstream> //save and load data
using namespace std;
struct cars {
    string Brand;
    string Model;
    string Type;
    double price_day;
    int ID;
    int plate_number;
    bool availability;
};
struct customors {
    string Name;
    int ID;
    string phone;
    int license_number;
    int completed_rentals;
};
struct Rental {
    string start_day;
    string planned_day;
    string actual_return_day;
    double late_fee;
    double total_cost;
    int rental_ID;
    int customor_ID;
    int car_ID;
};
struct agent {
    string name;
    string password;
    int ID;
};

int main()
{
    static vector <cars> Allcars;
    static vector<Rental> Allrentals;

    // Load the rental data from the file and store it in the Allrentals vector
    ifstream rentalReadfile("rentals.txt");// Open the rentals.txt file for reading

    Rental temprental;// Create a temporary Rental object to hold the data read from the file

    while (getline(rentalReadfile, temprental.start_day))// Read the start day as a string
    {
        getline(rentalReadfile, temprental.planned_day);
        getline(rentalReadfile, temprental.actual_return_day);

        rentalReadfile >> temprental.late_fee;// Read the late fee as a double
        rentalReadfile >> temprental.total_cost;// Read the total cost as a double
        rentalReadfile >> temprental.rental_ID;// Read the rental ID as an integer
        rentalReadfile >> temprental.customor_ID;// Read the customer ID as an integer
        rentalReadfile >> temprental.car_ID;// Read the car ID as an integer

        rentalReadfile.ignore();

        Allrentals.push_back(temprental);
    }

    rentalReadfile.close();
    // Display the loaded rental data

    ifstream Carsreadfile("cars.txt");

    cars tempcar;

    // Read the car data from the file and store it in the Allcars vector
    while (getline(Carsreadfile, tempcar.Brand)) // Read the car brand as a string
    {
        getline(Carsreadfile, tempcar.Model);// Read the car model as a string
        getline(Carsreadfile, tempcar.Type);// Read the car type as a string

        Carsreadfile >> tempcar.ID; // Read the car ID as an integer
        Carsreadfile >> tempcar.price_day; // Read the price per day as a double
        Carsreadfile >> tempcar.plate_number; // Read the plate number as an integer

        string status;
        Carsreadfile >> status;// Read the availability status as a string

        tempcar.availability = (status == "Available"); // Convert string to boolean

        Carsreadfile.ignore();

        Allcars.push_back(tempcar);
    }

    Carsreadfile.close();
    // Display the loaded car data


    vector<customors> newcustomor;
    vector<customors> oldcustomers;

    ifstream customerreadfile("customers.txt");

    customors tempcustomer; // Create a temporary customors object to hold the data read from the file that will be stored in the oldcustomers vector

    // Read the customer data from the file
    while (getline(customerreadfile, tempcustomer.Name))
    {
        customerreadfile >> tempcustomer.ID;
        customerreadfile >> tempcustomer.license_number;
        customerreadfile.ignore();

        getline(customerreadfile, tempcustomer.phone);

        customerreadfile >> tempcustomer.completed_rentals;
        customerreadfile.ignore();

        oldcustomers.push_back(tempcustomer);
    }

    customerreadfile.close();


    //------ start of the main program -------



    agent employee;

    employee.ID = 12345678;
    employee.name = "Ahmed12311";
    employee.password = "ahmed@ahmed";

    string username;
    string password;
    int id;

    cout << "Welcome!" << endl << "log in to continue" << endl;

    cout << "Enter the user name" << endl;
    getline(cin, username);

    cout << "Enter the Your ID" << endl;
    cin >> id;
    cin.ignore();

    cout << "Enter the Password" << endl;
    getline(cin, password);

    if (username == employee.name && password == employee.password && id == employee.ID)
    {
        cout << "Welcome again" << endl;

        int choice;

        cout << "\n CAR RENTAL SYSTEM " << endl;
        cout << "1. Cars" << endl;
        cout << "2. Customers" << endl;
        cout << "3. Rentals" << endl;
        cout << "4. Exit" << endl;
        cout << "Choose an option: ";

        cin >> choice;

        if (choice == 1)
        {
            int carChoice;

            cout << "\n CARS SECTION " << endl;
            cout << "1. Add a Car" << endl;
            cout << "2. Back to Main Menu" << endl;
            cout << "Choose an option: ";

            cin >> carChoice;

            if (carChoice == 1)
            {
                ofstream file("cars.txt", ios::app);
                cars addcar;

                cout << "Enter the Brand of the car" << endl;
                cin.ignore();
                getline(cin, addcar.Brand);
                file << addcar.Brand << endl;

                cout << "Enter the Model of the car" << endl;
                getline(cin, addcar.Model);
                file << addcar.Model << endl;

                cout << "Enter the Type of the car" << endl;
                getline(cin, addcar.Type);
                file << addcar.Type << endl;

                cout << "Enter the ID of the car" << endl;
                cin >> addcar.ID;
                file << addcar.ID << endl;

                cout << "Enter the Price per day for the car" << endl;
                cin >> addcar.price_day;
                file << addcar.price_day << endl;

                cout << "Enter the Plate number of the car" << endl;
                cin >> addcar.plate_number;
                file << addcar.plate_number << endl;

                cout << "Is the car available now? Press 1 if available & 0 if not." << endl;
                cin >> addcar.availability;

                if (addcar.availability == 0)
                    file << "Not available" << endl;
                else
                    file << "Available" << endl;

                file.close();

                Allcars.push_back(addcar);

                cout << "Car added successfully!" << endl;
            }

            else if (carChoice == 2)
            {
                cout << "Returning to Main Menu..." << endl; // Handle the case when the user chooses to go back to the main menu
            }// should be implemented to go back to the main menu

            else
            {
                cout << "Invalid choice!" << endl;
            }
        }

        else if (choice == 2)
        {
            int customerChoice;

            cout << "\n CUSTOMERS SECTION " << endl;
            cout << "1. Add a Customer" << endl;
            cout << "2. Back to Main Menu" << endl;
            cout << "Choose an option: ";

            cin >> customerChoice;


            if (customerChoice == 1)
            {
                ofstream file("customers.txt", ios::app);

                int choice;

                do
                {
                    customors addcustomer;

                    cout << "Enter the Name of the customer" << endl;
                    cin.ignore();
                    getline(cin, addcustomer.Name);
                    file << addcustomer.Name << endl;

                    cout << "Enter the ID of the customer" << endl;
                    cin >> addcustomer.ID;
                    file << addcustomer.ID << endl;

                    cout << "Enter the License number of the customer" << endl;
                    cin >> addcustomer.license_number;
                    file << addcustomer.license_number << endl;

                    cout << "Enter the Phone number of the customer" << endl;
                    cin >> addcustomer.phone;
                    file << addcustomer.phone << endl;

                    cout << "Enter the Completed rentals of the customer" << endl;
                    cin >> addcustomer.completed_rentals;
                    file << addcustomer.completed_rentals << endl;

                    newcustomor.push_back(addcustomer);

                    cout << "Customer added successfully!" << endl;

                    cout << "Do you want to add another customer? Press 1 for yes and 0 for no." << endl;
                    cin >> choice;

                } while (choice == 1); // Loop to add multiple customers if the AGENT chooses to do so




                file.close(); // Close the file after writing the customer data
            }

            else if (customerChoice == 2)
            {
                cout << "Returning to Main Menu..." << endl;// should be done
            }
            else
            {
                cout << "Invalid choice!" << endl;
            }
        }

        else if (choice == 3)
        {
            cout << "Rentals section" << endl;

            int rentalChoice;

            cout << "Do you want to create a new rental? Press 1 for yes and 0 for no." << endl;
            cin >> rentalChoice;
            cin.ignore();

            if (rentalChoice == 1)
            {
                int customerID;
                cout << "Enter the Customer ID:" << endl;
                cin >> customerID;

                bool customerFound = false;


                for (int j = 0; j < oldcustomers.size(); j++) // Check in the oldcustomers vector (from the last run)
                {
                    if (oldcustomers[j].ID == customerID)
                    {
                        customerFound = true;
                        cout << "Customer found: " << oldcustomers[j].Name << endl;
                        break;
                    }
                }

                for (int j = 0; j < newcustomor.size() && !customerFound; j++)// Check in the newcustomor vector (from the current run)
                {
                    if (newcustomor[j].ID == customerID)
                    {
                        customerFound = true;
                        cout << "Customer found: " << newcustomor[j].Name << endl;
                        break;
                    }
                }

                if (customerFound == false)
                {
                    cout << "Customer not found!" << endl;
                }

            }



            else if (choice == 4)
            {
                cout << "Goodbye!" << endl;
            }

            else
            {
                // Handle invalid input
                cout << "Invalid choice!" << endl;
            }
        }
        else
        {
            cout << "Wrong Data";
        }

    }

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
