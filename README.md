Smart Home Controller – Embedded Systems



Overview



The Smart Home Controller is an embedded home automation system developed using an Arduino UNO. It integrates multiple sensors and user controls to monitor a room and automatically control simulated household appliances.



The system uses a PIR motion sensor, LDR light sensor, DHT22 temperature/humidity sensor, manual switches, LCD display, LEDs, and a buzzer.



The project demonstrates practical Embedded Systems concepts including sensor interfacing, GPIO, ADC, I2C communication, threshold-based decision making, automation, manual override, security monitoring, and actuator control.



The complete system has been implemented and tested using Wokwi virtual simulation. The same design can be adapted for real Arduino hardware using low-voltage loads.



«Safety: LEDs are used as simulated appliances for this student project. Mains-voltage appliances should not be connected directly to the Arduino or breadboard.»



\---



Problem Statement



Traditional household appliances often require manual operation. This can lead to:



\- Unnecessary electricity consumption

\- Appliances being left ON

\- Lack of automatic environmental control

\- Limited security monitoring

\- Poor visibility of system status



This project addresses these problems by using sensors and a microcontroller to automatically monitor the environment and control simulated appliances.



\---



Objectives



The main objectives of the project are:



1\. Detect human motion using a PIR sensor.

2\. Detect room brightness using an LDR.

3\. Measure temperature and humidity using a DHT22.

4\. Automatically control a simulated room light.

5\. Automatically control a simulated fan.

6\. Implement temperature hysteresis.

7\. Implement a security alarm system.

8\. Provide manual override functionality.

9\. Display system status on an I2C LCD.

10\. Provide Serial Monitor debugging information.

11\. Validate the system using virtual simulation.

12\. Document the complete project for GitHub and placement purposes.



\---



Features



\- PIR-based motion detection

\- LDR-based room brightness detection

\- Automatic light control

\- Temperature-based fan control

\- Fan hysteresis

\- Security mode

\- Intruder detection

\- Buzzer alarm

\- Red security LED

\- Green status LED

\- Manual light control

\- Manual fan control

\- Manual override mode

\- LCD1602 I2C display

\- Serial Monitor output

\- Wokwi virtual simulation

\- Modular embedded control logic

\- Safe low-voltage demonstration



\---



Industry Relevance



The concepts demonstrated in this project are commonly applicable to:



\- Smart homes

\- Smart buildings

\- Offices

\- Hotels

\- Hospitals

\- Shopping malls

\- Building Management Systems

\- Industrial automation

\- Energy management systems

\- Security systems



Business Value



Smart automation systems can provide:



\- Energy savings

\- Improved convenience

\- Better safety

\- Reduced electricity wastage

\- Centralized monitoring

\- Automated decision making

\- Security monitoring

\- Improved user experience



\---



Career Relevance



This project demonstrates skills relevant to:



Embedded Systems Engineer



\- Microcontroller programming

\- GPIO

\- ADC

\- Sensor interfacing

\- Embedded control logic



Firmware Engineer



\- Embedded C/C++

\- Hardware-software integration

\- State-based control

\- Debugging



IoT Engineer



\- Sensor data acquisition

\- Automated control

\- Expandable ESP32 architecture



Electronics Engineer



\- Circuit interfacing

\- Sensors

\- Actuators

\- Digital and analog signals



Automation Engineer



\- Threshold-based automation

\- Control logic

\- Manual override

\- Safety logic



\---



Hardware Components



Component| Purpose| Interface

Arduino UNO| Main controller| Microcontroller

PIR Sensor| Motion detection| Digital Input

LDR Module| Light detection| Analog Input

DHT22| Temperature \& humidity| Digital

LED| Simulated room light| Digital Output

LED| Simulated fan| Digital Output

Red LED| Security alert| Digital Output

Green LED| System status| Digital Output

Buzzer| Security alarm| Digital Output

Push Buttons| Manual controls| Digital Input

LCD1602 I2C| Status display| I2C

Resistors| LED protection| Passive

Breadboard| Prototyping| Hardware

Jumper Wires| Connections| Hardware



\---



Technologies Used



\- Arduino UNO

\- Embedded C/C++

\- Arduino IDE

\- Wokwi

