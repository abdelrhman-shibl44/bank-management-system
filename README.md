# Bank Management System

A comprehensive console-based banking application built in C++ that provides complete client management functionality for banking operations.

## 🏦 Features

### Core Functionality

- **Client Management**: Add, view, update, and delete client records
- **Data Persistence**: File-based storage system with custom data format
- **Input Validation**: Duplicate account number checking and data integrity
- **User-Friendly Interface**: Menu-driven console application
- **Search Capabilities**: Find clients by account number

### Client Information Management

- Account Number (unique identifier)
- Client Name
- Phone Number
- PIN Code
- Account Balance

## 📋 Prerequisites

- **Compiler**: Any C++ compiler (GCC, Clang, MSVC)
- **Operating System**: Windows, Linux, or macOS
- **Build Tools**: Make or direct compilation

## 🚀 Installation & Setup

### Method 1: Direct Compilation

```bash
# Navigate to project directory
cd bank-management-system

# Compile the project
g++ -o BankProject BankProject.cpp

# Run the application
./BankProject
```

### Method 2: Using Makefile (if available)

```bash
make
./BankProject
```

## 📖 Usage Guide

### Starting the Application

1. Compile and run the program
2. The main menu will appear with 6 options

### Main Menu Options

#### 1. Show Client List

- Displays all registered clients in a formatted table
- Shows account number, name, phone, PIN, and balance
- Displays total number of clients

#### 2. Add New Client

- Prompts for client information:
  - Account Number (must be unique)
  - Client Name
  - PIN Code
  - Phone Number
  - Account Balance
- Validates for duplicate account numbers
- Option to add multiple clients consecutively

#### 3. Delete Client

- Enter the account number of the client to delete
- Shows client information for confirmation
- Requires user confirmation before deletion
- Permanently removes client from the system

#### 4. Update Client Info

- Enter the account number of the client to update
- Shows current client information
- Allows modification of all fields except account number
- Requires confirmation before saving changes

#### 5. Find Client

- Search for a specific client by account number
- Displays client information if found
- Shows "not found" message if account doesn't exist

#### 6. Exit

- Safely exits the application

## 📁 File Structure

```
bank-management-system/
├── BankProject.cpp          # Main application source code
├── headerFiles/
│   ├── myInput.h           # Input handling utilities
│   └── myLib.h             # General utility functions
├── Client Data             # Data file (created automatically)
└── README.md               # This file
```

## 🔧 Technical Details

### Data Storage

- **File Format**: Custom delimiter-based format using `#//#` as separator
- **File Name**: "Client Data" (no extension)
- **Data Structure**: Each line represents one client record

### Data Format Example

```
A001#//#John Doe#//#555-0123#//#1234#//#1000.50
A002#//#Jane Smith#//#555-0456#//#5678#//#2500.75
```

### Key Functions

- `convertRecordToLine()`: Converts client struct to file format
- `convertLineToRecord()`: Parses file data back to client struct
- `findClientByAccountNumber()`: Searches for clients
- `saveClientsFile()`: Writes updated data to file

## 🛡️ Data Integrity Features

- **Unique Account Numbers**: System prevents duplicate account numbers
- **Confirmation Prompts**: Critical operations require user confirmation
- **Data Validation**: Input validation for all client fields
- **Safe Deletion**: Soft delete mechanism with markForDeletion flag

## 🎯 Use Cases

### For Bank Administrators

- Manage client database efficiently
- Process new account registrations
- Update client information
- Remove inactive accounts
- Search for specific clients

### For Small Banking Operations

- Complete client management solution
- No external database required
- Simple file-based storage
- Easy to deploy and maintain

## 🔍 Troubleshooting

### Common Issues

1. **File Permission Errors**

   - Ensure write permissions in the project directory
   - Check if "Client Data" file is not read-only

2. **Compilation Errors**

   - Verify C++ compiler is installed
   - Check all header files are in the correct location

3. **Data Corruption**
   - Backup "Client Data" file regularly
   - Don't manually edit the data file

## 📝 Development Notes

### Code Structure

- **Modular Design**: Separated into logical functions
- **Header Files**: Utility functions in separate headers
- **Error Handling**: Comprehensive input validation
- **User Experience**: Clear prompts and confirmations

### Future Enhancements

- Database integration
- Transaction history
- Multiple user support
- GUI interface
- Data encryption
- Backup and restore functionality

## 📄 License

This project is open source and available under the MIT License.

## 🤝 Contributing

Feel free to submit issues, feature requests, or pull requests to improve the system.

## 📞 Support

For questions or support, please create an issue in the project repository.

---

**Note**: This is a demonstration project for learning purposes. For production banking systems, additional security measures and compliance requirements should be implemented.
