/*
    XVIRUS19 is a program that able to let user register / login account, input covid - 19 result and output SOP.
*/
#include <iostream>
#include <iomanip>
#include <string> // To define a string variable
#include <sstream>
#include <fstream>// For read, write, open file
#include <cctype> // For isdigit() function
#include <cstdlib>// For use pause and clear screen
using namespace std;

/*
    Database function: For write and read data that store in txt file
*/
const int maximum_users = 1000;
struct User
{
    string phone;
    string name;
    string address;
    string password;
    string result;
};

/*
    Define function
*/
#define UNDERLINE "\033[4m" // For start underline
#define CLOSEUNDERLINE "\033[0m" // For ending the underline

/*
    Function prototype
*/
int login_register_menu();
int load_data();
void user_login();
void user_register();
void save(struct User data[], int count);
int menu(string phone);
int covid19_test_result(string phone);
void show_category(string phone);
void update_category(string phone, string category);
void profile(string phone);
void password_hint(User user);

/*
    Main function
*/
int main(void)
{
    login_register_menu();

    return 0;
}

/*
    Login & register menu function: For display purpose
*/
int login_register_menu()
{
    int option;
    string user_phone;

    while (true)
    {
        system("cls");
        cout << "\n\n+---------MENU---------+" << endl;
        cout << " [ 1 ] Login" << endl;
        cout << " [ 2 ] Register" << endl;
        cout << " [ 3 ] Exit" << endl;
        cout << "+----------------------+" << endl;

        cout << "Enter a value: ";
        cin >> option;
        switch (option)
        {
        case 1:
            // Go to login function
            user_login();
            break;
            // If user login succeeded go to user menu
        case 2:
            user_register();
            // Go to register function
            break;
        case 3:
            // Terminate the program
            return 0;
            break;
        default:
            // Input error feedback
            cout << "Invalid value, please try again" << endl;
            system("pause");
            cin.clear();
            cin.ignore(50, '\n');
        }
    }

    return 0;
}

/*
    To load user data from txt file
*/
int load_data(User data[])
{
    int count = 0;

    // Read file
    ifstream databaseUser("databaseUser.txt");
    string line;
    while (getline(databaseUser, line) && count < maximum_users)
    {
        stringstream ss(line);
        string phone, username, address, password, result;
        // The ss stands for read a string from text file, the '/' stand for stop when read this '/'.
        getline(ss, phone, '/');
        getline(ss, username, '/');
        getline(ss, address, '/');
        getline(ss, password, '/');
        getline(ss, result, '/');
        // Add user's data into array of structs
        data[count].phone = phone;
        data[count].name = username;
        data[count].address = address;
        data[count].password = password;
        data[count].result = result[0]; // convert result from string to char
        count++;
    }
    databaseUser.close();
    return count;
}

/*
    Login function
*/
void user_login()
{
    User data[maximum_users];
    int count = load_data(data);

    while (true)
    {
        system("cls");
        string phone, password;
        string answer;
        cout << "\n\n+----------LOGIN----------+\n";
        cout << "Enter [esc] at phone number or password to return\n";
        cout << "Enter your phone number: ";
        cin >> phone; //key in phone number

        // Check input field
        if (phone == "esc" || phone == "ESC")
        {
            return;
        }

        // Check if phone number is in the database
        int user_index = -1;
        for (int i = 0; i < count; i++)
        {
            if (data[i].phone == phone)
            {
                user_index = i;
                break;
            }
        }

        if (user_index == -1) // Phone number not found
        {
            cout << "Invalid phone number\n";
            system("pause");
            continue;
        }

        cout << "Enter your password: ";
        cin >> password; //key in password

        // Check input field
        if (password == "esc" || password == "ESC")
        {
            return;
        }

        if (data[user_index].password != password) // Incorrect password
        {
            cout << "Incorrect password\n";
            system("pause");
            system("cls");
            password_hint(data[user_index]);

        }
        else
        {
            cout << "User located\n";
            system("pause");
            menu(phone);
            break;
        }

    }

    return;
}

