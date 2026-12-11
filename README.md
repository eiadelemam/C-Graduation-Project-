# Bank Database System (C Programming Project)

A console-based **Bank Database System** implemented in **C** (x86 compatible). The system simulates core banking operations through two main interfaces: an **Admin Window** for managing accounts and a **Client Window** for performing personal banking transactions.

---
##  Table of Contents
- [Features](#-features)
  - [Admin Window](#1-admin-window)
  - [Client Window](#2-client-window)
- [Account Structure & Validation Rules](#-account-structure--validation-rules)
- [Getting Started](#-getting-started)
  - [Prerequisites](#prerequisites)
  - [Compilation & Execution](#compilation--execution)
- [Default Credentials](#-default-credentials)
- [Author](#-author)
---
##  Features
### 1. Admin Window
Protected by an administrator username and password, allowing the admin to:
- **Create New Account:** Register a new client by entering Full Name, Address, Age, and National ID. A unique **Bank Account ID** and a random **Password** are generated automatically, and the account status is set to `Active` by default.
- **Open Existing Account:** Access any client account using its Bank Account ID to perform:
  - **Make Transaction:** Transfer funds between two active accounts.
  - **Change Account Status:** Update the account state to `Active`, `Restricted`, or `Closed`.
  - **Get Cash:** Withdraw cash from the account balance.
  - **Deposit in Account:** Add cash to the account balance.
  - **Return to Main Menu.**
- **Exit System:** Terminate the application.

### 2. Client Window
Accessible using a valid **Bank Account ID** and **Password** (only for `Active` accounts), allowing the client to:
- **Make Transaction:** Transfer money to another active bank account.
- **Change Account Password:** Update the account password after verifying the old password.
- **Get Cash:** Withdraw cash (validates sufficient balance).
- **Deposit in Account:** Deposit money into the account.
- **Return to Main Menu.**
---
##  Account Structure & Validation Rules

Each bank account stores:
- **Full Name:** Must contain at least **3 names** (e.g., `Mohamed Ramadan Shaheen`).
- **Full Address:** Client's residential address.
- **Age:** Client's age.
- **National ID:** Must be a **14-digit** numeric string.
- **Bank Account ID:** Auto-generated sequential ID starting from `1001`.
- **Password:** Randomly generated 8-character password upon creation.
- **Balance:** Initialized to `0.00` upon creation.
- **Account Status:** `Active` (default), `Restricted`, or `Closed`.
  > **Note:** No financial transactions, withdrawals, deposits, or client logins can be performed on `Restricted` or `Closed` accounts.

---

##  Getting Started

### Prerequisites
- A C compiler such as **GCC** (MinGW on Windows or GCC on Linux/macOS).

### Compilation & Execution

#### Option 1: Single-File Build (`Project.c`)
```bash
gcc Project.c -o Project.exe
./Project.exe
