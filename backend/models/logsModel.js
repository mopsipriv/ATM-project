const db = require('../../db');

const logs = {
  getLogs: function(id_account, callback) {
    const sql = `
      SELECT id_transaction, id_account, operation_type, amount, transaction_time
      FROM transactions
      WHERE id_account = ?
      ORDER BY transaction_time DESC
      LIMIT 10
    `;
    return db.query(sql, [id_account], callback);
  }
};

module.exports = logs;