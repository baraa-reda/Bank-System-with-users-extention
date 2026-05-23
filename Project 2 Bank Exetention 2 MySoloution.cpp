#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <iostream>
using namespace std;

const string ClientsFileName = "Clients.txt";

const string UsersFileName = "Users.txt";

enum enMenue { eShowClientList = 1, eAddNewClient, eDeleteClient, eUpdateClient, eFindClient, eTransations, eManageUsers, eLogout };

enum enTransatcions { eDeposit = 1, eWithdraw, eTotalBalances, eMainMenue };

enum enManageUsers { eListUsers = 1, eAddNewUser, eDeleteUser, eUpdateUser, eFindUser, eMainMenu};

enum enPermission { pListClients = 1, pAddNewClient = 2, pDeleteClient = 4, pUpdateClient = 8, pFindClient = 16, pTransactions = 32, pManageusers = 64 };

void ShowMainMenue();

void ShowTransactionsMenue();

void ShowManageUsersMenue();

void Login();

bool CheckAccessPermission(enPermission Permission);

void ShowAccessDeniedScreen();

void GoBackToMainMenu();

struct stClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance = 0;
    bool MarkForDelete = false;
};

struct stUser
{
    string Username;
    string Password;
    short Permission = 0;
    bool MarkDelete = false;
};

stUser CurrentUser;

vector <string> SplitString(string S1, string delim)
{
    vector < string > vString;
    short pos = 0;
    string sWord;

    while ((pos = S1.find(delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos);

        if (sWord != "")
        {
            vString.push_back(sWord);
        }

        S1.erase(0, pos + delim.length());
    }

    if (S1 != "")
    {
        vString.push_back(S1);
    }

    return vString;
}


stClient ConvertLineToRecord(string S1, string seperator = "#//#")
{
    vector <string> vString = SplitString(S1, seperator);
    stClient Client;

    Client.AccountNumber = vString[0];
    Client.PinCode = vString[1];
    Client.Name = vString[2];
    Client.Phone = vString[3];
    Client.AccountBalance = stod(vString[4]);

    return Client;
}

stUser ConvertUserLineToRecord(string S1, string seperator = "#//#")
{
    vector <string> vString = SplitString(S1, seperator);
    stUser User;

    User.Username = vString[0];
    User.Password = vString[1];
    User.Permission = stoi(vString[2]);

    return User;
}

string ConvertRecordToLine(stClient Client, string Seperator = "#//#")
{
    string S1;

    S1 += Client.AccountNumber + Seperator;
    S1 += Client.PinCode + Seperator;
    S1 += Client.Name + Seperator;
    S1 += Client.Phone + Seperator;
    S1 += to_string(Client.AccountBalance);

    return S1;
}

string ConvertUserRecordToLine(stUser User, string Seperator = "#//#")
{
    string S1;

    S1 += User.Username + Seperator;
    S1 += User.Password + Seperator;
    S1 += to_string(User.Permission);

    return S1;
}

string ReadAccountNumber()
{
    string AccountNumber;
    cout << "Please Enter Account Number ? ";
    cin >> AccountNumber;
    return AccountNumber;
}

string ReadUsername()
{
    string Username;
    cout << "Please Enter Username ? ";
    cin >> Username;
    return Username;
}

string ReadPassword()
{
    string Username;
    cout << "Please Enter a Password ? ";
    cin >> Username;
    return Username;
}

vector <stClient> LoadClientsDataFromFile(string FileName)
{
    vector <stClient> vClients;
    fstream MyFile;

    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        stClient Client;
        string Line;

        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            vClients.push_back(Client);
        }

        MyFile.close();
    }

    return vClients;
}

vector <stUser> LoadUsersDataFromFile(string FileName)
{
    vector <stUser> vUsers;
    fstream MyFile;

    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        stUser User;
        string Line;

        while (getline(MyFile, Line))
        {
            User = ConvertUserLineToRecord(Line);
            vUsers.push_back(User);
        }

        MyFile.close();
    }

    return vUsers;
}

bool FindClientByAccountNumber(vector <stClient>& vClients, stClient& Client, string AccountNumber)
{
    for (stClient& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }

    return false;
}