/*
    Register New User
*/
void user_register()
{
    User data[maximum_users];
    int count = load_data(data), alpha;
    bool all_digits;

    while (true)
    {
        all_digits = true;
        alpha = 1;
        system("cls");
        cout << "\n\n+----------REGISTER----------+\n";
        cout << "Enter [esc] at phone number or password to return\n";
        string phone, username, address, password, result;
        cout << "Enter your phone number: ";
        cin.ignore();
        getline(cin, phone);
        //alphabet not allowed in phone number
        if (phone == "esc" || phone == "ESC")
        {
            return;
        }
        for (int i = 0; i < phone.length(); i++)
        {
            if (!isdigit(phone[i]))
            {
                all_digits = false;
                break;
            }
        }
        if (!all_digits)
        {
            cout << "Invalid phone number\n";
            system("pause");
        }
        else
        {
            cout << "Enter your full name: ";
            getline(cin, username);
            // validate the username to contain only alphabet and blank
            if (!isalpha(username[0])) {
                cout << "The first word must be a letter.\n";
                system("pause");
            }
            else
            {
                for (int i = 0; i < username.length(); i++) {
                    if (!isalpha(username[i]) && username[i] != ' ')
                        alpha = 0;
                }
                if (alpha == 0) {
                    cout << "Username can contain alphabet and blank only.\n";
                    system("pause");
                }
                else
                {
                    cout << "Enter your address: ";
                    getline(cin, address);

                    cout << "Enter your password: ";
                    getline(cin, password);

                    if (password == "esc" || password == "ESC")
                    {
                        return;
                    }
                    string password2;
                    cout << "Enter your password again: ";
                    getline(cin, password2);
                    // Check password is match with confirm password
                    if (password2 == "esc" || password2 == "ESC")
                    {
                        return;
                    }
                    // Check the first password is equal to the second password or not
                    else if (password != password2)
                    {
                        cout << "Password not match\n";
                        system("pause");
                    }
                    // Check the password have at least 6 digits or not
                    else if (password.length() < 6)
                    {
                        cout << "Invalid password. Please enter at least 6 digits\n";
                        system("pause");
                    }

                    else
                    {
                        // Check if user phone number already exists in data or not
                        bool is_exist = false;
                        for (int i = 0; i < count; i++)
                        {
                            if (phone == data[i].phone)
                            {
                                is_exist = true;
                                break;
                            }
                        }

                        if (is_exist)
                        {
                            cout << "\nUser already exists\n";
                            system("pause");
                            return;
                        }

                        else
                        {
                            // Save user's information if no error
                            result = '0';
                            User user = { phone, username, address, password, result };
                            data[count] = user;
                            count++;
                            save(data, count);
                            cout << "\nRegistered successfully\n";
                            system("pause");
                            return;
                        }
                    }
                }
            }
        }
    }
}

/*
    Save user data to file
*/
void save(struct User data[], int count) {
    ofstream file("databaseUser.txt");

    for (int i = 0; i < count; i++)
    {
        file << data[i].phone << '/'
             << data[i].name << '/'
             << data[i].address << '/'
             << data[i].password << '/'
             << data[i].result << '\n';
    }

    file.close();
    return;
}

/*
    Menu function: For display purpose
*/
int menu(string phone)
{
    int option;
    
    do
    {
        system("cls");
        cout << "\n\n+-----Welcome to XVIRUS19-----+\n";
        cout << " [ 1 ] Enter Test Result" << endl;
        cout << " [ 2 ] Category" << endl;
        cout << " [ 3 ] Profile" << endl;
        cout << " [ 4 ] Logout" << endl;
        cout << "+------------------------------+\n";

        cout << "Enter a value: ";
        cin >> option;

        if (option == 1)
            // Go to test function
            covid19_test_result(phone);
        else if (option == 2)
            // Go to category function
            show_category(phone);
        else if (option == 3)
            // Go to profile function
            profile(phone);
        else if (option != 4)
        {
            cout << "Invalid value, please try again." << endl;
            system("pause");
            cin.clear();
            cin.ignore(50, '\n');
        }
    } while (option != 4);

    return 0;
}

