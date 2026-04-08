const express=require('express');
const jwt=require('jsonwebtoken');
const bcrypt=require('bcryptjs');
const router=express.Router();
const cards=require('../models/cardModel');

router.post('/', function(request, response)
{
    console.log(request.body);

    if(request.body.card_number && request.body.pin)
    {
        const card_number=request.body.card_number;
        const pin=request.body.pin;
        cards.check_login(card_number, function(err, result)
        {
            if(err)
            {
                return response.status(500).json({"error": "network error"});
            }
            else
            {
                // tarkistetaan jos kortti löytyy tietokannasta
                if(result.length > 0)
                {
                    // jos kortti löytyy, tarkistetaan onko se lukittu
                    if (result[0].locked === 1)
                    {
                        return response.status(401).json({"message": "Card is locked"});
                    }
                    else
                    {
                        const id_card = result[0].id_card;
                        const id_user = result[0].id_user;
                        const card_number = result[0].card_number;
                        console.log("DEBUG: Numero menossa tokeniin:", card_number);
                        // jos korrti löytyy ja se ei ole lukittu, verrataan pin-koodia tietokannassa olevaan hash-arvoon
                        bcrypt.compare(pin, result[0].pin_hash, function(bcError, bcResult)
                        {
                            if(bcError)
                            {
                                return response.status(500).json({"error": "network error"});
                            }
                            else if(bcResult)
                            {
                                cards.resetAttempts(id_card, function() {});
                                const token=generateToken(id_card, id_user, card_number);
                                return response.status(200).json({"success": "OK", "token": token});
                            }
                            else
                            {
                                const newAttempts = result[0].attempts + 1;
                                let newLocked = 0;
                                if (newAttempts >= 3) 
                                {
                                    newLocked = 1;
                                }
                                
                                cards.updateAttempts(id_card, newAttempts, newLocked, function(err, result)
                                {
                                    if (err)
                                    {
                                        return response.status(500).json({"error": "network error"});
                                    }

                                    if (newLocked === 1)
                                    {
                                        return response.status(401).json({"message": "Card is locked after too many failed attempts"});
                                    }

                                    return response.status(401).json({"message":"Card number and pin do not match"})
                                });
                            }
                        });
                    }
                }
                else
                {
                    console.log("Tunnusta ei ole tietokannassa");
                    return response.status(401).json({"message":"Card number is not in the database"});
                }
            }
        });
    }
    else
    {
        console.log("card number tai pin puuttuu");
        return response.status(400).json({"message":"Card number and pin do not match"})
    }
});

function generateToken(id_card, id_user, card_number)
{
    return jwt.sign({id_card, id_user, card_number}, process.env.MY_SECRET,{'expiresIn':'1800s'});
}
 
module.exports=router;