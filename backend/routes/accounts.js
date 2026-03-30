var express = require('express');
var router = express.Router();
var accounts=require('../models/accounts_model');

router.post("/:id_card/info", function(request,response){
accounts.addAccount(request.params.id_card, request.body, function(err,result){

    if(err){

       response.status(400).json({Error: err.message});

    }
    else{
        response.json(result);
    }

});
});

router.delete("/info/:id_account/delete", function(request, response){

accounts.deleteOneAccount(request.params.id_account, function(err,result){

    if(err){
        response.status(400).json({Error: err.message});
    }
    else{
        response.json(result);
    }

});
});



router.get("/info", function(request, response){

accounts.getAllAccounts(function(err,result){

    if(err){
        response.status(400).json({Error: err.message});
    }
    else{
        response.json(result)
    }
})

});

router.get("/info/:id_card", function(request, response){

accounts.getOneAccount(request.params.id_card, function(err,result){

    if(err){
        response.status(400).json({Error: err.message});
    }
    else{
        /*
        const user = result[0];
        response.json({
            message: `Hello, ${user.fname} ${user.lname}! Your balance is: ${user.balance}€`,
            fname: user.fname,
            lname: user.lname,
            balance: user.balance});
        //result[0])*/
        response.json(result);
    }
})

});

router.patch("/info/:id_account", function(request,response){

    accounts.updateAccount(request.params.id_account,request.body, function(err,result){
    if(err){
        response.status(400).json({Error: err.message});
    }
    else{
        response.json(result)
    }

    })
});

module.exports=router;

