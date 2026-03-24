const db = require('../../db');

const logs = {

  getLogs: function(accountId, callback) {
    const sql = `
      SELECT id, account_id, type, amount, created_at, description
      FROM transactions
      WHERE account_id = ?
      ORDER BY created_at DESC
      LIMIT 10
    `;
    return db.query(sql, [accountId], callback);
  }

};

module.exports = logs;