bool FindUserByUsername(vector <stUser>& vUsers, string Username, stUser& User)
{
    for (stUser& U : vUsers)
    {
        if (U.Username == Username)
        {
            User = U;
            return true;
        }
    }

    return false;
}

bool IsValidUsernameAndPassword(vector <stUser>& vUsers, stUser& User, string Username, string Password)
{
    for (stUser& U : vUsers)
    {
        if (U.Username == Username && U.Password == Password)
        {
            User = U;
            return true;
        }
    }

    return false;
}

bool ClientExistByAccountNumber(string AccountNumber, string FileName)
{
    vector <stClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string Line;
        stClient Client;

        while (getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;
            }
            vClients.push_back(Client);
        }

        MyFile.close();
        return false;
    }

    return false;
}

bool IsUserExistByUsername(string Username, string FileName)
{
    fstream MyFile;

    MyFile.open(FileName, ios::in);

    if (MyFile.is_open())
    {
        string Line;
        stUser User;

        while (getline(MyFile, Line))
        {
            User = ConvertUserLineToRecord(Line);
            if (User.Username == Username)
            {
                MyFile.close();
                return true;
            }
        }

        MyFile.close();
    }

    return false;
}

stClient ReadClientInfo()
{
    stClient C;

    cout << "\n\nEnter Account Number ? ";
    getline(cin >> ws, C.AccountNumber);

    while (ClientExistByAccountNumber(C.AccountNumber, ClientsFileName))
    {
        cout << "\n\nClient with [" << C.AccountNumber << "] is already exist, "
            << "Enter another Account Number ? ";
        getline(cin >> ws, C.AccountNumber);
    }

    cout << "\nEnter Pin Code ? ";
    getline(cin, C.PinCode);
    cout << "\nEnter Name ? ";
    getline(cin, C.Name);
    cout << "\nEnter Phone Number ? ";
    getline(cin, C.Phone);
    cout << "\nEnter Account Balace ? ";
    cin >> C.AccountBalance;

    return C;
}

void ShowClientInfo(stClient C)
{
    cout << "\n\nThe following are client details : \n";
    cout << "-------------------------------------\n";
    cout << "\nAccount Number   : " << C.AccountNumber;
    cout << "\nPin Code         : " << C.PinCode;
    cout << "\nName             : " << C.Name;
    cout << "\nPhone            : " << C.Phone;
    cout << "\nAccount Balance  : " << C.AccountBalance << endl;
    cout << "-------------------------------------\n";
}

void ShowUserInfo(stUser U)
{
    cout << "\n\nThe following are User details : \n";
    cout << "-------------------------------------\n";
    cout << "\nUsername : " << U.Username;
    cout << "\nPassword : " << U.Password;
    cout << "\nPermission : " << U.Permission;
    cout << "\n-------------------------------------\n";
}

bool MarkClientForDelete(vector <stClient>& vClients, string AccountNumber)
{
    for (stClient& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.MarkForDelete = true;
            return true;
        }
    }

    return false;
}

bool MarkUserForDelete(vector <stUser>& vUsers, string Username)
{
    for (stUser& U : vUsers)
    {
        if (U.Username == Username)
        {
            U.MarkDelete = true;
            return true;
        }
    }

    return false;
}

vector <stClient> SaveClientsDataToFile(string FileName, vector <stClient> vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);

    if (MyFile.is_open())
    {
        string Line;

        for (stClient& Client : vClients)
        {
            if (Client.MarkForDelete == false)
            {
                Line = ConvertRecordToLine(Client);

                MyFile << Line << endl;
            }
        }

        MyFile.close();
    }

    return vClients;
}

vector <stUser> SaveUsersDataToFile(string FileName,vector <stUser> vUsers)
{
    fstream MyFile;

    MyFile.open(FileName, ios::out);

    if (MyFile.is_open())
    {
        string Line;

        for (stUser& User : vUsers)
        {
            if (User.MarkDelete == false)
            {
                Line = ConvertUserRecordToLine(User);

                MyFile << Line << endl;
            }
        }

        MyFile.close();
    }

    return vUsers;
}

void AddDataToFile(string FileName, string stDataLine)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);

    if (MyFile.is_open())
    {
        MyFile << stDataLine << endl;

        MyFile.close();
    }


}

