const express=require('express');
const router=express.Router();
const users=require('../models/user_model');

//Version without checking roles!!


router.get('/', function(request, response) {
    users.getAllUsers(function(err, result) { 
        if (err) {
            response.status(500).json(err);
        } else {
            response.json(result);
        }
    });
});

router.get('/:id', function(request, response) {
    users.getOneUser(request.params.id, function(err, result) {
        if (err) {
            return response.status(500).json(err);
        } else {
            response.json(result[0]);
        }
    });
});

router.post('/', function(request, response) {
    users.add(request.body, function(err, result) {
        if (err) {
            return response.status(500).json(err);
        } else {
            response.json(result);
        }
    });
});

router.put('/:id', function(request, response) {
    users.update(request.params.id, request.body, function(err, result) {
        if (err) {
            return response.status(500).json(err);
        } else {
            response.json(result);
        }
    });
});

router.patch('/:id/password', function(request, response) { // Исправил опечатку в пути "password"
    users.updatePassword(request.params.id, request.body, function(err, result) {
        if (err) {
            response.status(500).json(err);
        } else {
            response.json(result);
        }
    });
});

router.delete('/:id', function(request, response) {
    users.delete(request.params.id, function(err, result) {
        if (err) {
            response.status(500).json(err);
        } else {
            response.json(result);
        }
    });
});

module.exports=router;


/*router.get('/',function(request,response){
    //if(request.user.role!='admin'){
        //return response.status(403).json("You don't have access");
    //}
    users.getAllCustomers(function(err,result){
        if(err){
            response.status(500).json(err);
        }
        else{
            response.json(result);
        }
    });
});

router.get('/:id',function(request,response){
    console.log(request.user);
    //if(request.user.id_user!=request.params.id && request.user.role !== 'admin'){
        //return response.status(403).json("You don't have access");
    users.getOneUser(request.params.id, function(err, result) { // Исправил request.params.u на .id
            if (err) {
                return response.status(500).json(err);
            } else {
                response.json(result[0]);
            }
        });
    });

    users.getOneUser(request.params.u,function(err,result){
        if(err){
            return response.status(500).json(err);
        }
        else{
            response.json(result[0]);
        }
    });
});

router.post('/',function(request,response){
    users.add(request.body,function(err,result){
        if(err){
            return response.status(500).json(err);
        }
        else{
            response.json(result);
        }
    });
});

router.put('/:id',function(request,response){
    users.update(request.params.id,request.body,function(err,result){
        if(err){
            return response.status(500).json(err);
        }
        else{
            response.json(result);
        }
    });
});

router.patch('/:id/passowrd',function(request,response){
    users.updatePassword(request.params.id,request.body,function(err,result){
        if(err){
            response.status(500).json(err);
        }
        else{
            response.json(result);
        }
    });
});

router.delete('/:id',function(request,response){
    if(request.user.role!='admin'){
        return response.status(403).json({message:"Only admin can delete users"});
    }
    users.delete(request.params.u,function(err,result){
        if(err){
            response.status(500).json(err);
        }
        else{
            response.json(result);
        }
    });
});

module.exports=router;
*/
