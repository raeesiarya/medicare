const express = require('express');
const app = express();
const port = 5000; // Velg en port for serveren din

app.use(express.json());

// Definer en rute for å sjekke at serveren fun
