const dotenv = require('dotenv');
dotenv.config();
var express = require('express');
var path = require('path');
var cookieParser = require('cookie-parser');
var logger = require('morgan');
const pool = require('./db');
const port = 3000;

var indexRouter = require('./routes/index');
var usersRouter = require('./routes/users');
var loginRouter = require('./routes/login');
var transactionsRouter = require('./routes/transactions');
var logsRouter = require('./routes/logs');
var accountsRouter = require('./routes/accounts');
var cardsRouter = require('./routes/cards');
var authMiddleware = require('./middleware/auth');

var app = express();

app.use(logger('dev'));
app.use(express.json());
app.use(express.urlencoded({ extended: false }));
app.use(cookieParser());
app.use(express.static(path.join(__dirname, 'public')));

app.use('/', indexRouter);
app.use('/users', usersRouter);
app.use('/login', loginRouter);
//app.use('/transactions', transactionsRouter);
//app.use('/logs', logsRouter);
app.use('/accounts', accountsRouter);
app.use('/cards', cardsRouter);

/*
app.listen(port, function() {
  console.log('Serveri pyörii portissa 3000');
}); */

app.use('/transactions', authMiddleware, transactionsRouter);
app.use('/logs', authMiddleware, logsRouter);
 
module.exports = app;