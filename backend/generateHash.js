// Testi koodi joka generoi hashin pin-koodista, jotta voidaan syöttää se tietokantaan ja testata login-reitin toimintaa.
const bcrypt = require('bcryptjs');
bcrypt.hash('1234', 12, function(err, hash) {
    console.log(hash);
});