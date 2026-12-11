"use client";
import Link from "next/link";
import { MapContainer, Marker, TileLayer, Popup } from "react-leaflet"
import "leaflet/dist/leaflet.css"
import L from "leaflet";
import markerIconPng from "leaflet/dist/images/marker-icon.png"
import {Icon} from 'leaflet'

const defaultIcon = new Icon({iconUrl: markerIconPng, iconSize: [25, 41], iconAnchor: [12, 41]});

function PlaceMarker({position, id, aqi, time}){
    console.log(aqi);
    console.log(time);
    const date = new Date(time);

    return(
        <Marker position={position} icon={defaultIcon} >
            <Popup>
                {aqi != null ? (
                    <>
                        <p>Last AQI: {aqi}</p>
                        <p>Last Updated: {date.toLocaleString()}</p>
                    </>
                ) : (
                    <>
                        <p>No Data</p>
                    </>
                )}
                <Link href={`/location/${id}`} className="bg-gray-400 rounded-lg hover:bg-[#4fab81] border-[10px] border-gray-400 hover:border-[#4fab81] !text-black">
                    View details
                </Link>
            </Popup>
        </Marker>
    )
}

export default function Map({position, zoom, markers}){
    console.log("markers:");
    console.log(markers);
    return(
        <MapContainer 
            center={position} 
            zoom={zoom} scrollWheelZoom={true}
            style={{
                height: "80vh",
                width: "80vw",
            }}
        >
            {markers.map((marker) => {
                console.log("AQI:", marker.latest_aqi);
                console.log("AQI value:", marker.latest_aqi?.AQI);
                return(
                <PlaceMarker key={marker.locID} position={marker.location} id={marker.locID} aqi={marker.latest_aqi?.AQI} time={marker.latest_aqi?.time} />
                )
            })
            }
            <TileLayer
            attribution='&copy; <a href="https://www.openstreetmap.org/copyright">OpenStreetMap</a> contributors'
            url="https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png"
            />
        </MapContainer>
    )
}