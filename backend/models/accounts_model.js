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
        return db.query("delete from user where user_id = ?",[un], callback);
    }
}
 
module.exports=accounts;

