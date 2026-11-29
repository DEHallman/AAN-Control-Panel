# Table of Contents

- [Automated Assistant Network (AAN)](#automated-assistant-network-aan)
  - [Node Typers](#node-typers)
    - [CP-01 - Control Panel Version 1](#cp-01---control-panel-version-1)
      - [Hardware](#hardware)
    - [WM-01 - Laundry Weather Monitor](#wm-01---laundry-weather-monitor)
      - [Hardware](#hardware-1)
  - [Messages](#messages)
    - [Common Messages](#common-messages)
      - [Message 0 - Status](#message-0---status)
      - [Message 1 - Ping](#message-1---ping)
      - [Message 2 - Subscribe](#message-2---subscribe)
      - [Message 3 - Unsubscribe](#message-3---unsubscribe)
    - [Laundry Weather Node Messages](#laundry-weather-node-messages)
      - [Message 4 - WeatherReportRequest](#message-4---weatherreportrequest)
      - [Message 5 - WeatherReport](#message-5---weatherreport)
      - [Message 6 - Get Settings](#message-6---get-settings)
      - [Message 7 - Get Node Settings Response](#message-7---get-node-settings-response)
      - [Message 8 - Set Settings](#message-8---set-settings)

# Automated Assistant Network (AAN)

The Automated Assistant Network is a collection of arduino/ESP32 based nodes that communicate using the painlessMesh.  There will be a number of types of nodes.  

## Node Typers

### CP-01 - Control Panel Version 1

This node allows the user to monitor and control AAN nodes.  The user interacts with a touchscreen to monitor and control the other nodes.  The screens are written using LVGL.  There are general screens and screens specific to node types.   See the .bmpr and screen mockup images for details of the screens.

Node Type: CP-01

#### Hardware

ELECROW ESP32 Display 800×480, 7" HMI Advanced ESP32 IPS Touch Display

### WM-01 - Laundry Weather Monitor

Node used to monitor weather related to laundry decisions.  

Node Type: WM-01

#### Hardware

* SparkFun Thing Plus - ESP32 WROOM (U.FL)  (P/N WRL-17381)
* SparkFun Atmospheric Sensor Breakout - BME280 (Qwiic)  (P/N SEN-15440)
* Anemometer Sensor Wind Speeds Cup, Wind Speed Sensor with 8M Waterproof Cable 4cm Mounting Hole Anti Interference 3 Cups Wind Speed Detector 0‑3.8v.  (P/N Yuecoomg948qozmu)
* Sparkfun Rain Gauge (P/N SEN-28867)

#### Properties
| Name | Permanant | Description |
| --- | --- | --- |
| weatherSamplingFrequency | true | Frequency for sampling all sensors in seconds (#.##) |
| weatherReportingEnabled | true | Boolean that determines if reports should be published |
| weatherReportingFrequency | true | Frequency for publishing the report to subscribers(#.##) |
| temperatureAlertTrigger | true | Array of temperature lower and upper bounds used for alerting ([#.##,#.##])|
| pressureAlertTrigger | true | Array of pressure lower and uppoer bounds used for alerting ([#.##,#.##])|
| humidityAlertTrigger | true | Array of humidity lower and uppoer bounds used for alerting ([#.##,#.##])|
| rainInchesPHAlertTrigger | true | Array of rain inches per hour lower and uppoer bounds used for alerting ([#.##,#.##])|
| temperature | false | Latest temperature in degrees |
| pressure | false | Latest pressure  inHg (inches mercury) |
| humidity | false | Latest humidity % |
| windSpeed | false | Latest wind speed |
| rainInchesPH | false | Latest rain inches per hour |




#### Processes

##### Weather Sampling
This process runs based on the weatherSamplingFrequency (seconds).

Trigger:  Starts when weatherSamplingFrequency (seconds) has passed.

1. Read the BME280 to get the temperature, pressure, and humidity values
2. Set the temperature property =  temperature (convert to degrees if necessary)
3. Set the pressure property = pressure (convert to InHg if necessary)
4. Set the humidity property = humidity
5. Read the anemometor
6. Set the windSpeed property = wind speed (covert anemometor voltage reading to mph)
7. Read the rain guage
8. Calculate inches per hour based on current values of rainInchesPH, the on/off state of the rain gauge, and the weatherSamplingFrequency
9. Set the rainInchesPH to the calculated value


## Messages

These are the JSON messagers that will be exchanged using the painlessMESH library.

### Common Messages

---

#### Message 0 - Status

This is used to return the response fron a node responding to a request message.

| From Node Type     | To Node Type  | Message Type | Name         | Description                   |
| ------------------ | ------------- | ------------ | ------------ | ----------------------------- |
| Any Node/All Nodes | Control Panel | 0            | PingResponse | Generic response to a request |

Example:

```
{
     mtp: 0,
     fni:1212121,
     tni:3343434,
     st:0
}
```

where:

```
  mtp = Message Type
  fni = From Node ID
  tni = To Node ID
  st = Status, 1 for success, any other number is a warning or error
```

---

#### Message 1 - Ping

Used to get a response from a node to determine access/health/result of a request.

| From Node Type | To Node Type | Message Type | Name | Description                                                  |
| -------------- | ------------ | ------------ | ---- | ------------------------------------------------------------ |
| Control Panel  | Any Node     | 1            | Ping | Request to receive simple response to determine reachability |

Example:

```
{ 
    mtp: 1, 
    fni:3343434, 
    tni:1212121   
}

```

where:

```
  mtp = Message Type
  fni = From Node ID
  tni = To Node ID

```

---

#### Message 2 - Subscribe

| From Node Type     | To Node Type       | Message Type  | Name         | Description  | 
| --- | --- | --- | --- | --- |
| Control Panel | Any Node      | 2   | Subscribe | Request to subscribe to a message type of a node | 

Example:

```
{
    mtp: 2,
    fni:3343434,
    tni:1212121

}
```

where:

```
  mtp = Message Type
  fni = From Node ID
  tni = To Node ID
  
```

---

#### Message 3 - Unsubscribe

| From Node Type     | To Node Type       | Message Type  | Name         | Description  | 
| --- | --- | --- | --- | --- |
| Control Panel | Any Node      | 3   | Unsubscribe | Request to unsubscribe to a message type of a node | 

Example:

```
{
    mtp: 3,
    fni:3343434,
    tni:1212121

}
```

where:

```
  mtp = Message Type
  fni = From Node ID
  tni = To Node ID
  
```

### Laundry Weather Node Messages

** Trigger Patterns**

Triggers are a 2 part array used for alerts.  

Patterns:

```
  null = No Alert
  [45,null] = Alert on <= 45
  [null,100] = Alert on >= 100
  [25,50] = Alert on <= 25 or >= 50
```

---

#### Message 4 - WeatherReportRequest

| From Node Type | To Node Type         | Message Type | Name                 | Description                                |
| -------------- | -------------------- | ------------ | -------------------- | ------------------------------------------ |
| Control Panel  | Laundry Weather Node | 4            | WeatherReportRequest | Message requesting the weather information |

Example:

```
{
    mtp: 4,
    fni:3343434,
    tni:1212121 
}
```

where:

```
  mtp = Message Type
  fni = From Node ID
  tni = To Node ID

```

---

#### Message 5 - WeatherReport

| From Node Type     | To Node Type       | Message Type  | Name         | Description  | 
| --- | --- | --- | --- | --- |
| Laundry Weather Node | Control Panel  | 5   | WeatherReport | Weather information message | 

Example:

```
{
     mtp: 5,
     fni:1212121,
     tni:3343434,
     tmp:33.0,
     prs:23.0,
     hum:10,
     wsp:3.0,
     rih:4.0


}
```

where:

```
  mtp = Message Type
  fni = From Node ID
  tni = To Node ID
  tmp = Temperature in Farenheit
  prs = Barometric Pressure, inches mercury (inHg)
  hum = Humidity,  % Relative humidty
  wsp = Wind speed, MPH
  rih = Rain inches per hour
```

---

#### Message 6 - Get Settings

| From Node Type     | To Node Type       | Message Type  | Name         | Description  | 
| --- | --- | --- | --- | --- |
| Control Panel | Laundry Weather Node | 6   | Settings | Get Node Settings | 

Example:

```
{
    mtp: 6,
    fni:3343434, 
    tni:1212121
 
}
```

where:

```
  mtp = Message Type
  fni = From Node ID
  tni = To Node ID


```

---

#### Message 7 - Get Node Settings Response

| From Node Type     | To Node Type       | Message Type  | Name         | Description  | 
| --- | --- | --- | --- | --- |
| Laundry Weather Node | Control Panel  | 7  | SettingsResponse | Node Settings Response | 

Example:

```
{
     mtp: 7,
     fni:1212121, 
     tni:3343434,
     wcs: 5,
     wrs: 5,
     wre: 0,
     tmpt: [null,25.0],
     prst: null,
     humt: null,
     wspt: [4.0,null],
     riht: [1.0,null]



}
```

where:

```
  mtp = Message Type
  fni = From Node ID
  tni = To Node ID
  wcs: Weather sampling schedule in seconds.  Determines how often to check weather sensors
  wrs: Weather report cchedule in minutes.  Determines how often to send the standard weather report
  wre: Weather reporting enabled (0 = off, 1 = on).  This also applies to alerts.
  tmpt = Temperature alert trigger [<lower value>,<upper value>]
  prst = Pressure alert trigger
  humt = Humidity alert trigger
  wspt = Wind speed alert trigger
  riht = Rain inches per hour alert trigger

```

---

#### Message 8 - Set Settings

| From Node Type     | To Node Type       | Message Type  | Name         | Description  | 
| --- | --- | --- | --- | --- |
| Laundry Weather Node | Control Panel  | 8  | Settings | Set Node Settings | 

Example:

```
{
    mtp: 8,
    fni:3343434,
    tni:1212121, 
    wcs: 5,
    wrs: 5,
    wre: 0,
    tmpt: [null,25.0],
    prst: null,
    humt: null,
    wspt: [4.0,null],
    riht: [1.0,null]
}
```

where:

```
  mtp = Message Type
  fni = From Node ID
  tni = To Node ID
  wcs: Weather sampling schedule in seconds.  Determines how often to check weather sensors
  wrs: Weather report cchedule in minutes.  Determines how often to send the standard weather report
  wre: Weather reporting enabled (0 = off, 1 = on).  This also applies to alerts.
  tmpt = Temperature alert trigger [<lower value>,<upper value>]
  prst = Pressure alert trigger
  humt = Humidity alert trigger
  wspt = Wind speed alert trigger
  riht = Rain inches per hour alert trigger

```