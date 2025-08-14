#include <iostream>
#include <vector>
#include <iomanip>
#include <fstream>
#include "headerFiles/myInput.h"
using namespace std;

enum eMenu  {SHOW = 1, ADD, DELETE, UPDATE, FIND, TRANS, EXIST};
enum eTrans {DEPOSIT = 1, WITHDRAW, TOTALBALANCE, MAINMENU };
const string fileName = "Client Data";

struct stClientInfo {
    string AccountNumber;
    string ClientName;
    string PhoneNumber;
    string PINCode;
    bool markForDeletion = false;
    double AccountBalance;
};

void showMenuScreen();
void showTransationsMenu();
short readOperation(string msg, short minNum, short maxNum);

string convertRecordToLine(stClientInfo clientData, string seperator = "#//#"){
    string lineData = "";
    lineData += clientData.AccountNumber + seperator;
    lineData += clientData.ClientName + seperator;
    lineData += clientData.PhoneNumber + seperator;
    lineData += clientData.PINCode + seperator;
    lineData +=  to_string(clientData.AccountBalance);
    return lineData;
}

void appendClientToFile(stClientInfo clientData){
    fstream myFile;
    myFile.open(fileName, ios::out | ios::app);

    if(myFile.is_open()){
            string clinetDataLine =  convertRecordToLine(clientData);
            myFile << clinetDataLine << endl;
        myFile.close();
    }
}

vector<string> splitString(string data,string delim = " "){
    short pos = 0;
    vector<string> arr;
    for(int i = 0; i < data.length(); i++){
        if((pos = data.find(delim)) != string::npos){
            arr.push_back(data.substr(0, pos));
            data.erase(0, pos + delim.length());
        }
    }
    if(data != ""){
        arr.push_back(data);
    }
    return arr;
}

stClientInfo convertLineToRecord(string lineData){
    stClientInfo clientData;
    vector<string> vClientData = splitString(lineData,"#//#");
    clientData.AccountNumber = vClientData[0];
    clientData.ClientName = vClientData[1];
    clientData.PhoneNumber = vClientData[2];
    clientData.PINCode = vClientData[3];
    clientData.AccountBalance = stod(vClientData[4]);
    return clientData;
}
vector<stClientInfo> readDataFromFile(){
    fstream myFile;
    myFile.open(fileName, ios::in);
    string line;
    vector<stClientInfo> vClientsInfo;
    stClientInfo clientData;
    if(myFile.is_open()){
        while(getline(myFile, line)){
            clientData =  convertLineToRecord(line);
            vClientsInfo.push_back(clientData);
        }
        myFile.close();
    }
    return vClientsInfo;
}

bool findClientByAccountNumber(string accountNumber, stClientInfo &clientData){
    vector<stClientInfo> vClients = readDataFromFile();
    for(stClientInfo &client: vClients){
        if(client.AccountNumber == accountNumber){
            clientData = client;
            return true;
        }
    }
    return false;
}

void readClientInfo(stClientInfo &clientData){
    do{
        cout << "Enter the Account Number: ";
        getline(cin >> ws, clientData.AccountNumber);
        stClientInfo temClientData;
        if(findClientByAccountNumber(clientData.AccountNumber, temClientData)){
            cout << "This Account Number already Exist! please enter a unique one.\n";
            continue;
        }
        cout << "Enter the Client Name: ";
        getline(cin, clientData.ClientName);
        cout << "Enter the PIN Code: ";
        getline(cin, clientData.PINCode);
        cout << "Enter the Phone Number: ";
        getline(cin, clientData.PhoneNumber);
        cout << "Enter the Account Balance: ";
        cin >> clientData.AccountBalance;
        break;
    }while(true);
}
void addNewClient(){
    char readAgain = 'Y';
    do{
        system("cls");
        stClientInfo clientData;
        readClientInfo(clientData);
        appendClientToFile(clientData);
        cout << "Client Added Successfully. Do you want to add more clients? ";
        cin >> readAgain;
    }while(toupper(readAgain) == 'Y');
};
void printClientData(stClientInfo client){
        cout << "| " << left << setw(12) <<  client.AccountNumber;
        cout << "| " << left << setw(15) <<  client.ClientName;
        cout << "| " << left << setw(14) <<  client.PhoneNumber;
        cout << "| " << left << setw(6) <<  client.PINCode;
        cout << "| " << (client.AccountBalance) << endl;
}
void showClientList(){
    vector<stClientInfo> vClientList = readDataFromFile();
    printf("\n\tClient List (%d) Client(s).\t\n", vClientList.size());
    cout << "\n------------------------------------------------------\n";
    cout << "| " << "Account Number  | CientName | Phone        | Pin Code  | Balance";
    cout << "\n------------------------------------------------------\n";
    for(stClientInfo &client: vClientList){
        printClientData(client);
    }
    cout << "\n------------------------------------------------------\n";
}