void AddNewClient()
{
    stClient Client;
    Client = ReadClientInfo();
    AddDataToFile(ClientsFileName, ConvertRecordToLine(Client));
}

void AddClients()
{
    char AddMore = 'n';

    do
    {
        AddNewClient();

        cout << "\n\nClient Added Successfully, do you want to add more client ? ( Y | N ) ? ";
        cin >> AddMore;

    } while (tolower(AddMore) == 'y');

}

void ShowAddNewClientsScreen()
{
    system("cls");
    if (!CheckAccessPermission(enPermission::pAddNewClient))
    {
        ShowAccessDeniedScreen();
        return;
    }

    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Add New Cleint Screen";
    cout << "\n---------------------------------------------\n";
    cout << "Adding New Client : \n";

    AddClients();
}

short ReadPermitions()
{
    char Answer = 'n';
    short Permitions = 0;

    cout << "\n\nDo you want to give this user full access ? (y/n) ";
    cin >> Answer;

    if (tolower(Answer) == 'y')
        return -1;

    cout << "\nDo you want to give access to : \n";

    cout << "\nShow Client List ? (y/n) ";
    cin >> Answer;

    if (tolower(Answer) == 'y')
        Permitions += enPermission::pListClients;
    
    cout << "\nAdd New Client ? (y/n) ";
    cin >> Answer;
    
    if (tolower(Answer) == 'y')
        Permitions += enPermission::pAddNewClient;

    cout << "\nDelete Client ? (y/n) ";
    cin >> Answer;

    if (tolower(Answer) == 'y')
        Permitions += enPermission::pDeleteClient;
   
    cout << "\nUpdate Client ? (y/n) ";
    cin >> Answer;

    if (tolower(Answer) == 'y')
        Permitions += enPermission::pUpdateClient;

    cout << "\nFind Client ? (y/n) ";
    cin >> Answer;

    if (tolower(Answer) == 'y')
        Permitions += enPermission::pFindClient;

    cout << "\nTransactions ? (y/n) ";
    cin >> Answer;

    if (tolower(Answer) == 'y')
        Permitions += enPermission::pTransactions;


    cout << "\nManage users ? (y/n) ";
    cin >> Answer;

    if (tolower(Answer) == 'y')
        Permitions += enPermission::pManageusers;

    return Permitions;
}

bool CheckAccessPermission(enPermission Permission)
{
    if (CurrentUser.Permission == -1)
        return true;

    return ((CurrentUser.Permission & Permission) == Permission);
}

void ShowAccessDeniedScreen()
{
    cout << "------------------------------------------\n";
    cout << "Access Denied, \n";
    cout << "You don't Have Permission to Do This \n";
    cout << "Please Contact Your Admin\n";
    cout << "------------------------------------------\n";
    GoBackToMainMenu();
}

stUser ReadUserInfo()
{
    stUser U;

    cout << "\n\nEnter Account Number ? ";
    getline(cin >> ws, U.Username);

    while (IsUserExistByUsername(U.Username, UsersFileName))
    {
        cout << "\n\nUser with [" << U.Username << "] is already exist, "
            << "Enter another Username ? ";
        getline(cin >> ws, U.Username);
    }

    cout << "\nEnter Password ? ";
    cin >> U.Password;
    cout << "\n";
    U.Permission = ReadPermitions();

    return U;
}

void AddNewUser()
{
    stUser User;
    User = ReadUserInfo();
    AddDataToFile(UsersFileName, ConvertUserRecordToLine(User));
}

void AddUsers()
{
    char AddMore = 'n';

    do
    {
        AddNewUser();
        cout << "\n\nUser Added Successfully, do you want to add more Users ? ( Y | N ) ? ";
        cin >> AddMore;

    } while (tolower(AddMore) == 'y');

}

void ShowAddNewUserScreen()
{
    system("cls");
    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Add New User Screen";
    cout << "\n---------------------------------------------\n";
    cout << "Adding New User : \n";

    AddUsers();
}

stClient ReadUpdatedClientInfo(string AccountNumber)
{
    stClient C;
    C.AccountNumber = AccountNumber;

    cout << "\nEnter Pin Code ? ";
    getline(cin >> ws, C.PinCode);
    cout << "\nEnter Name ? ";
    getline(cin, C.Name);
    cout << "\nEnter Phone Number ? ";
    getline(cin, C.Phone);
    cout << "\nEnter Account Balace ? ";
    cin >> C.AccountBalance;

    return C;
}

