module.exports = {
  "/transactions/withdraw": {
    "post": {
      "summary": "Cash withdrawal",
      "tags": ["Transactions"],
      "security": [{ "bearerAuth": [] }],
      "requestBody": {
        "required": true,
        "content": {
          "application/json": {
            "schema": {
              "type": "object",
              "properties": {
                "id_account": { "type": "integer", "example": 1 },
                "amount": { "type": "number", "example": 50 }
              }
            }
          }
        }
      },
      "responses": {
        "200": { "description": "Money withdrawn successfully" },
        "400": { "description": "Incorrect amount (20/50 multiple) or insufficient funds" },
        "401": { "description": "Authorization error (token needed)" }
      }
    }
  },
  "/transactions": {
  "get": {
    "tags": ["Transactions"],
    "summary": "Get all transactions (Admin only)",
    "security": [{ "bearerAuth": [] }], 
    "responses": {
      "200": { "description": "List of all transactions" }
    }
  }
},

"/transactions/{id}": {
  "get": {
    "tags": ["Transactions"],
    "summary": "Get one transaction by ID",
    "security": [{ "bearerAuth": [] }],
    "parameters": [
      { "name": "id", "in": "path", "required": true, "schema": { "type": "integer" } }
    ],
    "responses": {
      "200": { "description": "Transaction details" },
      "404": { "description": "Transaction not found" }
    }
  },
  "put": {
    "summary": "Update transaction (Admin only)",
    "tags": ["Transactions"],
    "security": [{ "bearerAuth": [] }],
  },
  "delete": {
    "summary": "Delete transaction",
    "tags": ["Transactions"],
    "security": [{ "bearerAuth": [] }],
  }
},
  "/transactions/deposit": {
    "post": {
      "summary": "Cash deposit",
      "tags": ["Transactions"],
      "security": [{ "bearerAuth": [] }],
      "requestBody": {
        "required": true,
        "content": {
          "application/json": {
            "schema": {
              "type": "object",
              "properties": {
                "id_account": { "type": "integer", "example": 1 },
                "amount": { "type": "number", "example": 100 }
              }
            }
          }
        }
      },
      "responses": {
        "200": { "description": "The balance has been replenished" }
      }
    }
  },
  "/logs/{id_account}": {
    "get": {
      "summary": "Operation history",
      "tags": ["Logs"],
      "security": [{ "bearerAuth": [] }],
      "parameters": [
        { "name": "id_account", "in": "path", "required": true, "schema": { "type": "integer" } },
        { "name": "limit", "in": "query", "schema": { "type": "integer", "default": 10 } },
        { "name": "offset", "in": "query", "schema": { "type": "integer", "default": 0 } }
      ],
      "responses": {
        "200": { "description": "List of transactions" }
      }
    }
  },
  "/login": {
    "post": {
      "summary": "User login",
      "tags": ["Authentication"],
      "requestBody": {
        "required": true,
        "content": {
          "application/json": {
            "schema": {
              "type": "object",
              "required": ["card_number", "pin"],
              "properties": {
                "card_number": { "type": "string", "example": "1234567890123456" },
                "pin": { "type": "string", "example": "1234" }
              }
            }
          }
        }
      },
      "responses": {
        "200": { "description": "Login successful" },
        "401": { "description": "Invalid credentials" },
        "500": { "description": "Server error" }
      }
    }
  },
  "/cards": {
    "get": {
      "summary": "Get all cards (Admin only)",
      "tags": ["Cards"],
      "parameters": [
        {
          "name": "limit",
          "in": "query",
          "required": false,
          "schema": { "type": "integer", "example": 10 }
        },
        {
          "name": "offset",
          "in": "query",
          "required": false,
          "schema": { "type": "integer", "example": 0 }
        }
      ],
      "responses": {
        "200": {
          "description": "List of all cards",
          "content": {
            "application/json": {
              "schema": {
                "type": "array",
                "items": {
                  "type": "object",
                  "properties": {
                    "id_card": { "type": "integer", "example": 1 },
                    "card_number": { "type": "string", "example": "1234567890123456" },
                    "pin_hash": { "type": "string", "example": "$2b$12$lyaZuQ8yZzjvVM9mO0Plt.4mAlC5CnPcDY77jbn3FmclADuphod4K" },
                    "locked": { "type": "integer", "example": 0 },
                    "attempts": { "type": "integer", "example": 0 },
                    "id_user": { "type": "integer", "example": 1 }
                  }
                }
              }
            }
          }
        },
        "500": { "description": "Server error" }
      }
    },
    "post": {
      "summary": "Create new card",
      "tags": ["Cards"],
      "requestBody": {
        "required": true,
        "content": {
          "application/json": {
            "schema": {
              "type": "object",
              "required": ["card_number", "pin", "id_user"],
              "properties": {
                "card_number": { "type": "string", "example": "1234567890123456" },
                "pin": { "type": "string", "example": "1234" },
                "id_user": { "type": "integer", "example": 1 }
              }
            }
          }
        }
      },
      "responses": {
        "201": { "description": "Card created successfully" },
        "400": { "description": "Invalid input data" },
        "500": { "description": "Server error" }
      }
    }
  },
  "/cards/{id_card}": {
    "get": {
      "summary": "Get card by ID",
      "tags": ["Cards"],
      "parameters": [
        {
          "name": "id_card",
          "in": "path",
          "required": true,
          "description": "Card ID",
          "schema": { "type": "integer", "example": 6 }
        }
      ],
      "responses": {
        "200": {
          "description": "Card details",
          "content": {
            "application/json": {
              "schema": {
                "type": "object",
                "properties": {
                  "id": { "type": "integer", "example": 6 },
                  "card_number": { "type": "string", "example": "1234567890123456" },
                  "pin_hash": { "type": "string", "example": "$2b$12$lyaZuQ8yZzjvVM9mO0Plt.4mAlC5CnPcDY77jbn3FmclADuphod4K" },
                  "locked": { "type": "integer", "example": 0 },
                  "attempts": { "type": "integer", "example": 0 },
                  "id_user": { "type": "integer", "example": 1 }
                }
              }
            }
          }
        },
        "404": { "description": "Card not found" },
        "500": { "description": "Server error" }
      }
    },
    "put": {
      "summary": "Update card details",
      "tags": ["Cards"],
      "parameters": [
        {
          "name": "id_card",
          "in": "path",
          "required": true,
          "schema": { "type": "integer", "example": 6 }
        }
      ],
      "requestBody": {
        "required": true,
        "content": {
          "application/json": {
            "schema": {
              "type": "object",
              "properties": {
                "card_number": { "type": "string", "example": "1234567890123456" },
                "pin": { "type": "string", "example": "1234" },
                "locked": { "type": "integer", "example": 0 },
                "id_user": { "type": "integer", "example": 1 }
              }
            }
          }
        }
      },
      "responses": {
        "200": { "description": "Card updated successfully" },
        "400": { "description": "Invalid input data" },
        "404": { "description": "Card not found" },
        "500": { "description": "Server error" }
      }
    },
    "delete": {
      "summary": "Delete card by id_card",
      "tags": ["Cards"],
      "parameters": [
        {
          "name": "id_card",
          "in": "path",
          "required": true,
          "schema": { "type": "integer", "example": 6 }
        }
      ],
      "responses": {
        "200": { "description": "Card deleted successfully" },
        "404": { "description": "Card not found" },
        "500": { "description": "Server error" }
      }
    }
  },
  "/cards/{id_card}/unlock": {
    "put": {
      "summary": "Unlock a locked card (Admin only)",
      "tags": ["Cards"],
      "parameters": [
        {
          "name": "id_card",
          "in": "path",
          "required": true,
          "schema": { "type": "integer", "example": 6 }
        }
      ],
      "responses": {
        "200": { "description": "Card unlocked successfully" },
        "404": { "description": "Card not found" },
        "500": { "description": "Server error" }
      }
    }
  },
  '/accounts/info': {
    get: {
      tags: ['Accounts'],
      summary: 'Get all accounts',
      responses: {
        200: { description: 'Success' },
        400: { description: 'Bad request' }
      }
    }
  },
    /*
    post: {
      tags: ['Accounts'],
      summary: 'Create a new account',
      requestBody: {
        required: true,
        content: {
          'application/json': {
            schema: {
              type: 'object',
              properties: {
                account_type: { type: 'string', example: 'debit' },
                balance: { type: 'number', example: 500.00 },
                credit_limit: { type: 'number', example: 0 },
                id_user: { type: 'integer', example: 1 }
              }
            }
          }
        }*/
       '/accounts/{id_card}/info': { // Huom: Lisätty polkuparametri tähän
    post: {
      tags: ['Accounts'],
      summary: 'Create a new account and link it to a card',
      parameters: [
        {
          name: 'id_card',
          in: 'path',
          required: true,
          description: 'The ID of the card to link the account to',
          schema: { type: 'integer', example: 3 }
        }
      ],
      requestBody: {
        required: true,
        content: {
          'application/json': {
            schema: {
              type: 'object',
              properties: {
                account_type: { type: 'string', example: 'debit', enum: ['debit', 'credit'] },
                balance: { type: 'number', example: 500.00 },
                credit_limit: { type: 'number', example: 0 },
                id_user: { type: 'integer', example: 1 }
              }
            }
          }
        }
      },
      responses: {
        200: { 
          description: 'Account created and linked successfully' 
        },
        400: { 
          description: 'Bad Request - e.g. Card already has this account type',
          content: {
            'application/json': {
              schema: {
                type: 'object',
                properties: {
                  error: { type: 'string', example: 'Kortilla voi olla vain 1 debit- ja 1 credit-tili' }
                }
              }
            }
          }
        },
        500: { 
          description: 'Internal server error' 
        }
      }
    }
  },
  '/accounts/info/{id_card}': {
    get: {
      tags: ['Accounts'],
      summary: 'Get account by id_card',
      parameters: [
        {
          name: 'id_card',
          in: 'path',
          required: true,
          schema: { type: 'string' }
        }
      ],
      responses: {
        200: { description: 'Success' },
        400: { description: 'Bad request' }
      }
    }
  },
  '/accounts/info/{id_account}': {
    patch: {
      tags: ['Accounts'],
      summary: 'Update account',
      parameters: [
        {
          name: 'id_account',
          in: 'path',
          required: true,
          schema: { type: 'integer' }
        }
      ],
      requestBody: {
        required: true,
        content: {
          'application/json': {
            schema: {
              type: 'object',
              properties: {
                account_type: { type: 'string', example: 'credit' },
                balance: { type: 'number', example: 1500.50 },
                credit_limit: { type: 'number', example: 2000 }
              }
            }
          }
        }
      },
      responses: {
        200: { description: 'Updated' },
        400: { description: 'Bad request' }
      }
    }
  },
  '/accounts/info/{id_account}/delete': {
    delete: {
      tags: ['Accounts'],
      summary: 'Delete account',
      parameters: [
        {
          name: 'id_account',
          in: 'path',
          required: true,
          schema: { type: 'integer' }
        }
      ],
      responses: {
        200: { description: 'Deleted' },
        400: { description: 'Bad request' }
      }
    }
  },
  '/users': {
    get: {
      tags: ['Users'],
      summary: 'Get all users',
      description: 'Returns a list of all customers. Access: Admin only.',
      security: [{ bearerAuth: [] }],
      responses: {
        200: { description: 'A list of users' },
        403: { description: 'Forbidden - Admin role required' }
      }
    },
    post: {
      tags: ['Users'],
      summary: 'Register a new user',
      description: 'Creates a new user with a hashed password.',
      requestBody: {
        required: true,
        content: {
          'application/json': {
            schema: {
              type: 'object',
              properties: {
                fname: { type: 'string', example: 'Mops' },
                lname: { type: 'string', example: 'Mopsov' },
                address: { type: 'string', example: 'fdsfasdf 42, Oulu' },
                phone_number: { type: 'string', example: '+358123456789' },
                email: { type: 'string', example: 'mops_unique@example.com' },
                password: { type: 'string', example: 'secret123' }
              }
            }
          }
        }
      },
      responses: {
        200: { description: 'User created successfully' },
        409: { description: 'Conflict - Email already exists' },
        500: { description: 'Database error' }
      }
    }
  },
  '/users/{id}': {
    get: {
      tags: ['Users'],
      summary: 'Get user by ID',
      description: 'Returns data for a single user. Users can only see their own data.',
      security: [{ bearerAuth: [] }],
      parameters: [
        { name: 'id', in: 'path', required: true, schema: { type: 'integer' } }
      ],
      responses: {
        200: { description: 'User found' },
        404: { description: 'User not found' }
      }
    },
    put: {
      tags: ['Users'],
      summary: 'Update user',
      security: [{ bearerAuth: [] }],
      parameters: [
        { name: 'id', in: 'path', required: true, schema: { type: 'integer' } }
      ],
      requestBody: {
        required: true,
        content: {
          'application/json': {
            schema: {
              type: 'object',
              properties: {
                fname: { type: 'string' },
                lname: { type: 'string' },
                address: { type: 'string' },
                phone_number: { type: 'string' },
                email: { type: 'string' },
                password: { type: 'string' }
              }
            }
          }
        }
      },
      responses: {
        200: { description: 'User updated' }
      }
    },
    delete: {
      tags: ['Users'],
      summary: 'Delete user',
      description: 'Admin only.',
      security: [{ bearerAuth: [] }],
      parameters: [
        { name: 'id', in: 'path', required: true, schema: { type: 'integer' } }
      ],
      responses: {
        200: { description: 'User deleted' }
      }
    }
  },
};