void findClient(){
    string accountNumber;
    stClientInfo clientData;
    cout << "Enter Client Account Number? ";
    cin >> accountNumber;
    if(findClientByAccountNumber(accountNumber, clientData)){
        printClientData(clientData);
    } else{
        cout << "The Account Number was not found\n";
    };
}

void saveClientsFile(vector<stClientInfo> vClientsInfo) {
    fstream file;
    file.open(fileName, ios::out);
    if(file.is_open()){
        for(stClientInfo &client : vClientsInfo){
            if(!client.markForDeletion){
                string dataLine =  convertRecordToLine(client);
                file << dataLine << endl;
            }
        }
        file.close();    
    }
}
void deleteClient(){
    vector<stClientInfo> vClientsInfo = readDataFromFile();
    bool isDelete = false;
    string askForAccountNumber;
    cout << "Please Enter the Account Number for a client? ";
    cin >> askForAccountNumber;
    for(stClientInfo &client : vClientsInfo){
        if(findClientByAccountNumber(askForAccountNumber, client)){
            printClientData(client);
            if(client.AccountNumber == askForAccountNumber){
                isDelete = true;
                client.markForDeletion = true;
                break;
            }
            
        }
    }

    if(!isDelete) { 
        cout << "\n Account Not Found to delete! \n";
        return;
    }
    string userAnswer = "Y";
    cout << "\n\nAre you sure you want to delete this client? y/n ? ";
    cin >> userAnswer;
    if(userAnswer == "Y" || userAnswer == "y" ){
        saveClientsFile(vClientsInfo);
        cout << "Account Deleted Successfully :-)";
    }
}

stClientInfo updateClientData(string clientNumber){
    stClientInfo clientData;
    clientData.AccountNumber = clientNumber;
    cout << "Enter the Client Name: ";
    getline(cin >> ws, clientData.ClientName);
    cout << "Enter the PIN Code: ";
    getline(cin, clientData.PINCode);
    cout << "Enter the Phone Number: ";
    getline(cin, clientData.PhoneNumber);
    cout << "Enter the Account Balance: ";
    cin >> clientData.AccountBalance;
    return clientData;
}

void updateClient(){
    string accountNumber =  myInput::readString("Enter the Account Number for the client? ");
    char userAnswer = 'n';
    vector<stClientInfo> vClientsInfo = readDataFromFile();
    for(stClientInfo &client: vClientsInfo){
        if(client.AccountNumber == accountNumber){
            printClientData(client);
            cout << "Are you sure you want to update this client? y/n ?";
            cin >> userAnswer;
            if(userAnswer == 'Y' || userAnswer == 'y'){
                client = updateClientData(client.AccountNumber);
                saveClientsFile(vClientsInfo);
                cout << "client updated successfully!";        
            }
            break;
        } else{
            cout << "There is no client to update\n";
        }
    }
}

void goBackToMainMenu(){
    cout << "\n\nPress any key to go back to Main Menu...";
    system("pause>0");
    showMenuScreen();
}

void goBackToTransMenu(){
    cout << "\n\nPress any key to go back to Main Menu...";
    system("pause>0");
    showTransationsMenu();
}

stClientInfo updateClientDeposit(stClientInfo client, double newDeposit, bool isWithdraw){
    isWithdraw 
        ? client.AccountBalance += newDeposit * -1
        : client.AccountBalance += newDeposit;

    return client;
}

void makeDeposit(bool isWithdraw = false){
    string accountNumber =  myInput::readString("Enter the Account Number for the client? ");
    char userAnswer = 'n';
    double newDeposit = 0;
    vector<stClientInfo> vClientsInfo = readDataFromFile();
    bool clientFound = false;
    for(stClientInfo &client: vClientsInfo){
        if(findClientByAccountNumber(accountNumber, client)){
                printClientData(client);
                !isWithdraw  
                    ? cout << "Please Enter Deposit Amount ? "
                    : cout << "pleaes Enter Withdraw Amount? ";
                cin >> newDeposit;

                while(isWithdraw && (newDeposit > client.AccountBalance)){
                    cout << "the amount of money exceed your balance! \n";
                    cout << "Please Enter Deposit Amount ?";
                    cin >> newDeposit;
                }

                cout << "Are you sure you want to update this client? y/n ?";
                cin >> userAnswer;
                if(userAnswer == 'Y' || userAnswer == 'y'){
                    client = updateClientDeposit(client, newDeposit,isWithdraw);
                    saveClientsFile(vClientsInfo);
                    cout << "client updated successfully!";
                }
                clientFound = true;
                break;
            } 
    }
    if(!clientFound){
        cout << "Client with [" << accountNumber << "] doesn't Exist.";
    }
}

