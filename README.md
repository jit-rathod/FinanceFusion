# Finance Fusion

Finance Fusion is a console-based finance management system developed in C programming language.

The application simulates core banking and investment operations including:
- User authentication
- Bank account management
- Stock market investments
- SIP (Systematic Investment Plan) management
- Transaction history tracking
- Portfolio viewing
- File-based data persistence

---

# Features

## 1. User Authentication System
- New user registration
- Existing user login
- Username/password verification
- Maximum user limit handling

---

## 2. Banking Module

### Create Bank Account
Users can:
- Select a bank from predefined banks
- Generate a unique 5-digit account number
- Set a secure 4-digit PIN
- Make an optional initial deposit

### Account Management
Users can:
- Deposit money
- Withdraw money
- View current balance
- Access transaction history

### Transaction Logging
Each transaction stores:
- Timestamp
- Deposit details
- Withdrawal details
- Investment deductions

Example:
```text
[14:25] Deposited: 5000.00
```

---

## 3. Investment Module

### Stock Market Simulation
The application simulates stock trading with:
- Dynamic/random stock prices
- Multiple stock options:
  - TCS
  - INFY
  - RELIANCE
  - HDFC
  - ICICI

### Stock Purchase System
Users can:
- Buy stocks using bank balance
- Select quantity
- Store holdings in portfolio

---

## 4. SIP Management System

### Fixed SIP Schemes
The project contains predefined SIP schemes:

| Scheme Name | Monthly Amount |
|-------------|----------------|
| HUL_Growth | ₹500 |
| Bajaj_Finance | ₹1000 |
| SmallCap_Focus | ₹750 |
| Tech_Opportunity | ₹1200 |
| Global_Bonds | ₹600 |

### SIP Features
Users can:
- Create SIP investments
- Withdraw SIP investments
- Track SIP growth

### SIP Growth Simulation
- Every login updates SIP value by 3%
- Compound growth logic is implemented

---

## 5. Portfolio Management

Users can view:
- All bank accounts
- Account balances
- Stock holdings
- SIP investments
- Current SIP values

---

## 6. File Handling System

The project uses file handling for permanent data storage.

### Stored Data
- User credentials
- Bank accounts
- Transaction history
- Stock holdings
- SIP investments

### File Used
```text
userdata.txt
```

### Functions Used
- `saveData()`
- `loadData()`

---

# Technologies Used

- C Programming Language
- Structures
- Arrays
- Functions
- File Handling
- Random Number Generation
- String Manipulation

---

# Project Structure

```text
FinanceFusion/
│
├── financefusion.c
├── userdata.txt
├── README.md
├── .gitignore
```

---

# Program Architecture

## Main Modules

### Authentication Module
Handles:
- Sign up
- Login
- Credential validation

### Banking Module
Handles:
- Account creation
- Deposits
- Withdrawals
- Transaction management

### Investment Module
Handles:
- Stock purchasing
- SIP management
- Investment updates

### File Management Module
Handles:
- Saving user data
- Loading user data

---

# Important Data Structures

## User
Stores:
- Username
- Password
- Bank accounts
- Stocks
- SIPs

## BankAccount
Stores:
- Bank name
- PIN
- Account number
- Balance
- Transactions

## UserStock
Stores:
- Stock name
- Quantity

## UserSIP
Stores:
- SIP name
- Invested amount
- Scheme index

---

# Sample Workflow

```text
1. Sign Up
2. Login
3. Create Bank Account
4. Deposit Money
5. Buy Stocks / Create SIP
6. View Portfolio
7. Logout
```

---

# Security Features

- PIN verification before investments
- Account validation
- Transaction logging
- Invalid input handling

---

# Limitations

Current limitations include:
- Fixed maximum users
- Console-only interface
- Simulated stock prices
- Plain text password storage
- No real banking API integration

---

# Future Improvements

Possible future upgrades:
- GUI version using GTK or Qt
- Real-time stock market API
- Password encryption
- Money transfer between users
- Admin panel
- Database integration (MySQL)
- Online banking simulation
- Mobile app integration

---

# Learning Concepts Demonstrated

This project demonstrates:
- Structures in C
- Nested structures
- File handling
- Menu-driven programming
- Arrays and loops
- Random number generation
- Data persistence
- Modular programming

---
This project is for educational purposes.