\- PIR Sensor

\- LDR

\- DHT22

\- LCD1602 I2C

\- GPIO

\- ADC

\- I2C

\- Serial Communication

\- Git

\- GitHub



\---



Embedded Systems Concepts



Microcontroller



The Arduino UNO acts as the central controller. It continuously reads sensor inputs, processes them using programmed control logic, and generates output signals.



GPIO



GPIO pins are used for digital sensors, switches, LEDs, and the buzzer.



Digital Input



Digital inputs are used for:



\- PIR motion sensor

\- Manual mode button

\- Light button

\- Fan button

\- Security mode button



Digital Output



Digital outputs control:



\- Room light LED

\- Fan LED

\- Buzzer

\- Red security LED

\- Green status LED



Analog Input



The LDR provides an analog value that represents the detected light level.



ADC



The Arduino ADC converts the analog LDR signal into a numerical value that can be compared with a programmed threshold.



I2C



The LCD uses I2C communication through SDA and SCL.



Serial Communication



The Serial Monitor is used for debugging and observing sensor values and system states.



Hysteresis



The fan uses separate ON and OFF temperature thresholds to prevent rapid switching.



\---



System Architecture



&#x20;             ENVIRONMENT / USER

&#x20;                     |

&#x20;       +-------------+-------------+

&#x20;       |             |             |

&#x20;      PIR           LDR          DHT22

&#x20;       |             |             |

&#x20;       +-------------+-------------+

&#x20;                     |

&#x20;             Manual Switches

&#x20;                     |

&#x20;             Security Switch

&#x20;                     |

&#x20;                     v

&#x20;             +---------------+

&#x20;             |  Arduino UNO  |

&#x20;             | Microcontroller|

&#x20;             +---------------+

&#x20;                     |

&#x20;                     v

&#x20;             Control Algorithm

&#x20;                     |

&#x20;         +-----------+-----------+

&#x20;         |           |           |

&#x20;         v           v           v

&#x20;       LIGHT        FAN       SECURITY

&#x20;         |           |           |

&#x20;         v           v           v

&#x20;       LED          LED       Buzzer

&#x20;                              Red LED

&#x20;                     |

&#x20;                     v

&#x20;                LCD Display

&#x20;                     |

&#x20;                     v

&#x20;               Serial Monitor



\---



Control Workflow



Environmental / User Inputs

&#x20;           |

&#x20;           v

&#x20;     Sensors \& Switches

&#x20;           |

&#x20;           v

&#x20;      Microcontroller

&#x20;           |

&#x20;           v

&#x20;    Embedded Control Logic

&#x20;           |

&#x20;           v

&#x20;      Decision Making

&#x20;           |

&#x20;           v

&#x20;     Actuator Outputs

&#x20;           |

&#x20;     +-----+-----+------+

&#x20;     |           |      |

&#x20;   Light        Fan   Security

&#x20;     |           |      |

&#x20;     +-----------+------+

&#x20;           |

&#x20;           v

&#x20;      LCD / Serial



\---



Pin Configuration



Arduino Pin| Device

D2| DHT22 DATA

D3| PIR OUT

D4| Manual Mode Button

D5| Manual Light Button

D6| Manual Fan Button

D7| Security Mode Button

D8| Room Light LED

D9| Fan LED

D10| Buzzer

D11| Red Security LED

D12| Green Status LED

A0| LDR A0

A4| LCD SDA

A5| LCD SCL

5V| Sensor/LCD Power

GND| Common Ground



\---



Circuit Connections



PIR Sensor



PIR VCC  -> Arduino 5V

PIR GND  -> Arduino GND

PIR OUT  -> Arduino D3



When motion is detected, the PIR output becomes HIGH.



\---



LDR Module



The LDR module used in the project has:



VCC

GND

A0

D0



Connections:



LDR VCC -> Arduino 5V

LDR GND -> Arduino GND

LDR A0  -> Arduino A0



The analog A0 output is used by the program.



The D0 output is not required because the Arduino determines the room condition using its own threshold.



\---



DHT22



DHT22 VCC  -> Arduino 5V

DHT22 GND  -> Arduino GND

DHT22 DATA -> Arduino D2



The DHT22 provides:



