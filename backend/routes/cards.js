const express = require('express');
const router = express.Router();
const cards = require('../models/cardModel');

// GET all cards
router.get('/', function(req, res) 
{
    cards.getAll(function(err, result) 
    {
        if (err) 
        {
            return res.status(500).json({ error: 'Server error' });
        }

        return res.status(200).json(result);
    });
});

// GET one card by id
router.get('/:id_card', function(req, res) 
{
    cards.getOne(req.params.id_card, function(err, result) 
    {
        if (err) 
        {
            return res.status(500).json({ error: 'Server error' });
        }

        if (result.length === 0) 
        {
            return res.status(404).json({ error: 'Card not found' });
        }

        return res.status(200).json(result[0]);
    });
});

// POST create new card
router.post('/', function(req, res) 
{
    if (!req.body.card_number || !req.body.pin || !req.body.id_user) 
    {
        return res.status(400).json({ error: 'card_number, pin and id_user are required' });
    }

    cards.add(req.body, function(err, result) 
    {
        if (err) 
        {
            console.error("Cards add error:", err); 
            return res.status(500).json({ error: 'Server error' });
        }

        return res.status(201).json({ message: 'Card created', id_card: result.insertId });
    });
});

// PUT unlock card by id
router.put('/:id_card/unlock', function(req, res)
{
    cards.resetAttempts(req.params.id_card, function(err, result)
    {
        if (err)
        {
            return res.status(500).json({ error: 'Server error' });
        }

        if (result.affectedRows === 0)
        {
            return res.status(404).json({ error: 'Card not found' });
        }

        return res.status(200).json({ message: 'Card unlocked successfully' });
    });
});

// PUT update card by id
router.put('/:id_card', function(req, res) 
{
    if (!req.body.card_number || !req.body.pin || !req.body.id_user) 
    {
        return res.status(400).json({ error: 'card_number, pin and id_user are required' });
    }

    cards.update(req.params.id_card, req.body, function(err, result) 
    {
        if (err) 
        {
            console.error("Cards update error:", err);
            return res.status(500).json({ error: 'Server error' });
        }

        if (result.affectedRows === 0) 
        {
            return res.status(404).json({ error: 'Card not found' });
        }

        return res.status(200).json({ message: 'Card updated' });
    });
});

// DELETE card by id
router.delete('/:id_card', function(req, res) 
{
    cards.remove(req.params.id_card, function(err, result) 
    {
        if (err) 
        {
            console.error("Cards delete error:", err);
            return res.status(500).json({ error: 'Server error' });
        }

        if (result.affectedRows === 0) 
        {
            return res.status(404).json({ error: 'Card not found' });
        }

        return res.status(200).json({ message: 'Card deleted' });
    });
});

module.exports = router;