/*
    Enter COVID-19 test result function
*/
int covid19_test_result(string phone)
{
    string result, category, close_contact, event, travel;
    while (true)
    {
        system("cls");
        cout << "\n\n+---------TestResult---------+\n";
        cout << " [ 1 ] Positive\n";
        cout << " [ 2 ] Negative\n";
        cout << " [ 3 ] Exit\n";
        cout << "+----------------------------+\n";
        cout << "Please enter your result : ";
        cin >> result;

        if (result == "1") // For Category A
        {
            cout << "You are tested positive. \n"; 
            category = "1";
            break;
        }
        else if (result == "2")
        {
            cout << "Have you had close contact with any confirmed COVID-19 cases ?\n";
            cout << " [ 1 ] Yes\n";
            cout << " [ 2 ] No\n";
            cin >> close_contact;
            if (close_contact == "1") // For Category B
            {
                category = "2";
                break;
            }
            else if (close_contact == "2")
            {
                cout << "\nHave you attended any event associated with COVID-19 cluster ?\n";
                cout << " [ 1 ] Yes\n";
                cout << " [ 2 ] No\n";
                cin >> event;
                if (event == "1") // For casual contact
                {
                    category = "3";
                    break;
                }
                else if (event == "2")
                {
                    cout << "\nHave you traveled abroad within the last 14 days ?\n";
                    cout << " [ 1 ] Yes\n";
                    cout << " [ 2 ] No\n";
                    cin >> travel;
                    if (travel == "1") // For casual contact
                    {
                        category = "3";
                        break;
                    }
                    else if (travel == "2") // For the classification of Mysejahtera
                    {
                        category = "4";
                        break;
                    }
                    else
                    {
                        cout << "Invalid value, please try again\n";
                        system("pause");
                    }
                }
                else
                {
                    cout << "Invalid value, please try again\n";
                    system("pause");
                }
            }
            else
            {
                cout << "Invalid value, please try again\n";
                system("pause");
            }
        }
        else if (result == "3")
            return 0;
        else
        {
            cout << "Invalid value, please try again\n";
            system("pause");

        }
    }

    update_category(phone, category);
    show_category(phone);
    return 0;
}

/*
    To show the category of the user
*/
void show_category(string phone)
{
    system("cls");
    ifstream databaseUser("databaseUser.txt");
    string line;
    if (databaseUser.is_open())
    {
        while (getline(databaseUser, line))
        {
            if (line.find(phone) == 0)
            {
                // Find the position of the last forward slash in the line
                char last_slash = line.find_last_of('/');

                // Extract the last string from the line
                string last_string = line.substr(last_slash + 1);

                // Get the last character of the last string
                char last_char = last_string.back();

                cout << "YOUR CATEGORY IS:\n\n";

                switch (last_char)
                {
                case '1': // For tested positive
                    cout << "\n\n+-------------------------------------Category-------------------------------------+\n";
                    cout << "Category\t: A\n";
                    cout << "Quarantine time\t: 7 days\n";
                    cout << "Description\t: You must quarantine for 7 days.\n";
                    cout << "\t\t  However, you can released earlier if tested negative on Day 4.\n" << flush;
                    cout << "+------------------------------------------------------------------------------------+\n";
                    system("pause");
                    break;

                case '2': // For stay with closed contact
                    cout << "\n\n+-------------------------------------Category-------------------------------------+\n";
                    cout << "Category\t: B\n";
                    cout << UNDERLINE << "FOR ASYMPTOMATIC\t" << CLOSEUNDERLINE << endl;
                    cout << "Quarantine time\t: No need to quarantine\n";
                    cout << "Test Require\t: None\n";
                    cout << "Description\t: If you stay with tested positive COVID-19 patient, you must quarantine for 3 days.";
                    cout << "\n\t\t  You need to have a self-test at Day 1 and Day 3.";
                    cout << "\n\t\t  You only can be released if you have a self - test negative on Day 3.\n\n";

                    cout << UNDERLINE << "FOR SYMPTOMATIC\t" << CLOSEUNDERLINE << endl;
                    cout << "Quarantine time\t: 3 days\n";
                    cout << "Test Require\t: Self-test on Day 1 and Day 3\n";
                    cout << "Description\t: If you stay with tested positive COVID-19 patient, you must quarantine for 3 days.";
                    cout << "\n\t\t  You only can be released if you have a self - test negative on Day 3 and symptoms have improved.\n";
                    cout << "+------------------------------------------------------------------------------------+\n";
                    system("pause");
                    break;

                case '3': // For casual contact
                    cout << "\n\n+-------------------------------------Category-------------------------------------+\n";
                    cout << "Category\t: Casual Contact\n";
                    cout << "Quarantine time\t: No need to quarantine\n";
                    cout << "Description\t: You are allowed to access on campus.\n";
                    cout << "+------------------------------------------------------------------------------------+\n";
                    system("pause");
                    break;

                case '4': // For totally ntg one
                    cout << "\n\n+-------------------------------------Category-------------------------------------+\n";
                    cout << "Category\t: Classification in MySejahtera\n";
                    cout << "Description\t: You are allowed to access on campus and stay safe.\n";
                    cout << "+------------------------------------------------------------------------------------+\n";
                    system("pause");
                    break;

                default: // All user must key in their test value only can check
                    cout << "You are new user, please enter your test result\n";
                    system("pause");
                    break;
                }
            }
        }
        databaseUser.close();
    }
    return;
}

