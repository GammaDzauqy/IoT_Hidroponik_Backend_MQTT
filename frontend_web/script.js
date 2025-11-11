// frontend_web/script.js
async function getDataSensor() {
  const response = await fetch("http://localhost:3000/api/sensor");
  const data = await response.json();
  const table = document.getElementById("sensorData");
  table.innerHTML = "";
  data.forEach((item) => {
    const row = `<tr>
      <td>${item.suhu}</td>
      <td>${item.kelembapan}</td>
      <td>${item.kecerahan}</td>
      <td>${item.timestamp}</td>
    </tr>`;
    table.innerHTML += row;
  });
}
setInterval(getDataSensor, 3000);
