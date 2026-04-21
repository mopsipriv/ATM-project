const request = require('supertest');
const express = require('express');
const router = require('../routes/transactions');

jest.mock('../models/transaction_model.js', () => ({
    deposit: jest.fn(),
    withdraw: jest.fn(),
    getAll: jest.fn(),
    getOne: jest.fn(),
    delete: jest.fn(),
    update: jest.fn()
}));

jest.mock('../middleware/auth', () => (req, res, next) => {
    req.user = { id_card: 1, id_user: 1 };
    next();
});

const transactionModel = require('../models/transaction_model');
const app = express();
app.use(express.json());
app.use('/transactions',router);

describe('POST /transactions/deposit', () => {
    afterEach(() => {
        jest.clearAllMocks();
    });

    test('success in deposit returns 200',async () => {
        transactionModel.deposit.mockImplementationOnce((id_account,amount,callback) => {
            callback(null)
        });

    const res = await request(app)
        .post('/transactions/deposit')
        .send({id_account:1,amount:'100'});
    expect(res.statusCode).toBe(200);
    expect(res.body).toEqual({message: 'Deposit successful'});
    
        });

    test('amount must be positive returns 400',async () => {
        transactionModel.deposit.mockImplementationOnce((id_account,amount,callback) => {
            callback(new Error("Amount must be positive number"));
        });

    const res = await request(app)
        .post('/transactions/deposit')
        .send({id_account:1,amount:'-10'});

    expect(res.statusCode).toBe(400);
    });
    
});

describe('POST /transactions/withdraw', () => {
    afterEach(() => {
        jest.clearAllMocks();
    });

    test('success in withdraw returns 200',async () => {
        transactionModel.withdraw.mockImplementationOnce((id_account,amount,callback) => {
            callback(null,{ affectedRows: 1 })
        });

    const res = await request(app)
        .post('/transactions/withdraw')
        .send({id_account:1,amount:'20'});
    expect(res.statusCode).toBe(200);
    expect(res.body).toEqual({message: 'Withdraw successful'});
      });

    test('ATM cannot dispense this amount with 20€ and 50€ notes 500', async() => {
        transactionModel.withdraw.mockImplementationOnce((id_account,amount,callback) => {
            callback(new Error("ATM cannot dispense this amount with 20€ and 50€ notes"));
            });
    const res = await request(app)
        .post('/transactions/withdraw')
        .send({id_account:1,amount:'45'});

    expect(res.statusCode).toBe(500);
    });

    test('Insufficient funds 500', async() => {
        transactionModel.withdraw.mockImplementationOnce((id_account,amount,callback) => {
            callback(new Error("Insufficient funds"));
            });
    const res = await request(app)
        .post('/transactions/withdraw')
        .send({id_account:1,amount:'50'});

    expect(res.statusCode).toBe(500);
    });

});
