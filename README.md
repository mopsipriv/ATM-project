# Pankkiautomaatti sovellusprojekti :bank:

Ryhmä: SPO-01  
Tekijät, Andrei Tsiptsou, Paulus Määttä, Christopher Mikhaltsevitch, Topi Kuha

## Yleiskatsaus 

Tämä projekti on pankkiautomaatti järjestelmä joka on tehty TVT25/OAMK sovellusprojektina osana opintoja ensimmäisellä vuodella.

## Sisältöluettelo :pencil: 

- [Yleiskatsaus](#yleiskatsaus)
- [Käyttöönotto](#käyttöönotto)
- [Backend](#backend)
- [Endpointit](#endpointit)
- [ER-kaavio](#er-kaavio)

![MopsiMopsi](https://github.com/user-attachments/assets/a1c3aaa7-0332-4eca-9c5f-f7bc89e488ef)

## Käyttöönotto

asenna kaikki tarvittava jne (-work in progress-)

## Backend  

API:ssa on käytössä seuraavat sovellukset, Docker, Swagger, Mysql, node.js ja express.js

Sovelluksen käynnistyttyä, käyttäjä kirjautuu sisään ja hänelle luodaan istunnon ajaksi token. Sisäänkirjautuneena käyttäjä voi nostaa ja tallettaa rahaa, sekä katsoa hänen lokeja kaikesta mitä hän on tehnyt istunnollaan. Uloskurjauduttua käyttäjän tokenin tiedot poistetaan ja uudelleenkirjauduttua käyttäjälle luodaan uusi token. Vain tilin käyttäjä voi katsoa hänen lokejaan.

```
├───backend
│app.js
│db.js
│package-lock.json
│package.json
│
│───docs
│   │openapi.js
│
│───middleware
│   │auth.js
│
│───models
│    │accounts_model.js
│    │cardModel.js
│    │logsModel.js
│    │transaction_model.js
│
├───public
│    │index.html
│
└───stylesheets
│    │style.css
│
└───routes
     │ accounts.js
     │ cards.js
     │ index.js
     │ login.js
     │ logs.js
     │ transactions.js
     │ users.js
```

## Endpointit

tietoa en tiiä mitä kaikkea pittää laittaa :( -topi

## ER-kaavio :chart_with_upwards_trend:  

![ER-kaavio](https://github.com/user-attachments/assets/2b12d48b-b686-455b-bf08-4cd2f6005b87)

