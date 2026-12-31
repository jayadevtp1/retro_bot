---
title: "Desktop Bot"
github: "https://github.com/jayadevtp1/retro_bot/"
description: "A mini AI companion robot that sits on my desk. It has an animated face, a rotating head that turns and dances, and built-in voice so I can chat. A front eye cam to see me."
created_at: "2026-11-21"
total_time: "24h 54m"




---

# November 21, 2026: Desktop Bot Concept in Blender
<!-- fabricate:entry 3582 -->

Initially i converted my Desktop Bot Concept/idea in Blender




The main design idea of the bot is from the m5stackchan ai desktop bot and an old crt monitor.
The size of 66mm x 60mm x 60mm with a 2 inch lcd display.I thing that will be nice for this . 
A small cam a the top-center or bottom-center of the front . Some eye movements, clock ui and temperature.. etc are some main features in the display part.




![](https://fabricate.hackclub-assets.com/c6f7a8b666fe96907ad0dd7ce2bbe19becdcecd7f7ee882b3c92a7391440e085/image-png/87.png)

**Total time spent: 4h**

# November 23, 2026: Schematic completed
<!-- fabricate:entry 3748 -->

Completed schematic diagram 




I wired the esp32 module , mpu6050, max98357,1nmp441 ..etc . The capacitive toch pad and new modules if wanted then I will connect that to the headers i attached . That is the real reason for adding the headers.




![](https://fabricate.hackclub-assets.com/b7fcb3499c7044f8d4e18a25f7d5fc202071e3e6366b76f3a5375e59d243a494/image-png/89.png)

**Total time spent: 3h**

# November 23, 2026 (entry 2): Routed the PCB
<!-- fabricate:entry 3758 -->

While doing the PCB routing i noticed that the mic module must not place with the PCB that i think it will affect the voice quality so I place a 6 pin header in the PCB without editing the schematic diagram. I think due to the PCB size i think I want to increase the size of the case .
.




![](https://fabricate.hackclub-assets.com/d9481a45794cb687a97fe0e825a291ac71874b41351a1f7b910329aa0ff9c425/image-png/93.png)

**Total time spent: 3h**

# November 24, 2026: Bot Body Updation
<!-- fabricate:entry 3811 -->

Bot body updated based on display and PCB size and added display holding and PCB holding space . 
Esp32 programing port and attach a antenna for fancy. The RGB LED is placed on the top .While building the case i think that i forgot to add battery and battery charging circuits.




![](https://fabricate.hackclub-assets.com/7e185daa3959a240fb1a2687434444d044646d7e5db5f73abfbb42f96267ba45/image-png/95.png)
![](https://fabricate.hackclub-assets.com/0a386948734704f9e5c2a45bda477eb8831e215c5aeedd401c65cc24df6a1e5c/image-png/97.png)
![](https://fabricate.hackclub-assets.com/7323b2d8608d52fa3c4ca1e35ab7af89a86d3f5b4b3f31467c3c97804b3ddd08/image-png/98.png)

**Total time spent: 2h**

# November 24, 2026 (entry 2): Added Battery charging
<!-- fabricate:entry 3828 -->

Added TP4056 Battery charging circuits and Some unnoticed error in the schematic and edited PCB rooting .
Created a bom file based the PCB. I use robu.in for purchasing item

![](https://fabricate.hackclub-assets.com/8e8d7a33dc809bff701840a2120afb647fd8ded76e65673900e4c27c6af602d1/image-png/100.png)
![](https://fabricate.hackclub-assets.com/4dfa661317567e6ced6e8f4a506938269546bb222e2c73b95c5e03839d5870f3/image-png/107.png)

**Total time spent: 2h 30m**

# November 25, 2026: Edited the case
<!-- fabricate:entry 3887 -->

Added some bass reflex vent on the both sides of the the model for mic and speaker . The all parts are connected to the PCB using jumper wire or normal wires so I didn't give exact space for other components like speaker,battery and mic.

![](https://fabricate.hackclub-assets.com/ebb143078ad13698b2849b70c2c2231d42fa5b0bc35b12bccbee79f9cf8205f0/image-png/105.png)

**Total time spent: 1h**

# December 2, 2026: Firmware
<!-- fabricate:entry 4370 -->

Found some issues in issue in pcb solved that and create a Arduino Firmware for my desktop bot. Add my custom library, gemini ai voice assistant,text to speech ... Like that features.
## Retro bot
| # | Feature | What it does |
|---:|---|---|
| 1 | Virtual pet | Animated eyes, expressions, blinking, idle gaze and tilt-responsive gaze |
| 2 | AI voice assistant | Conversational answers through Gemini |
| 3 | Voice recognition | Capture spoken requests from INMP441 |
| 4 | Text-to-speech | Play spoken Gemini responses on MAX98357A and speaker |
| 5 | Pomodoro timer | 25/5, 50/10 and 15/3 profiles, pause/resume, completion and saved profile/session count |
| 6 | Health coach | Sitting/standing/movement reminders |
| 7 | Exercise coach | Guided exercise routines and countdowns |
| 8 | Calm SOS | Timed breathing session |
| 9 | Weather | Internet weather display and questions |
| 10 | Clock | NTP time/date |
| 11 | RGB expressions | J5 RGB LED indicates pet moods |
| 12 | Motion detection | MPU6050 tilt gaze and large-motion surprise expression |
| 13 | PC integration | Control Windows applications |
| 14 | PC screenshot AI | Ask Gemini about a PC screenshot |
| 15 | Reminders | Timed task notifications |
| 16 | Persistent memory | Save notes and preferences |
| 17 | Battery monitoring | Percentage and charging status |
| 18 | Power management | Dim, sleep and battery-saving modes |
| 19 | Settings | Configure brightness, volume and behavior |
| 20 | OTA updates | Wireless firmware update over Wi-Fi |

![](https://fabricate.hackclub-assets.com/9259fbc66a910d29ec27746875235b94e2db0f55a3b231271c7e1307a9521233/image-png/106.png)

**Total time spent: 3h 30m**

# December 5, 2026: Reorganize CAD and manufacturing files
<!-- fabricate:entry 4779 -->

Reorganize CAD and manufacturing files correctly added . 
Request changes have been done without modifying the actual PCB and firmware .
Created a manufacturing folder for Gerber and stl for PCB manufacturing and  3d printing.

![](https://fabricate.hackclub-assets.com/d36c54bc68fa992e9a1390d7ee917e26c1054bec4bb2533ef907ec5851535e55/image-png/109.png)

**Total time spent: 18m**

# December 8, 2026: Schematic cleanup and some changes in pcb
<!-- fabricate:entry 5177 -->

Schematic cleanup and some changes in pcb done that tell by the reviewer 
 Gound is replace by gnd 
Make the layout much cleaner version and net labelling 
Solve all other errrors

![](https://fabricate.hackclub-assets.com/03989a046531304dd8b4da006004c8aba00b2337bd7915e45716d26d10349f10/image-png/image.png)

**Total time spent: 1h 30m**

# December 12, 2026: Changes
<!-- fabricate:entry 5992 -->

Changes that tell by the reviewer has done . Correctly placed the esp32 and upaded the footprint of  TLV75801PDBV and usb c. Add a 2 pin jst connector  for the battery . Remove unwanted 1 pin connector.


![](https://fabricate.hackclub-assets.com/5745fc8fce169d7908aed3707ba0318d4f84e4839f41bb51e4f0900ed7a950d9/image-png/image.png)

**Total time spent: 18m**

# December 15, 2026: Larger traces and Load sharing
<!-- fabricate:entry 6356 -->

Add larger traces for  5VUSB, BAT+, BAT-, 3V3 and Load Sharing circuit and a switch to turn off.
Changes are done that requested by the reviewer. J4 pins 4 ,5 and 6 are not needed for the lcd screen.

![](https://fabricate.hackclub-assets.com/b7fb76b80eea10771037bbc9ce983c72c27cad98ae664ef4cb660afbe90b304c/image-png/image.png)

**Total time spent: 1h 30m**

# December 21, 2026: Reviewer suggested changes done
<!-- fabricate:entry 7197 -->

I've completed the changes suggested by the reviewer added decoupling capacitors to U3 and U5, and lowered the LDO feedback resistors to 100k and 20k.
 

![](https://fabricate.hackclub-assets.com/5bcb807a418033a07e4e97a64b64aa36a083c5c21c7595f6b3c3e897938c0fad/image-png/image.png)

**Total time spent: 30m**

# December 21, 2026 (entry 2): Connection errror
<!-- fabricate:entry 7273 -->

changes suggested by the reviewer added . There happened a unidentified connection error in U6 pin 9 solved that in schematic and updated the PCB and Gerber .

![](https://fabricate.hackclub-assets.com/149ad1772c49030e982bfbd16e746e6fdad85ebe38df1230b30f689712a75fad/image-jpeg/143.jpg)

**Total time spent: 18m**

# December 30, 2026: Unnoticed Error
<!-- fabricate:entry 8557 -->

![](https://fabricate.hackclub-assets.com/02bf1b729e5133202dbb4e612dd969d2111aab5c4d422f7bf398d336be7391b3/image-png/image.png)
Solve the problem that suggested by the reviewer . And maded so changes in schematic and bom also. I think now it is fine. The pullup resistor in esp32 is also there .

**Total time spent: 1h**

# December 31, 2026: Solved all DRC and ERC error
<!-- fabricate:entry 8631 -->

Solved all DRC and ERC error in the PCB .Changes the minimum thickness of all wire to 0.2mm  that was my major issues.In ERC pwr_flag is not add ... .

![](https://fabricate.hackclub-assets.com/7d1c14465d20bcc724dcbc871303ce4c55030a77b9410b9014c30ff22678d562/image-jpeg/152.jpg)

**Total time spent: 30m**
