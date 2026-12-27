# Table of Contents

- [Automated Assistant Network (AAN)](#automated-assistant-network-aan)
  - [Conventions](#conventions)
  - [Messages](#messages)
    - [Message index](#message-index)
    - [Envelope fields](#envelope-fields)
    - [Common Messages](#common-messages)
      - [Ping Response (0)](#ping-response-0)
      - [Ping Request (1)](#ping-request-1)
      - [Subscribe (2)](#subscribe-2)
      - [Unsubscribe (3)](#unsubscribe-3)
    - [WM-01 Messages](#wm-01-messages)
      - [Alert triples](#alert-triples)
      - [Weather Report Request (4)](#weather-report-request-4)
      - [Weather Report (5)](#weather-report-5)
      - [Get Settings (6)](#get-settings-6)
      - [Get Settings Response (7)](#get-settings-response-7)
      - [Set Settings (8)](#set-settings-8)
  - [Node Types](#node-types)
    - [CP-01 - Control Panel Version 1](#cp-01---control-panel-version-1)
      - [Hardware](#hardware)
      - [Stored data](#stored-data)
      - [Startup](#startup)
      - [Associating messages with a node](#associating-messages-with-a-node)
      - [Screens](#screens)
        - [CP-01 Main Dashboard](#cp-01-main-dashboard)
        - [CP-01 Log](#cp-01-log)
        - [CP-01 General Settings](#cp-01-general-settings)
        - [WM-01 Node Screen](#wm-01-node-screen)
          - [Dashboard Tab](#dashboard-tab)
          - [Last Weather Report Tab](#last-weather-report-tab)
          - [Rules Tab](#rules-tab)
          - [General Settings Tab](#general-settings-tab)
          - [Node Settings Tab](#node-settings-tab)
      - [Processes for received messages](#processes-for-received-messages)
        - [Weather Report (5) received](#weather-report-5-received)
        - [Ping Response (0) received](#ping-response-0-received)
        - [Get Settings Response (7) received](#get-settings-response-7-received)
    - [WM-01 - Laundry Weather Monitor](#wm-01---laundry-weather-monitor)
      - [Hardware](#hardware-1)
      - [Properties](#properties)
      - [Processes](#processes)
        - [Node start](#node-start)
        - [Weather sampling](#weather-sampling)
        - [Rain detected](#rain-detected)
        - [Answer Ping Request (1)](#answer-ping-request-1)
        - [Periodic weather report](#periodic-weather-report)
        - [Handle Subscribe (2)](#handle-subscribe-2)
        - [Handle Unsubscribe (3)](#handle-unsubscribe-3)
        - [Handle Weather Report Request (4)](#handle-weather-report-request-4)
        - [Handle Get Settings (6)](#handle-get-settings-6)
        - [Handle Set Settings (8)](#handle-set-settings-8)

# Automated Assistant Network (AAN)

The Automated Assistant Network (AAN) is a collection of Arduino/ESP32 nodes that communicate using painlessMesh. There are multiple node types. CP-01 monitors many nodes at the same time. More than one of those nodes can be type WM-01. Later node types follow the same rule: every stored value and every node screen belongs to one node, identified by its `meshNodeID`.

This document specifies CP-01 and WM-01. The screen layout is in `CP-01/CP-01 Screens.bmpr` and the exported PNG mockups in `CP-01/`, including `CP-01/CP-01 Main Dashboard.png` and `CP-01/CP-01 Log.png`. Mockup sample ids, names, node counts, and the strings `WM-1` and `Assistany` are examples. The specified type token is `WM-01`. The product name is Automated Assistant Network.

## Conventions

- Refer to a message by its common name and type, in that form: `Ping Request (1)`. Use the same words every time.
- `mtp`, `fni`, and `tni` are the envelope fields on every message. Settings and weather fields use the names in the tables below.
- Units: temperature is Fahrenheit, pressure is inHg, humidity is percent, wind speed is mph, rain is inches per hour.
- Permanent storage survives power-off. Working memory and edits that are still temporary do not.
- A screen that lists every node updates one row. A screen opened for one node shows that node only.
- CP-01 Rules and the WM-01 node alert settings are separate copies. Saving one leaves the other as it is.

## Messages

These JSON messages are exchanged with the painlessMesh library. Examples are valid JSON.

### Message index

| Type | Name |
| --- | --- |
| 0 | Ping Response (0) |
| 1 | Ping Request (1) |
| 2 | Subscribe (2) |
| 3 | Unsubscribe (3) |
| 4 | Weather Report Request (4) |
| 5 | Weather Report (5) |
| 6 | Get Settings (6) |
| 7 | Get Settings Response (7) |
| 8 | Set Settings (8) |

### Envelope fields

| Field | Meaning |
| --- | --- |
| mtp | Message type number |
| fni | From node id. The sender's `meshNodeID` |
| tni | To node id. The `meshNodeID` the message is sent to |

### Common Messages

#### Ping Response (0)

Reply to Ping Request (1).

| From | To | Type | Name | Description |
| --- | --- | --- | --- | --- |
| Any node | The requesting node, usually CP-01 | 0 | Ping Response (0) | Tells the requester this node is reachable |

```json
{
  "mtp": 0,
  "fni": 1212121,
  "tni": 3343434
}
```

#### Ping Request (1)

Asks a node to reply with Ping Response (0).

| From | To | Type | Name | Description |
| --- | --- | --- | --- | --- |
| Any node, usually CP-01 | The node being checked | 1 | Ping Request (1) | Reachability check |

```json
{
  "mtp": 1,
  "fni": 3343434,
  "tni": 1212121
}
```

#### Subscribe (2)

Asks the target node to add `fni` to its `subscribers` list. On WM-01, subscribers receive Weather Report (5). The message has no per-report type field. There is no reply message. CP-01 records the subscription locally when it sends this message.

| From | To | Type | Name | Description |
| --- | --- | --- | --- | --- |
| Any node, usually CP-01 | The node to subscribe to | 2 | Subscribe (2) | Add the sender to the target's subscriber list |

```json
{
  "mtp": 2,
  "fni": 3343434,
  "tni": 1212121
}
```

#### Unsubscribe (3)

Asks the target node to remove `fni` from its `subscribers` list. There is no reply message. CP-01 records the unsubscribe locally when it sends this message.

| From | To | Type | Name | Description |
| --- | --- | --- | --- | --- |
| Any node, usually CP-01 | The node to unsubscribe from | 3 | Unsubscribe (3) | Remove the sender from the target's subscriber list |

```json
{
  "mtp": 3,
  "fni": 3343434,
  "tni": 1212121
}
```

### WM-01 Messages

#### Alert triples

`temperatureAlert`, `pressureAlert`, `humidityAlert`, `windSpeedAlert`, and `rainAlert` are each a three-element array: `[below, above, enabled]`.

- `below` and `above` are numbers, or `null` when that side is inactive.
- `enabled` is `true` or `false`.
- An enabled alert trips when the value is less than or equal to `below`, or greater than or equal to `above`.
- A `null` bound does not trip. `enabled: false` does not trip.

```
[35.0, null, true]   trips when the value is <= 35.0
[null, 100.0, true]  trips when the value is >= 100.0
[25.0, 50.0, true]   trips when the value is <= 25.0 or >= 50.0
[25.0, 50.0, false]  does not trip
```

CP-01 Rules and WM-01 node settings both use this shape. They are stored in different places and can hold different values.

#### Weather Report Request (4)

Asks WM-01 to reply with Weather Report (5). WM-01 answers this request even when `environmentReportEnabled` is false.

| From | To | Type | Name | Description |
| --- | --- | --- | --- | --- |
| Any node, usually CP-01 | WM-01 | 4 | Weather Report Request (4) | Request the current weather measurements |

```json
{
  "mtp": 4,
  "fni": 3343434,
  "tni": 1212121
}
```

#### Weather Report (5)

Sends the current measurements. It does not include which alert tripped. CP-01 decides dashboard alert rows by comparing these measurements with that node's Rules.

| From | To | Type | Name | Description |
| --- | --- | --- | --- | --- |
| WM-01 | A subscriber, or the node that sent Weather Report Request (4) | 5 | Weather Report (5) | Current weather measurements |

```json
{
  "mtp": 5,
  "fni": 1212121,
  "tni": 3343434,
  "temperature": 33.0,
  "pressure": 23.0,
  "humidity": 10,
  "windSpeed": 3.0,
  "rainInchesPH": 4.0
}
```

| Field | Meaning |
| --- | --- |
| temperature | Fahrenheit |
| pressure | inHg |
| humidity | Percent relative humidity |
| windSpeed | mph |
| rainInchesPH | Inches per hour |

#### Get Settings (6)

Asks WM-01 to reply with Get Settings Response (7).

| From | To | Type | Name | Description |
| --- | --- | --- | --- | --- |
| Any node, usually CP-01 | WM-01 | 6 | Get Settings (6) | Request the node's current settings |

```json
{
  "mtp": 6,
  "fni": 3343434,
  "tni": 1212121
}
```

#### Get Settings Response (7)

The WM-01 schedule and alert settings. `subscribers` and the live sensor readings are omitted.

| From | To | Type | Name | Description |
| --- | --- | --- | --- | --- |
| WM-01 | The node that sent Get Settings (6) | 7 | Get Settings Response (7) | Current node settings |

```json
{
  "mtp": 7,
  "fni": 1212121,
  "tni": 3343434,
  "environmentSamplingIntervalSeconds": 15,
  "environmentReportIntervalMinutes": 5,
  "environmentReportEnabled": true,
  "temperatureAlert": [35.0, null, true],
  "pressureAlert": [35.0, 70.0, true],
  "humidityAlert": [null, 80.0, false],
  "windSpeedAlert": [null, 10.0, true],
  "rainAlert": [null, 1.0, true]
}
```

| Field | Meaning |
| --- | --- |
| environmentSamplingIntervalSeconds | Seconds between sensor samples |
| environmentReportIntervalMinutes | Minutes between periodic Weather Report (5) messages |
| environmentReportEnabled | When true, WM-01 publishes the periodic Weather Report (5) and a Weather Report (5) when one of its own alerts newly trips. Weather Report Request (4) is answered either way |
| temperatureAlert | Fahrenheit `[below, above, enabled]` |
| pressureAlert | inHg `[below, above, enabled]` |
| humidityAlert | Percent `[below, above, enabled]` |
| windSpeedAlert | mph `[below, above, enabled]` |
| rainAlert | Inches per hour `[below, above, enabled]` |

#### Set Settings (8)

Replaces the WM-01 schedule and alert settings. `subscribers` and the live sensor readings stay as they are.

| From | To | Type | Name | Description |
| --- | --- | --- | --- | --- |
| Any node, usually CP-01 | WM-01 | 8 | Set Settings (8) | Replace the node's schedule and alert settings |

```json
{
  "mtp": 8,
  "fni": 3343434,
  "tni": 1212121,
  "environmentSamplingIntervalSeconds": 15,
  "environmentReportIntervalMinutes": 5,
  "environmentReportEnabled": true,
  "temperatureAlert": [35.0, null, true],
  "pressureAlert": [35.0, 70.0, true],
  "humidityAlert": [null, 80.0, false],
  "windSpeedAlert": [null, 10.0, true],
  "rainAlert": [null, 1.0, true]
}
```

The fields are the same as Get Settings Response (7).

## Node Types

### CP-01 - Control Panel Version 1

CP-01 lets a person monitor and control AAN nodes from a touchscreen. The screens use LVGL. General screens apply to the panel. The WM-01 Node Screen applies to one WM-01 node. See `CP-01/CP-01 Screens.bmpr` and the PNG mockups for layout. Balsamiq controls are a guide; use the LVGL control that matches the behavior described here. Static labels and icons are shown in the mockups and are not repeated except where a process depends on them.

Node type: CP-01

#### Hardware

ELECROW ESP32 Display 800×480, 7 inch HMI Advanced ESP32 IPS Touch Display. This is the more advanced model than the display used in the AAN-Control-Panel project.

##### Real Time Clock (RTC)

This display has a real time clock. CP-01 uses it for the current date and time. The General Settings screen can set it. The clock survives power-off.

##### Permanent storage

This display has a 32GB flash card. That card is the CP-01 flash drive. Permanent data is stored on it as JSON files, so the data is still there after CP-01 is turned off and on:

| File | Contents |
| --- | --- |
| `panel.json` | `alertAudio` |
| `nodes.json` | One record per monitored node. Alert rows are not stored in this file |
| `log.json` | The rolling message log |
| `alerts/<meshNodeID>.json` | That node's alert rows. The file name is the node's saved `meshNodeID` |
| `pressure/<meshNodeID>.json` | That node's recent pressure samples. The file name is the node's saved `meshNodeID` |

Write a file by saving a temporary file and then replacing the old file. A power cut during the write leaves the previous good copy.

#### Stored data

`alertAudio` is stored in `panel.json`. The message log is stored in `log.json`. Node records are stored in `nodes.json`. Alert rows are stored in `alerts/<meshNodeID>.json`. CP-01 can store many nodes, including many nodes whose `type` is `WM-01`.

| Name | Scope | Permanent | Description | Default |
| --- | --- | --- | --- | --- |
| alertAudio | Panel | true | Sound the buzzer when a new alert row is added | true |
| log | Panel | true | Rolling window of messages CP-01 sent and received. At most 10 entries, oldest first | [] |
| meshNodeID | Node | true | Id of the monitored node. This is the value matched to `fni` | Required when the row is saved |
| name | Node | true | Display name | New Node |
| description | Node | true | Display description | New Node |
| type | Node | true | Node type. The specified value is `WM-01` | Empty until selected |
| subscribed | Node | true | True after CP-01 has sent Subscribe (2) and has not since sent Unsubscribe (3) | false |
| lastSubscriptionAction | Node | true | `Subscribed` or `Unsubscribed` | Empty |
| lastSubscriptionAt | Node | true | Local time of that send | Empty |
| lastMessageAt | Node | true | Local time of the last Ping Response (0), Weather Report (5), or Get Settings Response (7) from this node | Empty |
| rules | Node | true | CP-01 alert triples and the Pressure Drop rule for this node. Used only to build this node's alert rows and health color | WM-01 default triples when the type is set to WM-01 |
| weather | Node | true | Last Weather Report (5) measurements, the time that report was received, and the JSON of that report | Empty |
| pressureHistory | Node | true | Recent `{receivedAt, pressure}` samples for this node, kept for 12 hours. Stored in `pressure/<meshNodeID>.json` | [] |
| alerts | Node | true | Alert rows for this node, newest first. At most 50 rows | [] |
| nodeSettings | Node | true | Last Get Settings Response (7) or last Set Settings (8) for this node, plus the time it was stored | Empty |

A new WM-01 node's Rules start as a copy of the WM-01 default triples: `temperatureAlert [35.0, null, true]`, `pressureAlert [35.0, 70.0, true]`, `humidityAlert [null, 80.0, false]`, `windSpeedAlert [null, 10.0, true]`, `rainAlert [null, 1.0, true]`, and `pressureDrop [0.12, 3, true]`. `pressureDrop` is `[dropInHg, hours, enabled]`. `hours` is a whole number from 1 to 12. After that, Rules and the node's own settings change only through their own screens.

Timestamps are local RTC time, stored with enough precision to compare with the clock, and shown on screen as `M/D/YYYY h:MM AM`.

Example `panel.json`:

```json
{
  "alertAudio": true
}
```

Example `log.json`:

```json
{
  "entries": [
    {
      "dateTime": "2026-11-19T10:00:00",
      "direction": "Sent",
      "message": "Ping Request (1)",
      "from": "Control Panel (3232321)",
      "to": "Laundry Weather Monitor (34848484)",
      "detail": ""
    },
    {
      "dateTime": "2026-11-19T10:00:00",
      "direction": "Received",
      "message": "Ping Response (0)",
      "from": "Laundry Weather Monitor (34848484)",
      "to": "Control Panel (3232321)",
      "detail": ""
    },
    {
      "dateTime": "2026-11-19T10:05:00",
      "direction": "Received",
      "message": "Weather Report (5)",
      "from": "Laundry Weather Monitor (34848484)",
      "to": "Control Panel (3232321)",
      "detail": "95.5 F, 29.9 inHg, 33%, 4.5 mph, 0 in/h"
    }
  ]
}
```

Example `nodes.json`:

```json
{
  "nodes": [
    {
      "meshNodeID": 34848484,
      "name": "Laundry Weather Monitor",
      "description": "Weather monitor near the clothes line",
      "type": "WM-01",
      "subscribed": true,
      "lastSubscriptionAction": "Subscribed",
      "lastSubscriptionAt": "2026-12-13T16:00:00",
      "lastMessageAt": "2026-12-17T09:30:00",
      "rules": {
        "temperatureAlert": [35.0, null, true],
        "pressureAlert": [35.0, 70.0, true],
        "humidityAlert": [null, 80.0, false],
        "windSpeedAlert": [null, 10.0, true],
        "rainAlert": [null, 1.0, true],
        "pressureDrop": [0.12, 3, true]
      },
      "weather": {
        "receivedAt": "2026-12-17T09:30:00",
        "temperature": 95.5,
        "pressure": 29.9,
        "humidity": 33,
        "windSpeed": 4.5,
        "rainInchesPH": 0,
        "lastReport": {
          "mtp": 5,
          "fni": 34848484,
          "tni": 3232321,
          "temperature": 95.5,
          "pressure": 29.9,
          "humidity": 33,
          "windSpeed": 4.5,
          "rainInchesPH": 0
        }
      },
      "nodeSettings": {
        "storedAt": "2026-12-17T09:30:00",
        "environmentSamplingIntervalSeconds": 15,
        "environmentReportIntervalMinutes": 5,
        "environmentReportEnabled": true,
        "temperatureAlert": [35.0, null, true],
        "pressureAlert": [35.0, 70.0, true],
        "humidityAlert": [null, 80.0, false],
        "windSpeedAlert": [null, 10.0, true],
        "rainAlert": [null, 1.0, true]
      }
    }
  ]
}
```

Example `pressure/34848484.json`:

```json
{
  "samples": [
    {
      "receivedAt": "2026-12-17T06:30:00",
      "pressure": 30.04
    },
    {
      "receivedAt": "2026-12-17T09:30:00",
      "pressure": 29.90
    }
  ]
}
```

Example `alerts/34848484.json`:

```json
{
  "alerts": [
    {
      "dateTime": "2026-12-18T09:30:00",
      "name": "Temperature",
      "value": "95.0 degrees",
      "description": "Upper Threshold Exceeded"
    }
  ]
}
```

##### Health color

Each node has one color, from its own stored data:

1. Yellow, shown as `Unreachable`, when `lastMessageAt` is empty or more than 15 minutes before the RTC time. Yellow wins over Red and Green.
2. Red, shown as `Alert`, when the latest stored weather trips any enabled Rule on that node, including Pressure Drop.
3. Green, shown as `Good`, otherwise. A recent Ping Response (0) with no weather yet is Green.

CP-01 recalculates this every minute and whenever that node's record changes.

##### When the files are written

Write only the file whose saved data changed:

- `panel.json` is written when the mute control changes `alertAudio`.
- `log.json` is written a few seconds after the last sent or received message, and immediately when Clear removes the log entries.
- `nodes.json` is written immediately for Nodes Save, Rules Save, WM-01 General Settings Save, delete, Subscribe (2), Unsubscribe (3), and Set Settings (8). Ping Response (0), Weather Report (5), and Get Settings Response (7) mark `nodes.json` dirty, and the file is written a few seconds after the last of those changes.
- `alerts/<meshNodeID>.json` is written immediately when Rules Save rebuilds that node's alert rows. A Weather Report rebuild marks the file dirty, and it is written a few seconds later. Dirty files are written one at a time.
- `pressure/<meshNodeID>.json` is marked dirty when a Weather Report (5) adds a sample, and it is written a few seconds later.
- When a saved `meshNodeID` changes, rename that node's alerts file and pressure file to the new id.
- When a node is deleted, remove its record from `nodes.json` and delete `alerts/<meshNodeID>.json` and `pressure/<meshNodeID>.json`.

Edits still marked temporary, waiting for Save or Set, are kept in working memory only. They are gone after power-off.

#### Startup

Run this before the Main Dashboard is shown:

1. Read the RTC.
2. Read `panel.json`, `nodes.json`, `log.json`, each `alerts/<meshNodeID>.json`, and each `pressure/<meshNodeID>.json` from the flash card into working memory.
3. If a file is missing, create it and then load it. A missing `panel.json` is created with `alertAudio` true. A missing `nodes.json` is created with `nodes` empty. A missing `log.json` is created with `entries` empty. A node with no alerts file has no alert rows. A node with no pressure file has no pressure samples. If a node has stored weather measurements and no `weather.lastReport`, build that JSON from the stored measurements and write `nodes.json`. If a node has Rules and no `pressureDrop`, store the default `pressureDrop [0.12, 3, true]` and write `nodes.json`. If a node has stored weather and no pressure samples, add one sample from that stored weather.
4. Rebuild each node's alert rows from the stored weather and the saved Rules.
5. Calculate each node's health color from the loaded record.
6. Show the Main Dashboard from those records. When `nodes` is empty, the dashboard shows the empty state described on that screen.

Opening a WM-01 Node Screen later uses the loaded record for that node. Gauges, Rules, the last-message time, and Node Settings are the stored values. Alert rows are the current trips from that stored weather and those Rules. Opening the CP-01 Log screen shows the stored log. The user does not need a new message before the last data is visible.

#### Associating messages with a node

An inbound message belongs to the node record whose saved `meshNodeID` equals `fni`.

- Ping Response (0), Weather Report (5), and Get Settings Response (7) update that record only.
- If `fni` matches no saved `meshNodeID`, CP-01 ignores the message. It does not create a node and it does not change a screen.
- An unsaved edit to a mesh node id does not change the id used for matching. Matching uses the last saved `meshNodeID`. After that edit is saved, later messages match the new id. Messages that still carry the old id no longer match this record.

Outbound controls set `tni` to the saved `meshNodeID` of the row or screen the control belongs to. This covers the Main Dashboard Ping button, the WM-01 Node Screen Ping button, Dashboard Get, Subscribe (2), Unsubscribe (3), Get Settings (6), and Set Settings (8). `fni` on those messages is this CP-01 node's painlessMesh id.

Screens that list every node (Main Dashboard table, health pie, Nodes tab) update the matching row and the pie counts. A WM-01 Node Screen is bound to the record opened with View. Its header, Dashboard, Rules, General Settings, and Node Settings show that record. A message for a different node does not change the open screen. That other node's record is updated, and it appears when that node is opened.

```mermaid
flowchart LR
  inbound[Inbound_message] --> match[Match_fni_to_saved_meshNodeID]
  match --> record[That_node_record]
  record --> file[nodes_json_and_alerts_file]
  record --> allNodes[Main_Dashboard_row_and_pie]
  record --> oneNode[Refresh_WM01_screen_only_when_it_is_bound_to_this_record]
```

#### Screens

##### CP-01 Main Dashboard

Source: `CP-01/CP-01 Main Dashboard.png`.

The header title is `Dashboard`. The table lists every monitored node. The pie chart counts those same nodes by health color. The smoke-detector rows in the mockup are sample art. This document specifies WM-01; other node types can be added later.

###### Main Dashboard display elements

**Date/Time.** Upper right. Current RTC date and time. Refresh every minute.

**Node Health Pie Chart.** Center, upper screen. One slice each for Green, Red, and Yellow, using the health color rules. Show the count of nodes in each slice. The legend to the right of the pie is:

- Green square: `Good`
- Red square: `Alert`
- Yellow square: `Unreachable`

The counts drawn in the mockup pie are sample data.

When no nodes are stored, keep the pie area and the legend. Do not draw slices and do not show a count in a slice. Show an empty circle with `No nodes` in the center.

**Nodes Count.** `Nodes` followed by the number of stored nodes in parentheses, above the table. When no nodes are stored, show `Nodes (0)`.

**Nodes Table.** Scrollable. One row per stored node. When no nodes are stored, keep the column headers and the scrollbar, show no rows, and show `No nodes are being monitored. Add a node in Settings.` in the table body. There are no View or Ping buttons in that state. When the first node is saved, replace this empty display with the pie slices, the counts, and that node's row. Columns:

- Status: a colored square for the node's health color
- Name
- Description
- Last Message Date/Time: `lastMessageAt`
- Subscribed: checked when `subscribed` is true. This column is display-only. The same rules as the Nodes tab apply. The mockup shows `T` for a checked box
- Actions: View and Ping

Status and last-message time refresh when that row's record changes, and health color also refreshes on the one-minute check. Status, Name, and Last Message Date/Time show the sort icon and can be sorted ascending or descending. Description and Subscribed are not sorted.

###### Main Dashboard controls

**Home Button.** Upper left, house icon.

Process, click: open the CP-01 Main Dashboard.

**Mute/Unmute Alerts Button.** Upper right, below the date/time. The mockup caption is `Mute/Unmute Alerts`. The buzzer sounds when a new alert row is added and `alertAudio` is true.

- When `alertAudio` is true, the button label is `Mute Alerts`.
- When `alertAudio` is false, the button label is `Unmute Alerts`.

Process, click:

1. Reverse `alertAudio`.
2. Update the button label.
3. Write `panel.json`.

**Log Button.** Upper right, below the mute button and above Settings. This button is on the Main Dashboard mockup in `CP-01/CP-01 Screens.bmpr`.

Process, click: open the CP-01 Log screen.

**Settings Button.** Upper right, below the Log button.

Process, click: open CP-01 General Settings.

**Nodes View Button.** In the row, to the left of Ping.

Process, click: when the row's `type` is `WM-01`, open the WM-01 Node Screen bound to that row's record, on the Dashboard tab. The screen shows that record only.

**Nodes Ping Button.** In the row, to the right of View.

Process, click:

1. Send Ping Request (1) with `tni` set to that row's saved `meshNodeID`.
2. Append that send to the message log.
3. The node replies with Ping Response (0). The received-message process then updates that row's `lastMessageAt`.

**Nodes Scrollbar.** Right side of the table.

Process, drag or scroll: scroll the table.

##### CP-01 Log

Source: `CP-01/CP-01 Log.png`. The header title is `Control Panel Log`.

This screen shows the rolling message log. CP-01 adds one entry whenever it sends a message and whenever it receives a message. The log keeps at most 10 entries. When a new entry would make 11, remove the oldest entry first. The stored log survives power-off and is shown again after startup.

The sample rows in the mockup are:

| Date/Time | Direction | Message | From | To | Detail |
| --- | --- | --- | --- | --- | --- |
| 11/19/2026 10:00 AM | Sent | Ping Request (1) | Control Panel (3232321) | Laundry Weather Monitor (34848484) | |
| 11/19/2026 10:00 AM | Received | Ping Response (0) | Laundry Weather Monitor (34848484) | Control Panel (3232321) | |
| 11/19/2026 10:05 AM | Received | Weather Report (5) | Laundry Weather Monitor (34848484) | Control Panel (3232321) | 95.5 F, 29.9 inHg, 33%, 4.5 mph, 0 in/h |

###### Log display elements

**Log Date/Time.** Upper right. Current RTC date and time. Refresh every minute.

**Log Table.** Scrollable. One row per stored log entry, oldest first until the user sorts a column. Columns:

- Date/Time: RTC time when CP-01 sent or received the message. Display it as `M/D/YYYY h:MM AM`, as in the sample.
- Direction: `Sent` or `Received`.
- Message: the canonical name and type, for example `Ping Request (1)` or `Weather Report (5)`.
- From: the sender, as `<node name> (<meshNodeID>)`.
- To: the receiver, in the same form.
- Detail: a short summary of the message body. Leave it empty when the message has no body fields beyond `mtp`, `fni`, and `tni`.

From and To use `Control Panel` and this CP-01 node's painlessMesh id for the panel. For any other id, use the saved node `name` when that `meshNodeID` is in the node list. When the id is not in the node list, show the `meshNodeID` only.

Detail for the messages that carry a body:

- Weather Report (5): temperature, pressure, humidity, wind speed, and rain, in that order, with units `F`, `inHg`, `%`, `mph`, and `in/h`. The sample is `95.5 F, 29.9 inHg, 33%, 4.5 mph, 0 in/h`.
- Get Settings Response (7) and Set Settings (8): the sampling interval, the report interval, and whether reporting is enabled. Example: `sample 15 s, report 5 min, enabled`. Use `disabled` when `environmentReportEnabled` is false.

Date/Time, Direction, Message, From, and To show the sort icon and can be sorted ascending or descending. Detail is not sorted.

When a message is logged and this screen is open, refresh the table.

###### Log controls

**Log Home Button.** Upper left, house icon.

Process, click: open the CP-01 Main Dashboard.

**Clear Button.** Upper right, below the date/time.

Process, click:

1. Remove every entry from `log.json`.
2. Write `log.json`.
3. Refresh the log table. The table is empty.

**Log Scrollbar.** Right side of the table.

Process, drag or scroll: scroll the log rows.

##### CP-01 General Settings

Sources: `CP-01/CP-01 General Settings - General Tab.png` and `CP-01/CP-01 General Settings - Nodes Tab.png`.

This screen has a General tab and a Nodes tab. The header is shared.

###### Shared display elements

**General Settings Date/Time.** Upper right. Current RTC date and time. Refresh every minute.

###### Shared controls

**General Settings Home Button.** Upper left, house icon.

Process, click: open the CP-01 Main Dashboard.

**General Settings Tab Headers.** `General` and `Nodes`.

Process, click: show that tab.

###### General Tab

**Mesh Node ID.** First line of the entry area. Read-only. This CP-01 node's id from painlessMesh. Example: `3232321`.

**Date Entry Field.** Second line. Text entry plus a button that opens a calendar. The initial value is the RTC date. This is the date written to the RTC when Save is clicked.

Process, entry or calendar selection: remember the date temporarily. The RTC changes when Save is clicked.

**Time Entry Field.** Third line. Use an LVGL time control. The initial value is the RTC time. This is the time written to the RTC when Save is clicked.

Process, entry or selection: remember the time temporarily. The RTC changes when Save is clicked.

**General Tab Save Button.** Upper right of the entry area.

Process, click: write the temporary date and time to the RTC.

**General Tab Scrollbar.** Right side of the entry area. Scrolls the entry area so later settings can be added.

###### Nodes Tab

**Nodes Count.** In parentheses after the `Nodes` label. The number of node records.

**Nodes Table.** The main content. Columns:

1. Mesh Node ID. Editable numeric string. The on-screen keyboard allows digits only.
2. Name. Editable string. The on-screen keyboard is shown for editing.
3. Description. Editable string. The on-screen keyboard is shown for editing.
4. Type. Dropdown. The only specified choice is `WM-01`. The `SD-01` rows in the mockup are sample art and are not a node type and are not a dropdown choice.
5. Subscribed. Display-only checkbox. Checked when this record's `subscribed` is true, which means the last subscription message CP-01 sent for this node was Subscribe (2). Unchecked when that message was Unsubscribe (3) or none has been sent. Saving this table does not send Subscribe (2) or Unsubscribe (3). Those messages are sent from the WM-01 General Settings tab.
6. Actions. Delete, described below.

The Mesh Node ID, Name, and Description cells in this table and the fields on the WM-01 General Settings tab edit the same record. The header on the WM-01 Node Screen shows the saved `meshNodeID`, name, and type.

Sortable columns are the ones with a Balsamiq sort icon.

Process, user edits a cell:

1. Keep the change temporarily.
2. Enable the Nodes Save button.
3. Incoming messages still match the saved `meshNodeID` until Save.

**Nodes Save Button.** Upper right of the tab, above Add. Enabled when the table has temporary changes. Otherwise disabled.

Process, click:

1. Write the temporary table changes into the node records.
2. When a row's type is set to `WM-01` and that record does not yet have Rules, store the default WM-01 Rules triples.
3. Write `nodes.json`. When a saved `meshNodeID` changed, rename that node's alerts file to the new id.
4. Disable the Nodes Save button.

**Delete Button.** One per row, at the far right.

Process, click:

1. Ask the user to confirm with a popup.
2. When the user confirms:
   1. If `subscribed` is true, send Unsubscribe (3) with `tni` set to that record's saved `meshNodeID`, and append that send to the message log.
   2. Remove that node's record, including Rules, weather, and node settings, from `nodes.json`.
   3. Write `nodes.json` and delete `alerts/<meshNodeID>.json` for that node.
   4. The node disappears from every list, and CP-01 no longer keeps alerts for it.

**Add Button.** Above the table, on the right.

Process, click: append a row and enable Nodes Save. Defaults:

1. Mesh Node ID: `##########`
2. Name: `New Node`
3. Description: `New Node`
4. Type: empty
5. Subscribed: unchecked

**Nodes Tab Scrollbar.** Right side of the table.

Process, drag or scroll: scroll the rows.

##### WM-01 Node Screen

Sources:

- `CP-01/WM-01 Dashboard Tab.png`
- `CP-01/WM-01 Rules Tab.png`
- `CP-01/WM-01 General Settings Tab.png`
- `CP-01/WM-01 Node Settings (1) Tab.png`
- `CP-01/WM-01 Node Settings (2) Tab.png`

The screen is bound to one node record, the record opened with View. Every value on every tab is that record's value. The default tab is Dashboard.

The mockup header can show a different id in the title than in the Mesh Node ID field. Those drawings are sample data. On the device, the header shows the saved `meshNodeID`, name, and type of the bound record.

###### Header display elements

**Header Date/Time.** Upper right, first line. RTC date and time. Refresh every minute.

**Alert Status.** Upper left, second line, a colored square. The bound node's health color: Green, Red, or Yellow.

**Header Identity.** To the right of the status square. Shows the saved `meshNodeID`, the node name, and the type `WM-01`. Example: `(34848484) Laundry Weather Monitor (WM-01)`.

**Last Message Received.** Third line. The bound node's `lastMessageAt`. Refresh the health color and this line on the one-minute check, and immediately when a message is stored for this node.

###### Header controls

**Node Screen Home Button.** Upper left, house icon.

Process, click: open the CP-01 Main Dashboard.

**Node Screen Ping Button.** Third line, far right. Label `Ping`.

Process, click:

1. Send Ping Request (1) with `tni` set to the bound record's saved `meshNodeID`.
2. Append that send to the message log.
3. The node replies with Ping Response (0), which updates this record's `lastMessageAt` and this header when this screen is still bound to that record.

**Node Screen Tab Headers.** `Dashboard`, `Last Weather Report`, `Rules`, `General Settings`, `Node Settings`.

Process, click: show that tab for the bound node.

###### Dashboard Tab

**Alerts Table.** Under the `Alerts` label. Rows are this node's current alert rows from the latest weather and the saved Rules. One row is shown for each enabled Rule side that the latest measurement trips. Columns: Date/Time, Name, Value, Description. The table scrolls.

**Last Weather Update Received.** Under the alerts table. This node's `weather.receivedAt`.

**Temperature.** First gauge. An arc gauge with the Fahrenheit value in the center. Source: `weather.temperature`.

**Pressure.** Second gauge. An arc gauge with the inHg value in the center. Source: `weather.pressure`. The mockup text `inH` is sample art; the unit is inHg.

**Humidity.** Third gauge. An arc gauge with the percent value in the center. Source: `weather.humidity`.

**Wind Speed.** Fourth gauge. An arc gauge with the mph value in the center. Source: `weather.windSpeed`.

**Rain.** Fifth gauge. An arc gauge with the inches-per-hour value in the center. Source: `weather.rainInchesPH`.

Each gauge refreshes when this node's weather record changes.

**Dashboard Get Button.** Same line as Last Weather Update Received, far right.

Process, click:

1. Send Weather Report Request (4) with `tni` set to the bound record's saved `meshNodeID`.
2. Append that send to the message log.
3. The node replies with Weather Report (5). The received-message process stores it on that node and refreshes this tab when the screen is still bound to that node.

**Alerts Scrollbar.** Right side of the alerts table.

Process, drag or scroll: scroll the alert rows.

**Dashboard Tab Scrollbar.** Right side of the tab. Scrolls the tab contents.

###### Last Weather Report Tab

**Last Weather Report Text.** A non-input text box that fills the tab. It shows the JSON of this node's last Weather Report (5), from `weather.lastReport`. When no weather report has been stored for this node, the text box is empty. The text is display-only. The user cannot edit it.

When a Weather Report (5) from the bound node arrives, replace the text with that new JSON.

###### Rules Tab

The values are the bound node's `rules` in `nodes.json`. Editing this tab does not send Set Settings (8) and does not change `nodeSettings`.

**Rules Save Button.** Upper right. Enabled when there are temporary changes.

Process, click:

1. Store the temporary Rules on this node record.
2. Rebuild this node's alert rows from the stored weather and the new Rules.
3. Recalculate this node's health color from the stored weather and the new Rules.
4. Write `nodes.json` and `alerts/<meshNodeID>.json`.
5. Disable the Rules Save button.

**Rules Disable All Button.** On the line under the Below / Above headings, left of Enable All.

Process, click:

1. Set every Rule `enabled` flag to false in the temporary values.
2. Enable the Rules Save button.

**Rules Enable All Button.** To the right of Disable All.

Process, click:

1. Set every Rule `enabled` flag to true in the temporary values.
2. Enable the Rules Save button.

**Rules Tab Scrollbar.** Right side of the tab. Scrolls the tab contents.

Each measurement row below has a Below entry, an Above entry, and an Enabled switch. The shared process for a Below or Above edit, or for flipping a switch, is: keep the value temporarily, and enable the Rules Save button. Empty Below or Above is stored as `null`. The Pressure Drop row is separate: it has a Drop entry, an Hours entry, and an Enabled switch. Editing Drop or Hours, or flipping that switch, keeps the value temporarily and enables the Rules Save button.

| Control | Location | Entry |
| --- | --- | --- |
| Temperature Below | Temperature line, Below column | Number, negative allowed. Unit: degrees |
| Temperature Above | Temperature line, Above column | Number, negative allowed. Unit: degrees |
| Temperature Enabled | Temperature line, Enabled column | On/off |
| Pressure Below | Pressure line, Below column | Positive number. Unit: inHg |
| Pressure Above | Pressure line, Above column | Positive number. Unit: inHg |
| Pressure Enabled | Pressure line, Enabled column | On/off |
| Humidity Below | Humidity line, Below column | Positive percent |
| Humidity Above | Humidity line, Above column | Positive percent |
| Humidity Enabled | Humidity line, Enabled column | On/off |
| Wind Speed Below | Wind Speed line, Below column | Positive number. Unit: mph |
| Wind Speed Above | Wind Speed line, Above column | Positive number. Unit: mph |
| Wind Speed Enabled | Wind Speed line, Enabled column | On/off |
| Rain Below | Rain line, Below column | Positive number. Unit: in/h |
| Rain Above | Rain line, Above column | Positive number. Unit: in/h |
| Rain Enabled | Rain line, Enabled column | On/off |
| Pressure Drop Drop | Pressure Drop line | Positive number. Unit: inHg |
| Pressure Drop Hours | Pressure Drop line | Whole hours from 1 to 12 |
| Pressure Drop Enabled | Pressure Drop line, Enabled column | On/off |

###### General Settings Tab

Edits the bound node's `meshNodeID`, `name`, and `description`. Subscription buttons send Subscribe (2) and Unsubscribe (3) for this node.

**Subscription Last Action.** To the right of the `Last Action Date/Time:` label. Shows `lastSubscriptionAction` and `lastSubscriptionAt`, for example `Subscribed - 12/13/2026 4:00 PM`.

**General Settings Save Button.** Upper right. Enabled when Mesh Node ID, Name, or Description has a temporary change.

Process, click:

1. Store the temporary `meshNodeID`, `name`, and `description` on this record.
2. Write `nodes.json`. When the saved `meshNodeID` changed, rename that node's alerts file to the new id.
3. Disable the button.
4. Refresh the header identity from the saved values.

This Save does not change Rules, health color, or `nodeSettings`.

**General Settings Tab Scrollbar.** Right side of the tab. Scrolls the tab contents.

**Mesh Node ID Entry.** Next to the `Mesh Node ID:` label. Digits only.

Process, edit: keep the value temporarily and enable Save. The header and message matching keep using the saved id until Save.

**Name Entry.** Next to the `Name:` label.

Process, edit: keep the value temporarily and enable Save.

**Description Entry.** Next to the `Description` label.

Process, edit: keep the value temporarily and enable Save.

**Subscribe Button.** Under the last-action line, left of Unsubscribe.

Process, click:

1. Send Subscribe (2) with `tni` set to the bound record's saved `meshNodeID`.
2. Append that send to the message log.
3. Set `subscribed` true, `lastSubscriptionAction` to `Subscribed`, and `lastSubscriptionAt` to the RTC time.
4. Update the last-action line and the Subscribed checkbox on the Nodes tab and the Main Dashboard.
5. Write `nodes.json`.

**Unsubscribe Button.** To the right of Subscribe.

Process, click:

1. Send Unsubscribe (3) with `tni` set to the bound record's saved `meshNodeID`.
2. Append that send to the message log.
3. Set `subscribed` false, `lastSubscriptionAction` to `Unsubscribed`, and `lastSubscriptionAt` to the RTC time.
4. Update the last-action line and the Subscribed checkbox on the Nodes tab and the Main Dashboard.
5. Write `nodes.json`.

###### Node Settings Tab

This tab edits a draft of the bound node's WM-01 settings. Get loads them from the node. Set sends them to the node. Neither action reads or writes `rules`.

When the tab opens, fill the fields from `nodeSettings` if that object exists. Otherwise leave the fields blank. Set stays disabled until the user changes the draft. Restored values after power-up are the stored `nodeSettings`, which is the later of the last Get Settings Response (7) and the last Set Settings (8) for this node.

After a user change, enable Set when the draft has `environmentSamplingIntervalSeconds`, `environmentReportIntervalMinutes`, and `environmentReportEnabled`, and each alert has an enabled flag. Below and Above may be empty (`null`). Filling the fields from storage or from Get Settings Response (7) is not by itself a user change.

**Node Settings Get Button.** Top right, left of Set.

Process, click: send Get Settings (6) with `tni` set to the bound record's saved `meshNodeID`, and append that send to the message log. Get Settings Response (7) fills this tab when the screen is still bound to that node. Set stays disabled until the user then changes a value.

**Node Settings Set Button.** Top right, right of Get.

Process, click, when the button is enabled:

1. Send Set Settings (8) to the bound record's saved `meshNodeID`. The body is the draft schedule and the five alert triples. `subscribers` is omitted.
2. Append that send to the message log.
3. Store that payload as this node's `nodeSettings`, with `storedAt` set to the RTC time.
4. Write `nodes.json`.

**Environment Sampling Seconds.** Right of the `Environment Sampling` label. Seconds between samples. The mockup shows the word `Every` before the field and `seconds` after it.

Process, edit: keep the value temporarily. Enable Set when the draft meets the rule above.

**Environment Report Minutes.** Right of the `Environment Report` label. Minutes between periodic reports. The mockup shows `Every` before the field and `minutes` after it.

Process, edit: keep the value temporarily. Enable Set when the draft meets the rule above.

**Environment Report Enabled.** Right of the `Environment Report Enabled` label. On/off.

Process, change: keep the value temporarily. Enable Set when the draft meets the rule above.

**Node Settings Disable All.** Under the Below / Above headings.

Process, click: set every alert `enabled` flag in the draft to false, and enable Set when the draft meets the rule above.

**Node Settings Enable All.** To the right of Disable All.

Process, click: set every alert `enabled` flag in the draft to true, and enable Set when the draft meets the rule above.

**Node Settings Tab Scrollbar.** Right side of the tab. Scrolls the tab contents, including the schedule block and the alert block.

The alert rows use the same locations and entry rules as the Rules tab. The process is different: the temporary value is part of the node-settings draft, and the Set button is enabled when the draft meets the rule above. These edits are not written to `rules`.

| Control | Location | Entry |
| --- | --- | --- |
| Temperature Below | Temperature line, Below column | Number, negative allowed. Unit: degrees |
| Temperature Above | Temperature line, Above column | Number, negative allowed. Unit: degrees |
| Temperature Enabled | Temperature line, Enabled column | On/off |
| Pressure Below | Pressure line, Below column | Positive number. Unit: inHg |
| Pressure Above | Pressure line, Above column | Positive number. Unit: inHg |
| Pressure Enabled | Pressure line, Enabled column | On/off |
| Humidity Below | Humidity line, Below column | Positive percent |
| Humidity Above | Humidity line, Above column | Positive percent |
| Humidity Enabled | Humidity line, Enabled column | On/off |
| Wind Speed Below | Wind Speed line, Below column | Positive number. Unit: mph |
| Wind Speed Above | Wind Speed line, Above column | Positive number. Unit: mph |
| Wind Speed Enabled | Wind Speed line, Enabled column | On/off |
| Rain Below | Rain line, Below column | Positive number. Unit: in/h |
| Rain Above | Rain line, Above column | Positive number. Unit: in/h |
| Rain Enabled | Rain line, Enabled column | On/off |

#### Message log

Run this whenever CP-01 sends a message or receives a message, including a received message whose `fni` matches no saved node.

1. Build one log entry:
   - `dateTime`: the RTC time.
   - `direction`: `Sent` or `Received`.
   - `message`: the canonical name and type.
   - `from` and `to`: the From and To text described on the CP-01 Log screen.
   - `detail`: the Detail text described on the CP-01 Log screen.
2. If `log.json` already has 10 entries, remove the oldest entry.
3. Append the new entry.
4. Mark `log.json` to be written a few seconds after the last message.
5. When the CP-01 Log screen is open, refresh the table.

#### Processes for received messages

These processes run when a message arrives. First append the message to the log. Then match `fni` to a saved `meshNodeID`. If there is no match, stop. The log entry is kept.

##### Weather Report (5) received

1. Match `fni` to a node record. Stop when there is no match.
2. Store `temperature`, `pressure`, `humidity`, `windSpeed`, and `rainInchesPH` on that node's `weather`, store the received JSON as `weather.lastReport`, and set `weather.receivedAt` and `lastMessageAt` to the RTC time.
3. Append `{receivedAt, pressure}` to that node's pressure history and drop samples older than 12 hours.
4. Rebuild that node's alert rows from this report, the pressure history, and the saved Rules. Keep one row for each enabled Rule side that the latest measurement trips, and drop rows for sides that no longer trip. The row fields are:
   - Date/Time: `weather.receivedAt`
   - Name: `Temperature`, `Pressure`, `Humidity`, `Wind Speed`, or `Rain`
   - Value: the measurement with its unit (`degrees`, `inHg`, `%`, `mph`, or `in/h`)
   - Description: `Lower Threshold Exceeded` or `Upper Threshold Exceeded`
5. If Pressure Drop is enabled, compare the current pressure with the history sample nearest to `hours` ago. If there is no sample at least that old, the rule does not trip. If `oldPressure - currentPressure` is at least `dropInHg`, append one row:
   - Date/Time: `weather.receivedAt`
   - Name: `Pressure Drop`
   - Value: the measured fall and the window, for example `0.14 inHg / 3 h`
   - Description: `Pressure Drop Exceeded`
6. When a row is appended and `alertAudio` is true, sound the buzzer.
7. Recalculate that node's health color.
8. Refresh that node's Main Dashboard row and the pie chart.
9. When the open WM-01 Node Screen is bound to this record, refresh its header, gauges, last-weather time, alerts table, and Last Weather Report text.
10. Mark `nodes.json`, `alerts/<meshNodeID>.json`, and `pressure/<meshNodeID>.json` for this node to be written a few seconds later.

A Weather Report (5) that WM-01 sends because its own alert tripped is still only measurements. The alert row exists when this node's Rules trip.

##### Ping Response (0) received

1. Match `fni` to a node record. Stop when there is no match.
2. Set `lastMessageAt` to the RTC time.
3. Recalculate that node's health color.
4. Refresh that node's Main Dashboard row and the pie chart.
5. When the open WM-01 Node Screen is bound to this record, refresh its header last-message time and status color.
6. Mark `nodes.json` to be written a few seconds later.

##### Get Settings Response (7) received

1. Match `fni` to a node record. Stop when there is no match.
2. Store the schedule and five alert triples as that node's `nodeSettings`, with `storedAt` set to the RTC time. Leave `rules` unchanged.
3. Set `lastMessageAt` to the RTC time.
4. Recalculate that node's health color.
5. Refresh that node's Main Dashboard row and the pie chart.
6. When the Node Settings tab is open for this record, fill the fields from the message.
7. When the WM-01 Node Screen header is showing this record, refresh the last-message time and status color.
8. Mark `nodes.json` to be written a few seconds later.

### WM-01 - Laundry Weather Monitor

WM-01 monitors weather used for laundry decisions.

Node type: WM-01

#### Hardware

- SparkFun Thing Plus - ESP32 WROOM (U.FL) (P/N WRL-17381)
- SparkFun Atmospheric Sensor Breakout - BME280 (Qwiic) (P/N SEN-15440)
- Anemometer Sensor Wind Speeds Cup, Wind Speed Sensor with 8M Waterproof Cable 4cm Mounting Hole Anti Interference 3 Cups Wind Speed Detector 0-3.8v. (P/N Yuecoomg948qozmu)
- Sparkfun Rain Gauge (P/N SEN-28867)

##### Sensor connections

**BME280.** Connected with the Qwiic cable (I2C).

**Anemometer (P/N Yuecoomg948qozmu).** The anemometer positive wire connects through a 10 kΩ resistor to pin A2 (GPIO34, ADC1). A 22 kΩ resistor connects from that pin to GND. A 1 µF capacitor connects from that pin to GND. A 3.3 V Zener diode connects from that pin to GND, with the cathode on the pin and the anode on GND. The anemometer negative wire connects to GND. See `WM-01/Anemometer Wiring Schematic.png`.

**Sparkfun Rain Gauge (P/N SEN-28867).** One rain-gauge wire connects to pin A0 (GPIO26). The other connects to GND. See `WM-01/Rain Gauge Schematic.txt`.

##### Flash memory

The SparkFun Thing Plus ESP32 WROOM has 16MB of embedded SPI flash. A filesystem partition, created once and kept across reboots, holds `WM-01-Settings.json`. Use LittleFS. Updates to that file are kept when the node powers off.

#### Properties

Working memory holds every property below. Permanent properties are also stored in `WM-01-Settings.json`. Field names match Get Settings Response (7) and Set Settings (8), except `subscribers` and the live readings. `subscribers` is permanent and changes only when Subscribe (2) or Unsubscribe (3) arrives. Live readings and the rain window are working memory only; sampling fills them again after power-up.

| Name | Permanent | Description | Default |
| --- | --- | --- | --- |
| environmentSamplingIntervalSeconds | true | Seconds between sensor samples | 15 |
| environmentReportIntervalMinutes | true | Minutes between periodic Weather Report (5) messages | 5 |
| environmentReportEnabled | true | When true, publish the periodic Weather Report (5) and a Weather Report (5) when a local alert newly trips | true |
| temperatureAlert | true | `[below, above, enabled]` in Fahrenheit | [35.0, null, true] |
| pressureAlert | true | `[below, above, enabled]` in inHg | [35.0, 70.0, true] |
| humidityAlert | true | `[below, above, enabled]` in percent | [null, 80.0, false] |
| windSpeedAlert | true | `[below, above, enabled]` in mph | [null, 10.0, true] |
| rainAlert | true | `[below, above, enabled]` in inches per hour | [null, 1.0, true] |
| subscribers | true | `meshNodeID` values that receive published Weather Report (5) messages | [] |
| temperature | false | Latest Fahrenheit | null |
| pressure | false | Latest inHg | null |
| humidity | false | Latest percent | null |
| windSpeed | false | Latest mph | null |
| rainInchesPH | false | Latest inches per hour | null |
| rainInchesPHRollingWindow | false | Timestamps of rain-gauge tips | [] |

`WM-01-Settings.json` stores the permanent rows. See `WM-01/WM-01-Settings.json` for an example of those fields. Live readings are left out of that file.

#### Processes

##### Node start

Runs when the node is powered on.

1. If `WM-01-Settings.json` does not exist, create it with the permanent defaults above.
2. Read the permanent properties into working memory.
3. Leave the live readings and `rainInchesPHRollingWindow` at their defaults.

##### Weather sampling

Trigger: every `environmentSamplingIntervalSeconds`. Sampling runs whether or not `environmentReportEnabled` is true, so a later Weather Report Request (4) can be answered with current readings.

1. Read the BME280 for temperature, pressure, and humidity.
2. Set `temperature` to Fahrenheit, converting if the sensor value is Celsius.
3. Set `pressure` to inHg, converting if the sensor value is in another unit.
4. Set `humidity` to percent.
5. Read the anemometer.
6. Set `windSpeed` to mph, converting the anemometer voltage to mph.
7. Set `rainInchesPH` from `rainInchesPHRollingWindow`. Count tips whose timestamps are within the last 15 minutes (900,000 ms):

$$\text{Inches/Hour} = (\text{Tips in last 15 mins} \times 0.011) \times 4$$

A 15-minute window avoids a spike from two tips that land close together, and it still moves soon after rain starts or stops.

8. Compare the new readings with `temperatureAlert`, `pressureAlert`, `humidityAlert`, `windSpeedAlert`, and `rainAlert`.
9. When `environmentReportEnabled` is true, and at least one enabled alert newly trips (it trips now and the same side did not trip on the previous sample), send one Weather Report (5) to each `meshNodeID` in `subscribers`. The message contains the current measurements and no alert name. `tni` is that subscriber. `fni` is this node's `meshNodeID`.

##### Rain detected

Trigger: falling-edge interrupt when the rain-gauge circuit closes.

1. Append the current timestamp to `rainInchesPHRollingWindow`.

`rainInchesPH` is calculated in Weather sampling.

##### Answer Ping Request (1)

Trigger: Ping Request (1) is received.

1. Read `fni` from Ping Request (1).
2. Build Ping Response (0). Set its `tni` to the request's `fni`. Set its `fni` to this node's `meshNodeID`.
3. Send Ping Response (0) to that `tni`.

##### Periodic weather report

Trigger: `environmentReportEnabled` is true and `environmentReportIntervalMinutes` has elapsed since the last periodic send.

1. Read `subscribers`.
2. For each subscriber `meshNodeID`, send Weather Report (5) with the current measurements. `tni` is that subscriber. `fni` is this node's `meshNodeID`.

This send happens on the interval even when no local alert is tripped. It is independent of the CP-01 Rules on the control panel.

##### Handle Subscribe (2)

Trigger: Subscribe (2) is received.

1. Read `fni`.
2. If that id is already in `subscribers`, stop.
3. Add it to the working-memory `subscribers` list.
4. Write `subscribers` to `WM-01-Settings.json`.

##### Handle Unsubscribe (3)

Trigger: Unsubscribe (3) is received.

1. Read `fni`.
2. If that id is not in `subscribers`, stop.
3. Remove it from the working-memory `subscribers` list.
4. Write `subscribers` to `WM-01-Settings.json`.

##### Handle Weather Report Request (4)

Trigger: Weather Report Request (4) is received.

1. Send Weather Report (5) to the request's `fni`, using the current measurements.
2. Send this reply even when `environmentReportEnabled` is false.

##### Handle Get Settings (6)

Trigger: Get Settings (6) is received.

1. Build Get Settings Response (7) from the current permanent schedule and alert properties. Omit `subscribers` and the live readings.
2. Send Get Settings Response (7) to the request's `fni`.

##### Handle Set Settings (8)

Trigger: Set Settings (8) is received.

1. Set the working-memory schedule and alert properties from the message: `environmentSamplingIntervalSeconds`, `environmentReportIntervalMinutes`, `environmentReportEnabled`, `temperatureAlert`, `pressureAlert`, `humidityAlert`, `windSpeedAlert`, and `rainAlert`.
2. Write those properties to `WM-01-Settings.json`.
3. Leave `subscribers` and the live readings unchanged.
