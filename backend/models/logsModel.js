const db = require('../../db');

const logs = {
  getLogs: function(accountId, callback) {
    const sql = `
      SELECT id_transaction, id_account, operation_type, amount, transaction_time
      FROM transactions
      WHERE id_account = ?
      ORDER BY transaction_time DESC
      LIMIT 10
    `;
    return db.query(sql, [accountId], callback);
  }
};

module.exports = logs;