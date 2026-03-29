{
  "id": null,
  "uid": "cyberpunk_iot",
  "title": "CYBERPUNK IOT DASHBOARD",
  "tags": ["iot", "cyberpunk", "smart-building", "m1"],
  "timezone": "browser",
  "schemaVersion": 36,
  "version": 1,
  "refresh": "5s",
  "style": "dark",
  "fiscalYearStartMonth": 0,
  "liveNow": false,

  "panels": [

    /////////////////////////////////////////////////
    // 🔥 TEMPERATURE PANEL (Gauge)
    /////////////////////////////////////////////////
    {
      "id": 1,
      "type": "gauge",
      "title": "Temperature °C",
      "datasource": {"type":"influxdb","uid":"influxdb"},
      "targets": [{
        "refId": "A",
        "query": "SELECT last(\"temp\") FROM \"sensors\" WHERE $timeFilter"
      }],
      "fieldConfig": {
        "defaults": {
          "unit": "celsius",
          "color": {"mode":"continuous-GrYlRd"},
          "thresholds": {
            "mode": "absolute",
            "steps": [
              {"color":"blue", "value":null},
              {"color":"purple", "value":20},
              {"color":"yellow", "value":28},
              {"color":"red", "value":32}
            ]
          }
        },
        "overrides": []
      },
      "options": {"orientation":"auto"},
      "gridPos": {"h":4,"w":4,"x":0,"y":0}
    },

    /////////////////////////////////////////////////
    // 🔥 HUMIDITY PANEL (Gauge)
    /////////////////////////////////////////////////
    {
      "id": 2,
      "type": "gauge",
      "title": "Humidity %",
      "datasource": {"type":"influxdb","uid":"influxdb"},
      "targets": [{
        "refId":"A",
        "query":"SELECT last(\"humidity\") FROM \"sensors\" WHERE $timeFilter"
      }],
      "fieldConfig": {
        "defaults": {
          "unit": "percent",
          "color": {"mode":"continuous-RdYlGn"},
          "thresholds": {
            "mode":"absolute",
            "steps":[
              {"color":"purple","value":null},
              {"color":"blue","value":20},
              {"color":"green","value":45},
              {"color":"yellow","value":60},
              {"color":"red","value":80}
            ]
          }
        }
      },
      "gridPos":{"h":4,"w":4,"x":4,"y":0}
    },

    /////////////////////////////////////////////////
    // 🔥 LIGHT SENSOR (Time Series)
    /////////////////////////////////////////////////
    {
      "id": 3,
      "type":"timeseries",
      "title":"Light Intensity (Cyber Glow)",
      "datasource":{"type":"influxdb","uid":"influxdb"},
      "targets":[{
        "refId":"A",
        "query":"SELECT mean(\"light\") FROM sensors WHERE $timeFilter GROUP BY time($__interval)"
      }],
      "fieldConfig":{
        "defaults":{
          "color": {"mode": "gradient"},
          "custom":{"lineWidth":3, "gradientMode":"hue"}
        }
      },
      "gridPos":{"h":6,"w":8,"x":0,"y":4}
    },

    /////////////////////////////////////////////////
    // 🔥 CO2 SENSOR (Trend + Danger Zones)
    /////////////////////////////////////////////////
    {
      "id": 4,
      "type":"timeseries",
      "title":"CO₂ (ppm)",
      "datasource":{"type":"influxdb","uid":"influxdb"},
      "targets":[{
        "refId":"A",
        "query":"SELECT mean(\"co2\") FROM sensors WHERE $timeFilter GROUP BY time($__interval)"
      }],
      "fieldConfig":{
        "defaults":{
          "color":{"mode":"continuous-RdYlGn"},
          "thresholds":{
            "mode":"absolute",
            "steps":[
              {"color":"green","value":null},
              {"color":"yellow","value":600},
              {"color":"red","value":900}
            ]
          }
        }
      },
      "gridPos":{"h":6,"w":8,"x":8,"y":4}
    },

    /////////////////////////////////////////////////
    // 🔥 NOISE LEVEL SENSOR
    /////////////////////////////////////////////////
    {
      "id": 5,
      "type":"timeseries",
      "title":"Noise Level (dB)",
      "datasource":{"type":"influxdb","uid":"influxdb"},
      "targets":[{
        "refId":"A",
        "query":"SELECT mean(\"noise\") FROM sensors WHERE $timeFilter GROUP BY time($__interval)"
      }],
      "fieldConfig":{
        "defaults":{
          "color":{"mode":"palette-classic"},
          "custom":{"lineWidth":2}
        }
      },
      "gridPos":{"h":6,"w":8,"x":0,"y":10}
    },

    /////////////////////////////////////////////////
    // 🔥 WATER LEAK (Binary Indicator)
    /////////////////////////////////////////////////
    {
      "id":6,
      "type":"stat",
      "title":"Water Leak Status",
      "datasource":{"type":"influxdb","uid":"influxdb"},
      "targets":[{
        "refId":"A",
        "query":"SELECT last(\"water\") FROM sensors WHERE $timeFilter"
      }],
      "fieldConfig":{
        "defaults":{
          "mappings":[
            {"type":"value","options":{"0":{"text":"No Leak","color":"green"},"1":{"text":"LEAK!","color":"red"}}}
          ],
          "thresholds":{"mode":"absolute","steps":[{"value":0,"color":"green"},{"value":1,"color":"red"}]}
        }
      },
      "gridPos":{"h":4,"w":4,"x":8,"y":0}
    },

    /////////////////////////////////////////////////
    // 🔥 DOOR STATUS
    /////////////////////////////////////////////////
    {
      "id":7,
      "type":"stat",
      "title":"Door Status",
      "datasource":{"type":"influxdb","uid":"influxdb"},
      "targets":[{
        "refId":"A",
        "query":"SELECT last(\"door\") FROM sensors WHERE $timeFilter"
      }],
      "fieldConfig":{
        "defaults":{
          "mappings":[
            {"type":"value","options":{"open":{"text":"OPEN","color":"purple"},"close":{"text":"CLOSED","color":"green"}}}
          ]
        }
      },
      "gridPos":{"h":4,"w":4,"x":12,"y":0}
    },

    /////////////////////////////////////////////////
    // 🔥 PANIC BUTTON
    /////////////////////////////////////////////////
    {
      "id": 8,
      "type": "stat",
      "title": "Panic Button",
      "datasource": { "type": "influxdb", "uid": "influxdb" },
      "targets": [{
        "refId":"A",
        "query":"SELECT last(\"panic\") FROM sensors WHERE $timeFilter"
      }],
      "fieldConfig":{
        "defaults":{
          "mappings":[
            {"type":"value","options":{"0":{"text":"Safe","color":"green"},"1":{"text":"PANIC!","color":"red"}}}
          ]
        }
      },
      "gridPos":{"h":4,"w":4,"x":16,"y":0}
    }

  ]
}
