#pragma once

#include <string>
#include <iostream>
#include <vector>
#include <iomanip>
#include <fstream>
//#include "BankExtension2.h"

using namespace std;
//using namespace bankExtension2Lib;

const string clientDataFile = "ClientsData.txt";


enum enMainMenue
{
    eShowClientList = 1, eAddNewClient = 2,
    eDeleteClient = 3, eUpdateClientInfo = 4,
    eFindClient = 5, eTransactions = 6,
    eManageUsers = 7, eLogout = 8 //These two option was added in bank extenstion2 project.
};

enum enTransactionMenue
{
    eDeposit = 1, eWithdraw = 2,
    eTotalBalance = 3, eMainMenue = 4,
};

enum enManageUsersMenue
{
    eListUsers = 1, eAddNewUser = 2,
    eDeleteUser = 3, eUpdateUser = 4,
    eFindUser = 5, MainMenue = 6
};

enum enMainMenuePermissions {
    eAll = -1, pListClient = 1, pAddNewClient = 2, pDeleteClient = 4,
    pUpdateClient = 8, pFindClient = 16, pTransactions = 32, pManageUsers = 64
};

struct sClients
{
    string AccountNumber;
    string pinCode;
    string Name;
    string Phone;
    float Balance = 0;
    bool MrakForDelete = false;
};

struct stUser
{
	string Username;
	string Password;
	short permission = 0;
    bool MarkForDelete = false;
};



const string usersDateFile = "Users.txt";

stUser CurrentUser;


namespace bankExtension2Lib
{

    short pShowClientList = 1;
    short pAddNewClient = 2;
    short pDeleteClient = 4;
    short pUpdateClient = 8;
    short pFindClient = 16;
    short pTransactions = 32;
    short pManageUsers = 64;

    void GoBackToMainMenue();
    void ShowMainMenueScreen();
    void Login();

    void printClient(sClients Client)
    {
        cout << "| " << setw(15) << left << Client.AccountNumber;
        cout << "| " << setw(10) << left << Client.pinCode;
        cout << "| " << setw(25) << left << Client.Name;
        cout << "| " << setw(15) << left << Client.Phone;
        cout << "| " << setw(10) << left << Client.Balance;
    }

    bool CheckAccessPermission(enMainMenuePermissions Permission);
    
    void ShowAccessDeniedMessage();

    vector <sClients> LoadClientsDataFromFile(string fileName);

    void saveLineToFile(string s, string file)
    {
        fstream myFile;

        myFile.open(file, ios::out | ios::app);

        if (myFile.is_open())
        {
            myFile << s << endl;
            cout << "\nClients Added Successfully.\n";
            myFile.close();
        }
    }

    bool FindClientByAccountNo(string fileName, string AccountNo, sClients& Client)
    {
        vector <sClients> vClients = LoadClientsDataFromFile(fileName);
        for (sClients C : vClients)
        {
            if (C.AccountNumber == AccountNo)
            {
                Client = C;
                return true;
            }
        }
        return false;
    }

    string ConvertClientRecordToLine(sClients Client)
    {
        string line;

        line += Client.AccountNumber + "#//#";
        line += Client.pinCode + "#//#";
        line += Client.Name + "#//#";
        line += Client.Phone + "#//#";
        line += to_string(Client.Balance);

        return line;
    }

    string ConvertUserRecordToLine(stUser User)
    {
        string line;

        line += User.Username + "#//#";
        line += User.Password + "#//#";
        line += to_string(User.permission);

        return line;
    }

    void SaveClientsRecordToFile(string fileName, vector <sClients> vClients)
    {
        fstream myFile;

        myFile.open(fileName, ios::out);

        if (myFile.is_open())
        {
            for (sClients C : vClients)
            {
                string line = ConvertClientRecordToLine(C);
                if (!C.MrakForDelete)
                {
                    myFile << line << endl;
                }

            }
            myFile.close();
        }
    }

    sClients ReadNewClient()
    {
        sClients Client;
        cout << "Enter Account Number? ";

        getline(cin >> ws, Client.AccountNumber);

        while (FindClientByAccountNo(clientDataFile, Client.AccountNumber, Client))
        {
            cout << "Client with [" << Client.AccountNumber << "] already exists, Enter another Account Number? ";
            getline(cin >> ws, Client.AccountNumber);
        }

        cout << "\nEnter PIN Code? ";
        getline(cin, Client.pinCode);

        cout << "\nEnter Name? ";
        getline(cin, Client.Name);

        cout << "\nEnter Phone? ";
        getline(cin, Client.Phone);

        cout << "\nEnter Balance? ";
        cin >> Client.Balance;

        return Client;
    }

