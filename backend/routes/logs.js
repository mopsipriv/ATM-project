
var express = require('express');
var router = express.Router();
var logsModel = require('../models/logsModel');

const express = require('express');
const router = express.Router();
const logsModel = require('../models/logsModel');
//>>>>>>> 07df1068c5af96bccdef6da0922f2a9fb8130f34
//>>>>>>> a18cdeeee48e703620ea9b4da563b0947c500166

router.get('/:id_account', function (req, res) {
  console.log("Logs reitti, id_account:", req.params.id_account);

  var id_account = parseInt(req.params.id_account, 10);
  const id_card = req.user?.id_card;

  if (isNaN(id_account)) {
    return res.status(400).json({ error: 'Invalid accountId' });
  }

  if (!id_card) {
    return res.status(401).json({ error: 'Invalid token payload' });
  }

  logsModel.isCardLinkedToAccount(id_card, id_account, function(err, accessRows) {
    if (err) {
      console.error('Database error:', err);
      return res.status(500).json({ error: 'Database error' });
    }

    if (!accessRows.length) {
      return res.status(403).json({ error: 'No access' });
    }

    logsModel.getLogs(id_account, function(err, rows) {
      if (err) {
        console.error('Database error:', err);
        return res.status(500).json({ error: 'Database error' });
      }

      res.json({
        id_account: id_account,
        count: rows.length,
        items: rows
      });
    });
  });
});
 
module.exports = router;