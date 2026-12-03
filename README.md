<div align="center">

# 🏦 Bank Management System

**A modular C++20 console-based banking application with client management, financial transactions, role-based user permissions, and currency exchange.**

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![IDE](https://img.shields.io/badge/Visual%20Studio-v145%20Toolset-5C2D91?style=for-the-badge&logo=visualstudio&logoColor=white)
![Storage](https://img.shields.io/badge/Persistence-Flat%20File%20I%2FO-4CAF50?style=for-the-badge)

</div>

---

## 📖 Project Overview

The **Bank Management System** is an object-oriented C++ console application designed to manage core day-to-day banking operations. It provides a structured menu-driven interface for bank staff to manage client accounts, execute deposits/withdrawals/transfers, administer system users with granular access permissions, audit login and transfer logs, and perform currency rate lookups and conversions.

The codebase is organized with a clean separation between public interfaces (`include/`), implementations (`src/`), custom reusable utility libraries (`utils/`), domain models (`core/`), and UI screens (`screens/`).

---

## ✨ Key Features

| Module | Implemented Capabilities |
| :--- | :--- |
| **🔐 Authentication & Access Control** | • User login via `clsLoginScreen` with a 3-attempt lockout limit.<br>• Bitmask-based permission checking (`clsUser::enPermissions` & `clsScreen::CheckAccessRights`) across screens.<br>• Automatic login auditing (`clsUser::RegisterLogIn`) and log viewing via `clsLoginRegisterScreen`.<br>• Password encryption/decryption in storage using `clsUtil::EncryptText` / `clsUtil::DecryptText`. |
| **👥 Client Management** | • List all bank clients (`clsClientListScreen`).<br>• Add new clients with duplicate account number validation (`clsAddNewClientScreen`).<br>• Update existing client details (`clsUpdateClientScreen`), delete clients (`clsDeleteClientScreen`), and search by account number (`clsFindClientScreen`). |
| **💸 Financial Transactions** | • Deposit funds (`clsDepositScreen`) and withdraw funds with balance validation (`clsWithdrawScreen`).<br>• View total balances across all accounts with numeric-to-text conversion (`clsTotalBalancesScreen`).<br>• Transfer funds between client accounts (`clsTransferScreen`) and inspect transfer history (`clsTransferLogScreen`). |
| **🛠️ User Management** | • List, add, update, delete, and find system users (`clsManageUsersScreen`, `clsListUsersScreen`, `clsAddNewUserScreen`, `clsUpdateUserScreen`, `clsDeleteUserScreen`, `clsFindUserScreen`).<br>• Assign full access (`-1`) or selective per-module permissions during user creation/update. |
| **💱 Currency Exchange** | • List all supported currencies and USD exchange rates (`clsCurrenciesListScreen`).<br>• Find currencies by currency code or country name (`clsFindCurrencyScreen`).<br>• Update exchange rates (`clsUpdateCurrencyRateScreen`) and convert amounts between currencies (`clsCurrencyCalculatorScreen`). |

---

## 📁 Project Structure

```text
Bank Project/
├── Bank Project.vcxproj          # Visual Studio project configuration (C++20, Win32/x64)
├── Bank Project.vcxproj.filters  # IDE folder filters matching include/ and src/
├── Clients.txt                   # Client records store
├── Users.txt                     # User accounts & encrypted credentials store
├── Currencies.txt                # Currency codes & exchange rates store
├── LoginRegister.txt             # Login audit log
├── TransferLog.txt               # Transfer log data file
├── include/                      # Header files (.h)
│   ├── core/                     # Domain models (clsPerson, clsBankClient, clsUser, clsCurrency, Global)
│   ├── utils/                    # Reusable utility libraries (clsString, clsDate, clsUtil, clsInputValidate)
│   └── screens/                  # Console UI screens grouped by module
│       ├── auth/                 # clsLoginScreen, clsLoginRegisterScreen
│       ├── clients/              # Client CRUD & list screens
│       ├── transactions/         # Deposit, withdraw, balances, transfer & log screens
│       ├── users/                # User management & CRUD screens
│       └── currency/             # Currency exchange & calculator screens
└── src/                          # Implementation files (.cpp) mirroring include/
    ├── main.cpp                  # Application entry point
    ├── core/
    ├── utils/
    └── screens/
```

---

## 🧠 Technical Highlights

- **Object-Oriented Design**: Uses inheritance (`clsBankClient` and `clsUser` inherit from `clsPerson`; all UI screens inherit from `clsScreen`) and encapsulation of domain state and file persistence logic.
- **Header / Source Separation**: Declarations in `include/` and definitions in `src/` reduce coupling and prevent circular include dependencies across screens.
- **Custom C++ Utility Libraries**: Built-in, self-contained helper classes for string manipulation (`clsString`), date/calendar arithmetic (`clsDate`), console input validation (`clsInputValidate`), and encryption/number-to-text formatting (`clsUtil`).
- **Modular Screen Architecture**: Screens are grouped by domain responsibility (`auth`, `clients`, `transactions`, `users`, `currency`), with shared header rendering and permission enforcement in `clsScreen`.
- **File-Based Persistence**: Uses `fstream` with `#//#`-delimited records to persist clients, users, currencies, login history, and transfer logs without external database dependencies.

---

## 🛠️ Technologies Used

- **Language**: C++20 (`/std:c++20`)
- **IDE & Compiler**: Microsoft Visual Studio (MSVC `v145` platform toolset, Windows SDK 10.0)
- **Standard Library**: STL (`iostream`, `fstream`, `vector`, `string`, `iomanip`, `limits`)

---

## 🚀 Getting Started

### Prerequisites

- **Windows 10 / 11**
- **Visual Studio 2022 or newer** with the **Desktop development with C++** workload installed (`v145` toolset or compatible MSVC toolset).

### Clone & Build

1. **Clone the repository**
   ```bash
   git clone https://github.com/mostafamansour745-dotcom/<your-repo-name>.git
   cd "<your-repo-name>"
   ```

2. **Open the Solution**
   - Open `Bank Project.slnx` in Visual Studio.

3. **Build the Project**
   - Select your target configuration (`Debug` or `Release`) and platform (`x64` or `Win32`).
   - Build via **Build → Build Solution** (`Ctrl+Shift+B`).
   - The project is preconfigured with `$(ProjectDir)include` in **Additional Include Directories**.

4. **Run the Application**
   - Run via **Debug → Start Without Debugging** (`Ctrl+F5`), or execute the compiled binary from the project root directory so it locates the `.txt` data files.

---

## 🔮 Future Improvements

The following enhancements are not currently implemented and are proposed for future iterations:

- Replace flat-file `.txt` storage with an embedded relational database (e.g., SQLite).
- Replace simple character-shift text encryption with a cryptographic hashing algorithm (e.g., SHA-256 / Argon2) for user passwords.
- Remove Windows-specific `system("cls")` / `system("pause>0")` calls and `__declspec(property(...))` extensions to make the codebase cross-platform.
- Add automated unit tests for core domain classes (`clsBankClient`, `clsUser`, `clsCurrency`) and utility libraries (`clsString`, `clsDate`).

---

## 👤 Author

**Mostafa Mansour**

- GitHub: [@mostafamansour745-dotcom](https://github.com/mostafamansour745-dotcom)
- LinkedIn: [Mostafa Mansour](https://www.linkedin.com/in/mostafa-mansour-1ab050381)
