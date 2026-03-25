var express = require('express');
var router = express.Router();
const db=require('../db');

const accounts ={

    getAllAccounts(callback){
    return db.query("select * from accounts", callback);
    },

    getOneAccount(un, callback){
        return db.query(
            "SELECT u.fname, u.lname, a.balance, a.account_type FROM cards c JOIN users u ON c.id_user = u.id_user JOIN accounts a ON u.id_user = a.id_user WHERE c.card_number = ?",
            [un], callback);
    },
    deleteOneAccount(un,callback){
        return db.query("delete from accounts where id_account = ?",[un], callback);
    },

    addAccount(newA, callback){
        return db.query(
            "INSERT INTO accounts (account_type, balance, credit_limit, id_user) VALUES(?,?,?,?)",
                    [
                        newA.account_type,
                        newA.balance,
                        newA.credit_limit,
                        newA.id_user

                    ],callback);
    },

    updateAccount(un, updA, callback){
        return db.query(
            "UPDATE accounts SET account_type = ?, balance = ?, credit_limit = ? WHERE id_account = ?;",
            [
            updA.account_type,
            updA.balance,
            updA.credit_limit,
            un   
            ],
            callback
        );

    }

}
 
module.exports=accounts;

