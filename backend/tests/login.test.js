const request = require('supertest');
const express = require('express');
const router = require('../routes/login');

jest.mock('../models/cardModel', () => ({
    check_login: jest.fn(),
    resetAttempts: jest.fn(),
    updateAttempts: jest.fn()
}));

const cards = require('../models/cardModel');

const app = express();
app.use(express.json());
app.use('/login', router);

describe('POST /login', () => {

    afterEach(() => {
        jest.clearAllMocks();
    });

    test('empty fields return 400', async () => {
        const res = await request(app)
            .post('/login')
            .send({});
        expect(res.statusCode).toBe(400);
    });

    test('card is not found returns 401', async () => {
    cards.check_login.mockImplementationOnce((card, callback) => {
        callback(null, []);
    });

    const res = await request(app)
        .post('/login')
        .send({ card_number: '1122', pin: '1122' });
    expect(res.statusCode).toBe(401);
    expect(res.body.message).toBe('Card number is not in the database');
    });

    test('card is blocked returns 401',async () =>{
        cards.check_login.mockImplementationOnce((card,callback) =>{
            callback(null, [{
                id_card: 1,
                locked: 1,
                attemps: 3
            }]);
        });

    const res = await request(app)
        .post('/login')
        .send({card_number: '1122', pin: '1122'});

    expect(res.statusCode).toBe(401);
    expect(res.body.message).toBe('Card is locked');
    });


});