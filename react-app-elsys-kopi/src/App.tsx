{/*import { useState } from 'react'*/ }
{/*import reactLogo from './assets/react.svg'*/ }
{/*import viteLogo from '/vite.svg'*/ }
import elsysLogo from './assets/medicare-logo.png'
import './App.css'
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
    labels: data.map((_, index) => `Min ${(index * 5 + 5)}`), // Eller en annen identifikator fra dine data
    datasets: [
      {
        label: 'Temperatur (°C)',
        data: data, // Anta at hver item har en 'temperatur'-egenskap
        borderColor: '#2FB69F',
        backgroundColor: 'rgba(47, 182, 159, 0.5)',
      },
      {
        label: '2°C',
        data: new Array(data.length).fill(2), // Oppretter en array med lengde lik 'data.length' og fyller den med 2
        borderColor: '#0000FF', // Rød farge for konstant 2
        borderWidth: 1,
        //borderDash: [5, 5], // Lager en stiplet linje
        fill: false, // Sørger for at området under linjen ikke fylles
        pointRadius: 0
      },
      {
        label: '6°C',
        data: new Array(data.length).fill(6), // Oppretter en array med lengde lik 'data.length' og fyller den med 6
        borderColor: '#FF0000', // Blå farge for konstant 6
        borderWidth: 1,
        //borderDash: [5, 5], // Lager en stiplet linje
        fill: false, // Sørger for at området under linjen ikke fylles
        pointRadius: 0
      }
    ]
  };

  useEffect(() => {

    fetch('http://localhost:3001/api/data1')
      .then(response => response.json())
      .then(data => {
        setCsvData(data); // Oppdaterer tilstanden for CSV-data
      })
      .catch(error => console.error('Det oppstod en feil ved henting av CSV-data:', error));

    // Funksjon for å hente TemperaturData
    const fetchTemperaturData = () => {
      fetch('http://localhost:3001/api/data2')
        .then(response => response.json())
        .then(revData => {
          // Konverterer strengene til tall og reverserer arrayen
          const data = revData.map((str: string) => parseFloat(str)).reverse();
          setData(data);
        })
        .catch(error => console.error('Det oppstod en feil ved henting av TemperaturData:', error));
    };

    const fetchAvgTemperature = () => {
      fetch('http://localhost:3001/api/data')
        .then(response => response.json())
        .then(avgTemperature => {
          setAvgTemperature(avgTemperature);
          setTemperatureStatus(avgTemperature >= 2 && avgTemperature <= 6 ? 'Ok' : 'Ikke ok');
        })
        .catch(error => console.error('Det oppstod en feil:', error));
    };



    const runPythonScript = async () => {
      try {
        const response = await fetch('http://localhost:3001/run-python');
        const data = await response.text();
        console.log(data);
      } catch (error) {
        console.error('Det oppstod en feil:', error);
      }
    };

    fetchTemperaturData();
    fetchAvgTemperature();
    runPythonScript();
    //fetchLastTemperature();

    // Opprett et intervall for å hente data hvert 10. sekund
    const interval = setInterval(() => {
      fetchTemperaturData();
      fetchAvgTemperature();
      //fetchLastTemperature();
    }, 10000);

    // Rydd opp intervall når komponenten avmonteres
    return () => clearInterval(interval);
  }, []);




  return (
    <>
      <div className='headerHolder'>
        <div className='header'>

          <a href="/">
            <img src={elsysLogo} className="logo" alt="ELSYS gruppe 2 logo" />
          </a>

          <a className='headerLink' href="#Dashboard">Dashboard</a>

          <a className='headerLink' href="#Medikament">Medikamentsortering</a>

          <a className='headerLink' href="#Temperatur">Temperatur</a>

        </div>
      </div>

      <div className='Intro'>
        <h1>MediCare</h1>
        <h3 className='topBelowText'>
          Vi har utviklet en logistikktjeneste til helsebransjen
        </h3>

        <a href="#Dashboard"><button>Se vår dashboard</button></a>

        <p>
          Scroll lengre ned for å finne status til hver medikament
        </p>

        <p className="read-the-docs">
          Lær mer om samarbeidet mellom oss og rehabiliteringsklinikken på St. Olavs Hospital nede
        </p>
      </div>

      <div className='siteHolder'>


        <div id='Dashboard'>
          <h2>Dashboard</h2>
          <h3>Texttexttext</h3>
          <p>
            Edit <code>src/App.tsx</code> and save to test HMR
          </p>
          <p>
            Edit <code>src/App.tsx</code> and save to test HMR
          </p>
        </div>

        <div id='Medikament'>
          <h2>Medikamentsortering</h2>
          <h3>Texttexttext</h3>
          <p>
            Edit <code>src/App.tsx</code> and save to test HMR
          </p>
          <p>
            Edit <code>src/App.tsx</code> and save to test HMR
          </p>
        </div>

        <div id='Temperatur'>
          <h2>Temperatur</h2>
          <h3 className='temperaturUndertekst'>Vi har automatisert temperaturinnsamling</h3>
          {/*<p>{backendMessage}</p>*/}
          <div className='inTemperatur0'>
            <div className='inTemperatur'>
              <div className='sistTemperaturHolder'>
                <h4>Gjennomsnittlig temperatur sist time:</h4>
                <p className='sistTemperatur'>{avgTemperature?.toFixed(2)}°C</p>
              </div>
              <div className='statusTemperaturHolder'>
                <h4>Status:</h4>
                <p className='statusTemperatur'>{temperatureStatus}</p>
              </div>
            </div>
          </div>
          <div className='chart-container'>
            <p className='grafOverText'>Gjennomsnittlig temperatur sist time i 5-min intervaller</p>
            <Line data={chartData} />
          </div>

          <DownloadCSVButton data={csvData} />

        </div>

        <div className='Samarbeid'>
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
