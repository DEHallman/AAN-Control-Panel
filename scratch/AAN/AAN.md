# Table of Contents

- [Automated Assistant Network (AAN)](#automated-assistant-network-aan)
  - [Node Types](#node-types)
    - [CP-01 - Control Panel Version 1](#cp-01---control-panel-version-1)
      - [Hardware](#hardware)
        - [Real Time Clock (RTC)](#real-time-clock-rtc)
        - [Permanant Storage](#permanant-storage)
      - [Properties](#properties)
        - [alertAudio](#alertaudio)
      - [Screens](#screens)
        - [CP-01- Main Dashboard](#cp-01--main-dashboard)
          - [Display Elements](#display-elements)
            - [Date/Time](#datetime)
            - [Node Health Pie Chart](#node-health-pie-chart)
            - [Nodes Table](#nodes-table)
          - [Control/Entry Elements](#controlentry-elements)
            - [Home Button](#home-button)
              - [Process](#process)
            - [Mute/Unmute Alerts Button](#muteunmute-alerts-button)
              - [Process](#process-1)
            - [Settings Button](#settings-button)
              - [Process](#process-2)
            - [Nodes - View Button](#nodes---view-button)
              - [Process](#process-3)
            - [Nodes - Ping Button](#nodes---ping-button)
              - [Process](#process-4)
            - [Nodes - Scrollbar](#nodes---scrollbar)
              - [Process](#process-5)
        - [CP-01- General Settings Screen](#cp-01--general-settings-screen)
          - [Common Display Elements](#common-display-elements)
            - [Date/Time](#datetime-1)
          - [Common Control/Entry Elements](#common-controlentry-elements)
            - [Home Button](#home-button-1)
              - [Process](#process-6)
            - [Tab headers](#tab-headers)
              - [Process](#process-7)
          - [General Tab](#general-tab)
            - [General Tab - Display Elements](#general-tab---display-elements)
              - [Mesh Node ID](#mesh-node-id)
            - [General Tab - Control/Entry Elements](#general-tab---controlentry-elements)
              - [Date Entry Field](#date-entry-field)
                - [Process](#process-8)
              - [Time Entry Field](#time-entry-field)
                - [Process](#process-9)
              - [Save Button](#save-button)
                - [Process](#process-10)
              - [Scrollbar](#scrollbar)
                - [Process](#process-11)
          - [Nodes Tab](#nodes-tab)
            - [Nodes Tab - Display Elements](#nodes-tab---display-elements)
              - [Nodes Count](#nodes-count)
            - [Nodes Tab - Combination Display Elements and Control/Entry Elements](#nodes-tab---combination-display-elements-and-controlentry-elements)
              - [Nodes Table](#nodes-table-1)
                - [Process](#process-12)
            - [Nodes Tab - Control/Entry Elements](#nodes-tab---controlentry-elements)
              - [Save Button](#save-button-1)
                - [Process](#process-13)
              - [Delete Button](#delete-button)
                - [Process](#process-14)
              - [Add Button](#add-button)
                - [Process](#process-15)
              - [Nodes - Scrollbar](#nodes---scrollbar-1)
                - [Process](#process-16)
        - [WM-01 Node Screen](#wm-01-node-screen)
          - [Header Display Elements](#header-display-elements)
            - [Date/Time](#datetime-2)
            - [Alert Status (Colored square Green, Red, or Yellow)](#alert-status-colored-square-green-red-or-yellow)
            - [meshNodeID (e.g. 34848484)](#meshnodeid-eg-34848484)
            - [Last Message Receiveed Date and Time](#last-message-receiveed-date-and-time)
          - [Header Control/Entry Elements](#header-controlentry-elements)
            - [Home Button](#home-button-2)
              - [Process](#process-17)
            - [Nodes - Ping Button](#nodes---ping-button-1)
              - [Process](#process-18)
            - [Tab headers](#tab-headers-1)
              - [Process](#process-19)
          - [Dashboard Tab](#dashboard-tab)
            - [Dashboard Tab - Display Elements](#dashboard-tab---display-elements)
              - [Alerts Table](#alerts-table)
              - [Last Weather Update Received](#last-weather-update-received)
              - [Temperature](#temperature)
              - [Pressure](#pressure)
              - [Humidity](#humidity)
              - [Wind Speed](#wind-speed)
              - [Rain](#rain)
            - [Dashboard Tab - Control/Entry Elements](#dashboard-tab---controlentry-elements)
              - [Get Button](#get-button)
                - [Process](#process-20)
              - [Alerts Scrollbar](#alerts-scrollbar)
                - [Process](#process-21)
              - [Tab Scrollbar](#tab-scrollbar)
                - [Process](#process-22)
          - [Rules Tab](#rules-tab)
            - [Rules Tab Display Elements](#rules-tab-display-elements)
            - [Rules Tab Control/Entry Elements](#rules-tab-controlentry-elements)
              - [Save button](#save-button-2)
                - [Process](#process-23)
              - [Disable All button](#disable-all-button)
                - [Process](#process-24)
              - [Enable All button](#enable-all-button)
                - [Process](#process-25)
              - [Tab Scrollbar](#tab-scrollbar-1)
                - [Process](#process-26)
              - [Temperature (Below)](#temperature-below)
                - [Process](#process-27)
              - [Temperature (Above)](#temperature-above)
                - [Process](#process-28)
              - [Temperature On/Off switch](#temperature-onoff-switch)
                - [Process](#process-29)
              - [Pressure (Below)](#pressure-below)
                - [Process](#process-30)
              - [Pressure (Above)](#pressure-above)
                - [Process](#process-31)
              - [Pressure On/Off switch](#pressure-onoff-switch)
                - [Process](#process-32)
              - [Humidity (Below)](#humidity-below)
                - [Process](#process-33)
              - [Humidity (Above)](#humidity-above)
                - [Process](#process-34)
              - [Humidity On/Off switch](#humidity-onoff-switch)
                - [Process](#process-35)
              - [Wind Speed (Below)](#wind-speed-below)
                - [Process](#process-36)
              - [Wind Speed (Above)](#wind-speed-above)
                - [Process](#process-37)
              - [Wind Speed On/Off switch](#wind-speed-onoff-switch)
                - [Process](#process-38)
              - [Rain (Below)](#rain-below)
                - [Process](#process-39)
              - [Rain (Above)](#rain-above)
                - [Process](#process-40)
              - [Rain On/Off switch](#rain-onoff-switch)
                - [Process](#process-41)
          - [General Settings Tab](#general-settings-tab)
            - [General Settings Tab Display Elements](#general-settings-tab-display-elements)
              - [Subscription Last Action Date/Time](#subscription-last-action-datetime)
            - [General Settings Tab Control/Entry Elements](#general-settings-tab-controlentry-elements)
              - [Save button](#save-button-3)
                - [Process](#process-42)
              - [Tab Scrollbar](#tab-scrollbar-2)
                - [Process](#process-43)
              - [Mesh Node ID Entry](#mesh-node-id-entry)
                - [Process](#process-44)
              - [Name Entry](#name-entry)
                - [Process](#process-45)
              - [Description Entry](#description-entry)
                - [Process](#process-46)
              - [Subscribe Button](#subscribe-button)
                - [Process](#process-47)
              - [Unsubscribe Button](#unsubscribe-button)
                - [Process](#process-48)
          - [Node Settings Tab](#node-settings-tab)
            - [Node Settings Tab Display Elements](#node-settings-tab-display-elements)
            - [Node Settings Tab Control/Entry Elements](#node-settings-tab-controlentry-elements)
              - [Get Button](#get-button-1)
                - [Process](#process-49)
              - [Set Button](#set-button)
                - [Process](#process-50)
              - [Environment Sampling Seconds](#environment-sampling-seconds)
                - [Process](#process-51)
              - [Environment Report Minutes](#environment-report-minutes)
                - [Process](#process-52)
              - [Environment Report Enabled](#environment-report-enabled)
                - [Process](#process-53)
              - [Disable All button](#disable-all-button-1)
                - [Process](#process-54)
              - [Enable All button](#enable-all-button-1)
                - [Process](#process-55)
              - [Tab Scrollbar](#tab-scrollbar-3)
                - [Process](#process-56)
              - [Temperature (Below)](#temperature-below-1)
                - [Process](#process-57)
              - [Temperature (Above)](#temperature-above-1)
                - [Process](#process-58)
              - [Temperature On/Off switch](#temperature-onoff-switch-1)
                - [Process](#process-59)
              - [Pressure (Below)](#pressure-below-1)
                - [Process](#process-60)
              - [Pressure (Above)](#pressure-above-1)
                - [Process](#process-61)
              - [Pressure On/Off switch](#pressure-onoff-switch-1)
                - [Process](#process-62)
              - [Humidity (Below)](#humidity-below-1)
                - [Process](#process-63)
              - [Humidity (Above)](#humidity-above-1)
                - [Process](#process-64)
              - [Humidity On/Off switch](#humidity-onoff-switch-1)
                - [Process](#process-65)
              - [Wind Speed (Below)](#wind-speed-below-1)
                - [Process](#process-66)
              - [Wind Speed (Above)](#wind-speed-above-1)
                - [Process](#process-67)
              - [Wind Speed On/Off switch](#wind-speed-onoff-switch-1)
                - [Process](#process-68)
              - [Rain (Below)](#rain-below-1)
                - [Process](#process-69)
              - [Rain (Above)](#rain-above-1)
                - [Process](#process-70)
              - [Rain On/Off switch](#rain-onoff-switch-1)
                - [Process](#process-71)
      - [Processes](#processes)
    - [WM-01 - Laundry Weather Monitor](#wm-01---laundry-weather-monitor)
      - [Hardware](#hardware-1)
        - [Sensor Connections](#sensor-connections)
          - [BME280](#bme280)
          - [Anemometer (P/N Yuecoomg948qozmu)](#anemometer-pn-yuecoomg948qozmu)
          - [Sparkfun Rain Gauge (P/N SEN-28867)](#sparkfun-rain-gauge-pn-sen-28867)
        - [Flash Memory (Permanant Memory)](#flash-memory-permanant-memory)
      - [Properties](#properties-1)
      - [Processes](#processes-1)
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

ELECROW ESP32 Display 800×480, 7" HMI Advanced ESP32 IPS Touch Display.  

This is the more advanced model than that used in ANN-Control-Panel.

###### Real Time Clock (RTC)

This version of the display has Real Time Clock that should be used to store/retrieve the date/time.  The CP-01 General Settings screen allows the user to update the date and/or time.

###### Permanant Storage

This display has a 32GB flash card.  This should be used for permanant storage.  

#### Properties

List the properties that CP-01 needs to maintain.  Some properties should be stored in permananent storage so they can be retrieved later.  

##### alertAudio

Permanant: true
Default: true
This property is a boolean that specifies if the buzzer should be sounded when an alert occurs.  

#### Screens

The following screens provide the user the ability to monitor and manage ANN nodes.  The attached Balsamiq model provides a general design for the interface.  Balsamiq models provide a high level somewhat abstract design. For instance, the LVGL vs the specified Balsamiq controls are not the same in a number of cases.  Also, coloring and formatting is either not specified or very basic at best.  So, you'll need to determine how best to implement using the  appropriate LVGL elements.  See the individual screen descriptions for additional details on each screen's elements and processing.   The additional details may also change how the elements are shown and/or used.

The display and control/entry elements are specified for each screen.  The display elements describe what is shown on the screen and the source of the related data.  The Control/Entry elements describe processes initiated when controls are used and/or data is entered.  Static text/images are not described in detail in these sections.

##### CP-01- Main Dashboard

###### Display Elements

####### Date/Time
Location: Upper Right Corner
This displays the current date and time that can be retrieved using the RTC.  The time displayed should be updated every minute.

####### Node Health Pie Chart
Location: Center Upper Screen
This Pie chart provides an overview of the status of the nodes.  3 colors should be used as follows:

* Green - Node is Good
* Red - Node has an alert
* Yellow - No message has been received from the node within the last 15 minutes

The number of nodes for each stauts should be shown within the appropriate slice.

####### Nodes Table
The nodes table is a scrollable table that lists the monitored nodes.  Each line shows:

* Status
* Name of the node
* The description of the node
* Last Date/Time that a message was received
* Subscribed
  * Follow the rules for showing Subscribed described in the General Settings - Nodes Screen.
* Actions (specified in Control/Entry Elements)

The Status and Last Date/Time should be updated automatically whenever it changes.

Nodes table columns that can be sorted are noted with Balsamiq sort image/icons.  If one exists it means that the rows can be sorted ascending or descending.

###### Control/Entry Elements

####### Home Button
Location: Upper left corner
This is the icon that looks like a little house.
Takes the user directly to the Dashboard

######## Process
Event: Click

1. Go to the CP-01- Main Dashboard screen

####### Mute/Unmute Alerts Button
Location: Upper right below Date/Time
Mutes or Unmutes the buzzer.  The buzzer is used to notify the user when an alert has occurred.  Muting it stops the buzzer from being buzed.  Unmuting turns buzzing on for alerts.

If alertAudio = true then "Unmute Alerts" should be shown
If alertAudio = false then "Mute Alerts" should be shown

######## Process
Event: Click

1. Reverse the boolean value of alertAudio
2. Update dependent elements

####### Settings Button
Location: Upper right below Mute/Unmute Alerts Button
Used to take the user to the **CP-01 General Settings** screen

######## Process
Event: Click

1. Go to the **GP-01 General Settings** screen

####### Nodes - View Button  
Location: Nodes table far right to the left of the Ping button  
Used to take the user to the associaed node's dashboard screen.  The type determines the types of screen to go to.  

e.g.  If the type is WM-01 then the user should be taken to the WM-01 Dashboard (Dashboard tab)

######## Process
Event: Click

1. Go to the appropriate node dashboard screen

####### Nodes - Ping Button
Location: Nodes table far right to the right of the View button
Used to determine if the node is accessible by sending a ping to the associaed node

######## Process
Event: Click

1. Send a Ping Request message (1) to the associaed node

Note: The node should respond with a Ping response thereby updating the Last Message Date/Time.

####### Nodes - Scrollbar
Location: Nodes table far right
Used to scroll the nodes in the table

######## Process
Event: Click/click and drag or scroll

##### CP-01- General Settings Screen

This screen updates the general settings for CP-01. It contains a tab control that holds multiple tabs.  The common display and control elements are described first. Then, the display and control elements are described for each tab.

###### Common Display Elements

####### Date/Time
Location: Upper Right Corner
This displays the current date and time that can be retrieved using the RTC.  The time displayed should be updated every minute.

###### Common Control/Entry Elements

####### Home Button
Location: Upper left corner
This is the icon that looks like a little house.
Takes the user directly to the Dashboard

######## Process
Event: Click

1. Go to the CP-01- Main Dashboard screen

####### Tab headers
Each tab has it's own name (e.g. General, Nodes).  Selecting one of these takes the user to that tab.

######## Process
Event: Click on a tab header

1. Go to the appropriate General Settings tab

###### General Tab

####### General Tab - Display Elements

######## Mesh Node ID  
Location: Main entry area, 1st entry line  
This shows the CP-01's meshNodeID (e.g. 3232321).  Use the painlessMesh library to retrieve the meshNodeID for this value.

####### General Tab - Control/Entry Elements

######## Date Entry Field
Location: Main entry area, 2nd entry line
This field allows the user to enter and/or select the date.  So there should be an entry area and a button that allows the user to pull up a calendar from which the date could be selected.  This is the date that will be used to set the RTC time when Save is hit.

The date initially shown is the current RTC date.

######### Process
Event: Text Entry or date selection

1. Changes to the date are temporarily remembered.

   1.1.  NOTE:  The RTC will only be updated when Save is clicked.

######## Time Entry Field
Location: Main entry area, 3rd entry line
This field allows the user to enter and/or select the time.  The appropriate LVGL time entry controls should be used for this control. This is the date that will be used to set the RTC time when Save is hit.

The time initially shown is the current RTC time.

######### Process
Event: Text Entry or time selection

1. Changes to the time are temporarily remembered.

   1.1.  NOTE:  The RTC will only be updated when Save is clicked.

######## Save Button
Location: Main entry area, upper right
This allows the user to save changes to the date and time.

######### Process
Event: Click

1. The RTC is updated with the new Date and Time

Changes to the time are temporarily remembered.

######## Scrollbar  
Location: Main entry area to the right  
Used to scroll the main entry area.  This being put in to standardize entry type screens as well as prepare of additional settings.

######### Process
Event: Click/click and drag or scroll

###### Nodes Tab

####### Nodes Tab - Display Elements

######## Nodes Count
Location: In parentheses to the right of the Nodes label
This is a count of the number of nodes monitored/managed.

####### Nodes Tab - Combination Display Elements and Control/Entry Elements

######## Nodes Table
Location: Below the Nodes label.  It is the main content of this tab
This is for both display and editing.  Lists the following columns:

1. Mesh Node ID (number string/editable):  The meshNodeID of the associated node.
2. Name (string/editable): Name of the node
3. Description (string/editable): A description of the node
4. Type (selectable):  Dropdown combobox that shows/edits the type of the node.  At this point there is only the WM-01 type.  In the future there will be other types.
5. Subscribed

   5.1.  If the last message related to subscription was a subscribe, show a check in the checkbox
    5.2.  If the last message related to subscription was an unsubscribe, show an empty checkbox
   The system needs to remember the last type of subscription message sent to this node.
6. Actions

   6.1 Described in the Controls section

Editable means the user can put focus on the cell and start editing.  For the following fields:

* Mesh Node ID
* Name
* Description

a keyboard should be displayed that allows editing.  Mesh Node ID should only contain numbers.  

Selectable controls:

* Type - a dropdown combobox

######### Process
Event: User makes changes

1. The changes are temporarily saved
2. Enable the Save button

Nodes table columns that can be sorted are noted with Balsamiq sort image/icons.  If one exists it means that the rows can be sorted ascending or descending.

####### Nodes Tab - Control/Entry Elements

######## Save Button
Location: Upper right of tab content above the Add button
The button is enabled if any changes are made to any values in the Nodes table.  Otherwise it is disabled.  When pressed it saves the updated nodes information.

######### Process
Event: Click

1. Save the changes made in the Nodes table to permanant storage
2. Disable the Save button

######## Delete Button 
Location: One for each row in the Nodes table far right
The button allows the user to delete the node so that it is no longer monitored.

######### Process
Event: Click

1. With some kind of popup confirm the user really wants to delete the node.
2. If the user confirms they want to delete

   2.1. Delete the node
      2.1.1 It should not be visible in the nodes list and no alerts should be handled for it
      2.1.2 Anything related to the node should be removed

######## Add Button 
Location: Located above the Nodes table to the right
The button allows the user to add a new node with default values to the Nodes table.

######### Process
Event: Click

1. Add a row below the last row in the Nodes table.

   1.1. Default values
      1.1.1. Mesh Node ID:  ##########
      1.1.2. Name: New Node
      1.1.2. Description: New Node
      1.1.3. Type:  Blank/not-selected
      1.1.4. Subscribed: Not checked

######## Nodes - Scrollbar
Location: Nodes table Scrollbar far right
Used to scroll the nodes in the table

######### Process
Event: Click/click and drag or scroll

1. Scroll the nodes in the table

##### WM-01 Node Screen

This is the screen for the WM-01 type.  This screen has a common header with a tab control containing a number of tabs.  The Dashboard tab is the default view shown when going to a node of this type.  The header display and control elements will be described and then the different tab display and control elements will be described.

###### Header Display Elements

These are the display elements at the top of the screen and are the same for all tabs.

####### Date/Time
Location: Upper Right Corner, line 1
This displays the current date and time that can be retrieved using the RTC.  The time displayed should be updated every minute.

####### Alert Status (Colored square Green, Red, or Yellow)
Location: Upper Left 2nd line to the left of the meshNodeID of the node (in parenthesis)
This displays the latest status color (in a box) for the node.  

####### meshNodeID (e.g. 34848484)
Location: Upper Left 2nd line to the right of the Alert Status
This displays the node's meshNodeID of the current node. The meshNodeID is pulled from the local config/memory node info.

####### Last Message Receiveed Date and Time  
Location: Upper Left 3rd line  
This displays the date and time of the last message received from the node.  This should be updated every minute.

###### Header Control/Entry Elements

These are the control/entry elements at the top of the screen and are the same for all tabs.

####### Home Button  
Location: Upper left corner  
This is the icon that looks like a little house.  
Takes the user directly to the CP-01 Dashboard screen.

######## Process
Event: Click

1. Go to the CP-01- Main Dashboard screen

####### Nodes - Ping Button  
Location: 3rd line far right  
Used to determine if the node is accessible by sending a ping to the associaed node.

######## Process
Event: Click

1. Send a Ping Request message (1) to the associaed node

Note: The node should respond with a Ping response thereby updating the Last Message Date/Time.

####### Tab headers
Each tab has it's own name (e.g. Dashboard, Rules, General Settings, Node Settings).  Selecting one of these takes the user to that tab.

######## Process
Event: Click on a tab header

1. Go to the appropriate General Settings tab

###### Dashboard Tab

####### Dashboard Tab - Display Elements

######## Alerts Table  
Location: In tab area under the Alerts label  
This displays a table for all alerts for the node.  It shows the following fields:

* Date/Time
* Name of the alert
* Alert value
* Description of the alert

######## Last Weather Update Received 
Location: The Tab area under the Alerts table
This displays the last date and time a Weather update was received.  This value is stored by the CP-01 node whenever it receives a weather message.  

######## Temperature 
Location: Last Weather Update Section - position 1
This displays the temperature received in the last weather message.   The view should look like some kind of range as well as the actual temperature number in Farenheit.  Pick the best LVGL option for displaying a temperature.  

This value should be updated every time the weather values have been updated for the associated node.

######## Pressure 
Location: Last Weather Update Section - position 2
This displays the pressure received in the last weather message.   The view should look like some kind of range as well as the actual pressure number in inHG.  Pick the best LVGL option for displaying a pressure.  

This value should be updated every time the weather values have been updated for the associated node.

######## Humidity 
Location: Last Weather Update Section - position 3
This displays the humidity received in the last weather message.   The view should look like some kind of range as well as the actual pressure number in percentage.  Pick the best LVGL option for displaying humidity percentage. pressure.  

This value should be updated every time the weather values have been updated for the associated node.

######## Wind Speed 
Location: Last Weather Update Section - position 4
This displays the wind speed received in the last weather message.   The view should look like some kind of range as well as the actual wind speed number in MPH.  Pick the best LVGL option for displaying wind speed MPH. pressure.  

This value should be updated every time the weather values have been updated for the associated node.

######## Rain 
Location: Last Weather Update Section - position 5
This displays the rain received in the last weather message.   The view should look like some kind of range as well as the actual rain number in inches per hour.  Pick the best LVGL option for displaying rain in inches per hours. 

This value should be updated every time the weather values have been updated for the associated node.

####### Dashboard Tab - Control/Entry Elements

######## Get Button
Location: Same line as Last Weather Update Received to the far right
Used to ask the node to send the weather report.  The response message from the node will force the weather figures to update.

######### Process
Event: Click

1. Send a WeatherReportRequest message (4) to the associated node.

Note: The node should send a WeatherReport message (5) thereby providing the latesty weather information.

######## Alerts Scrollbar
Location: To the right of the Alerts table
Used to scroll the entires in the Alerts table.  

######### Process
Event: Click/click and drag or scroll the Alerts table entries

######## Tab Scrollbar
Location: To the right
Used to scroll the entire tab content area.  This being put in to standardize entry type screens as well as prepare of additional settings.

######### Process
Event: Click/click and drag or scroll the tab content area


###### Rules Tab

####### Rules Tab Display Elements

The rules tab displays data related to the rules used to determine if/when alerts should activate. The data is displayed in the entry elements.

####### Rules Tab Control/Entry Elements

The rules tab displays data related to the rules used to determine if/when alerts should activate.  The data is pulled from the rules stored in permanant store for the associated node.

######## Save button
Location: Upper right of tab content area
If enabled saves any changes to permanant storage.

######### Process
Event: Click

1. All values are permanantly stored
2. Save button is disabled
3. Alert state is changed as needed

######## Disable All button
Location: Line below the "Below" "Above" column labels/to the right
Turns off/disables all On/Off switches

######### Process
Event: Click

1. All Enabled On/Off switches are turned off/disabled
2. State is stored temporarily
3. Save button is enabled

######## Enable All button
Location: Line below the "Below" "Above" column labels/to the right of the "Disable All" button
Turns on/enables all On/Off switches

######### Process
Event: Click

1. All Enabled On/Off switches are turned on/enabled
2. State is stored temporarily
3. Save button is enabled

######## Tab Scrollbar
Location: To the right
Used to scroll the entire tab content area.  This being put in to standardize entry type screens as well as prepare of additional settings.

######### Process
Event: Click/click and drag or scroll the tab content area

######## Temperature (Below)
Location: Temperature line/Below column
Number entry input.  Can be negative.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Save button is enabled

######## Temperature (Above)
Location: Temperature line/Above column
Number entry input.  Can be negative.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Save button is enabled

######## Temperature On/Off switch
Location: Temperatur line/Enabled column
On/Off switch

######### Process
Event: User turns on/off

1. State is temporarily saved
2. Save button is enabled

######## Pressure (Below)
Location: Pressure line/Below column
Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Save button is enabled

######## Pressure (Above)
Location: Pressure line/Below column
Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Save button is enabled

######## Pressure On/Off switch
Location: Pressure line/Enabled Column
On/Off switch

######### Process
Event: User turns on/off

1. State is temporarily saved
2. Save button is enabled

######## Humidity (Below)
Location: Hunidity line/Below column
Percentage Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Save button is enabled

######## Humidity (Above)
Location: Humidity line /Above column
Percentage Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Save button is enabled

######## Humidity On/Off switch
Location: Humidity line/Enabled Column
On/Off switch

######### Process
Event: User turns on/off

1. State is temporarily saved
2. Save button is enabled

######## Wind Speed (Below)
Location: Wind Speed line/Below column
Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Save button is enabled

######## Wind Speed (Above)
Location: Wind Speed line/Above column
Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Save button is enabled

######## Wind Speed On/Off switch
Location: Wind Speed line/Enabled column
On/Off switch

######### Process
Event: User turns on/off

1. State is temporarily saved
2. Save button is enabled

######## Rain (Below)
Location: Rain line/Below column
Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Save button is enabled

######## Rain (Above)
Location: Rain line/Above column
Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Save button is enabled

######## Rain On/Off switch
Location: Rain line/Enabled column
On/Off switch

######### Process
Event: User turns on/off

1. State is temporarily saved
2. Save button is enabled


###### General Settings Tab
The General Settings Tab allows the user to update general information about the node and to subscribe/unsubscribe.


####### General Settings Tab Display Elements

######## Subscription Last Action Date/Time
Location: In tab content,to the right of the "Last Action Date/Time" label.
Shows the last action and date/time of the action.  This could either be a subscription or an unsubscription.


####### General Settings Tab Control/Entry Elements

######## Save button
Location: Upper right of tab content area
If enabled saves any changes to permanant storage.

######### Process
Event: Click

1. All values are permanantly stored
2. Save button is disabled
3. Alert state is changed as needed


######## Tab Scrollbar
Location: To the right
Used to scroll the entire tab content area.  This being put in to standardize entry type screens as well as prepare of additional settings.

######### Process
Event: Click/click and drag or scroll the tab content area


######## Mesh Node ID Entry
Location: In tab content, next to the "Mesh Node ID:" label
Allows the user to enter the meshNodeID used to send/receive messages from the node.

######### Process
Event: Click

1. Value is temporarily stored
2. Save button is enabled

######## Name Entry
Location: In tab content, next to the "Name:" label
Allows the user to enter the name of the node.

######### Process
Event: Click

1. Value is temporarily stored
2. Save button is enabled


######## Description Entry
Location: In tab content, next to the "Description:" label
Allows the user to enter the description of the node.

######### Process
Event: Click

1. Value is temporarily stored
2. Save button is enabled


######## Subscribe Button
Location: In tab content, under the "Last Action Date/Time:" Label, to the left of the Unsubscribe buttonn
Allows the user to send a subscribe message to the associated node.

######### Process
Event: Click

1. A subscribe message is sent to the node


######## Unsubscribe Button
Location: In tab content, under the "Last Action Date/Time:" Label, to the right of the Subscribe buttonn
Allows the user to send an unsubscribe message to the associated node.

######### Process
Event: Click

1. An unsubscribe message is sent to the node






###### Node Settings Tab
The Node Settings Tab allows the user to get and set settings used by the node.  The user would normally follow the following process:

1. User clicks the Get button
2. A GetSettings message is sent to the node
3. The node sends a GetSettingsReport message to this CP-01 (this node)
4. The Node Settings values are updated on the screen and the Set button is enabled.
5. The user updates the values
6. The user clicks the Set button
7. A setSettings message is sent to the node with the updated values




####### Node Settings Tab Display Elements

None


####### Node Settings Tab Control/Entry Elements
The settings on this tab are blank until the user does a Get.  The Set button is disabled until all the values are entered by the user or the Get fills them and the user has changed them.

######## Get Button
Location: In tab content, at the top right to the left of the Set button
Allows the user to send a get settings message to the associated node.  This will allow you to see the latest settings.

######### Process
Event: Click

1. A Get settings message is sent to the node


######## Set Button
Location: In tab content, at the top right to the right of the Get button
Allows the user to send a set settings message to the associated node.  This will allow you to send the updated settings to the node.  This done if the Set button is enabled.

######### Process
Event: Click

1. A Set settings message is sent to the node


######## Environment Sampling Seconds
Location: In tab content, at the right of the "Environment Sampling" label
Allows the user to enter the number of seconds to wait between the node sampling the weather.

######### Process
Event: The user updates the value

1. The value is temporarily stored
2. The Set button is enabled if there are values for all fields

######## Environment Report Minutes
Location: In tab content, at the right of the "Environment Report" label
Allows the user to enter the number of minutes to wait between the node sending the weather report.

######### Process
Event: The user updates the value

1. The value is temporarily stored
2. The Set button is enabled if there are values for all fields.

######## Environment Report Enabled
Location: In tab content, at the right of the "Environment Report Label" label
Allows the user to enable/disable the Environment Report.  When sent this will let the node know if it should send weather reports.

######### Process
Event: The user enables/disables

1. The value is temporarily stored
2. The Set button is enabled if there are values for all fields.


######## Disable All button
Location: Line below the "Below" "Above" column labels/to the right
Turns off/disables all On/Off switches

######### Process
Event: Click

1. All Enabled On/Off switches are turned off/disabled
2. State is stored temporarily
3. Set button is enabled

######## Enable All button
Location: Line below the "Below" "Above" column labels/to the right of the "Disable All" button
Turns on/enables all On/Off switches

######### Process
Event: Click

1. All Enabled On/Off switches are turned on/enabled
2. State is stored temporarily
3. Set button is enabled

######## Tab Scrollbar
Location: To the right
Used to scroll the entire tab content area.  This being put in to standardize entry type screens as well as prepare of additional settings.

######### Process
Event: Click/click and drag or scroll the tab content area

######## Temperature (Below)
Location: Temperature line/Below column
Number entry input.  Can be negative.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Set button is enabled

######## Temperature (Above)
Location: Temperature line/Above column
Number entry input.  Can be negative.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Set button is enabled

######## Temperature On/Off switch
Location: Temperatur line/Enabled column
On/Off switch

######### Process
Event: User turns on/off

1. State is temporarily saved
2. Set button is enabled

######## Pressure (Below)
Location: Pressure line/Below column
Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Set button is enabled

######## Pressure (Above)
Location: Pressure line/Below column
Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Set button is enabled

######## Pressure On/Off switch
Location: Pressure line/Enabled Column
On/Off switch

######### Process
Event: User turns on/off

1. State is temporarily saved
2. Set button is enabled

######## Humidity (Below)
Location: Hunidity line/Below column
Percentage Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Set button is enabled

######## Humidity (Above)
Location: Humidity line /Above column
Percentage Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Set button is enabled

######## Humidity On/Off switch
Location: Humidity line/Enabled Column
On/Off switch

######### Process
Event: User turns on/off

1. State is temporarily saved
2. Set button is enabled

######## Wind Speed (Below)
Location: Wind Speed line/Below column
Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Set button is enabled

######## Wind Speed (Above)
Location: Wind Speed line/Above column
Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Set button is enabled

######## Wind Speed On/Off switch
Location: Wind Speed line/Enabled column
On/Off switch

######### Process
Event: User turns on/off

1. State is temporarily saved
2. Set button is enabled

######## Rain (Below)
Location: Rain line/Below column
Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Set button is enabled

######## Rain (Above)
Location: Rain line/Above column
Number entry input.  Can only be positive.

######### Process
Event: User enters number

1. Data is temporarily saved
2. Set button is enabled

######## Rain On/Off switch
Location: Rain line/Enabled column
On/Off switch

######### Process
Event: User turns on/off

1. State is temporarily saved
2. Set button is enabled

#### Processes

##### WeatherReport Message Received
This process runs when a WeatherReport message has been received from a node

###### Steps
1. Determine the source node meshNodeID
2. Update the weather info related to the from node
3. Update the appropriate screens
4. Update the last message received date/time for the from node
5. Update the last weatherreport message received for the from node
6. Permanantly store the appropriate information

##### PingRequestReponse Message Received
This process runs when a PingRequestResponse message has been received from a node

###### Steps
1. Determine the source node meshNodeID
3. Update the apporpriate screens
4. Update the last message received date/time for the from node
5. Permanantly store the appropriate information


##### GetSettingsResonse Message Received
This process runs when a GetSettingsResponse message has been received from a node

###### Steps
1. Determine the source node meshNodeID
2. Update the settings info related to the from node
3. Update the appropriate screens
4. Update the last message received date/time for the from node
5. Permanantly store the appropriate information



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
