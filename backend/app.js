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
const swaggerDocsData = require('./docs/openapi');


const swaggerOptions = {
  definition: {
    openapi: '3.0.0',
    info: {
      title: 'ATM API',
      version: '1.0.0',
      description: 'API for Bank Project',
    },
    servers: [{ url: 'http://localhost:3000' }],
    components: {
      securitySchemes: {
        bearerAuth: {
          type: 'http',
          scheme: 'bearer',
          bearerFormat: 'JWT',
        }
      }
    },
    paths: swaggerDocsData 
  },
  apis: [],
};

var app = express();

app.use(logger('dev'));
app.use(express.json());
app.use(express.urlencoded({ extended: false }));
app.use(cookieParser());
app.use(express.static(path.join(__dirname, 'public')));

app.use('/', indexRouter);
app.use('/login', loginRouter);
//app.use('/transactions', transactionsRouter);
//app.use('/logs', logsRouter);
app.use('/accounts', accountsRouter);
app.use('/cards', cardsRouter);
app.use('/users',usersRouter);

/*
app.listen(port, function() {
  console.log('Serveri pyörii portissa 3000');
}); */

app.use('/transactions', authMiddleware, transactionsRouter);
app.use('/logs', authMiddleware, logsRouter);
//????? app.use('/users', authMiddleware, usersRouter);

const swaggerUI = require('swagger-ui-express');
const swaggerJsDoc = require('swagger-jsdoc');

const swaggerDocs = swaggerJsDoc(swaggerOptions);
app.use('/api-docs', swaggerUI.serve, swaggerUI.setup(swaggerDocs));
 
module.exports = app;