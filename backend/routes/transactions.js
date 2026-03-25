const express = require('express');
const router = express.Router();
const transactionModel = require('../models/transaction_model');
const transaction = require('../models/transaction_model');

router.post('/deposit',function(request,response){
    console.log(request.body);

if(request.body.id_account && request.body.amount){
    const id_account=request.body.id_account;
    const amount=request.body.amount;
    console.log("Data is found:", id_account,amount);

    transactionModel.deposit(id_account,amount,function(err,result){
        if(err){
            return response.status(500).json({"error":"Server error"});
        }
        else{
            console.log("Success in database");
            return response.status(200).json({"message":"Deposit successful"});
        }
    });
    }
    else{
        return response.status(401).json({"message":"Missing account or amount"});
    }
});

router.post('/withdraw',function(request,response){
    console.log(request.body);

if(request.body.id_account && request.body.amount){
    const id_account=request.body.id_account;
    const amount=request.body.amount;
    console.log("Data is found:", id_account,amount);

    transactionModel.withdraw(id_account,amount,function(err,result){
        if(err){
            return response.status(500).json({"error":"Server error"});
        }
        if (result.affectedRows === 0) {
            return response.status(400).json({ "message": "Not enough money or invalid account" });
        }
        return response.status(200).json({"message":"Withdraw successful"});
    });
    }
    else{
        return response.status(401).json({"message":"Missing account or amount"});
    }
});

router.delete('/:id',function(request,response){
    transactionModel.delete(request.params.id,function(err,result){
        if(err){
            return response.status(500).json(err);
        }
        else{
            return response.status(200).json(result);
        }
    });
});

router.put('/:id',function(request,response){
    transactionModel.update(request.params.id,request.body,function(err,result){
        if(err){
            return response.status(500).json(err);
        }
        else{
            return response.status(200).json(result);
        }
    });
});
 
module.exports=router;