    void AddNewClient()
    {
        sClients Client;
        Client = ReadNewClient();
        saveLineToFile(ConvertClientRecordToLine(Client), clientDataFile);
    }

    void AddNewClients()
    {
        char addClient = 'y';

        do
        {
            cout << "Adding New Client:\n\n";

            AddNewClient();
            cout << "\n\nClient Added Successfully. Do you want to add more clients? y/n?  ";
            cin >> addClient;

        } while (addClient == 'y' || addClient == 'Y');
    }

    void ShowAddNewClients()
    {
        if (!CheckAccessPermission(enMainMenuePermissions::pAddNewClient))
        {
            ShowAccessDeniedMessage();
            GoBackToMainMenue();
        }

        cout << "----------------------------------------\n";
        cout << "        Adding New Client Screen\n";
        cout << "----------------------------------------\n";

        AddNewClients();
      
    }

    void printClientDetails(sClients Client)
    {
        cout << "\n\nThe following are Client (" << Client.AccountNumber << ") Details: \n\n";
        cout << "AccountNo  : " << setw(15) << left << Client.AccountNumber << endl;
        cout << "PIN Code   : " << setw(10) << left << Client.pinCode << endl;
        cout << "Client Name: " << setw(25) << left << Client.Name << endl;
        cout << "Phone      : " << setw(15) << left << Client.Phone << endl;
        cout << "Balance    : " << setw(10) << left << Client.Balance;
    }

    void MarkForDelete(vector <sClients>& Clients, sClients& Client)
    {
        for (sClients& C : Clients)
        {
            if (Client.AccountNumber == C.AccountNumber)
            {
                C.MrakForDelete = true;
            }
        }
    }

    string ReadClientAccountNumber()
    {
        string Ac;
        cout << "\n\nEnter Account Number? ";
        cin >> Ac;

        return Ac;
    }

    bool DeleteClientByAccountNumber(string AccountNo, vector <sClients>& vClients)
    {
        sClients Client;
        char Ans = 'n';

        if (FindClientByAccountNo(clientDataFile, AccountNo, Client))
        {
            printClientDetails(Client);

            cout << "\n\nAre you sure that you want to delete this Client? y/n? ";
            cin >> Ans;
            if (Ans == 'y' || Ans == 'Y')
            {
                MarkForDelete(vClients, Client);
                SaveClientsRecordToFile(clientDataFile, vClients);
                cout << "\n\nAccount Deleted Successfully!\n\n";

                vClients = LoadClientsDataFromFile(clientDataFile);
                return true;
            }
            else
            {
                return false;
            }
        }
        else
        {
            cout << "\n\nClient with Account Number [" << AccountNo << "] is NOT Found!\n";
            return false;
        }
    }

    void ShowDeleteClientScreen()
    {
        if (!CheckAccessPermission(enMainMenuePermissions::pDeleteClient))
        {
            ShowAccessDeniedMessage();
            GoBackToMainMenue();
        }

        cout << "----------------------------------------\n";
        cout << "        Delete Client Screen\n";
        cout << "----------------------------------------\n";

        vector <sClients> vClients = LoadClientsDataFromFile(clientDataFile);
        string AccountNumber = ReadClientAccountNumber();
        DeleteClientByAccountNumber(AccountNumber, vClients);
    }

    sClients ChangeClietnRecord(string AccountNumber)
    {
        sClients Client;
        Client.AccountNumber = AccountNumber;


        cout << "\nEnter PIN Code? ";
        getline(cin, Client.pinCode);

        cout << "\nEnter Name? ";
        getline(cin, Client.Name);

        cout << "\nEnter Phone? ";
        getline(cin, Client.Phone);

        cout << "\nEnter Balance? ";
        cin >> Client.Balance;

        return Client;
    }

