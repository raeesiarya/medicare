import React from 'react';

// Definerer typen for de komprimerte dataene
interface KomprimertTemperaturData {
    date: number;
    avgTemperatur: number; // Eller string, avhengig av dine data
    notTempGoodTooSmall: number;
    notTempGoodTooBig: number;
    maxTemp: number;
    minTemp: number;
}

function convertJsonToCsv(json: KomprimertTemperaturData[]): string {
    if (json.length === 0) {
        return '';
    }

    const headers = "Dato,Gjennomsnittstemperatur, Tid med for lav temperatur (min), Tid med for høy temperatur (min), Maks temperatur, Minimum temperatur";
    const rows = json.map(row =>
        `${row.date},${row.avgTemperatur},${row.notTempGoodTooSmall},${row.notTempGoodTooBig},${row.maxTemp},${row.minTemp}`
    ).join('\n');

    return `${headers}\n${rows}`;
}


const DownloadCSVButton: React.FC = () => {
    const handleDownload = async () => {
        try {
            const response = await fetch('http://localhost:3001/api/data1');
            if (!response.ok) {
                throw new Error('Nettverksrespons var ikke ok');
            }
            const data: KomprimertTemperaturData[] = await response.json();
            const csvData: string = convertJsonToCsv(data);
            const blob = new Blob([csvData], { type: 'text/csv' });
            const url = window.URL.createObjectURL(blob);
            const a = document.createElement('a');
            a.href = url;
            a.download = 'komprimertData.csv';
            document.body.appendChild(a);
            a.click();
            document.body.removeChild(a);
            window.URL.revokeObjectURL(url); // Frigjør ressursen etter nedlastingen
        } catch (error) {
            console.error('Det oppstod en feil:', error);
        }
    };

    return <button onClick={handleDownload}>Last ned komprimert data fra sist uke</button>;
};

export default DownloadCSVButton;

