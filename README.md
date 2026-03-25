# Pankkiautomaatti sovellusprojekti :bank:

Ryhmä: SPO-01  
Tekijät, Andrei Tsiptsou, Paulus Määttä, Christopher Mikhaltsevitch, Topi Kuha

Tämä projekti on pankkiautomaatti järjestelmä joka on tehty TVT25/OAMK sovellusprojektina  
osana opintoja ensimmäisellä vuodella.  

## Sisältöluettelo

- [Yleiskatsaus](#yleiskatsaus)
- [Käyttöönotto](#käyttöönotto)
- [Frontend](#frontend)
- [Backend](#backend)
- [ER-kaavio](#er-kaavio)

![MopsiMopsi](https://github.com/user-attachments/assets/a1c3aaa7-0332-4eca-9c5f-f7bc89e488ef)

## Yleiskatsaus

Ballerina cappuchina

## Käyttöönotto

tung tung tung sahur

## Frontend

Tralalero tralala

## Backend

Christopher: Authentication & Security (Login)  
Main Responsibility: Ensuring the ATM correctly verifies and grants access to the user.  
•    Task: Create a POST /login route.  
•    Implementation: Receive the card number and PIN code. Query the cards table to verify the PIN and check if the card is   active (not locked).  
•    Expected Output: Return a success/fail response (later to be upgraded with a JWT Token).  

__
Paulus: Account Management (Account Info)  
Main Responsibility: Handling the display of financial and personal data.  
•    Task: Create GET /balance/:cardId and GET /account-info/:userId routes.  
•    Implementation: Write SQL queries (using JOIN) to fetch the owner's name and the current balance of their debit or  credit accounts based on the card number.  
•    Expected Output: Data for the welcome screen, e.g., "Hello, [Name]! Your balance is: 1000€".  

__
Andrei: Core Operations (Transactions)  
Main Responsibility: Managing the logic for changing account data.  
•    Task: Create POST /withdraw (withdrawal) and POST /deposit (deposit) routes.  
•    Implementation: Verify if the account has sufficient funds. If yes, perform an UPDATE on the accounts table  (subtract/add the amount) and an INSERT into the transactions table to log the history.  
•    Expected Output: Updated balance in the database and a record of the operation.  

__
Topi:  Logging & Reporting (Logs)  
Main Responsibility: Ensuring the user can track their past activity.  
•    Task: Create a GET /transactions/:accountId route.  
•    Implementation: Fetch the last 5–10 records from the transactions table for a specific account,  
sorted by time (ORDER BY transaction_time DESC).  
•    Expected Output: A list of operations for the on-screen display or a printed receipt.  

## ER-kaavio  

![ER-kaavio](https://github.com/user-attachments/assets/2b12d48b-b686-455b-bf08-4cd2f6005b87)

