# Table of Contents

- [Automated Assistant Network (AAN)](#automated-assistant-network-aan)
  - [Node Types](#node-types)
    - [CP-01 - Control Panel Version 1](#cp-01---control-panel-version-1)
      - [Hardware](#hardware)
    - [WM-01 - Laundry Weather Monitor](#wm-01---laundry-weather-monitor)
      - [Hardware](#hardware-1)
        - [Sensor Connections](#sensor-connections)
          - [BME280](#bme280)
          - [Anemometer (P/N Yuecoomg948qozmu)](#anemometer-pn-yuecoomg948qozmu)
          - [Sparkfun Rain Gauge (P/N SEN-28867)](#sparkfun-rain-gauge-pn-sen-28867)
        - [Flash Memory (Permanant Memory)](#flash-memory-permanant-memory)
      - [Properties](#properties)
      - [Processes](#processes)
        - [Node Start](#node-start)
          - [Steps](#steps)
        - [Weather Sampling](#weather-sampling)
          - [Steps](#steps-1)
        - [Rain Detected](#rain-detected)
          - [Steps](#steps-2)
          - [Additional Notes](#additional-notes)
        - [Answer Ping Request](#answer-ping-request)
          - [Steps](#steps-3)
        - [Weather Report](#weather-report)
          - [Steps](#steps-4)
        - [Handle Subscribe Request](#handle-subscribe-request)
          - [Steps](#steps-5)
        - [Handle Unsubscribe Request](#handle-unsubscribe-request)
          - [Steps](#steps-6)
        - [Handle WeatherReportRequest](#handle-weatherreportrequest)
          - [Steps](#steps-7)
        - [Handle GetSettings message](#handle-getsettings-message)
          - [Steps](#steps-8)
        - [Handle SetSettings message](#handle-setsettings-message)
          - [Steps](#steps-9)
  - [Messages](#messages)
    - [Common Messages](#common-messages)
      - [Message 0 - Ping Response](#message-0---ping-response)
      - [Message 1 - Ping Request](#message-1---ping-request)
      - [Message 2 - Subscribe](#message-2---subscribe)
      - [Message 3 - Unsubscribe](#message-3---unsubscribe)
    - [Laundry Weather Node Messages](#laundry-weather-node-messages)
        - [Trigger Patterns](#trigger-patterns)
      - [Message 4 - WeatherReportRequest](#message-4---weatherreportrequest)
      - [Message 5 - WeatherReport](#message-5---weatherreport)
      - [Message 6 - Get Settings](#message-6---get-settings)
      - [Message 7 - Get Node Settings Response](#message-7---get-node-settings-response)
      - [Message 8 - Set Settings](#message-8---set-settings)

# Automated Assistant Network (AAN)

The Automated Assistant Network is a collection of arduino/ESP32 based nodes that communicate using the painlessMesh.  There will be a number of types of nodes.  

## Node Types

### CP-01 - Control Panel Version 1

This node allows the user to monitor and control AAN nodes.  The user interacts with a touchscreen to monitor and control the other nodes.  The screens are written using LVGL.  There are general screens and screens specific to node types.   See the .bmpr and screen mockup images for details of the screens.

Node Type: CP-01

#### Hardware

ELECROW ESP32 Display 800×480, 7" HMI Advanced ESP32 IPS Touch Display

#### Properties

#### Processes

### WM-01 - Laundry Weather Monitor

Node used to monitor weather related to laundry decisions.  

Node Type: WM-01

#### Hardware

* SparkFun Thing Plus - ESP32 WROOM (U.FL)  (P/N WRL-17381)
* SparkFun Atmospheric Sensor Breakout - BME280 (Qwiic)  (P/N SEN-15440)
* Anemometer Sensor Wind Speeds Cup, Wind Speed Sensor with 8M Waterproof Cable 4cm Mounting Hole Anti Interference 3 Cups Wind Speed Detector 0‑3.8v.  (P/N Yuecoomg948qozmu)
* Sparkfun Rain Gauge (P/N SEN-28867)

##### Sensor Connections

###### BME280

This uses the qwiic cable (I2C)

###### Anemometer (P/N Yuecoomg948qozmu)

The Anemometer + wire will be connected to the node Pin A2 (GPIO34 ADC1 Pin).
The Anemometer - wire will be connected to the node GND

See **Anemometer Wiring.png** for illustration of the wiring.

###### Sparkfun Rain Gauge (P/N SEN-28867)

1 Rain Gauge wire will be attached to Pin A0 (GPIO26)
1 Rain Gauge wire will be attached to the node GND

See **Rain Gauge Schematic.txt** for illustration of the wiring.

##### Flash Memory (Permanant Memory)

The Sparkfun Thing Plus ESP32 WROOM has 16MB of Embedded SPI flash storage.  A small part of this storage is to be partitioned as a Filesystem partition to hold the WM-01-Settings.json file.  The LittleFS filesystem should be used for this purpose.   The partition should be created once and available from that point on so that changes to the WM-01-Settings.json file are not lost.  During operation updates will be made to this .json file based on events.

#### Properties

Properties are values stored in working memory some of which are also stored in WM-01-Settings.json (Permanant Memory).

| Name | Permanant | Description | Default |
| --- | --- | --- | --- |
| weatherSamplingFrequency | true | Frequency for sampling all sensors in seconds (#.##) | 5 |
| weatherReportingEnabled | true | Boolean that determines if reports should be published | true |
| weatherReportingFrequency | true | Frequency for publishing the report to subscribers(#.##) in minutes | 15 |
| temperatureAlertTrigger | true | Array of temperature lower and upper bounds used for alerting ([#.##,#.##])| [35 , null] |
| pressureAlertTrigger | true | Array of pressure lower and uppoer bounds used for alerting ([#.##,#.##])| [ null, null] |
| humidityAlertTrigger | true | Array of humidity lower and uppoer bounds used for alerting ([#.##,#.##])| [ null, 75.0] |
| rainInchesPHAlertTrigger | true | Array of rain inches per hour lower and uppoer bounds used for alerting ([#.##,#.##])| [null, 1.0] |
| subscribers | true | List of nodes that should receive reports and alerts | [] |
| temperature | false | Latest temperature in degrees | null |
| pressure | false | Latest pressure  inHg (inches mercury) | null |
| humidity | false | Latest humidity % | null |
| windSpeed | false | Latest wind speed | null |
| rainInchesPH | false | Latest rain inches per hour | null |
| rainInchesPHRollingWindow | false | Rolling window of rain measurements | [] |

#### Processes

##### Node Start

This process is run when the node is turned on.

###### Steps

1. Determine if the WM-01-Settings.json exists

   1.1.  If it does not exist:  
         1.1.1. Create it with the default values in Permananc Memory  
         1.1.2. Read the appropriate properties into working memory  
       1.2. If it does exist:  
         1.2.1. Read the appropriate properties into working memory

##### Weather Sampling

This process runs based on the weatherSamplingFrequency (seconds).

Trigger:  Starts when the environmentSamplingIntervalSeconds interval has.

###### Steps

1. Read the BME280 to get the temperature, pressure, and humidity values
2. Set the temperature property =  temperature (convert to degrees if necessary)
3. Set the pressure property = pressure (convert to InHg if necessary)
4. Set the humidity property = humidity
5. Read the anemometor
6. Set the windSpeed property = wind speed (covert anemometor voltage reading to mph)
7. Calculate and set the rainInchesPH

   7.1 count how many timestamps in the buffer (rainInchesPHRollingWindow) occurred within the last 15 minutes (900,000 ms):$$\text{Inches/Hour} = (\text{Tips in last 15 mins} \times 0.011) \times 4$$(Using a 10- or 15-minute sliding window avoids wild spikes from two drops falling close together while still reacting quickly when a storm starts or stops.)
8. Determine if any weather properties require an alert
9. If any weather property requires an alert for an enabled alert

   9.1. For each subscriber  
         9.1.1. Generate a weather report message  
         9.1.2. Send the message to the subscriber

##### Rain Detected

This process runs as an ISR falling edge interupt whenever the rain gauge circuit closes.

Additional Notes:

Trigger:  This process runs as an ISR falling edge interupt whenever the rain gauge circuit closes.

###### Steps

1. Add the timestamp to the rolling window (rainInchesPHRollingWindow)

###### Additional Notes

rainInchesPH is calculated during the sampling process.

##### Answer Ping Request

Answer a ping request from another node (normally the Control Panel)

Trigger:  A ping message (mtp:1) is received from another node, normally the Control Panel.

###### Steps

1. Read the ping message (mtp:1) to get the fni
2. Generate a ping response message (mtp:0)

   2.1 Use the fni as the tni
       2.2 Use the node's meshNodeID as the fni
3. Send the ping response messasge (mtp:0) to the fni

##### Weather Report

Publishes the weather support

Trigger: Executed whenever weatherReportingEnabled is true and weatherReportingFrequency has passed.

###### Steps

1. Determine subscriber meshNodeIDs (in the subscriber property)
2. For each subscriber meshNodeID

   2.1 Generate the weather report message (mtp:5) for that subscriber
       2.2. Send the message to that subscriber

##### Handle Subscribe Request

Adds a subsriber to the subscribers list if not already subscribed

Trigger: Executed whenever subscribe message (mtp:2) is received

###### Steps

1. Determine if the subscriber (fni) is already in subscribers list
2. If the subscriber is not in the list

   2.1 Add the subscriber to the working memory subscribers list
       2.2 Update the permanant memory subscribers with the updated list

##### Handle Unsubscribe Request

Removes a subscriber from the subscribers list if it is in the list

Trigger: Executed whenever unsubscribe message (mtp:3) is received

###### Steps

1. Determine if the subscriber (fni) is in subscribers list
2. If the subscriber is in the list

   2.1 Remove the subscriber from the working memory subscribers list  
      2.2 Update the permanant memory subscribers with the updated list

##### Handle WeatherReportRequest

Handle receipt of a WeatherReportRequest message

Trigger: Executed whenever WeatherReportRequest message (mtp:4) is received

###### Steps

1. Generate and send a Weather Report Message (mtp:5) to the fni

##### Handle GetSettings message

Handle receipt of a GetSettings message

Trigger: Executed whenever GetSettings message (mtp:6) is received

###### Steps

1. Generate a Get Node Settings Response message (mtp:7) based on the current properties
2. Send the message to the fni

##### Handle SetSettings message

Handle receipt of a SetSettings message

Trigger: Executed whenever SetSettings message (mtp:8) is received

###### Steps

1. Set working and permanant properties based on the message.

## Messages

These are the JSON messagers that will be exchanged using the painlessMESH library.

### Common Messages

---

#### Message 0 - Ping Response

This is used to repond to a ping request message.

| From Node Type     | To Node Type  | Message Type | Name         | Description                   |
| ------------------ | ------------- | ------------ | ------------ | ----------------------------- |
| Any Node/All Nodes | Requestion node (normally Control Panel) | 0  | PingResponse | Response to a ping message |

Example:

```
{
     mtp: 0,
     fni:1212121,
     tni:3343434
}
```

where:

```
  mtp = Message Type
  fni = From Node ID
  tni = To Node ID
```

---

#### Message 1 - Ping Request

Used to request a ping response from a node to determine accessibility of a node.

| From Node Type                   | To Node Type | Message Type | Name | Description                                                    |
| -------------------------------- | ------------ | ------------ | ---- | -------------------------------------------------------------- |
| A node (usually a Control Panel) | Any Node     | 1            | Ping | Request to receive simple response to determine accessibility. |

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

Request from a node to subscribe to a node.

| From Node Type                     | To Node Type | Message Type | Name      | Description                                      |
| ---------------------------------- | ------------ | ------------ | --------- | ------------------------------------------------ |
| Any node (usually a Control Panel) | Any Node     | 2            | Subscribe | Request to subscribe to a message type of a node |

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

Request from a node to unsubscribe from a node.

| From Node Type                      | To Node Type | Message Type | Name        | Description                                        |
| ----------------------------------- | ------------ | ------------ | ----------- | -------------------------------------------------- |
| Any node ( usually a Control Panel) | Any Node     | 3            | Unsubscribe | Request to unsubscribe to a message type of a node |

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

##### Trigger Patterns

Triggers are a 2 part array used for alerts.  Trigger patterns identify when an alert is triggered.  There are lower and upper bounds.   Anything below the lower bound will trigger an alert.  Anything above the upper bound will also trigger an alert.  If a null exists in either position then that trigger will not trigger an alert.

Patterns:

```
  null = No Alert
  [45,null] = Alert on <= 45
  [null,100] = Alert on >= 100
  [25,50] = Alert on <= 25 or >= 50
```

---

#### Message 4 - WeatherReportRequest

This is the request for the Laundry Weather Node to respond with a weather report.

| From Node Type | To Node Type         | Message Type | Name                 | Description                                |
| -------------- | -------------------- | ------------ | -------------------- | ------------------------------------------ |
| Any Node (usually a Control Panel)  | Laundry Weather Node | 4            | WeatherReportRequest | Message requesting the weather information |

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

Used to send the weather data to subscriber nodes.

| From Node Type     | To Node Type       | Message Type  | Name         | Description  | 
| --- | --- | --- | --- | --- |
| Laundry Weather Node | Any node  | 5   | WeatherReport | Weather information message | 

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
  rih = Rain in inches per hour
```

---

#### Message 6 - Get Settings

Used to request that the Laundry Weather Node send back its current settings.

| From Node Type     | To Node Type       | Message Type  | Name         | Description  | 
| --- | --- | --- | --- | --- |
| Any node (usually a Control Panel) | Laundry Weather Node | 6   | Settings | Get Node Settings | 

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

Used to send settings as a response to a GetSettings request

| From Node Type     | To Node Type       | Message Type  | Name         | Description  | 
| --- | --- | --- | --- | --- |
| Laundry Weather Node | Any nocde (usually a Control Panel)  | 7  | SettingsResponse | Node Settings Response | 

Example:

```
{
     mtp: 7,
     fni:1212121, 
     tni:3343434,
     wcs: 5,
     wrs: 5,
     wre: true,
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
  wre: Weather reporting enabled.  This also applies to alerts.
  tmpt = Temperature alert trigger [<lower value>,<upper value>]
  prst = Pressure alert trigger
  humt = Humidity alert trigger
  wspt = Wind speed alert trigger
  riht = Rain inches per hour alert trigger

```

---

#### Message 8 - Set Settings

Used to send settings that override the current settings

| From Node Type     | To Node Type       | Message Type  | Name         | Description  | 
| --- | --- | --- | --- | --- |
| Any node (usually a Control Panel) | Laundry Weather Node | 8  | Settings | Set Node Settings | 

Example:

```
{
    mtp: 8,
    fni:3343434,
    tni:1212121, 
    wcs: 5,
    wrs: 5,
    wre: true,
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
  wre: Weather reporting enabled.  This also applies to alerts.
  tmpt = Temperature alert trigger [<lower value>,<upper value>]
  prst = Pressure alert trigger
  humt = Humidity alert trigger
  wspt = Wind speed alert trigger
  riht = Rain inches per hour alert trigger

```