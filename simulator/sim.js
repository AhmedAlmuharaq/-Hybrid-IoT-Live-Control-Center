const mqtt = require("mqtt");
const client = mqtt.connect("mqtt://mosquitto:1883");

client.on("connect", () => {
    console.log("SIM connected ✔");

    setInterval(() => {
        const data = {
            light: random(100, 900),
            co2: random(300, 900),
            noise: random(20, 90),
            water: Math.random() < 0.1 ? 1 : 0,
            door: Math.random() < 0.5 ? "open" : "close",
       
            panic: Math.random() < 0.05 ? 1 : 0,
        };

        client.publish("sim/light", String(data.light));
        client.publish("sim/co2", String(data.co2));
        client.publish("sim/noise", String(data.noise));
        client.publish("sim/water", String(data.water));
        client.publish("sim/door", data.door);
       
        client.publish("sim/panic", String(data.panic));

        console.log("Published SIM:", data);
    }, 3000);
});

function random(min, max) {
    return +(Math.random() * (max - min) + min).toFixed(2);
}
