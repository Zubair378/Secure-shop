# SecureShop - Programming Fundamentals Project

Welcome! This project was developed as a semester project for the CS-1002 Programming Fundamentals course at FAST NUCES, Islamabad.

SecureShop is a console-based C++ shopping management system.

It provides role-based access for Admin, Employee, and Customer users, along with text-file based record handling for stock, sales, support, feedback, and user credentials.

## Project Highlights

- Role-based login system:
  - Admin login with OTP-based second factor
  - Employee login
  - Customer login
- User registration with password encryption/decryption logic (XOR-based)
- Product search by:
  - Product ID
  - Price
  - Price range
  - Category
  - Availability
- Cart management:
  - Add items
  - Delete items
  - View cart
  - Checkout and order confirmation
- Promo code and discount support
- Wishlist support
- Support ticket workflow (customer request, employee resolve)
- Feedback submission and response flow
- Inventory and user management for admin
- Sales and audit/activity record handling
- ANSI color output in menus and interface text

## Tech Stack

- Language: C++
- Data storage: Plain text files
- Interface: Terminal/Console
- Platform tested: Windows

## Core Source Files

- reg_log.cpp: Main entry point, login/registration flow, and app navigation
- admin.cpp / admin.h: Admin operations (users, promos, inventory, bulk, audit)
- employee.cpp / employee.h: Employee operations (catalog, support, feedback, sales)
- customer.cpp / main.h: Customer operations (search, cart, wishlist, checkout, support)

## Data Files Used

The project uses text files as a lightweight data layer.

- admin.txt
- employee_cred.txt
- customers_credentials.txt
- stock.txt
- cart.txt
- orders.txt
- sales.txt
- promo.txt
- notifications.txt
- feedback.txt
- support.txt
- otp.txt
- audit.txt
- Activitylogs.txt
- bulk.txt
- wishlist.txt
- records.txt
- history.txt
- temp_cart.txt
- temp_support.txt

## How to Run

1. Open terminal in this project folder:

```bash
cd 24i-2095_B
```

2. Compile the code using a C++ compiler:

```bash
g++ reg_log.cpp -o secure_shop.exe
```

3. Run the executable (PowerShell / Command Prompt):

```powershell
.\secure_shop.exe
```

4. Run the executable (Git Bash):

```bash
./secure_shop.exe
```

Optional clone workflow:

```bash
git clone https://github.com/Zubair378/Secure-shop.git
cd Secure-shop
```

Note:
- Do not compile with wildcard commands like g++ *.cpp because reg_log.cpp already includes other .cpp files.

## Application Flow

1. Start program
2. Choose from main menu:
   - Register
   - Login (Customer/Employee)
   - Admin Login (2FA OTP)
   - Exit
3. After login, role-specific menu is shown
4. Actions are persisted to text files

## Security Features Implemented

- Password obfuscation using XOR encryption/decryption
- OTP generation for admin authentication
- Invalid login tracking with threat alerts in activity logs
- Role-separated menus and operations

## Console Color Support

The project prints ANSI escape color codes in multiple menus.

If colors do not appear on your terminal:

- Use a modern terminal (Windows Terminal, VS Code integrated terminal)
- Ensure ANSI/VT processing is enabled in your environment