    bool UpdateClientInfo(vector <sClients>& vClients, string AccountNumber)
    {
        char ans = 'n';
        sClients Client;

        if (FindClientByAccountNo(clientDataFile, AccountNumber, Client))
        {
            printClientDetails(Client);

            cout << "\n\nAre you sure you want to update this Acount? y/n? ";
            cin >> ans;

            if (ans == 'y' || ans == 'Y')
            {
                for (sClients& C : vClients)
                {
                    if (Client.AccountNumber == C.AccountNumber)
                    {
                        C = ChangeClietnRecord(AccountNumber);
                        break;
                    }
                    SaveClientsRecordToFile(clientDataFile, vClients);

                    cout << "\n\n client Updated Successfully!\n\n";
                    return true;

                }
            }
            else
            {
                return false;
            }
        }
        else
        {
            cout << "\n\nClient with Account Number [" << Client.AccountNumber << "] is NOT Found!\n";
            return false;
        }
    }

    void ShowUpdateClientScreen()
    {
        if (!CheckAccessPermission(enMainMenuePermissions::pUpdateClient))
        {
            ShowAccessDeniedMessage();
            GoBackToMainMenue();
        }
        cout << "----------------------------------------\n";
        cout << "        Update Client Screen\n";
        cout << "----------------------------------------\n";

        vector <sClients> vClients = LoadClientsDataFromFile(clientDataFile);
        string AccountNumber = ReadClientAccountNumber();
        UpdateClientInfo(vClients, AccountNumber);
        
    }

    void ShowFindClientScreen()
    {
        if (!CheckAccessPermission(enMainMenuePermissions::pFindClient))
        {
            ShowAccessDeniedMessage();
            GoBackToMainMenue();
        }

        cout << "----------------------------------------\n";
        cout << "        Find Client Screen\n";
        cout << "----------------------------------------\n";

        vector <sClients> vClients = LoadClientsDataFromFile(clientDataFile);
        string AccountNumber = ReadClientAccountNumber();
        sClients Client;

        if (FindClientByAccountNo(clientDataFile, AccountNumber, Client))
        {
            printClientDetails(Client);
        }
        else
        {
            cout << "\n\nClient with Account Number [" << AccountNumber << "] is NOT Found!\n";
        }
    }

    vector <string> SeperateString(string s, string seperator = "#//#")
    {
        vector <string> Words;
        short pos = 0;
        string word;

        while ((pos = s.find(seperator)) != std::string::npos)
        {
            word = s.substr(0, pos);

            if (word != "")
            {
                Words.push_back(word);
            }

            s.erase(0, pos + seperator.length());
        }

        if (s != "")
            Words.push_back(s);

        return Words;
    }

    sClients ConvertLineToRecord(string line)
    {
        vector <string> Words = SeperateString(line);
        sClients Client;

        Client.AccountNumber = Words[0];
        Client.pinCode = Words[1];
        Client.Name = Words[2];
        Client.Phone = Words[3];
        Client.Balance = stof(Words[4]);

        return Client;
    }

    //void PerformMainMenueOptions(enMainMenue UserChoice);

    vector <sClients> LoadClientsDataFromFile(string fileName)
    {
        fstream myFile;
        vector <sClients> vClients;

        myFile.open(fileName, ios::in);

        if (myFile.is_open())
        {
            string line;
            sClients Client;
            while (getline(myFile, line))
            {
                Client = ConvertLineToRecord(line);
                vClients.push_back(Client);
            }
            myFile.close();
        }
        return vClients;
    }

    bool CheckAccessPermission(enMainMenuePermissions Permission)
    {
        if (CurrentUser.permission == enMainMenuePermissions::eAll)
            return true;

        if ((Permission & CurrentUser.permission) == Permission)
            return true;
        else
            return false;
    }

    void ShowAccessDeniedMessage()
    {
        cout << "\n--------------------------------------------------\n";
        cout << "Access Denied,\n";
        cout << "You don't have permission to do this,\n";
        cout << "Please Contact Your Admin.\n";
        cout << "--------------------------------------------------\n";
    }

