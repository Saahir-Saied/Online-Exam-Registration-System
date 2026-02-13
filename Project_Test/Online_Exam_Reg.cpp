// ONLINE EXAM REGISTRATION
#include <iostream>
#include <string>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <vector>
using namespace std;

class user
{
public:
    string username;
    string password;
    void reg()
    {
        cout << "\n" << setw(25) << left << "=== Registration ===\n";
        cout << setw(16) << setfill(' ') << "Enter username: ";
        cin >> username;
        cout << setw(20) <<right << "Enter password: ";
        cin >> password;
        cout << setw(25) << "Registration successful!\n\n";

        ofstream outfile("users.txt", ios::app);
        if (outfile.is_open())
        {
            outfile << username << " " << password << "\n";
            outfile.close();
        }
        else 
        {
            cout << setw(25) << "Error saving registration data!\n";
        }
    }
    virtual void display() = 0;
};

class student : public user
{
public:
    string f_name, s_name, address, gender;
    int age, id;
    int seat_no=seat();
    void details()
    {
        cout << "\n" << setw(25) << "=== Enter Student Details ===\n";
        cout << setw(25) << "Enter first name: ";
        cin >> f_name;
        cout << setw(25) << "Enter last name: ";
        cin >> s_name;
        cout << setw(25) << "Enter address: ";
        cin >> address;
        cout << setw(25) << "Enter age: ";
        cin >> age;
        cout << setw(25) << "Enter gender: ";
        cin >> gender;
        cout << setw(25) << "Details recorded successfully!\n\n";

        ofstream outfile("details.txt", ios::app);
        if (outfile.is_open())
        {
            outfile << f_name << " " << s_name << " " << age << " " << gender << " " << address << " " << seat_no << "\n";
            outfile.close();
        }
    }

    inline int seat()
    {
        seat_no = 1 + rand() % 100;
        return seat_no;
    }

    void display()
    {
        ifstream infile("details.txt");
        if (infile.is_open())
        {
            string line;
            while (getline(infile,line))
            {
                cout << "\n" << setw(25) << "=== Student Information ===\n";
                cout << setw(25) << "Name: " << f_name << " " << s_name << "\n";
                cout << setw(25) << "Age: " << age << "\n";
                cout << setw(25) << "Gender: " << gender << "\n";
                cout << setw(25) << "Address: " << address << "\n";
                cout << setw(25) << "Seat Number: " << seat_no << "\n\n";
                break;
            }
            infile.close();
        }
        
    }
};

class exam 
{
public:
    
    float percentage;
    exam() : percentage(75.00) {}

    exam(float per) : percentage(per) {}

    bool operator<=(exam e1)
    {
        return percentage <= e1.percentage;
    }
};

class manager : public student, public exam 
{
public:
    vector<int> selectedSubjects;
    int subject;
    void selectSubjects(int numSub=3) 
    {
        int numSubjects = numSub;
        
        if (numSubjects >= 1 && numSubjects <= 3) 
        {
            selectedSubjects.clear();
            
            if (numSubjects == 3)
            {
                selectedSubjects.push_back(1);
                selectedSubjects.push_back(2);
                selectedSubjects.push_back(3);
                
                cout << setw(25) << "Subjects selected successfully!\n\n";
            }
            else
            {
                cout << setw(25) << "Enter the subject numbers: ";
                for (int i = 0; i < numSubjects; ++i) 
                {
                    cin >> subject;
                    if (subject >= 1 && subject <= 3) 
                    {
                        selectedSubjects.push_back(subject);
                    }
                    else 
                    {
                        cout << setw(25) << "Invalid subject number. Please enter a number between 1 and 3.\n";
                        --i;
                    }
                }
                displaySubjects();
                cout << setw(25) << "Subjects selected successfully!\n\n";
            }
           
        }

        else 
        {
            cout << setw(25) << "Invalid number of subjects. Please choose 1, 2, or 3 subjects.\n";
        }
    }

    void displaySubjects() 
    {
        cout << "\n" << setw(25) << "=== Selected Subjects ===\n";
        for (int subject : selectedSubjects) 
        {
            cout << setw(15) << "Subject " << subject << "\n";
        }
        cout << endl;
    }
};

class mainmenu : public manager {
public:
    bool check(const string& u, const string& p) {
        ifstream infile("users.txt");
        string file_u, file_p;

        if (infile.is_open())
        {
            while (infile >> file_u >> file_p) 
            {
                if (file_u == u && file_p == p) 
                {
                    return true;
                }
            }
            infile.close();
        }
        return false;
    }

    bool loggedIn = false;

    void login() 
    {
        string u, p;
        cout << "\n" << setw(25) << "=== Login ===\n";
        cout << setw(25) << "Enter username: ";
        cin >> u;
        cout << setw(25) << "Enter password: ";
        cin >> p;

        if (check(u, p)) 
        {
            loggedIn = true;
            cout << setw(25) << "Access Granted!\n\n";
        }
        else 
        {
            cout << setw(25) << "Login Failed! Details not matched.\n\n";
        }
    }

    template<class T>
    bool check(T inputPercentage) 
    {
        return percentage <= inputPercentage;
    }