\- Temperature

\- Humidity



\---



Simulated Room Light



Arduino D8 -> LED -> Resistor -> GND



The LED represents the room light.



\---



Simulated Fan



Arduino D9 -> LED -> Resistor -> GND



The LED represents the fan.



\---



Buzzer



Arduino D10 -> Buzzer



The buzzer activates during an intrusion.



\---



Security LED



Arduino D11 -> Red LED -> Resistor -> GND



The red LED indicates an intrusion alert.



\---



Status LED



Arduino D12 -> Green LED -> Resistor -> GND



The green LED indicates normal system operation.



\---



LCD1602 I2C



LCD VCC -> Arduino 5V

LCD GND -> Arduino GND

LCD SDA -> Arduino A4

LCD SCL -> Arduino A5



\---



Automation Logic



Automatic Light



The light turns ON when:



Motion = DETECTED

AND

Room = DARK



The light turns OFF when motion is absent after the configured timeout.



\---



Automatic Fan



The fan turns ON when:



Temperature >= 30°C



The fan turns OFF when:



Temperature <= 28°C



The difference between the ON and OFF thresholds provides hysteresis.



\---



Security System



When:



Security Mode = ON

AND

Motion = DETECTED



the system activates:



Buzzer = ON

Red LED = ON

LCD = INTRUDER ALERT



\---



Manual Override



When:



Manual Mode = ON



the user can manually control the light and fan.



\---



Control Priority



The project follows this control priority:



Security Monitoring

&#x20;       |

&#x20;       v

Manual Override

&#x20;       |

&#x20;       v

Automatic Control



Security monitoring remains active independently of normal appliance control.



\---



Thresholds



Parameter| Threshold| Result

LDR| Below configured threshold| DARK

LDR| Above configured threshold| BRIGHT

Temperature| >= 30°C| Fan ON

Temperature| <= 28°C| Fan OFF

PIR| HIGH| Motion Detected

Security + PIR| Security ON + Motion| Alarm ON



The LDR threshold can be calibrated according to the actual sensor and environment.



\---



Testing



The system was tested using virtual simulation.



Test ID| Input| Expected Output

TC01| Bright + No Motion| Light OFF

TC02| Bright + Motion| Light OFF

TC03| Dark + No Motion| Light OFF

TC04| Dark + Motion| Light ON

TC05| Temperature 31°C| Fan ON

TC06| Temperature 27°C| Fan OFF

TC07| Security OFF + Motion| Alarm OFF

TC08| Security ON + Motion| Alarm ON

TC09| Manual Light ON| Light ON

TC10| Manual Fan ON| Fan ON

TC11| Manual Mode ON| Manual control active

TC12| Manual Mode OFF| Automatic control active

TC13| Rapid temperature changes| Stable fan control

TC14| System restart| Safe initialization



\---



Demonstration Scenarios



Scenario 1 – Bright Room + No Motion



Room = BRIGHT

Motion = NONE



Expected:



Light = OFF

Security = SAFE



\---



Scenario 2 – Dark Room + Motion



Room = DARK

Motion = DETECTED



Expected:



Light = ON



\---



Scenario 3 – High Temperature



Temperature = 31°C



Expected:



Fan = ON



\---



Scenario 4 – Normal Temperature



Temperature = 27°C



Expected:



Fan = OFF



\---



Scenario 5 – Security + Motion



Security = ON

Motion = DETECTED



Expected:



Buzzer = ON

Red LED = ON

LCD = INTRUDER ALERT



\---



Scenario 6 – Manual Override



Manual Mode = ON



Expected:



User controls Light/Fan manually



\---



Sample Serial Monitor Output



================================

SMART HOME CONTROLLER

System Started

================================



Manual Mode: OFF

Manual Light: OFF

Manual Fan: OFF

Security Mode: OFF

\--------------------------------

Temperature: 24.0 C

Humidity: 40.0 %

LDR Value: 250

Room: DARK

Motion: NONE

Light: OFF

Fan: OFF

Security: SAFE

Manual Mode: OFF

Alarm: OFF



During motion:



Temperature: 24.0 C

Humidity: 40.0 %

LDR Value: 250

Room: DARK

Motion: DETECTED