    void ShowClientList()
    {
        if (!CheckAccessPermission(enMainMenuePermissions::pListClient))
        {
            ShowAccessDeniedMessage();
            GoBackToMainMenue();
            return;
        }

        vector <sClients> vClients = LoadClientsDataFromFile(clientDataFile);
        cout << "\t\t\tClient List (" << vClients.size() << ") client(s).\n";
        cout << "--------------------------------------------------";
        cout << "--------------------------------------------------\n";
        cout << "| " << setw(15) << left << "Account Number";
        cout << "| " << setw(10) << left << "PIN Code ";
        cout << "| " << setw(25) << left << "Client Name ";
        cout << "| " << setw(15) << left << "Phone ";
        cout << "| " << setw(10) << left << "Balance ";
        cout << "\n--------------------------------------------------";
        cout << "--------------------------------------------------\n";
        for (sClients c : vClients)
        {
            printClient(c);
            cout << endl;
        }

        cout << "--------------------------------------------------";
        cout << "--------------------------------------------------\n";

    }

    void printClientBalance(sClients Client)
    {
        cout << "| " << setw(20) << left << Client.AccountNumber;
        cout << "| " << setw(35) << left << Client.Name;
        cout << "| " << setw(10) << left << Client.Balance;
    }

    void ShowTotalBalanceList()
    {
        vector <sClients> vClients = LoadClientsDataFromFile(clientDataFile);

        cout << "\t\t\tBalances List (" << vClients.size() << ") client(s).\n";
        cout << "--------------------------------------------------";
        cout << "--------------------------------------------------\n";
        cout << "| " << setw(20) << left << "Account Number";
        cout << "| " << setw(35) << left << "Client Name ";
        cout << "| " << setw(10) << left << "Balance ";
        cout << "\n--------------------------------------------------";
        cout << "--------------------------------------------------\n";

        float TotalBalance = 0;

        if (vClients.size() == 0)
        {
            "\n\n\nNo availabe Clients in the system!\n";
        }
        else
        {
            for (sClients c : vClients)
            {
                printClientBalance(c);
                TotalBalance += c.Balance;
                cout << endl;
            }
        }
        cout << "--------------------------------------------------";
        cout << "--------------------------------------------------\n";

        cout << "\t\t\tTotal Balances = " << TotalBalance;
    }

    void ShowTransactionsMenueScreen();

