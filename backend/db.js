const mysql = require('mysql2/promise');

const pool = mysql.createPool({
  host: 'localhost',
  user: 'user', 
  password: 'user123',
  database: 'bank_project',
  waitForConnections: true,
  connectionLimit: 10
});

module.exports = pool;