Light: ON

Fan: OFF

Security: SAFE

Manual Mode: OFF

Alarm: OFF



During an intrusion:



Temperature: 24.0 C

Humidity: 40.0 %

LDR Value: 250

Room: DARK

Motion: DETECTED

Light: ON

Fan: OFF

Security: ARMED

Manual Mode: OFF

Alarm: ACTIVE



\---



LCD Display



Normal operation may display:



T:24.0C L:OFF

F:OFF SAFE



During an intrusion:



INTRUDER ALERT

MOTION DETECTED



\---



Virtual Simulation



The project was implemented and tested using Wokwi.



The simulation includes:



\- Arduino UNO

\- PIR sensor

\- LDR

\- DHT22

\- LEDs

\- Buzzer

\- LCD

\- Push buttons



Simulation Procedure



1\. Open the Wokwi project.

2\. Start the simulation.

3\. Open the Serial Monitor.

4\. Change the LDR/light condition.

5\. Trigger the PIR sensor.

6\. Verify automatic lighting.

7\. Increase the DHT22 temperature.

8\. Verify fan activation.

9\. Enable security mode.

10\. Trigger motion.

11\. Verify buzzer and red LED.

12\. Enable manual mode.

13\. Test manual light and fan control.



\---



Real Hardware Implementation



The circuit can be implemented using an Arduino UNO and the same sensors.



Recommended physical components:



\- Arduino UNO

\- PIR sensor

\- LDR module

\- DHT22

\- LEDs

\- Buzzer

\- LCD1602 I2C

\- Push buttons

\- Resistors

\- Breadboard

\- Jumper wires



For safe student testing, LEDs should be used as appliance representations.



For actual mains appliance control, appropriate isolated and correctly rated switching hardware and electrical safety procedures are required.



\---



Project Structure



Smart-Home-Controller-Embedded-System/

│

├── src/

│

├── arduino\_code/

│   └── smart\_home\_controller.ino

│

├── simulation/

│   ├── sketch.ino

│   ├── diagram.json

│   └── libraries.txt

│

├── circuit\_diagram/

│

├── test\_cases/

│   └── test\_results.md

│

├── outputs/

│

├── screenshots/

│

├── reports/

│   └── Smart\_Home\_Controller\_Project\_Report.md

│

├── docs/

│

├── README.md

│

└── .gitignore



\---



Folder Description



Folder| Purpose

"src/"| Additional source modules

"arduino\_code/"| Final Arduino firmware

"simulation/"| Wokwi simulation files

"circuit\_diagram/"| Circuit diagrams

"test\_cases/"| Testing documentation

"outputs/"| Generated outputs

"screenshots/"| Project evidence

"reports/"| Project report

"docs/"| Technical documentation



\---



How to Run



Arduino IDE



1\. Install Arduino IDE.

2\. Connect the Arduino UNO.

3\. Open "arduino\_code/smart\_home\_controller.ino".

4\. Install the required libraries.

5\. Select Arduino UNO as the board.

6\. Select the correct COM port.

7\. Compile the program.

8\. Upload the program.

9\. Open Serial Monitor.

10\. Test the sensors and controls.



\---



Wokwi