    void menu() 
    {
        int ch, ch1, ch2, ch3, feePaid = 0;
        int numSub;
        float percentageInput;
        cout << "\n" << setw(25) << "=== Welcome to the Online Exam Registration System ===\n";

        do
        {
            cout << "\n" << setw(25) << "1. New Registration\n"
                << setw(25) << "2. Already Registered\n"
                << setw(25) << "3. Exit\n";
            cout << setw(25) << "Choose an option: ";
            cin >> ch;
            try
            {
                if (ch == 1) 
                {
                    reg();
                    login();
                    if (!loggedIn) continue; // If login fails, skip the rest of the loop

                    cout << "\n" << setw(25) << "1. Add Student Details\n"
                        << setw(25) << "2. Logout\n";
                    cout << setw(25) << "Choose an option: ";
                    cin >> ch1;
                    try
                    {
                        if (ch1 == 1) 
                        {
                            details();
                            exam e1;
                            cout << setw(25) << "Enter percentage: ";
                            cin >> percentageInput;
                            exam e2(percentageInput);

                            if (check(percentageInput)) 
                            {
                                cout << setw(25) << "Eligible to register for the exam.\n";

                                do
                                {
                                    cout << "\n" << setw(25) << "1. Select Subjects\n"
                                        << setw(25) << "2. Pay Fees\n"
                                        << setw(25) << "3. Logout\n";
                                    cout << setw(25) << "Choose an option: ";
                                    cin >> ch2;
                                    try
                                    {
                                        if (ch2 == 1) 
                                        {

                                            cout << "\n" << setw(25) << "=== Select Subjects ===\n";
                                            cout << setw(25) << "Available Subjects:\n";
                                            cout << setw(15) << "1. Subject 1" << setw(15) << "2. Subject 2" << setw(15) << "3.Subject 3\n";
                                            cout << setw(25) << "Number of subjects you want to select (1, 2, or 3): ";
                                            cin >> numSub;
                                            selectSubjects(numSub);
                                        }
                                        else if (ch2 == 2) 
                                        {
                                            display();
                                            displaySubjects();
                                            float totalFee = fees(numSub);
                                            cout << setw(25) << "Total Fee: "
                                                << fixed << setprecision(2) << totalFee << "\n";
                                            cout << setw(25) << "Press 1 to pay fees: ";
                                            cin >> ch3;

                                            try
                                            {
                                                if (ch3 == 1) 
                                                {
                                                    if (feePaid == 1) 
                                                    {
                                                        cout << setw(25) << "You have already paid the fees.\n";
                                                    }
                                                    else 
                                                    {
                                                        cout << setw(25) << "Fees paid successfully!\n";
                                                        feePaid = 1;
                                                        ch2 = 3;
                                                        ch1 = 2;
                                                        /*cout << "Press any key to continue..." << endl;
                                                        system("pause");*/
                                                    }
                                                }
                                                else
                                                {
                                                    cout << setw(25) << "Invalid Input.\n";
                                                    throw ch3;
                                                }
                                            }
                                            catch (int) 
                                            {
                                                cout << setw(45) << "Please re-enter your choice: \n";
                                            }
                                        }
                                        
                                        else if (ch2 == 3) 
                                        {
                                            loggedIn = false; // Absolute logout
                                            break;
                                        }

                                        else
                                        {
                                            throw ch2;
                                        }
                                    }
                                    catch (int)
                                    {
                                        cout << setw(45) << "Re-enter your choice: " << endl;
                                    }
                                } while (loggedIn && ch2 != 3);
                            }
                            else 
                            {
                                cout << setw(25) << "You are not eligible to register.\n\n";
                            }
                        }
                        
                        else if(ch1==2)
                        {
                            loggedIn = false; // Logout if the user chooses option 2
                        }

                        else
                        {
                            throw ch1;
                        }
                    }
                    catch (int)
                    {
                        cout << setw(45) << "Re-enter your choice: " << endl;
                    }
                }
                else if (ch == 2) {
                    login();
                    cout << setw(25) << "1. Display Details\n" << setw(25) << "2.Logout\n\n";
                    int ch4;
                    cin >> ch4;
                    if (ch4 == 1)
                    {
                        ifstream infile("details.txt");
                        if (infile.is_open())
                        {
                            string line;
                            while (getline(infile, line))
                            {
                                cout << "\n" << setw(25) << "=== Student Information ===\n";
                                cout << setw(25) << "Name: " << f_name << " " << s_name << "\n";
                                cout << setw(25) << "Age: " << age << "\n";
                                cout << setw(25) << "Gender: " << gender << "\n";
                                cout << setw(25) << "Address: " << address << "\n";
                                cout << setw(25) << "Seat Number: " << seat_no << "\n\n";
                                //break;
                            }
                            infile.close();
                        }
                        displaySubjects();
                    }
                    else if (ch4 == 2)
                    {
                        break;
                    }
                }
                else
                {
                    throw ch;
                }
            }
            catch (int)
            {
                cout << setw(45) << "Re-enter your choice: " << endl;
            }
            
        } while (ch != 3);

        cout << setw(25) << "Exiting system. Thank you!\n";
        exit(0);
    }
    friend float fees(float);
};

float fees(float t) 
{
    return 500 * t;
}

int main()
{
    mainmenu m1;
    m1.menu();
    return 0;
}