const request = require('supertest');
const express = require('express');
const router = require('../routes/cards');

jest.mock('../models/cardModel', () => ({
    getAll: jest.fn(),
    getOne: jest.fn(),
    add: jest.fn(),
    update: jest.fn(),
    remove: jest.fn(),
    resetAttempts: jest.fn(),
}));

const cards = require('../models/cardModel');

const app = express();
app.use(express.json());
app.use('/cards', router);

describe('cards route test', () =>
{
    afterEach(() => 
    {
        jest.clearAllMocks();
    });

    test('get all cards returns 200', async () => 
    {
        cards.getAll.mockImplementationOnce((callback) => 
        {
            callback(null, [{ id_card: 1, card_number: '2211', locked: 0, attempts: 0, id_user: 1 }, { id_card: 2, card_number: '1234', locked: 0, attempts: 0, id_user: 2 }]);
        });

        const res = await request(app)
            .get('/cards');
        expect(res.body).toHaveLength(2);
        expect(res.body[0].card_number).toBe('2211');
        expect(res.body[0].locked).toBe(0);
        expect(res.body[0].attempts).toBe(0);
        expect(res.body[0].id_user).toBe(1);
        expect(res.body[1].card_number).toBe('1234');
        expect(res.body[1].locked).toBe(0);
        expect(res.body[1].attempts).toBe(0);
        expect(res.body[1].id_user).toBe(2);
        expect(res.statusCode).toBe(200);
    });

    test('get one card returns 200', async () => 
    {
        cards.getOne.mockImplementationOnce((id_card, callback) => 
        {
            callback(null, [{ id_card: 1, card_number: '2211', locked: 0, attempts: 0, id_user: 1 }]);
        });

        const res = await request(app)
            .get('/cards/1');
        expect(res.body.card_number).toBe('2211');
        expect(res.body.locked).toBe(0);
        expect(res.body.attempts).toBe(0);
        expect(res.body.id_user).toBe(1);
        expect(res.statusCode).toBe(200);
    });

    test('get one card not found returns 404', async () => 
    {
        cards.getOne.mockImplementationOnce((id_card, callback) => 
        {
            callback(null, []);
        });

        const res = await request(app)
            .get('/cards/1');
        expect(res.body.error).toBe('Card not found');
        expect(res.statusCode).toBe(404);
    });

    test('create card failed returns 400', async () => 
    {
        const res = await request(app)
            .post('/cards')
            .send({ });
        expect(res.statusCode).toBe(400);
        expect(res.body.error).toBe('card_number, pin and id_user are required');
    });

    test('create card successfully returns 201', async () => 
    {
        cards.add.mockImplementationOnce((card, callback) => 
        {
            callback(null, { insertId: 1 });
        });

        const res = await request(app)
            .post('/cards')
            .send({ card_number: '2211', pin: '2211', id_user: 1 });
        expect(res.statusCode).toBe(201);
        expect(res.body.message).toBe('Card created');
        expect(res.body.id_card).toBe(1);
    });

    test('update card successfully returns 200', async () => 
    {
        cards.update.mockImplementationOnce((id_card, card, callback) => 
        {
            callback(null, { affectedRows: 1 });
        });

        const res = await request(app)
            .put('/cards/1')
            .send({ card_number: '2211', pin: '2211', locked: 0, id_user: 1 });
        expect(res.body.message).toBe('Card updated');
        expect(res.statusCode).toBe(200);
    });

    test('update card not found returns 404', async () => 
    {
        cards.update.mockImplementationOnce((id_card, card, callback) => 
        {
            callback(null, { affectedRows: 0 });
        });

        const res = await request(app)
            .put('/cards/999')
            .send({ card_number: '2211', pin: '2211', locked: 0, id_user: 1 });
        expect(res.body.error).toBe('Card not found');
        expect(res.statusCode).toBe(404);
    });

    test('update card failed returns 400', async () => 
    {
        const res = await request(app)
            .put('/cards/1')
            .send({ });
        expect(res.statusCode).toBe(400);
        expect(res.body.error).toBe('card_number, pin and id_user are required');
    });

    test('unlock card successfully returns 200', async () =>
    {
        cards.resetAttempts.mockImplementationOnce((id_card, callback) =>
        {
            callback(null, { affectedRows: 1 });
        });

        const res = await request(app)
            .put('/cards/1/unlock')
            .send();
        expect(res.body.message).toBe('Card unlocked successfully');
        expect(res.statusCode).toBe(200);
    });

    test('unlock card not found returns 404', async () =>
    {
        cards.resetAttempts.mockImplementationOnce((id_card, callback) =>
        {
            callback(null, { affectedRows: 0 });
        });

        const res = await request(app)
            .put('/cards/999/unlock')
            .send();
        expect(res.statusCode).toBe(404);
        expect(res.body.error).toBe('Card not found');
    });

    test('delete card successfully returns 200', async () => 
    {
        cards.remove.mockImplementationOnce((id_card, callback) => 
        {
            callback(null, { affectedRows: 1 });
        });

        const res = await request(app)
            .delete('/cards/1');
        expect(res.body.message).toBe('Card deleted');
        expect(res.statusCode).toBe(200);
    });

    test('delete card not found returns 404', async () => 
    {
        cards.remove.mockImplementationOnce((id_card, callback) => 
        {
            callback(null, { affectedRows: 0 });
        });

        const res = await request(app)
            .delete('/cards/999');
        expect(res.body.error).toBe('Card not found');
        expect(res.statusCode).toBe(404);
    });
});