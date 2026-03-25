var express = require('express');
var router = express.Router();
var accounts=require('../models/accounts_model');

router.post("/info", function(request,response){
accounts.addAccount(request.body, function(err,result){

    if(err){
        response.send(err);
    }
    else{
        response.json(result);
    }

});
});

router.delete("/info/:id_account/delete", function(request, response){

accounts.deleteOneAccount(request.params.id_account, function(err,result){

    if(err){
        response.send(err);
    }
    else{
        response.json(result);
    }

});
});



router.get("/info", function(request, response){

accounts.getAllAccounts(function(err,result){

    if(err){
        response.send(err)
    }
    else{
        response.json(result)
    }
})

});

router.get("/info/:card_number", function(request, response){

accounts.getOneAccount(request.params.card_number, function(err,result){

    if(err){
        response.send(err)
    }
    else{
        const user = result[0];
        response.json({
            message: `Hello, ${user.fname} ${user.lname}! Your balance is: ${user.balance}€`,
            fname: user.fname,
            lname: user.lname,
            balance: user.balance});
        //result[0])
    }
})

});

router.patch("/info/:id_account", function(request,response){

    accounts.updateAccount(request.params.id_account,request.body, function(err,result){
    if(err){
        response.send(err)
    }
    else{
        response.json(result)
    }

    })
});

module.exports=router;