void showDepositScreen(){
    cout << "========================================" << endl;
    cout << "\t Deposit Screen\t" << endl;
    cout << "========================================" << endl;
    makeDeposit();
}

void showWithdrawScreen(){
    cout << "========================================" << endl;
    cout << "\t Withdraw Screen\t" << endl;
    cout << "========================================" << endl;
    makeDeposit(true);
}

void showBalances(){
    vector<stClientInfo> vClients = readDataFromFile();
    cout << "\n------------------------------------------------------\n";
    cout << "| " << "Account Number  | CientName | Balance";
    cout << "\n------------------------------------------------------\n";
    double totalBalances = 0;
    for(stClientInfo &client: vClients ){
        cout << "| " << left << setw(12) <<  client.AccountNumber;
        cout << "| " << left << setw(15) <<  client.ClientName;
        cout << "| " << (client.AccountBalance) << endl;
        totalBalances += client.AccountBalance;
    }
    cout << "\n------------------------------------------------------\n";
    cout << "\t\tTotal Balances: " << totalBalances << "\t\t"; 
}

void showBalanceScreen(){
    cout << "========================================" << endl;
    cout << "\t Balance Screen\t" << endl;
    cout << "========================================" << endl;
    showBalances();
}

void getTransOperation(eTrans op){
    switch(op){
        case eTrans::DEPOSIT:
            showDepositScreen();
            goBackToTransMenu();
            break;
            case eTrans::WITHDRAW:
            showWithdrawScreen();
            goBackToTransMenu();
            break;
            case eTrans::TOTALBALANCE:
            showBalanceScreen();
            goBackToTransMenu();
            break;
        case eTrans::MAINMENU: 
            system("cls");
            showMenuScreen();
            break;
        default: 
        cout << "Invalid selection\n";
    }
}

void showTransationsMenu(){
    system("cls");
    cout << "========================================" << endl;
    cout << "\t Transaction Menue Screen\t" << endl;
    cout << "========================================" << endl;
    cout << "[1] Deposit." << endl;
    cout << "[2] Withdraw." << endl;
    cout << "[3] Total Balances." << endl;
    cout << "[4] Main Menue." << endl;
    cout << "========================================" << endl;
    getTransOperation((eTrans) readOperation("Choose what do you want to do? [1 to 4]? ", 1, 4));
}
void getOperation(eMenu userAnswer){
    switch(userAnswer){
        case eMenu::SHOW:
            system("cls");
            showClientList();
            goBackToMainMenu();
            break;
            case eMenu::ADD :
            addNewClient();
            goBackToMainMenu();
            break;
            case eMenu::UPDATE :
            updateClient();
            goBackToMainMenu();
            break;
            case eMenu::DELETE :
            deleteClient();
            goBackToMainMenu();
            break;
            case eMenu::FIND :
            findClient();
            goBackToMainMenu();
            break;
            case eMenu::TRANS :
            showTransationsMenu();
            goBackToMainMenu();
            break;
        case eMenu::EXIST: 
            cout << "\nExisting program. GoodBye!\n";
            break;
        default: 
        cout << "Invalid selection\n";
    }
};

short readOperation(string msg,short minNum=1,short maxNum=100){
    short userNum = 0;
    while(userNum < minNum || userNum > maxNum){
        cout << msg;
        cin >> userNum;
    }
    return userNum;
}

void showMenuScreen(){
    system("cls");
    cout << "========================================" << endl;
    cout << "\t Main Menue Screen\t" << endl;
    cout << "========================================" << endl;
    cout << "[1] Show Client List." << endl;
    cout << "[2] Add New Client." << endl;
    cout << "[3] Delete New Client." << endl;
    cout << "[4] Update Client Info." << endl;
    cout << "[5] Find Client." << endl;
    cout << "[6] Transactions." << endl;
    cout << "[7] Exist" << endl;
    cout << "========================================" << endl;
    getOperation((eMenu) readOperation("Choose what do you want to do? [1 to 6]? ",1 , 6));
}


int main(){
        showMenuScreen();
        system("pause>0");
    return 0;
}