/*
    Update the lastest test for user
*/
void update_category(string phone, string category)
{
    ifstream databaseUser("databaseUser.txt");
    ofstream tempFile("temp.txt"); // Create a temporary file to write the updated lines and also prevent the data lose when happen error 
    string line;
    if (databaseUser.is_open() && tempFile.is_open())
    {
        while (getline(databaseUser, line))
        {
            if (line.find(phone) == 0)
            {
                // Find the position of the last forward slash in the line
                char last_slash = line.find_last_of('/');

                // Extract the last string from the line
                string last_string = line.substr(last_slash + 1);

                // Replace the last string with a new string
                line.replace(last_slash + 1, last_string.length(), category);
            }
            // Write the updated line to the temporary file
            tempFile << line << endl;
        }
        databaseUser.close();
        tempFile.close();
        remove("databaseUser.txt");
        rename("temp.txt", "databaseUser.txt");
    }
    return;
}
/*
    Profile function (use for change password)
*/
void profile(string phone){
    User data[maximum_users];
    int count = load_data(data);
    string option;
    // Search for the user after login
    int index = -1;
    for (int i = 0; i < count; i++)
    {
        if (data[i].phone == phone)
        {
            index = i;
        }
    }

    while (true)
    {
        if (index != -1)
        {
            // Display user's profile details
            system("cls");
            cout << "\n\n+--------------Profile--------------+\n";
            cout << " Name: " << data[index].name << endl;
            cout << " Address: " << data[index].address << endl;
            cout << " Phone Number: " << data[index].phone << endl;
            cout << " [ 1 ] Change Password" << endl;
            cout << " [ 2 ] Exit Profile Page" << endl;
            cout << "+-----------------------------------+\n";

            cout << "Enter a value: ";
            cin >> option;

            if (option == "1") 
            {
                // Allow user change password
                string old_pw, new_pw;
                bool found = false;
                // To find the user locate at which row of database
                for (int i = 0; i < maximum_users; i++) 
                {
                    if (data[i].phone == phone) 
                    {
                        found = true;
                        // Input the old password
                        cout << "Enter old password: ";
                        cin >> old_pw;
                        
                        // Check the current password is correct kah
                        if (data[i].password != old_pw) 
                        {
                            cout << "Incorrect password\n";
                            system("pause");
                        }
                        // If correct, can allow then input a new password
                        else {
                            cout << "Enter new password: ";
                            cin >> new_pw;
                            if (new_pw == old_pw) 
                            {
                                cout << "The password is same as old password\n";
                                system("pause");
                            }
                            else if (new_pw.length() < 6)
                            {
                                cout << "Invalid password. Please enter at least 6 digits\n";
                                system("pause");
                            }
                            else 
                            {
                                data[i].password = new_pw;

                                // Save updated data to file
                                ofstream update_f("databaseUser.txt");
                                for (int j = 0; j < count; j++) 
                                {
                                    update_f << data[j].phone << "/"
                                        << data[j].name << "/"
                                        << data[j].address << "/"
                                        << data[j].password << "/"
                                        << data[j].result << endl;
                                }
                                update_f.close();
                                cout << "Your password has changed successfully\n";
                                system("pause");
                                return;
                            }
                        }
                    }
                }
            }
            else if (option == "2") {
                // Go back to menu
                break;
            }

            else {
                cout << "Invalid value, please try again\n";
                cin.clear();
                cin.ignore(50, '\n');
                system("pause");
            }
        }
    }
    return;
}

/*
    Give password hint to the user
*/
void password_hint(User user)
{
    User data[maximum_users];
    int count = load_data(data);
    string answer;
    while (true)
    {
        cout << "+-------------------------+\n";
        cout << "[ 1 ] Password Hint\n";
        cout << "[ 2 ] Exit\n";
        cout << "+-------------------------+\n";
        cin >> answer;

        // Check for invalid input
        if (answer != "1" && answer != "2")
        {
            cout << "Invalid value. Please enter 1 or 2.\n";
            system("pause");
            system("cls");
            continue;
        }
        else
        {
            break;
        }
    }

    string password = user.password;
    string hint = password.substr(0, 3);
    if (answer == "1") // Forgot password
    {
        system("pause");
        system("cls");
        cout << "+-------------------------+\n";
        for (int i = 3; i < password.length(); i++)
        {
            hint += "*";
        }
        cout << "Password hint: " << hint << endl;
        cout << "Characters left: " << password.length() - 3 << endl;
        cout << "+-------------------------+\n";
        system("pause");
        system("cls");
    }
    else // Exit
    {
        return;
    }
}
