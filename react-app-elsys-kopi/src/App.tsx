{/*import { useState } from 'react'*/ }
{/*import reactLogo from './assets/react.svg'*/ }
{/*import viteLogo from '/vite.svg'*/ }
import elsysLogo from './assets/medicare-logo.png'
import './App.css'
import './index.css'
import { useState, useEffect } from 'react';
import { Line } from 'react-chartjs-2';
import { Chart as ChartJS, CategoryScale, LinearScale, PointElement, LineElement, Title, Tooltip, Legend } from 'chart.js';
import DownloadCSVButton from './DownloadCSV';

ChartJS.register(
  CategoryScale,
  LinearScale,
  PointElement,
  LineElement,
  Title,
  Tooltip,
  Legend
);


interface TemperaturData {
  id: number;
  temperatur: number;
}


function App() {
  const [data, setData] = useState<TemperaturData[]>([]);
  const [csvData, setCsvData] = useState([]);
  const [temperatureStatus, setTemperatureStatus] = useState<string>('');
  const [avgTemperature, setAvgTemperature] = useState<number | null>(null);


  const chartData = {
    labels: data.map((_, index) => `Min ${(index * 5 + 5)}`),
    datasets: [
      {
        label: 'Temperatur (°C)',
        data: data,
        borderColor: '#2FB69F',
        backgroundColor: 'rgba(47, 182, 159, 0.5)',
      },
      {
        label: '20°C',
        data: new Array(data.length).fill(20),
        borderColor: '#0000FF',
        borderWidth: 1,
        fill: false,
        pointRadius: 0
      },
      {
        label: '30°C',
        data: new Array(data.length).fill(30),
        borderColor: '#FF0000',
        borderWidth: 1,
        fill: false,
        pointRadius: 0
      }
    ]
  };

  useEffect(() => {

    // Tilkobling for å hente data1 (CSV data)
    fetch('http://172.20.10.2:3001/api/data1')
      .then(response => response.json())
      .then(data => {
        setCsvData(data);
      })
      .catch(error => console.error('Det oppstod en feil ved henting av CSV-data:', error));

    // Funksjon for å hente TemperaturData som brukes i grafen
    const fetchTemperaturData = () => {
      fetch('http://172.20.10.2:3001/api/data2')
        .then(response => response.json())
        .then(revData => {
          const data = revData.map((str: string) => parseFloat(str)).reverse();
          setData(data);
        })
        .catch(error => console.error('Det oppstod en feil ved henting av TemperaturData:', error));
    };

    // Funksjon for å hente data (gjennomsnittlig temperatur fra sist time)
    const fetchAvgTemperature = () => {
      fetch('http://172.20.10.2:3001/api/data')
        .then(response => response.json())
        .then((data: number) => {
          setAvgTemperature(data);
          updateTemperatureStatus(data);
        })
        .catch(error => console.error('Det oppstod en feil:', error));
    };

    // Funksjon som kaller run-python (API til å sende varslingsmelding ved ikke-ønsket temperatur)
    const runPythonScript = async () => {
      try {
        const response = await fetch('http://172.20.10.2:3001/run-python');
        const data = await response.text();
        console.log(data);
      } catch (error) {
        console.error('Det oppstod en feil:', error);
      }
    };

    // Kjøring av funksjonene ved nettsideopplastning
    fetchTemperaturData();
    fetchAvgTemperature();
    //runPythonScript();

    // Kjøring av funksjonene hvert 10. sekund etter nettsideopplastning
    const interval = setInterval(() => {
      fetchTemperaturData();
      fetchAvgTemperature();
    }, 10000);

    return () => clearInterval(interval);
  }, []);


  // Funksjon som setter temperaturstatusen med hensyn på temperaturen
  const updateTemperatureStatus = (temperature: number) => {
    if (temperature > 30) {
      setTemperatureStatus('For høy');
    } else if (temperature < 20) {
      setTemperatureStatus('For lav');
    } else {
      setTemperatureStatus('Ok');
    }
  };

  // Funksjon som hjelper å setter klasser til gjennomsnittstemperaturen for å deretter fargelegge det henholdsvis
  const getTemperatureClass = () => {
    if (avgTemperature! > 30) {
      return 'statusTemperatur high';
    } else if (avgTemperature! < 20) {
      return 'statusTemperatur low';
    } else {
      return 'statusTemperatur';
    }
  };

  // Funksjon som hjelper å setter klasser til statusen til gjennomsnittstemperaturen for å deretter fargelegge det henholdsvis
  const getTemperatureClass1 = () => {
    if (avgTemperature! > 30) {
      return 'statusTemperatur1 high';
    } else if (avgTemperature! < 20) {
      return 'statusTemperatur1 low';
    } else {
      return 'statusTemperatur1';
    }
  };

  return (
    <>
      <div className='headerHolder'>
        <div className='header'>


          <a className='headerLink' href="#Temperatur">Temperatur</a>

          <a href="/">
            <img src={elsysLogo} className="logo" alt="ELSYS gruppe 2 logo" />
          </a>

          <a className='headerLink' href="#Samarbeid">Samarbeid</a>

        </div>
      </div>

      <div className='Intro'>
        <h1>MediCare</h1>
        <h3 className='topBelowText'>
          Vi har utviklet en logistikktjeneste til helsebransjen
        </h3>

        <a href="#Temperatur"><button>Se vår temperaturdata</button></a>

        <p>
          Scroll lengre ned for å finne status til hver medikament
        </p>

        <p className="read-the-docs">
          Lær mer om samarbeidet mellom oss og rehabiliteringsklinikken på St. Olavs Hospital nede
        </p>
      </div>

      <div className='siteHolder'>

        <div id='Temperatur'>
          <h2>Temperatur</h2>
          <h3 className='temperaturUndertekst'>Vi har automatisert temperaturinnsamling</h3>
          <div className='inTemperatur0'>

            <div className='inTemperatur'>
              {/*Under vil gjennomsnittlig temperatur sist time og temperaturstatusen til sist time stå*/}
              <div className='sistTemperaturHolder'>
                <h4>Gjennomsnittlig temperatur sist time:</h4>
                <p className={getTemperatureClass1()}>{avgTemperature?.toFixed(2)}°C</p>
              </div>
              <div className='statusTemperaturHolder'>
                <h4>Status:</h4>
                <p className={getTemperatureClass()}>{temperatureStatus}</p>
              </div>
            </div>
          </div>

          {/*Under er selve plottingen av den automatisk oppdaterende grafen*/}
          <div className='chart-container'>
            <p className='grafOverText'>Gjennomsnittlig temperatur sist time i 5-min intervaller</p>
            <Line data={chartData} />
          </div>

          {/*Knappen som automatisk endrende CSV data lastes ned fra*/}
          <DownloadCSVButton data={csvData} />
        </div>

        <div id='Samarbeid'>
          <h2>Samarbeid</h2>
          <h3>Texttexttext</h3>
          <p>
            Edit <code>src/App.tsx</code> and save to test HMR
          </p>
          <p>
            Edit <code>src/App.tsx</code> and save to test HMR
          </p>
        </div>
      </div >


    </>
  )
}

export default App
