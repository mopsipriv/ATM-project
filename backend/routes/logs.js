var express = require('express');
var router = express.Router();
var logsModel = require('./logsModel'); // käytä oikeaa polkua

router.get('/:accountId', function (req, res) {
  console.log("Logs route hit, accountId:", req.params.accountId);
  var accountId = parseInt(req.params.accountId, 10);

  if (isNaN(accountId)) {
    return res.status(400).json({ error: 'Invalid accountId' });
  }

  logsModel.getLogs(accountId, function(err, rows) {
    if (err) {
      console.error('DB error:', err);
      return res.status(500).json({ error: 'Database error' });
    }

    res.json({
      accountId: accountId,
      count: rows.length,
      items: rows
    });
  });
});

//*/

/*

//  TESTI \/ \/

router.get('/:accountId', function (req, res) {
  console.log("Logs route hit:", req.params.accountId);

  res.json({
    accountId: req.params.accountId,
    count: 2,
    items: [
      {
        id: 1,
        type: "deposit",
        amount: 100,
        created_at: "2026-03-23",
        description: "Test deposit"
      },
      {
        id: 2,
        type: "withdraw",
        amount: 50,
        created_at: "2026-03-22",
        description: "ATM withdraw"
      }
    ]
  });
});

*/

module.exports = router;