const db = require('../db');
const bcrypt = require('bcryptjs');
const saltrounds = 12;

const cards = {

    check_login: function(un, callback)
    {
        return db.query("SELECT id_card, pin_hash FROM cards WHERE card_number=?",[un], callback);
    }
}
 
module.exports = cards;