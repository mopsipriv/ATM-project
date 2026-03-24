const db = require('../db');

const transaction = {
    deposit: function(accountId, amount, callback) {

        return db.query(
            "UPDATE accounts SET balance = balance + ? WHERE id_account = ?",
            [amount, accountId],
            callback
        );
    },

    withdraw: function(accountId, amount, callback) {
            return db.query(
            "UPDATE accounts SET balance = balance - ? WHERE id_account = ? AND balance>=?",
            [amount, accountId,amount],
            callback
        );
    }

}; 



module.exports = transaction;