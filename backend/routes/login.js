const express=require('express');
//const dotenv=require('dotenv');
const bcrypt=require('bcryptjs');
const router=express.Router();
const cards=require('../models/cardModel');

//seuraava on jo app.js tiedostossa
//dotenv.config();

router.post('/', function(request, response){
    console.log(request.body);

if(request.body.card_number && request.body.pin){
    const card_number=request.body.card_number;
    const pin=request.body.pin;
    cards.check_login(card_number, function(err, result){
        if(err){
            return response.status(500).json({"error": "palvelinvirhe"});
        }
        else{
            if(result.length > 0){
                bcrypt.compare(pin, result[0].pin_hash, function(bcError, bcResult){
                    if(bcError){
                        return response.status(500).json({"error": "palvelinvirhe"});
                    }
                    else if(bcResult){
                        return response.status(200).json({"success": "OK"});
                    }
                    else{
                        return response.status(401).json({"message":"tunnus ja salasana eivät täsmää"})
                    }
                });
            }
            else{
                console.log("Tunnusta ei ole tietokannassa");
                return response.status(401).json({"message":"tunnus ja salasana eivät täsmää"})
            }
        }
    });
}
else{
    console.log("tunnus tai salasana puuttuu");
    return response.status(400).json({"message":"tunnus ja salasana eivät täsmää"})
}
});

module.exports=router;