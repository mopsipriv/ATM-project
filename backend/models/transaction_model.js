const db = require('../db');

const transaction = {

    //READ ALL
    getAll:function(callback)
    {
        return db.query(
            "SELECT id_transaction,id_account, amount, transaction_time, operation_type FROM transactions",callback);
    },

    //READ ONE
    getOne: function(id, callback) {
    return db.query(
        "SELECT * FROM transactions WHERE id_transaction = ?",
        [id],callback);
    },

    //DEPOSIT(CREATE,UPDATE)
    deposit: function(id_account, amount, callback) {
        if(amount<=0){
            return callback(new Error("Amount must be positive number"));
        }
        return db.query(
            "UPDATE accounts SET balance = balance + ? WHERE id_account = ?",
            [amount, id_account],
            function(err, result) {
                if (err) {
                    return callback(err);
                }
                db.query(
                    "INSERT INTO transactions (id_account, amount, operation_type) VALUES (?, ?, ?)",
                    [id_account, amount, 'deposit'], 
                    function(err2, result2) {
                        if (err2) {
                            console.error("Error writing log:", err2);
                        }
                        callback(null, result);
                    }
                );
            }
        );
    },

    //WITHDRAW(CREATE,UPDATE)
    withdraw: function(id_account, amount, callback) {
        const banknotes=(amount>=20 && amount!=30 && amount%10==0)
        if(!banknotes){
            return callback(new Error("ATM cannot dispense this amount with 20€ and 50€ notes."));
        }

            db.query("SELECT account_type, balance, credit_limit FROM accounts WHERE id_account = ?",
        [id_account],
        function(err, rows) {
            if (err) return callback(err);
            if (rows.length === 0) return callback(new Error("Account not found"));
 
            const account = rows[0];
            const balance = parseFloat(account.balance);
            const credit_limit = parseFloat(account.credit_limit);

            let available = balance;
            if (account.account_type === 'credit') {
                available = balance + credit_limit;
            }

            if (available < amount) {
                return callback(new Error("Insufficient funds"));
            }

        return db.query(
            "UPDATE accounts SET balance = balance - ? WHERE id_account = ?",
            [amount, id_account],
            function(err, result) {
                if (err)
                     return callback(err);

                if (result.affectedRows === 0) {
                    return callback(new Error("Insufficient funds"));
                }

                db.query(
                    "INSERT INTO transactions (id_account, amount, operation_type) VALUES (?, ?, ?)",
                    [id_account, amount, 'withdrawal'],
                    function(err2, result2) {
                        if (err2) console.error("Error writing log:", err2);
                        callback(null, result);
                    }
                );
            }
        );
    });
    },

    //DELETE
    delete: function(id,callback){
        return db.query(
            "DELETE FROM transactions WHERE id_transaction=?",
            [id],callback
        );
    },

    //UPDATE(PUT)
    update: function(id,data,callback){
        return db.query(
            "UPDATE transactions SET amount=?, operation_type=?, id_account=? WHERE id_transaction=?",
            [data.amount,data.operation_type,data.id_account,id],
            callback
        );
    }
    
};
 
module.exports = transaction;