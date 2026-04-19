var express = require('express');
var router = express.Router();
const db=require('../db');

const accounts ={

    getAllAccounts(callback){
    return db.query("select a.id_account, a.account_type, a.balance, a.credit_limit, a.id_user, c.id_card from accounts a left join card_accounts c on a.id_account = c.id_account", function(err,result){
            if(err){
                const newError = new Error("400: Bad request");
                return callback(newError);
            }
            else{
                return callback(null,result);
            }
        });
    },

    getOneAccount(un, callback){
        /*
        return db.query(
            "SELECT u.fname, u.lname, a.balance, a.account_type FROM cards c JOIN users u ON c.id_user = u.id_user JOIN accounts a ON u.id_user = a.id_user WHERE c.card_number = ?",
            [un], callback);*/
        return db.query(
            "select a.id_account, a.account_type, a.balance, a.credit_limit, a.id_user, ca.id_card from accounts a join card_accounts ca on a.id_account = ca.id_account join cards c on ca.id_card = c.id_card where c.card_number = ? or c.id_card = ?"
        ,[un, un], function(err,result){
            if(err){
                const newError = new Error("400: Bad request");
                return callback(newError);
            }
            else{
                return callback(null,result);
            }
        });

    },
    deleteOneAccount(un,callback){
        return db.query("delete from accounts where id_account = ?",[un], function(err,result){
            if(err){
                const newError = new Error("400: Bad request");
                return callback(newError);
            }
            else{
                return callback(null,result);
            }
    });
    },

    addAccount(id_card, newA, callback){
        
        const checkAccount = "select account_type from accounts join card_accounts on accounts.id_account = card_accounts.id_account where card_accounts.id_card = ?";

        db.query(checkAccount, [id_card], function(err, result){

            if(err){
                return callback(err)
            }
            
            else{}
            
            const accTypeExists = result.some(function(row){
               return row.account_type === newA.account_type;
            });

            if(accTypeExists){
                const newError = new Error("400: Bad request");
                return callback(newError);
            }
            else{}

            return db.query(
            "INSERT INTO accounts (account_type, balance, credit_limit, id_user) VALUES(?,?,?,?)",
                    [
                        newA.account_type,
                        newA.balance,
                        newA.credit_limit,
                        newA.id_user,
                        

                    ]
                    , function(err,result){

                    if(err){
                    return callback(err)
                    } 

                    const newAccId = result.insertId;

                        db.query(
                        "insert into card_accounts (id_account, id_card) values(?,?)",
                    [
                        newAccId,
                        id_card
                    ],
                    callback);
                }
            );
        
        });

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
            function(err,result){
            if(err){
                const newError = new Error("400: Bad request");
                return callback(newError);
            }
            else{
                return callback(null,result);
            }
        });
    }

}
 
module.exports=accounts;