stUser ReadUpdatedUserInfo(string Username)
{
    stUser U;
    U.Username = Username;

    cout << "\nEnter Password ? ";
    getline(cin >> ws, U.Password);
    U.Permission = ReadPermitions();

    return U;
   
}

bool DeleteClientByAccountNumber(string AccountNumber, vector <stClient>& vClients)
{
    stClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(vClients, Client, AccountNumber))
    {
        ShowClientInfo(Client);
        cout << "\nAre you sure you want to delete this account ? ( y | n ) ? ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            MarkClientForDelete(vClients, AccountNumber);
            SaveClientsDataToFile(ClientsFileName, vClients);

            vClients = LoadClientsDataFromFile(ClientsFileName);

            cout << "\n\nClient Deleted Successfully.";
            return true;
        }
    }
    else
    {
        cout << "\n\nClient with [" << AccountNumber << "] is NOT found ";
        return false;
    }
}

bool DeleteUserByUsername(vector <stUser>& vUsers, string Username)
{
    char Answer = 'n';
    stUser User;

    if (FindUserByUsername(vUsers, Username, User))
    {
        ShowUserInfo(User);
        cout << "\nAre you sure you want to delete this user ? ( y | n ) ? ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            if (Username == "Admin")
            {
                cout << "You cannot delete this user.";
                return false;
            }
            else
            {
                MarkUserForDelete(vUsers, Username);
                SaveUsersDataToFile(UsersFileName, vUsers);

                vUsers = LoadUsersDataFromFile(UsersFileName);

                cout << "\n\nUser Deleted Successfully.";
                return true;
            }
        }
    }
    else
    {
        cout << "\n\nUser with [" << Username << "] is NOT found ";
        return false;
    }
}

void ShowDeleteClientScreen()
{
    system("cls");

    if (!CheckAccessPermission(enPermission::pDeleteClient))
    {
        ShowAccessDeniedScreen();
        return;
    }

    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Delete Cleint Screen\t\n";
    cout << "\n\n---------------------------------------------\n";

    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);
}

void ShowDeleteUserScreen()
{
    system("cls");
    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Delete User Screen\t\n";
    cout << "\n\n---------------------------------------------\n";

    vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string Username = ReadUsername();
    DeleteUserByUsername(vUsers, Username);
}

bool UpdateClientByAccountNumber(string AccountNumber, vector <stClient>& vClients)
{
    stClient Client;
    char Answer = 'n';

    if (FindClientByAccountNumber(vClients, Client, AccountNumber))
    {
        ShowClientInfo(Client);
        cout << "\nAre you sure you want to update this account ? ( y | n ) ? ";
        cin >> Answer;

        if (toupper(Answer) == 'Y')
        {
            for (stClient& C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C = ReadUpdatedClientInfo(AccountNumber);
                    break;
                }
            }

            SaveClientsDataToFile(ClientsFileName, vClients);

            cout << "\n\nClient Updated Successfully.";
            return true;
        }
    }
    else
    {
        cout << "\n\nClient with [" << AccountNumber << "] is NOT found ";
        return false;
    }
}

void ShowUpdateClientScreen()
{
    system("cls");
    if (!CheckAccessPermission(enPermission::pUpdateClient))
    {
        ShowAccessDeniedScreen();
        return;
    }

    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Update Cleint Screen\t\n";
    cout << "\n\n---------------------------------------------\n";

    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClients);
}

bool UpdateUserByUsername(string Username, vector <stUser>& vUsers)
{
    char Answer = 'n';
    stUser User;

    if (FindUserByUsername(vUsers, Username, User))
    {
        ShowUserInfo(User);
        cout << "\nAre you sure you want to update this User ? ( y | n ) ? ";
        cin >> Answer;

        if (tolower(Answer) == 'y')
        {
            for (stUser& u : vUsers)
            {
                if (u.Username == Username)
                {
                    u = ReadUpdatedUserInfo(Username);
                    break;
                }
            }

            SaveUsersDataToFile(UsersFileName, vUsers);

            cout << "\n\nUser Updated Successfully.";
            return true;
        }      
    }
    else
    {
        cout << "\n\nClient with [" << Username << "] is NOT found ";
        return false;
    }
}

