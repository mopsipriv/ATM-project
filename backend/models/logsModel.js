const db = require('../db');

const logs = {
  isCardLinkedToAccount: function(id_card, id_account, callback) {
    const sql = `
      SELECT 1
      FROM card_accounts
      WHERE id_card = ? AND id_account = ?
      LIMIT 1
    `;
    return db.query(sql, [id_card, id_account], callback);
  },

  getLogs: function(id_account, offset, callback) {
    const sql = `
      SELECT id_transaction, id_account, operation_type, amount, transaction_time
      FROM transactions
      WHERE id_account = ?
      ORDER BY transaction_time DESC
      LIMIT 10 OFFSET ?
    `;
    return db.query(sql, [id_account,offset], callback);
  }
};
 
module.exports = logs;