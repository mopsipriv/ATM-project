const db = require('../db');
const bcrypt = require('bcryptjs');
const saltrounds = 12;

const cards = {

    getAll: function(callback) 
    {
        return db.query("SELECT * FROM cards",callback);
    },

    getOne: function(un,callback) 
    {
        return db.query("SELECT * FROM cards WHERE card_number=?",[un],callback);
    },
    
    add: function(card, callback) 
    {
        bcrypt.hash(card.pin_hash, saltrounds, function (err, hashed) 
        {
            if (err) 
            {
                return callback(err.message);
            }
            else 
            {
                return db.query("INSERT INTO cards VALUES(?)", [hashed], callback);
            }
        });
    },

    check_login: function(un, callback)
    {
        return db.query("SELECT id_card, pin_hash FROM cards WHERE card_number=?",[un], callback);
    }
}

module.exports = cards;