void ShowUpdateUserScreen()
{
    system("cls");
    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Update User Screen\t\n";
    cout << "\n\n---------------------------------------------\n";

    vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string Username = ReadUsername();
    UpdateUserByUsername(Username, vUsers);
}

void FindClient(string AccountNumber, vector <stClient>& vClients)
{
    stClient C;

    if (FindClientByAccountNumber(vClients, C, AccountNumber))
    {
        ShowClientInfo(C);
    }
    else
    {
        cout << "\n\nClient with [" << AccountNumber << "] is NOT found ";
    }
}


void ShowFindClientScreen()
{
    system("cls");
    if (!CheckAccessPermission(enPermission::pFindClient))
    {
        ShowAccessDeniedScreen();
        return;
    }

    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Find Cleint Screen\t\n";
    cout << "\n\n---------------------------------------------\n";

    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();
    FindClient(AccountNumber, vClients);
}


void FindUser(string Username, vector <stUser>& vUsers)
{
    stUser User;

    if (FindUserByUsername(vUsers, Username, User))
    {
        ShowUserInfo(User);
    }
    else
    {
        cout << "\n\nUser with [" << Username << "] is NOT found ";
    }
}

void ShowFindUserScreen()
{
    system("cls");
    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Find User Screen\t\n";
    cout << "\n\n---------------------------------------------\n";

    vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string Username = ReadUsername();
    FindUser(Username, vUsers);
}

bool Deposit(vector <stClient>& vClients, double DepositAmount, string AccountNumber)
{
    char Answer = 'Y';

    cout << "\n\nAre you sure you want to perform this Transaction ? ( y | n ) ? ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
        for (stClient& c : vClients)
        {
            if (c.AccountNumber == AccountNumber)
            {
                c.AccountBalance += DepositAmount;
                SaveClientsDataToFile(ClientsFileName, vClients);
                cout << "\n\nDone Seccessfully, New balance is : " << c.AccountBalance;
                return true;
            }
        }
    }

    return false;
}

void ShowDepositScreen()
{
    system("cls");
    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Deposit Screen\t\n";
    cout << "\n\n---------------------------------------------\n";

    stClient Client;
    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();

    while (!FindClientByAccountNumber(vClients, Client, AccountNumber))
    {
        cout << "\n\nClient with [" << AccountNumber << "] is NOT found \n";
        AccountNumber = ReadAccountNumber();
    }
    ShowClientInfo(Client);

    int DepositAmount = 0;

    cout << "\nEnter Amount you want to deposit? ";
    cin >> DepositAmount;

    Deposit(vClients, DepositAmount, AccountNumber);
}

void ShowWithdrawScreen()
{
    system("cls");
    cout << "\n\n---------------------------------------------\n";
    cout << "\t\t Withdraw Screen\t\n";
    cout << "\n\n---------------------------------------------\n";

    stClient Client;
    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();

    while (!FindClientByAccountNumber(vClients, Client, AccountNumber))
    {
        cout << "\n\nClient with [" << AccountNumber << "] is NOT found \n";
        AccountNumber = ReadAccountNumber();
    }

    ShowClientInfo(Client);

    double WithdrawAmount = 0;
    cout << "\nPlease enter withdraw amount ? ";
    cin >> WithdrawAmount;

    while (WithdrawAmount > Client.AccountBalance)
    {
        cout << "\nAmount Exceeds the balance, you can with draw up to " << Client.AccountBalance << endl;
        cout << "\nPlease enter another amount ? ";
        cin >> WithdrawAmount;
    }

    Deposit(vClients, WithdrawAmount * -1, AccountNumber);
}

short ReadUserChoice()
{
    short Choice;
    cout << "\nChoose what do you want to do [1 to 8] ? ";
    cin >> Choice;
    return Choice;
}

short ReadTransactionChoice()
{
    short Choice;
    cout << "\nChoose what do you want to do [1 to 4] ? ";
    cin >> Choice;
    return Choice;
}

