var express = require('express');
var router = express.Router();
var logsModel = require('./logsModel');

router.get('/:accountId', function (req, res) {
  console.log("Logs reitti, accountId:", req.params.accountId);

  var accountId = parseInt(req.params.accountId, 10);

  if (isNaN(accountId)) {
    return res.status(400).json({ error: 'Invalid accountId' });
  }

  const userAccountId = req.user?.accountId;

  if (!userAccountId || userAccountId !== accountId) {
    return res.status(403).json({ error: 'No access' });
  }

  logsModel.getLogs(accountId, function(err, rows) {
    if (err) {
      console.error('Database error:', err);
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