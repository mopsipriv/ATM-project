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
      SELECT t.id_transaction, t.id_account, t.operation_type, t.amount, 
      t.transaction_time, a.account_type
      FROM transactions t
      JOIN accounts a ON t.id_account = a.id_account
      WHERE t.id_account = ?
      ORDER BY t.transaction_time DESC
      `;
    return db.query(sql, [id_account], callback);
  }
};
 
module.exports = logs;