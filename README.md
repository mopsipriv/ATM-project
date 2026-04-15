# ATM software project

Group: SPO-01  
Contributors: Andrei Tsiptsou, Paulus Määttä, Christopher Mikhaltsevitch, Topi Kuha

## Overview

This project is an ATM system developed as a part of TVT25/OAMK studies in 2026 during the courses first year  

## Table of contents

- [Overview](#overview)
- [Apps and programs used](#apps-and-programs-used)
- [Setup](#setup)
- [Backend](#backend)
- [Endpoints](#endpoints)
- [UML-diagram](uml-diagram)
- [ER-diagram](#er-diagram)

## Apps and programs used

These apps were used when developing the ATM system.  

Docker, Swagger, MYSql, node.js, express.js, Visual Studio Code, QT Creator

## Setup

Before use, you must have the GIT repository cloned

https://github.com/tvt25spo-bank/group_1.git

#### Open the project in QT

Press the 'Open Project...' button in QT and select the 'OOPProjectATM' folder.  

#### Build and run the program

<img width="959" height="505" alt="image" src="https://github.com/user-attachments/assets/3a7b4d17-5bc0-448f-b68c-7eae5b174fc0" />

You must have the backend server on for the application to work.

## Backend

The API uses the next apps: Docker, Swagger, Mysql, node.js, express.js

#### Setting up the server

Open Docker with administrator permissions 

Run the command 'docker-compose up -d' in the terminal

Head into the 'backend' folder, open Git Bash and run 'npm install' and after that, 'npm start'

<img width="758" height="135" alt="image" src="https://github.com/user-attachments/assets/0e84dcb8-d493-42a9-b87e-84b2b92147e7" />

Graph of the backend routes

```
├───backend
│app.js
│db.js
│package-lock.json
│package.json
│
│───docs
│   │openapi.js
│
│───middleware
│   │auth.js
│
│───models
│    │accounts_model.js
│    │cardModel.js
│    │logsModel.js
│    │transaction_model.js
│
├───public
│    │index.html
│
└───stylesheets
│    │style.css
│
└───routes
     │ accounts.js
     │ cards.js
     │ index.js
     │ login.js
     │ logs.js
     │ transactions.js
     │ users.js
```

## Endpoints

## API Endpoint: User Login
```
POST /login

#### Description
Authenticate a user using card number and PIN. Returns an authentication token used for protected endpoints.

#### Authentication
No authentication required.

Request Body
credentials (object, required):

#### Parameters
cardNumber (string, required): The card number.
pin (string, required): The card PIN.

#### Responses
200 OK – Login successful  
401 Unauthorized – Invalid card number or PIN  
500 Internal Server Error – Unexpected error  
```

## API Endpoint: Get Cards
```
GET /cards

#### Description
Retrieve a list of all cards. This endpoint is restricted to admin users.

#### Authentication
Requires a valid API token with admin privileges.

#### Responses
200 OK – Cards retrieved successfully  
401 Unauthorized – Unauthorized access  
500 Internal Server Error – Unexpected error  
```

## API Endpoint: Create Card
```
POST /cards

#### Description
Create a new card.

#### Authentication
Requires a valid API token.

#### Request Body
cardNumber (string, required): Card number
cardType (string, required): Type of card

#### Responses
201 Created – Card created successfully  
400 Bad Request – Invalid input  
401 Unauthorized – Unauthorized access  
```

## API Endpoint: Get Account Information
```
GET /accounts/info/{id_card}

#### Description
Retrieve account information linked to a specific card.

#### Authentication
Requires a valid API token.

#### Parameters
id_card (string, required): Card ID

#### Responses
200 OK – Account retrieved successfully  
401 Unauthorized – Invalid or missing token
404 Not Found – Account not found  
```

## API Endpoint: Create Account
```
POST /accounts/{id_card}/info

#### Description
Create a new bank account and link it to an existing card.

#### Authentication
Requires a valid API token.

#### Parameters
id_card (string, required): Card ID

#### Responses
201 Created – Account created successfully  
400 Bad Request – Invalid input  
401 Unauthorized – Unauthorized access  
```

## API Endpoint: Update Account
```
PATCH /accounts/info/{id_account}

#### Description
Update account details.

#### Authentication
Requires a valid API token.

#### Parameters
id_account (string, required): Account ID

#### Responses
200 OK – Account updated successfully  
401 Unauthorized – Unauthorized access  
404 Not Found – Account not found  
```

## API Endpoint: Get Operation Logs
```
GET /logs/{id_account}

#### Description
Retrieve operation history for a specific account.

#### Authentication
Requires a valid API token.

#### Parameters
id_account (string, required): Account ID

#### Responses
200 OK – Logs retrieved successfully  
401 Unauthorized – Unauthorized access  
404 Not Found – Logs not found  
```

## API Endpoint: Register User
```
POST /users

#### Description
Register a new user in the system.

#### Authentication
No authentication required.

#### Request Body
firstName (string, required)
lastName (string, required)
email (string, required)

#### Responses
201 Created – User registered successfully  
400 Bad Request – Invalid input  
```

## UML-diagram

<img width="199" height="295" alt="MopsiMopsi" src="https://github.com/user-attachments/assets/607e5caa-8b70-4d3b-b0ba-ada36ba12a68" />

## ER-diagram 

![ER-kaavio](https://github.com/user-attachments/assets/2b12d48b-b686-455b-bf08-4cd2f6005b87)

