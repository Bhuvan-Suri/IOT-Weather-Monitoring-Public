type Props = {
  params: Promise<{ id: string }>; // App Router params are modern async Promises
};

export default async function idPage({ params }:Props){
    const {id} = await params;
    console.log(id);

    const response = await fetch(`http://ec2-18-116-62-242.us-east-2.compute.amazonaws.com:8000/location/${id}`);
    const data = await response.json();
    console.log(data)

    function parseDeviceList(devicesArray) {
      const result = {
        devIDs: [],
        latestAQI: null,
        latestTime: null
      };

      for (let i = 0; i < devicesArray.length; i++) {
        const device = devicesArray[i];
        
        if (device.devID) {
          result.devIDs.push(device.devID);
        }

        if (device.latest_aqi && device.latest_aqi.time) {
          const currentTimeString = device.latest_aqi.time;

          if (!result.latestTime || currentTimeString > result.latestTime) {
            result.latestTime = currentTimeString;
            result.latestAQI = device.latest_aqi.AQI;
          }
        }
      }

      return result;
    }

    const deviceData = parseDeviceList(data.devices)
    const date = new Date(deviceData.latestTime);

    return(
      <>
        <p>Location is: {data.location.locName}</p>
        <p>Latest AQI is: {deviceData.latestAQI} recorded at time: {date.toLocaleString()}</p>
        <p>There are {deviceData.devIDs.length} devices at this location</p>

        <iframe 
          width="100%"
          height="600"
          style={{ border: "none" }}
          src="https://charts.mongodb.com/charts-project-0-dglmfua/embed/dashboards?id=fbba877b-5add-4355-a9bf-ed132476e682&theme=light&autoRefresh=true&maxDataAge=14400&showTitleAndDesc=false&scalingWidth=scale&scalingHeight=fixed"
        />
      </>
    );
}