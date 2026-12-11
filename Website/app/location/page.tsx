"use client";
import dynamic from 'next/dynamic';
import { useState, useEffect } from 'react';

const Map = dynamic(
  () => import('@/components/Map'),
  { ssr: false }
);

export default function mapPage(){
    
    const [locations, setLocations] = useState([]);

    useEffect(() => {
        async function getLocations() {
            const response = await fetch("http://ec2-18-116-62-242.us-east-2.compute.amazonaws.com:8000/location");
            const data = await response.json();
            console.log("data:")
            console.log(data);   
            setLocations(data);
        }
        getLocations();
    }, []);

    return(
        <div className="flex justify-center pt-5">
            <Map position={[34.41360334402486,-119.8409030709474]} zoom={13} markers={locations}/>
        </div>
    )
}