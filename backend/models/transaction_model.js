const db = require('../db');

const transaction = {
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

    withdraw: function(id_account, amount, callback) {
        if(amount<=0 || amount%5!=0){
            return callback(new Error("Amount must be positive number. Withdraw fail!"));
        }
        return db.query(
            "UPDATE accounts SET balance = balance - ? WHERE id_account = ? AND (balance+credit_limit) >= ?",
            [amount, id_account, amount],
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
    }
};
 
module.exports = transaction;