    bool DepositUsingAccountNumber(vector <sClients>& vClients, string AccountNumber, float DepositAmount)
    {
        sClients Client;
        char ans = 'n';

        cout << "\nAre you sure you want to perform this transaction? y/n? ";
        cin >> ans;

        if (ans == 'y' || ans == 'Y')
        {
            for (sClients& C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    {
                        C.Balance += DepositAmount;
                        SaveClientsRecordToFile(clientDataFile, vClients);
                        cout << "\n\nDone successflly. New Balance is " << C.Balance;

                        return true;
                    }
                }
            }
        }
        return false;
    }

    void ShowDepositScreen()
    {
        vector <sClients> vClients = LoadClientsDataFromFile(clientDataFile);
        sClients Client;
        string AccountNumber = ReadClientAccountNumber();

        while (!FindClientByAccountNo(clientDataFile, AccountNumber, Client))
        {
            cout << "\n\nClient with [" << AccountNumber << "] doesn't exist!\n";
            AccountNumber = ReadClientAccountNumber();
        }

        printClientDetails(Client);

        float DepositAmount = 0;
        cout << "\n\nplease, enter deposit Amount? ";
        cin >> DepositAmount;

        DepositUsingAccountNumber(vClients, AccountNumber, DepositAmount);
    }

    void ShowWithdrawScreen()
    {
        cout << "----------------------------------------\n";
        cout << "        Withdraw Screen\n";
        cout << "----------------------------------------\n";

        vector <sClients> vClients = LoadClientsDataFromFile(clientDataFile);
        string AccountNumber = ReadClientAccountNumber();
        sClients Client;

        while (!FindClientByAccountNo(clientDataFile, AccountNumber, Client))
        {
            cout << "\n\nClient with [" << AccountNumber << "] doesn't exist!\n";
            AccountNumber = ReadClientAccountNumber();
        }

        printClientDetails(Client);

        float WithdrawAmount = 0;
        cout << "\n\nplease, enter Withdraw Amount? ";
        cin >> WithdrawAmount;

        while (WithdrawAmount > Client.Balance)
        {
            cout << "\n\nAmount exceeds the balance, you can withdraw up to: " << Client.Balance;
            cout << "\n\nplease, enter another Amount? ";
            cin >> WithdrawAmount;
        }

        DepositUsingAccountNumber(vClients, AccountNumber, WithdrawAmount * -1);
    }

    void ShowTotalbalanceScreen()
    {
        ShowTotalBalanceList();
    }

    short ReadTranactionOption()
    {
        short userChoice = 0;
        cout << "Choose what do you want to do?[1 to 6]? ";
        cin >> userChoice;

        return userChoice;
    }

    void GoBackToMainMenue()
    {
        cout << "\n\nPress Any key to go to the Main Screen!\n\n";
        system("pause>0");
        system("cls");
        ShowMainMenueScreen();
    }

    void GoBackToTransactionMenue()
    {
        cout << "\n\nPress Any key to go to the Transaction Menue Screen!\n\n";
        system("pause>0");
        system("cls");
        ShowTransactionsMenueScreen();
    }

    void ShowEndScreen()
    {
        cout << "----------------------------------------\n";
        cout << "        End Screen :-)\n";
        cout << "----------------------------------------\n";

    }

    void PerformTransactionsOptions(enTransactionMenue UserChoice)
    {
        switch (UserChoice)
        {
        case eDeposit:
            system("cls");
            ShowDepositScreen();
            GoBackToTransactionMenue();
            break;
        case eWithdraw:
            system("cls");
            ShowWithdrawScreen();
            GoBackToTransactionMenue();
            break;
        case eTotalBalance:
            system("cls");
            ShowTotalbalanceScreen();
            GoBackToTransactionMenue();
            break;
        case eMainMenue:

            ShowMainMenueScreen();

        default:
            break;
        }
    }

    void ShowTransactionsMenueScreen()
    {
        if (!CheckAccessPermission(enMainMenuePermissions::pTransactions))
        {
            ShowAccessDeniedMessage();
            GoBackToMainMenue();
        }

        system("cls");
        cout << "=======================================================\n";
        cout << "\t\tTransactions Menue Screen\n";
        cout << "=======================================================\n";
        cout << "\t[1] Deposit.\n";
        cout << "\t[2] Withdraw.\n";
        cout << "\t[3] Total Balance.\n";
        cout << "\t[4] Main Menue.\n";
        cout << "=======================================================\n";

        PerformTransactionsOptions((enTransactionMenue)ReadTranactionOption());
    }

    stUser ConvertUserLineToRecord(string line)
    {
        vector <string> Words = SeperateString(line);
        stUser User;

        User.Username = Words[0];
        User.Password = Words[1];
        User.permission = stoi(Words[2]);

        return User;
    }

    vector <stUser> LoadUsersDataFromFile(string fileName)
    {
        fstream myFile;
        vector <stUser> vUsers;

        myFile.open(fileName, ios::in);

        if (myFile.is_open())
        {
            string line;
            stUser User;
            while (getline(myFile, line))
            {
                User = ConvertUserLineToRecord(line);
                vUsers.push_back(User);
            }
            myFile.close();
        }
        return vUsers;
    }

    void showLoginScreenHeader();

    void ReadUserName(string& User)
    {
        cout << "\nEnter userName? ";
        cin >> User;
    }

    void ReadUserPassword(string& Password)
    {
        cout << "\nEnter Password? ";
        cin >> Password;
    }

    bool FindUserByUsernameAndPassword(string Username, string Password, stUser& User)
    {
        vector <stUser> vUsers;
        vUsers = LoadUsersDataFromFile(usersDateFile);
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

    void showLoginScreenHeader()
    {
        cout << "\n-------------------------------\n";
        cout << "           Login Screen";
        cout << "\n-------------------------------\n";
    }

    short ReadManageUsersMenue()
    {
        short userChoice = 0;
        cout << "Choose what do you want to do? [1 to 6]? ";
        cin >> userChoice;

        return userChoice;
    }

    //Show List Users 
    void ShowManageUsersMenueScreen();
    void printUserInfo(stUser User)
    {
        cout << "| " << setw(25) << left << User.Username;
        cout << "| " << setw(15) << left << User.Password;
        cout << "| " << setw(10) << left << User.permission;
    }
    
    void showAllUsersScreen()
    {
        vector <stUser> vUsers = LoadUsersDataFromFile(usersDateFile);
        cout << "\t\t\tUsers List (" << vUsers.size() << ") Users(s).\n";
        cout << "--------------------------------------------------";
        cout << "------------------------------\n";
        cout << "| " << setw(25) << left << "User Name ";
        cout << "| " << setw(15) << left << "Password ";
        cout << "| " << setw(10) << left << "Permissions ";
        cout << "\n--------------------------------------------------";
        cout << "------------------------------\n";
        if (vUsers.size() == 0)
            cout << "\t\t\tNo Users Available in the System!";
        else
        {
            for (stUser u : vUsers)
            {
                printUserInfo(u);
                cout << endl;
            }
        }
        cout << "--------------------------------------------------";
        cout << "------------------------------\n";
    }

    void ShowListUserScreen()
    {
        showAllUsersScreen();
    }

    void GoBackToManageUsersMenueScreen()
    {
        cout << "\n\nPress Any key to go to Manage users screeen...";
        system("pause>0");
        ShowManageUsersMenueScreen();
    }

    //Show Add New user Screen


    int ReadPermissionsToSet()
    {
        int Permissions = 0;
        char ans = 'n';

        cout << "\nDo you want to give full access to? y/n? ";
        cin >> ans;
        if (ans == 'y' || ans == 'Y')
        {
            return -1;
        }


        cout << "\nDo you want to give access to:\n ";
        cout << "\nShow Client List? y/n? ";
        cin >> ans;
        if (ans == 'y' || ans == 'Y')
        {
            Permissions += enMainMenuePermissions::pListClient;
        }

        cout << "\nAdd New Client? y/n? ";
        cin >> ans;
        if (ans == 'y' || ans == 'Y')
        {
            Permissions += enMainMenuePermissions::pAddNewClient;
        }
        
        cout << "\nDelete Client? y/n? ";
        cin >> ans;
        if (ans == 'y' || ans == 'Y')
        {
            Permissions += enMainMenuePermissions::pDeleteClient;
        }

        cout << "\nUpdate Client? y/n? ";
        cin >> ans;
        if (ans == 'y' || ans == 'Y')
        {
            Permissions += enMainMenuePermissions::pUpdateClient;
        }

        cout << "\nFind Client? y/n? ";
        cin >> ans;
        if (ans == 'y' || ans == 'Y')
        {
            Permissions += enMainMenuePermissions::pFindClient;
        }

        cout << "\nTranactions? y/n? ";
        cin >> ans;
        if (ans == 'y' || ans == 'Y')
        {
            Permissions += enMainMenuePermissions::pTransactions;
        }

        cout << "\nManage Users? y/n? ";
        cin >> ans;
        if (ans == 'y' || ans == 'Y')
        {
            Permissions += enMainMenuePermissions::pManageUsers;
        }

    }


    stUser ReadNewUser()
    {
        stUser User;

        cout << "\nEnter Username?";
        getline(cin >> ws, User.Username);

        while (FindUserByUsernameAndPassword(clientDataFile, User.Username, User))
        {
            cout << "User wiht [" << User.Username << "] already exists, Enter another Username ? ";
            cin >> User.Username;
        }

        cout << "\nEnter Password?";
        getline(cin >> ws, User.Password);

        User.permission = ReadPermissionsToSet();

        return User;

    }

    void AddDateUserLineToFile(string fileName, string s)
    {

        fstream myFile;

        myFile.open(fileName, ios::out | ios::app);

        if (myFile.is_open())
        {
            myFile << s << endl;

            myFile.close();
        }

    }

    void AddNewUser()
    {
        stUser User;
        User = ReadNewUser(); // there is a problem which is when saving the new user info it is saved without username.
        AddDateUserLineToFile(usersDateFile, ConvertUserRecordToLine(User));
        
    }

    void AddNewUsers()
    {
        char AddMore = 'y';
        do
        {
            AddNewUser();
            cout << "\nUser Added Successfully, do you want to add more? n/y? ";
            cin >> AddMore;
        } while (AddMore == 'y' || AddMore == 'Y');

    }

    void AddNewUserScreen()
    {
        cout << "\n-------------------------------\n";
        cout << "       Add New User Screen";
        cout << "\n-------------------------------\n";
        AddNewUsers();
    }

    //Delete User:

    void SaveUserRecordsToFile(string fileName, vector <stUser> vUsers)
    {
        fstream myFile;

        myFile.open(fileName, ios::out);

        if (myFile.is_open())
        {
            for (stUser u : vUsers)
            {
                string line = ConvertUserRecordToLine(u);
                if (!u.MarkForDelete)
                {
                    myFile << line << endl;
                }

            }
            myFile.close();
        }
    }

    void printUserDetail(stUser User)
    {
        cout << "\nThe following are the User details:\n";
        cout << "----------------------------------------\n";
        cout << "Username  :" << User.Username;
        cout << "\nPassword  :" << User.Password;
        cout << "\nPermissions  :" << User.permission;
        cout << "\n----------------------------------------\n";
    }

    void MarkUserForDelete(vector <stUser>& Users, stUser& User)
    {
        for (stUser& C : Users)
        {
            if (C.Username == User.Username)
            {
                C.MarkForDelete = true;
            }
        }
    }

    bool DeleteUsername(string Username, vector <stUser> vUsers)
    {
        stUser User;
        char Ans = 'n';

        if (FindUserByUsernameAndPassword(usersDateFile, Username, User))
        {
            printUserDetail(User);

            cout << "\n\nAre you sure that you want to delete this Client? y/n? ";
            cin >> Ans;
            if (Ans == 'y' || Ans == 'Y')
            {
                MarkUserForDelete(vUsers, User);
                SaveUserRecordsToFile(usersDateFile, vUsers);
                cout << "\n\nAccount Deleted Successfully!\n\n";

                vUsers = LoadUsersDataFromFile(usersDateFile);
                return true;
            }
            else
            {
                return false;
            }
        }
        else
        {
            cout << "\n\nClient with Account Number [" << Username << "] is NOT Found!\n";
            return false;
        }
    }

    string ReadUsername()
    {
        string Ac;
        cout << "\n\nEnter Username? ";
        cin >> Ac;

        return Ac;
    }

    void ShowDeleteUserScreen()
    {
        cout << "----------------------------------------\n";
        cout << "        Delete User Screen\n";
        cout << "----------------------------------------\n";

        vector <stUser> vUsers = LoadUsersDataFromFile(usersDateFile);
        string Username = ReadUsername();
        if (Username == "Admin")
        {
            cout << "\nYou cannot delete this User.\n";
        }
        else
        {
            DeleteUsername(Username, vUsers);
        }
    }

    // Show Update Screen related functions:

    bool FindUserByUsername(string Username, vector <stUser> vUsers, stUser& User)
    {
        for (stUser& u : vUsers)
        {
            if (u.Username == Username)
            {
                User = u;
                return true;
            }
        }
        return false;
    }
    
    stUser ChangeUserRecord(string username)
    {
        stUser User;

        User.Username = username;

        cout << "\n\nEnter Password? ";
        getline(cin >> ws, User.Password);

        User.permission = ReadPermissionsToSet();
        return User;
    }

    bool UpdateUserByUsername(string Username, vector <stUser> vUsers)
    {
        stUser User;
        char ans = 'n';

        if (FindUserByUsername(Username, vUsers, User))
        {
            printUserDetail(User);
            cout << "\n\nAre you sure you want to update this User? y/n? ";
            cin >> ans;

            if (ans == 'y' || ans == 'Y')
            {
                for (stUser& u : vUsers)
                {
                    if (u.Username == Username)
                    {
                        u = ChangeUserRecord(Username);
                        break;
                    }
                }
                SaveUserRecordsToFile(usersDateFile, vUsers);

                cout << "\n\nUser Updated Successfully.";
                return true;
            }
        }
        else
        {
            cout << "\nUser with Username[" << Username << "] is not Found!";
            return false;
        }


    }

 
    void ShowUpdateUserScreen()
    {
        cout << "----------------------------------------\n";
        cout << "        Update User Screen\n";
        cout << "----------------------------------------\n";

        vector <stUser> vUsers = LoadUsersDataFromFile(usersDateFile);
        string Username = ReadUsername();
        UpdateUserByUsername(Username, vUsers);
    }

    //find User Screen
    void ShowFindUserScreen()
    {
        cout << "----------------------------------------\n";
        cout << "        Find User Screen\n";
        cout << "----------------------------------------\n";

        stUser User;
        string Username = ReadUsername();

        if (FindUserByUsernameAndPassword(usersDateFile, Username, User))
        {
            printUserDetail(User);
        }
        
    }

    void PerformManageUsersMenueOptions(enManageUsersMenue UserChoice)
    {
        switch (UserChoice)
        {
        case eListUsers:
            system("cls");
            ShowListUserScreen();
            GoBackToManageUsersMenueScreen();
            break;
        case eAddNewUser:
            system("cls");
            AddNewUserScreen();
            GoBackToManageUsersMenueScreen();
            break;
        case eDeleteUser:
            system("cls");
            ShowDeleteUserScreen();
            GoBackToManageUsersMenueScreen();
            break;
        case eUpdateUser:
            system("cls");
            ShowUpdateUserScreen();
            GoBackToManageUsersMenueScreen();
            break;
        case eFindUser:
            system("cls");
            ShowFindUserScreen();
            GoBackToManageUsersMenueScreen();
            break;
        case MainMenue:
            system("cls");
            ShowMainMenueScreen();
            break;
        default:
            break;
        }
    }

    void ShowManageUsersMenueScreen()
    {
        if (!CheckAccessPermission(enMainMenuePermissions::pManageUsers))
        {
            ShowAccessDeniedMessage();
            GoBackToMainMenue();
        }

        system("cls");
        cout << "=======================================================\n";
        cout << "\t\tManage Users Menue Screen\n";
        cout << "=======================================================\n";
        cout << "\t[1] List Users.\n";
        cout << "\t[2] Add New User.\n";
        cout << "\t[3] Delete User.\n";
        cout << "\t[4] Update User.\n";
        cout << "\t[5] Find User\n";
        cout << "\t[6] Main Menue.\n";
        cout << "=======================================================\n";

        PerformManageUsersMenueOptions((enManageUsersMenue)ReadManageUsersMenue());
    }

    short ReadMainMenueOption()
    {
        short userChoice = 0;
        cout << "Choose what do you want to do? [1 to 8]? ";
        cin >> userChoice;

        return userChoice;
    }

    void PerformMainMenueOptions(enMainMenue UserChoice)
    {

        switch (UserChoice)
        {
        case eShowClientList:
            system("cls");
            ShowClientList();
            GoBackToMainMenue();
            break;
        case eAddNewClient:
            system("cls");
            ShowAddNewClients();
            GoBackToMainMenue();
            break;
        case eDeleteClient:
            system("cls");
            ShowDeleteClientScreen();
            GoBackToMainMenue();
            break;
        case eUpdateClientInfo:
            system("cls");
            ShowUpdateClientScreen();
            GoBackToMainMenue();
            break;
        case eFindClient:
            system("cls");
            ShowFindClientScreen();
            GoBackToMainMenue();
            break;
        case eTransactions:
            system("cls");
            ShowTransactionsMenueScreen();
            GoBackToMainMenue();
            break;
        case eManageUsers:
            system("cls");
            ShowManageUsersMenueScreen();
            GoBackToMainMenue();
            break;
        case eLogout:
            system("cls");
            Login();
            break;
        default:
            break;
        }
    }

    void ShowMainMenueScreen()
    {
        system("cls");
        cout << "=======================================================\n";
        cout << "\t\tMain Menue Screen\n";
        cout << "=======================================================\n";
        cout << "\t[1] Show Client List.\n";
        cout << "\t[2] Add New Client.\n";
        cout << "\t[3] Delete Client.\n";
        cout << "\t[4] Update Client Info.\n";
        cout << "\t[5] Find Client\n";
        cout << "\t[6] Transactions.\n";
        cout << "\t[7] Manage Users.\n";
        cout << "\t[8] Logout.\n";
        cout << "=======================================================\n";

        PerformMainMenueOptions((enMainMenue)ReadMainMenueOption());
    }

    bool LoadUserInfo(string Username, string Password)
    {
        if (FindUserByUsernameAndPassword(Username, Password, CurrentUser))
            return true;
        else
            return false;
    }
    
	void Login()
	{
        bool LoginFaild = false;

        string Username, Password;
        do
        {
            system("cls");
            showLoginScreenHeader();

            if (LoginFaild)
            {
                cout << "\nInvalid Username/Password!\n";
            }

            cout << "Enter Username? ";
            cin >> Username;

            cout << "Enter Password? ";
            cin >> Password;
            LoginFaild = !LoadUserInfo(Username, Password);

        } while (LoginFaild);

        ShowMainMenueScreen();
	}

}