short ReadManageUsersChoice()
{
    short Choice;
    cout << "\nChoose what do you want to do [1 to 6] ? ";
    cin >> Choice;
    return Choice;
}

void ShowLoginScreen()
{
    system("cls");
    cout << "-------------------------------";
    cout << "\n          Login Screen         \n";
    cout << "-------------------------------\n";

    stUser User;
    vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    string Username = ReadUsername();
    string Password = ReadPassword();
    
    while (!IsValidUsernameAndPassword(vUsers, User, Username, Password))
    {
        cout << "\nInvalid Username/Password! \n";
        Username = ReadUsername();
        Password = ReadPassword();
    }

    CurrentUser = User;
}

void PrintClientRecord(stClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintBalanceClientRecord(stClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintUserRecordLine(stUser User)
{
    cout << "| " << setw(15) << left << User.Username;
    cout << "| " << setw(10) << left << User.Password;
    cout << "| " << setw(40) << left << User.Permission;
}

void MainMenueScreen()
{
    cout << "\n=============================================\n";
    cout << setw(10) << "              Main Menue Screen   ";
    cout << "\n=============================================\n";

    cout << setw(6) << "[1] Show Client List. \n";
    cout << setw(6) << "[2] Add New Client. \n";
    cout << setw(6) << "[3] Delete Client. \n";
    cout << setw(6) << "[4] Update Client. \n";
    cout << setw(6) << "[5] Find Client. \n";
    cout << setw(6) << "[6] Transactions. \n";
    cout << setw(6) << "[7] Manage Users. \n";
    cout << setw(6) << "[8] Logout. \n";

    cout << "\n=============================================\n";
}

void TransactionsMenueScreen()
{
    system("cls");

    if (!CheckAccessPermission(enPermission::pTransactions))
    {
        ShowAccessDeniedScreen();
        return;
    }

    cout << "\n=============================================\n";
    cout << setw(10) << "         Transactions Menue Screen   ";
    cout << "\n=============================================\n";

    cout << setw(6) << "[1] Deposit. \n";
    cout << setw(6) << "[2] Withdraw. \n";
    cout << setw(6) << "[3] Total Balances. \n";
    cout << setw(6) << "[4] Main Menue. \n";

    cout << "\n=============================================\n";
}

void ManageUsersMenueScreen()
{
    system("cls");
    if (!CheckAccessPermission(enPermission::pManageusers))
    {
        ShowAccessDeniedScreen();
        return;
    }

    cout << "\n=============================================\n";
    cout << setw(10) << "         Manage Users Menue Screen   ";
    cout << "\n=============================================\n";

    cout << setw(6) << "[1] List Users. \n";
    cout << setw(6) << "[2] Add New User. \n";
    cout << setw(6) << "[3] Delete User. \n";
    cout << setw(6) << "[4] Update User. \n";
    cout << setw(6) << "[5] Find User. \n";
    cout << setw(6) << "[6] Main Menue. \n";

    cout << "\n=============================================\n";
}

void PrintClientsDashBoard()
{
    if (!CheckAccessPermission(enPermission::pListClients))
    {
        ShowAccessDeniedScreen();
        return;
    }

    system("cls");
    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    if (vClients.size() == 0)
        cout << "\t\t\t\tNo Clients Available In the System! ";

    for (stClient& Client : vClients)
    {
        PrintClientRecord(Client);
        cout << endl;
    }

    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

}

void ShowAllUsersScreen()
{
    system("cls");
    vector <stUser> vUsers = LoadUsersDataFromFile(UsersFileName);
    cout << "\n\t\t\t\t\tUsers List (" << vUsers.size() << ") User(s).";
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "User Name";
    cout << "| " << left << setw(10) << "Password";
    cout << "| " << left << setw(40) << "Permissions";
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    if (vUsers.size() == 0)
        cout << "\t\t\t\tNo Users Available In the System!";
    else
        for (stUser User : vUsers)
        {
            PrintUserRecordLine(User);
            cout << endl;
        }
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
}

void PrintTotalBalancesDashBoard()
{
    vector <stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

    system("cls");
    cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s).";
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Balance";
    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    if (vClients.size() == 0)
        cout << "\t\t\t\tNo Clients Available In the System! ";

    double TotalBalances = 0;

    for (stClient& Client : vClients)
    {
        PrintBalanceClientRecord(Client);
        TotalBalances += Client.AccountBalance;
        cout << endl;
    }

    cout <<
        "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    cout << "\t\t\t\t Total Balances = " << TotalBalances << endl;
}

void GoBackToMainMenu()
{
    cout << "\n\nPress any key to return to main menu...";
    system("pause > nul");
    ShowMainMenue();
}

void GoBackToTransactionsScreen()
{
    cout << "\n\nPress any key to return to transaction menu...";
    system("pause > nul");
    ShowTransactionsMenue();
}

void GoBackToManageUsersScreen()
{
    cout << "\n\nPress any key to return to Manage users menu...";
    system("pause > nul");
    ShowManageUsersMenue();
}

void ShowEndScreen()
{
    system("cls");
    cout << "\n------------------------------------\n";
    cout << "\tProgramm Ends :-) ";
    cout << "\n------------------------------------\n";
}

void PerformManageUsersOption(enManageUsers ManageUsersOption)
{
    switch (ManageUsersOption)
    {
    case enManageUsers::eListUsers:
    {
        ShowAllUsersScreen();
        GoBackToManageUsersScreen();
        break;
    }
    case enManageUsers::eAddNewUser:
    {
        ShowAddNewUserScreen();
        GoBackToManageUsersScreen();
        break;
    }
    case enManageUsers::eDeleteUser:
    {
        ShowDeleteUserScreen();
        GoBackToManageUsersScreen();
        break;
    }
    case enManageUsers::eUpdateUser:
    {
        ShowUpdateUserScreen();
        GoBackToManageUsersScreen();
        break;
    }
    case enManageUsers::eFindUser:
    {
        ShowFindUserScreen();
        GoBackToManageUsersScreen();
        break;
    }
    case enManageUsers::eMainMenu:
    {
        ShowMainMenue();
        break;
    }
    }
}

void PerformTransactionsOption(enTransatcions TransactionOption)
{
    switch (TransactionOption)
    {
    case enTransatcions::eDeposit:
    {
        ShowDepositScreen();
        GoBackToTransactionsScreen();
        break;
    }
    case enTransatcions::eWithdraw:
    {
        ShowWithdrawScreen();
        GoBackToTransactionsScreen();
        break;
    }
    case enTransatcions::eTotalBalances:
        PrintTotalBalancesDashBoard();
        GoBackToTransactionsScreen();
        break;
    case enTransatcions::eMainMenue:
        ShowMainMenue();
        break;
    }
}

void PerfromMainMenueOption(enMenue MainMenueOption)
{
    switch (MainMenueOption)
    {
    case enMenue::eShowClientList:
    {
        system("cls");
        PrintClientsDashBoard();
        GoBackToMainMenu();
        break;
    }
    case enMenue::eAddNewClient:
    {
        ShowAddNewClientsScreen();
        GoBackToMainMenu();
        system("cls");
        break;
    }
    case enMenue::eDeleteClient:
        ShowDeleteClientScreen();
        GoBackToMainMenu();
        system("cls");
        break;

    case enMenue::eUpdateClient:
        ShowUpdateClientScreen();
        GoBackToMainMenu();
        system("cls");
        break;

    case enMenue::eFindClient:
        ShowFindClientScreen();
        GoBackToMainMenu();
        system("cls");
        break;

    case enMenue::eTransations:
        ShowTransactionsMenue();
        break;

    case enMenue::eManageUsers:
        ShowManageUsersMenue();
        GoBackToMainMenu();
        break;

    case enMenue::eLogout:
        Login();
        break;
    }
}

void ShowMainMenue()
{
    system("cls");
    MainMenueScreen();
    PerfromMainMenueOption((enMenue)ReadUserChoice());
}

void ShowTransactionsMenue()
{
    system("cls");
    TransactionsMenueScreen();
    PerformTransactionsOption((enTransatcions)ReadTransactionChoice());
}

void ShowManageUsersMenue()
{
    system("cls");
    ManageUsersMenueScreen();
    PerformManageUsersOption((enManageUsers)ReadManageUsersChoice());
}

void Login()
{
    ShowLoginScreen();
    ShowMainMenue();
}

int main()
{
    Login();

    return 0;
}
