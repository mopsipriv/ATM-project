var express = require('express');
var router = express.Router();
var logsModel = require('./logsModel');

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

module.exports = router;