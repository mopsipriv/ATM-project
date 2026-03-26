const db = require('../db');
const bcrypt = require('bcryptjs');
const saltrounds = 12;


const customers = {
    getAllUsers(callback) {
        return db.query(
            "SELECT id_user, fname, lname, address, phone_number, email FROM users", callback);
    },
    getOneUser(id, callback) {
        return db.query(
            "SELECT * FROM users WHERE id_user = ?", 
            [id], callback);
    },
    add(newC, callback) {
        bcrypt.hash(newC.password, saltrounds, function(err, hashedPassword) {
            if (err) {
                return callback(err.message);
            } else {
                return db.query(
                    "INSERT INTO users (fname, lname, address, phone_number, email, password_hash) VALUES (?,?,?,?,?,?)",
                    [
                        newC.fname,
                        newC.lname,
                        newC.address,
                        newC.phone_number,
                        newC.email,
                        hashedPassword
                    ], callback);
            }
        });
    },
    updatePassword(id, newC, callback) {
        bcrypt.hash(newC.password, saltrounds, function(err, hashedPassword) {
            if (err) {
                return callback(err.message);
            } else {
                return db.query(
                    "UPDATE users SET password_hash=? WHERE id_user=?",
                    [hashedPassword, id], callback);
            }
        });
    },
    delete(id, callback) {
        return db.query(
            "DELETE FROM users WHERE id_user=?", [id], callback);
    },
    checkLogin(email, callback) {
        return db.query(
            "SELECT password_hash, id_user FROM users WHERE email = ?",
            [email], callback);
    }
}



/*const customers = {
    getAllUsers(callback) {
        return db.query(
            "SELECT id_user, fname, lname, address, phone_number, email, role FROM users", callback);
    },
    getOneUser(id, callback) {
        return db.query(
            "SELECT * FROM users WHERE id_user = ?", 
            [id], callback);
    },
    add(newC, callback) {
        bcrypt.hash(newC.password, saltrounds, function(err, hashedPassword) {
            if (err) {
                return callback(err.message);
            } else {
                return db.query(
                    "INSERT INTO users (fname, lname, address, phone_number, email, password_hash) VALUES (?,?,?,?,?,?)",
                    [
                        newC.fname,
                        newC.lname,
                        newC.address,
                        newC.phone_number,
                        newC.email,
                        hashedPassword
                    ], callback);
            }
        });
    },
    updatePassword(id, newC, callback) {
        bcrypt.hash(newC.password, saltrounds, function(err, hashedPassword) {
            if (err) {
                return callback(err.message);
            } else {
                return db.query(
                    "UPDATE users SET password_hash=? WHERE id_user=?",
                    [hashedPassword, id], callback);
            }
        });
    },
    delete(id, callback) {
        return db.query(
            "DELETE FROM users WHERE id_user=?", [id], callback);
    },
    checkLogin(email, callback) {
        return db.query(
            "SELECT password_hash, role, id_user FROM users WHERE email = ?",
            [email], callback);
    }
}
*/
module.exports = customers;