🔗 "https://wokwi.com/projects/472493523014072321" (https://wokwi.com/projects/472493523014072321)



1\. Open the Wokwi project.

2\. Open the Arduino simulation.

3\. Verify all connections.

4\. Open the code.

5\. Start the simulation.

6\. Open Serial Monitor.

7\. Change sensor values.

8\. Test each automation rule.

9\. Capture screenshots of important states.



\---



Required Libraries



The project uses libraries for:



DHT sensor

LiquidCrystal I2C



The Wokwi project contains the required library configuration.



\---



Debugging



PIR not detecting motion



Check:



\- VCC

\- GND

\- OUT connection

\- Arduino pin configuration



LDR behaving incorrectly



Check:



\- VCC

\- GND

\- A0

\- ADC reading

\- Darkness threshold



DHT22 error



Check:



\- DATA pin

\- VCC

\- GND

\- Correct DHT library

\- Sensor reading interval



LCD not displaying



Check:



\- SDA

\- SCL

\- VCC

\- GND

\- I2C address

\- LiquidCrystal I2C library



Buzzer not working



Check:



\- Buzzer connection

\- Arduino D10

\- Security mode

\- Motion detection



\---



Project Results



The system successfully demonstrates:



\- Motion detection

\- Analog light sensing

\- Temperature monitoring

\- Automatic lighting

\- Temperature-based fan control

\- Fan hysteresis

\- Security monitoring

\- Intrusion alert

\- Manual override

\- LCD status monitoring

\- Serial debugging

\- Virtual hardware simulation



\---



Limitations



\- Primary validation was performed through virtual simulation.

\- LEDs are used instead of actual household appliances.

\- Cloud connectivity is not currently implemented.

\- Mobile control is not included.

\- Energy monitoring is not included.

\- Real-world sensor thresholds may require calibration.

\- The current implementation is based on Arduino UNO.



\---



Future Improvements



The project can be upgraded with:



\- ESP32

\- Wi-Fi connectivity

\- MQTT

\- Mobile application

\- Web dashboard

\- Cloud monitoring

\- Push notifications

\- Energy monitoring

\- Smart energy meter

\- Voice control

\- Google Home/Alexa integration

\- Multi-room automation

\- Appliance scheduling

\- Real-time clock

\- EEPROM configuration

\- OTA firmware updates

\- PWM-based fan speed control



\---



Development Roadmap



Day 1  -> Project Setup \& Architecture

Day 2  -> PIR Motion Detection

Day 3  -> LDR Automatic Lighting

Day 4  -> Temperature Fan Control

Day 5  -> Security Alarm

Day 6  -> Manual Override \& LCD

Day 7  -> Complete Integration

Day 8  -> Simulation \& Testing

Day 9  -> Documentation \& GitHub



\---



Suggested Git Commit History



Initial Smart Home Controller project

Add PIR motion detection

Implement LDR based automatic lighting

Add temperature based fan control

Implement fan hysteresis

Implement security alert system

Add manual override functionality

Add LCD status display

Complete smart home simulation

Add testing results

Add project documentation



\---



Learning Outcomes



This project provided practical experience with:



\- Embedded C/C++

\- Arduino programming

\- Microcontrollers

\- GPIO

\- Digital input/output

\- Analog input

\- ADC

\- PIR interfacing

\- LDR interfacing

\- DHT22 interfacing

\- I2C communication

\- LCD interfacing

\- Actuator control

\- Threshold logic

\- Hysteresis

\- Manual override

\- Security logic

\- Serial debugging

\- Virtual simulation

\- Testing

\- Git

\- GitHub documentation



\---



Interview Explanation



Short Project Explanation



«I developed a Smart Home Controller using an Arduino UNO that integrates PIR, LDR, and DHT22 sensors. The system automatically controls a simulated room light based on motion and brightness, controls a simulated fan based on temperature using hysteresis, and activates a security alarm when motion is detected while security mode is enabled. I also implemented manual override controls, an I2C LCD for status monitoring, and Serial Monitor debugging. The complete control system was validated using Wokwi virtual simulation.»



\---



Applications



The project architecture can be extended to:



\- Smart homes

\- Smart offices

\- Hotels

\- Hospitals

\- Smart classrooms

\- Building automation

\- Industrial monitoring

\- Security systems

\- Energy management



\---



Advantages



\- Automatic operation

\- Reduced energy wastage

\- Improved convenience

\- Motion-based control

\- Temperature-based control

\- Security monitoring

\- Manual control option

\- Centralized status display

\- Low-cost prototype

\- Easy to expand



\---



Conclusion



The Smart Home Controller demonstrates how sensors, a microcontroller, embedded control logic, and actuators can be integrated to create a practical automation system.



The project combines environmental sensing, automatic decision-making, manual user control, security monitoring, and real-time status display.



Although the primary validation was performed using virtual simulation, the architecture is suitable for adaptation to real Arduino hardware using safe low-voltage loads.



The project provides a foundation for future IoT-based smart home systems using ESP32, Wi-Fi, cloud services, mobile applications, and energy monitoring.



\---



Author



Yashika Aggarwal



Embedded Systems Course Project



\---



License



This project is created for educational and portfolio purposes.

