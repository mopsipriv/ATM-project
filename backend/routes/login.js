const express=require('express');
//const dotenv=require('dotenv');
const jwt=require('jsonwebtoken');
const bcrypt=require('bcryptjs');
const router=express.Router();
const cards=require('../models/cardModel');

//seuraava on jo app.js tiedostossa
//dotenv.config();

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
                return response.status(500).json({"error": "palvelinvirhe"});
            }
            else
            {
                if(result.length > 0)
                {
                    bcrypt.compare(pin, result[0].pin_hash, function(bcError, bcResult)
                    {
                        if(bcError)
                        {
                            return response.status(500).json({"error": "palvelinvirhe"});
                        }
                        else if(bcResult)
                        {
                            const token=generateToken(result[0].id_card);
                            return response.status(200).json({"success": "OK", "token": token});
                        }
                        else
                        {
                            return response.status(401).json({"message":"Card number ja pin eivät täsmää"})
                        }
                    });
                }
                else
                {
                    console.log("Tunnusta ei ole tietokannassa");
                    return response.status(401).json({"message":"Card number ei ole tietokannassa"});
                }
            }
        });
    }
    else
    {
        console.log("card number tai pin puuttuu");
        return response.status(400).json({"message":"Card number ja pin eivät täsmää"})
    }
});

function generateToken(id_card)
{
    return jwt.sign({id_card}, process.env.MY_SECRET,{'expiresIn':'1800s'});
}
 
module.exports=router;