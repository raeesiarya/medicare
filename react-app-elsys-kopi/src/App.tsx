{/*import { useState } from 'react'*/ }
{/*import reactLogo from './assets/react.svg'*/ }
{/*import viteLogo from '/vite.svg'*/ }
import elsysLogo from './assets/testlogo-elsysprosjekt.png'
import './App.css'
import { useState, useEffect } from 'react';

function App() {
  /*const [count, setCount] = useState(0)*/

  const [greeting, setGreeting] = useState('');

  useEffect(() => {
    // Hent data fra backend
    fetch('/api')
      .then(response => response.text())
      .then(data => setGreeting(data))
      .catch(error => console.error('Feil ved henting av data:', error));
  }, []);


  return (
    <>
      <div className='headerHolder'>
        <div className='header'>

          <a className='headerLink' href="#Status">Status</a>

          <a href="/">
            <img src={elsysLogo} className="logo" alt="ELSYS gruppe 2 logo" />
          </a>

          <a className='headerLink' href="#Dashboard">Dashboard</a>
        </div>
      </div>

      <div className='Intro'>
        <h1>ELSYS gruppe 2 prosjekt</h1>
        <h3 className='topBelowText'>
          Vi har utviklet en logistikktjeneste til helsebransjen
        </h3>
        {/*<button onClick={() => setCount((count) => count + 1)}>
            count is {count}
          </button>*/}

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
          <p>{greeting}</p>
          <p>
            Edit <code>src/App.tsx</code> and save to test HMR
          </p>
          <p>
            Edit <code>src/App.tsx</code> and save to test HMR
          </p>
        </div>

        <div id='Status'>
          <h2>Status</h2>
          <h3>Texttexttext</h3>
          <p>
            Edit <code>src/App.tsx</code> and save to test HMR
          </p>
          <p>
            Edit <code>src/App.tsx</code> and save to test HMR
          </p>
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
      </div>


    </>
  )
}

export default App
