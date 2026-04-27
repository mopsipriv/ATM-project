# ATM Software Project

**Group:** SPO-01  
**Contributors:** Andrei Tsiptsou, Paulus Määttä, Christopher Mikhaltsevitch, Topi Kuha  
**Course:** TVT25 / OAMK 2026

---

## Overview

A fully functional ATM prototype. The Qt C++ desktop application communicates with a Node.js/Express REST API, which handles all database operations via MySQL. The system supports user registration, physical RFID card scanning, PIN authentication, debit/credit account management, deposits, withdrawals, and transaction history.

---

## Poster

![POSTER](https://github.com/tvt25spo-bank/group_1/blob/frontend/documents/poster.png?raw=true)

---

## Features

- **Login** — card number + PIN authentication, JWT token issued on success
- **PIN timeout** — 10 second timer on login screen, returns to start if no input
- **Inactivity timeout** — 30 second timer on all other screens, auto-logout to main screen
- **Card locking** — card is locked after 3 failed PIN attempts, lock saved to database
- **Registration** — create a user account and link a physical RFID card
- **Dual card support** — one card linked to both a Debit and Credit account
- **Deposit** — add funds to debit or credit account
- **Withdrawal** — 20, 40, 50, 100€ or custom amount (20€ and 50€ bills only), confirmed with PIN
- **Transaction history** — paginated list, 10 transactions per page, forward/back navigation
- **Balance view** — separate display for debit balance, credit balance and credit limit
- **Profile** — view and edit personal information and password
- **RFID card scanning** — physical card reader support via serial port (COM3 and COM5)
- **Full CRUD** — all database tables have complete Create/Read/Update/Delete API endpoints
- **Swagger docs** — interactive API documentation at `/api-docs`
- **Automated testing** — backend API tested with Jest and Supertest using mock functions
- **CI/CD** — GitHub Actions automatically runs tests on every push to the repository

---

## Tech Stack

| Layer | Technology |
|---|---|
| Frontend | Qt , C++, QSerialPort |
| Backend | Node.js, Express.js |
| Auth | JWT (jsonwebtoken), bcryptjs |
| Database | MySQL 8.0 |
| Container | Docker, Docker Compose |
| API Docs | Swagger (OpenAPI 3.0) |
| Testing | Jest, Supertest |
| CI/CD | GitHub Actions |

---

## Requirements

- **Qt** 6.19.0.0 with Qt Network and Qt SerialPort modules
- **Node.js** v18+
- **Docker** with Docker Compose
- **RFID reader** (MOD-RFID125) connected on COM3 and COM5
- **Jest + Supertest** for running API tests

---

## Setup

### 1. Clone the repository

```bash
git clone https://github.com/tvt25spo-bank/group_1.git
cd group_1
```

### 2. Configure environment

Create a `.env` file in the `backend/` folder:

```
MY_SECRET= example_toke
DB_HOST=localhost
DB_USER=user
DB_PASSWORD=user123
DB_NAME=bank_project
```

### 3. Start the database and backend

Run Docker with administrator permissions:

```bash
docker-compose up -d
```

This starts MySQL 8.0 and Node.js backend automatically. Database schema is initialized from `database/init.sql`.

- API: `http://localhost:3000`
- Swagger docs: `http://localhost:3000/api-docs`


### 4. Open the frontend in Qt Creator

Open Qt Creator → **Open Project** → select the `OOPProjectATM` folder → build and run.

> The backend must be running before launching the frontend.

---

## Testing

Backend API is tested using **Jest** and **Supertest** with mock functions — no real database connection required.

### Running the tests locally  

```bash
cd backend
npm test
```


### Test files

| File | What it tests |
|---|---|
| `login.test.js` | Empty fields → 400, card not found → 401, card locked → 401, wrong PIN → 401 |
| `users.test.js` | Create user → 200, get all users → 200, get one user → 200, delete user → 200 |
| `transactions.test.js` | Deposit → 200, negative amount → 400, withdraw → 200, invalid amount → 500, insufficient funds → 500 |
| `cards.test.js` | Get all cards → 200, get one card → 200, card not found → 404, create card → 201, create card missing fields → 400 |

### Mocked modules

| Module | Mocked functions |
|---|---|
| `cardModel` | `check_login`, `resetAttempts`, `updateAttempts`, `getAll`, `getOne`, `add`, `update`, `remove` |
| `user_model` | `add`, `getAllUsers`, `getOneUser`, `delete`, `update` |
| `transaction_model` | `deposit`, `withdraw`, `getAll`, `getOne`, `delete`, `update` |
| `bcryptjs` | `compare` |
| `auth middleware` | JWT verification bypass for testing |

## Project Structure

```
group_1/
├── OOPProjectATM/                    # Qt C++ frontend
│   ├── apiclient.cpp/h               # HTTP communication with REST API
│   ├── rfidreader.cpp/h              # RFID card reader via serial port
│   ├── mainwindow                    # Start screen (Login / Register buttons)
│   ├── loginwindow                   # Card number + PIN login
│   ├── registerwindow                # New user registration form
│   ├── createnewcardwindow           # Card creation (Debit / Credit / Both)
│   ├── menuwindow                    # Main menu after login
│   ├── cardsinformationwindow        # Card and balance details
│   ├── newoperationwindow            # Choose account type for operation
│   ├── newdepositwindow              # Deposit funds
│   ├── newwithdrawwindow             # Withdraw funds with PIN confirmation
│   ├── transactionshistorywindow     # Paginated transaction history
│   ├── operationconfirmationwindow   # Success screen after transaction
│   ├── profilewindow                 # View and edit user info
│   └── customerservicewindow         # Customer service info screen
│
├── backend/                                                                                        
│   │   ├── app.js                    # Express app, route registration
│   │   ├── db.js                     # MySQL connection pool
│   │   ├── Dockerfile                # Docker image configuration for backend
│   │   ├── .dockerignore             # Files excluded from Docker build
│   │   ├── routes/
│   │   │   ├── login.js              # POST /login
│   │   │   ├── users.js              # CRUD /users
│   │   │   ├── cards.js              # CRUD /cards
│   │   │   ├── accounts.js           # CRUD /accounts
│   │   │   ├── transactions.js       # Deposit / Withdraw
│   │   │   └── logs.js               # Transaction history
│   │   ├── models/                   # Database query logic
│   │   ├── middleware/auth.js        # JWT verification middleware
│   │       └── docs/openapi.js       # Swagger API definition
│   ├── tests/
│       ├── login.test.js             # Auth endpoint tests
│       ├── transactions.test.js      # Deposit / Withdraw tests
│       ├── users.test.js             # User CRUD tests
│       └── cards.test.js             # Card CRUD tests
│
│── database/
│   └── init.sql                      # Database schema
├── .github/
│   └── workflows/
│       ├── qt-release.yml            # GitHub Actions CI/CD
│       └── backend-test.yml          # GitHub Actions CI/CD pipeline
```

---

## API Endpoints

Full interactive documentation: **`http://localhost:3000/api-docs`**

---

## CI/CD  

This project uses GitHub Actions for continuous integration and Render for continuous deployment.

### Pipeline overview

Every push to the repository automatically triggers the following pipeline:

- **Checkout** — GitHub Actions checks out the latest code on an Ubuntu runner
- **Docker start** — spins up the full environment using Docker Compose
- **Run tests** — executes npm test inside the backend container via docker compose exec backend npm test
- **Docker shutdown** — tears down the Docker environment after tests complete
- **Deploy** — if tests pass, Render automatically redeploys the latest backend

### Workflow file  

The GitHub Actions configuration is located at .github/workflows/backend-test.yml

## Database Schema

Five tables: `users`, `cards`, `accounts`, `card_accounts`, `transactions`.

![ER-kaavio](https://github.com/tvt25spo-bank/group_1/blob/frontend/documents/ER-kaavio.png?raw=true)

---

## License

Created for educational purposes as part of OAMK TVT25 studies, 2026.
