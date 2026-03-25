const db = require('../db');
const bcrypt = require('bcryptjs');
const saltrounds = 12;

const cards = {

    // READ ALL
    getAll: function(callback) 
    {
        return db.query("SELECT id_card, card_number, pin_hash, locked, attempts, id_user FROM cards", callback);
    },

    // READ ONE by id_card
    getOne: function(id_card, callback) 
    {
        return db.query("SELECT id_card, card_number, pin_hash, locked, attempts, id_user FROM cards WHERE id_card = ?", [id_card], callback);
    },

    // CREATE
    add: function(card, callback) 
    {
        bcrypt.hash(card.pin, saltrounds, function(err, hashed) 
        {
            if (err)
            {
                return callback(err);
            } 
            return db.query("INSERT INTO cards (card_number, pin_hash, locked, attempts, id_user) VALUES (?, ?, 0, 0, ?)", [card.card_number, hashed, card.id_user], callback);
        });
    },

    // UPDATE — change pin or locked status
    update: function(id_card, card, callback) 
    {
        bcrypt.hash(card.pin, saltrounds, function(err, hashed) 
        {
            if (err) 
            {
                return callback(err);
            }
            return db.query("UPDATE cards SET card_number = ?, pin_hash = ?, locked = ?, id_user = ? WHERE id_card = ?", [card.card_number, hashed, card.locked, card.id_user, id_card], callback);
        });
    },

    // DELETE
    remove: function(id_card, callback) 
    {
        return db.query("DELETE FROM cards WHERE id_card = ?", [id_card], callback);
    },

    // Login
    check_login: function(card_number, callback) 
    {
        return db.query("SELECT id_card, pin_hash, locked, attempts FROM cards WHERE card_number = ?", [card_number], callback);
    },

    // FOR LATER VVVVVVV
    // Update attempts/locked directly 
    updateAttempts: function(id_card, attempts, locked, callback) 
    {
        return db.query("UPDATE cards SET attempts = ?, locked = ? WHERE id_card = ?", [attempts, locked, id_card], callback);
    },

    resetAttempts: function(id_card, callback) 
    {
        return db.query("UPDATE cards SET attempts = 0, locked = 0 WHERE id_card = ?", [id_card], callback);
    }

}
 
module.exports = cards;