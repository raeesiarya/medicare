require('dotenv').config();
const express = require('express');
const mysql = require('mysql2');
const cors = require("cors");

const app = express();
app.use(cors());

app.use(express.json());

const { exec } = require('child_process');

// Opprett en tilkobling til databasen
const db = mysql.createConnection({
    host: process.env.DB_HOST || '127.0.0.1',
    user: process.env.DB_USER || 'root',
    password: process.env.DB_PASSWORD || '',
    database: process.env.DB_NAME || 'test'
});

// Koble til databasen
db.connect((err) => {
    if (err) {
        throw err;
    }
    console.log('Koblet til databasen');
});

//***********************************************************************************************************
//***********************************************************************************************************
//***********************************************************************************************************

// API-tilkobling til python script som sender automatiserte varslingsmeldinger til rehabiliteringsklinikken

app.get('/run-python', (req, res) => {
    exec('python3 server/sms.py', { maxBuffer: 1024 * 1024 * 1024 }, (error, stdout, stderr) => {
        if (error) {
            console.error(`exec error: ${error}`);
            return res.status(500).send(`Server error: ${error}`);
        }
        res.send(`Python script output: ${stdout}`);
    });
});

//***********************************************************************************************************
//***********************************************************************************************************
//***********************************************************************************************************

// API som henter ut temperaturdata fra sist time 

app.get('/api/data', (req, res) => {
    let sql = 'SELECT * FROM temperatur ORDER BY id DESC LIMIT 360';
    db.query(sql, (err, result) => {
        if (err) {
            console.error('En feil oppstod ved henting av data:', err);
            res.status(500).send('Det oppstod en feil ved henting av data');
            return;
        }

        const avgTemperature = result.reduce((acc, curr) => acc + (parseFloat(curr.temperatur) || 0), 0) / result.length;

        res.json(avgTemperature);

    });
});

// API for å hente ut en array av temperaturer som brukes i grafen

app.get('/api/data2', (req, res) => {
    let sql = 'SELECT * FROM temperatur ORDER BY id DESC LIMIT 360';
    db.query(sql, (err, result) => {
        if (err) {
            console.error('En feil oppstod ved henting av data:', err);
            res.status(500).send('Det oppstod en feil ved henting av data');
            return;
        }

        let shortedTemperatureArray = [];

        for (let i = 0; i < result.length; i += 30) {
            var temperaturesSum = 0;
            for (let j = i; j < i + 30; j++) {
                temperaturesSum += parseFloat(result[j].temperatur);
            }
            const avgTemperature = (temperaturesSum / 30).toFixed(2);
            const avgTemperatureString = avgTemperature.toString();
            shortedTemperatureArray.push(avgTemperatureString)
        }
        res.json(shortedTemperatureArray);
    });
});


//***********************************************************************************************************
//***********************************************************************************************************
//***********************************************************************************************************

// API som sender data fra sist uke som skal vises i CSV-fil

app.get('/api/data1', (req, res) => {
    let sql = 'SELECT * FROM temperatur ORDER BY id DESC LIMIT 60480';
    db.query(sql, (err, result) => {
        if (err) {
            console.error('En feil oppstod ved henting av data:', err);
            return res.status(500).send('Det oppstod en feil ved henting av data');
        }

        const intervalSize = 8640;
        const compressedData = [];
        const intervalData = [];

        for (let j = 0; j < result.length; j += intervalSize) {
            intervalData.push(result.slice(j, j + intervalSize));
        }

        for (let i = 0; i < intervalData.length; i++) {
            const currentInterval = intervalData[i];
            const avgTemperature = currentInterval.reduce((acc, curr) => acc + (Number(curr.temperatur) || 0), 0) / currentInterval.length;
            const representativeDate = (currentInterval[0].dato + 1).slice(0, 15);

            const temperatures = currentInterval.map(obj => obj.temperatur);

            const maxTemp = Math.max(...temperatures);
            const minTemp = Math.min(...temperatures);


            let notTempGoodTooSmall = 0;
            let notTempGoodTooBig = 0;

            for (let k = 0; k < currentInterval.length; k++) {
                if (currentInterval[k].temperatur > 30) {
                    notTempGoodTooBig += 10 / 60;
                }
                if (currentInterval[k].temperatur < 20) {
                    notTempGoodTooSmall += 10 / 60;
                }
            }

            compressedData.push({
                date: representativeDate,
                avgTemperatur: avgTemperature.toFixed(2),
                notTempGoodTooSmall: notTempGoodTooSmall.toFixed(2),
                notTempGoodTooBig: notTempGoodTooBig.toFixed(2),
                maxTemp: maxTemp,
                minTemp: minTemp
            });
        }

        res.json(compressedData);
    });
});

//***********************************************************************************************************
//***********************************************************************************************************
//***********************************************************************************************************

// Siste temperatur API

app.get('/api/lasttemperature', (req, res) => {
    let sql = 'SELECT * FROM temperatur ORDER BY id DESC LIMIT 1';
    db.query(sql, (err, result) => {
        if (err) {
            console.error('En feil oppstod ved henting av data:', err);
            res.status(500).send('Det oppstod en feil ved henting av data');
            return;
        }
        res.send(result[0]);
    });
});


//***********************************************************************************************************
//***********************************************************************************************************
//***********************************************************************************************************

// Start serveren

const hostname = process.env.SERVER_HOST || '0.0.0.0'; // Listen on all network interfaces
const port = process.env.SERVER_PORT || 3001; // Change via SERVER_PORT in .env

app.listen(port, hostname, () => {
    console.log(`Server kjører på http://${hostname}:${port}/`);
});