// backend/server.js
import express from "express";
import mysql from "mysql2";
import cors from "cors";

const app = express();
app.use(cors());

const db = mysql.createConnection({
  host: "localhost",
  user: "root",
  password: "",
  database: "iot_hidroponik",
});

app.get("/api/sensor", (req, res) => {
  const query = `
    SELECT suhu, humidity AS kelembapan, lux AS kecerahan, timestamp 
    FROM data_sensor ORDER BY timestamp DESC`;
  db.query(query, (err, results) => {
    if (err) return res.status(500).json({ error: err.message });
    res.json(results);
  });
});

app.listen(3000, () => console.log("Server running on port 3000"));
