const request = require('supertest');
const express = require('express');
const router = require('../routes/users');

jest.mock('../models/user_model',() =>({
    add:jest.fn(),
    getAllUsers:jest.fn(),
    getOneUser:jest.fn(), 
    delete:jest.fn(), 
    update:jest.fn()
}));

const users = require('../models/user_model');
const app = express();
app.use(express.json());
app.use('/users',router);

describe('POST /users', () => {
    afterEach(() => {
        jest.clearAllMocks();
    });

    test('create user successfully returns 200', async () => {
        users.add.mockImplementationOnce((data, callback) => {
            callback(null, { insertId: 1 });
        });

        const res = await request(app)
            .post('/users')
            .send({
                fname: 'Test',
                lname: 'User',
                email: 'test@test.com',
                address: 'Street 1',
                phone_number: '123456789',
                password: 'test123'
            });
        expect(res.statusCode).toBe(200);
    });

    test('get all users returns 200', async () => {
    users.getAllUsers.mockImplementationOnce((callback) => {
        callback(null, [{ id_user: 1, fname: 'Test' }]);
    });

    const res = await request(app)
        .get('/users');
    expect(res.statusCode).toBe(200);
    });

    test('get one user returns 200',async () =>{
        users.getOneUser.mockImplementationOnce((id,callback) => {
            callback(null, [{id_user: 1,fname: 'Test' }]);
        });

    const res = await request(app)
        .get('/users/1');
    expect(res.statusCode).toBe(200);    
    });

    test('delete user returns 200', async () => {
    users.delete.mockImplementationOnce((id,callback) => {
        callback(null, [{affectedRows: 1}]);
    });

    const res = await request(app)
        .delete('/users/1');
    expect(res.statusCode).toBe(200);    
    });

});