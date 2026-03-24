var express = require('express');
var router = express.Router();
var logsModel = require('./logsModel');

router.get('/:accountId', function (req, res) {
  console.log("Logs reittia kutsuttu, accountId:", req.params.accountId);

  var accountId = parseInt(req.params.accountId, 10);

  if (isNaN(accountId)) {
    return res.status(400).json({ error: 'Ei valid accountId' });
  }

  const userAccountId = req.user?.accountId;

  // estetään muiden tietojen haku
  if (!userAccountId || userAccountId !== accountId) {
    return res.status(403).json({ error:'Ei oikeuksia' });
  }

  logsModel.getLogs(accountId, function(err, rows) {
    if (err) {
      console.error('database error', err);
      return res.status(500).json({ error: 'database error' });
    }

    res.json({
      accountId: accountId,
      count: rows.length,
      items: rows
    });
  });
});

module.exports = router;