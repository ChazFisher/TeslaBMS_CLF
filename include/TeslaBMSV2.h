#ifndef ARDUINOGLUE_H
#define ARDUINOGLUE_H

//============ Includes ====================

#include <Arduino.h>
#include "config.h"
#include "SerialConsole.h"
#include "Logger.h"
#include <ADC.h>
#include <EEPROM.h>   //https://github.com/pedvide/ADC
#include <FlexCAN.h>  //https://github.com/collin80/FlexCAN_Library
#include <SPI.h>
#include <Filters.h>  //https://github.com/JonHub/Filters 
#include "Serial_CAN_Module_TeensyS2.h" //https://github.com/tomdebree/Serial_CAN_Teensy


//============ Defines & Macros====================
#define CPU_REBOOT (_reboot_Teensyduino_());
#define RESTART_ADDR       0xE000ED0C
#define READ_RESTART()     (*(volatile uint32_t *)RESTART_ADDR)
#define WRITE_RESTART(val) ((*(volatile uint32_t *)RESTART_ADDR) = (val))
#define CPU_REBOOT WRITE_RESTART(0x5FA0004)

//Current sensor values
#define Undefined 0
#define Analoguedual 1
#define Canbus 2
#define Analoguesing 3

// Can current sensor values
#define LemCAB300 1
#define IsaScale 3
#define VictronLynx 4
#define LemCAB500 2
#define CurCanMax 4 // max value

//Charger Types
#define NoCharger 0
#define BrusaNLG5 1
#define ChevyVolt 2
#define Eltek 3
#define Elcon 4
#define Victron 5
#define Coda 6
#define VictronHV 7

#define EEPROM_VERSION      0x14    //update any time EEPROM struct below is changed.
#define EEPROM_PAGE         0
#define LOGGER_H_
#define SERIALCONSOLE_H_

//============ Structs, Unions & Enums ============
//-- from config.h
typedef struct {
  uint8_t version;
  uint8_t checksum;
  uint32_t canSpeed;
  uint8_t batteryID;  //which battery ID should this board associate as on the CAN bus
  uint8_t logLevel;
  float OverVSetpoint;
  float UnderVSetpoint;
  float DischHys;
  float ChargeVsetpoint;
  float DischVsetpoint;
  float ChargeHys;
  float StoreVsetpoint;
  float WarnOff;
  float OverTSetpoint;
  float UnderTSetpoint;
  uint16_t triptime;
  float ChargeTSetpoint;
  float DisTSetpoint;
  float WarnToff;
  float CellGap;
  uint8_t IgnoreTemp;
  float IgnoreVolt;
  float balanceVoltage;
  float balanceHyst;
  int Scells;
  int Pstrings;
  int CAP;
  uint16_t  chargecurrentmax;
  uint16_t  chargecurrent2max;
  uint16_t  chargecurrentend;
  uint16_t  discurrentmax ;
  int socvolt[4];
  int invertcur;
  int cursens;
  int curcan;
  int voltsoc;
  int Pretime;
  int conthold;
  int Precurrent;
  float convhigh;
  float convlow;
  int32_t changecur;
  uint16_t offset1;
  uint16_t offset2;
  int balanceDuty;
  int ESSmode;
  int gaugelow;
  int gaugehigh;
  int ncur;
  int chargertype;
  int chargerspd;
  uint16_t UnderDur;
  uint16_t CurDead;
  float DisTaper;
  uint8_t ChargerDirect; // bool
  uint8_t ExpMess; // bool
  uint8_t SerialCan; // bool
  uint16_t PulseCh;
  uint16_t PulseChDur;
  uint16_t PulseDi;
  uint16_t PulseDiDur;
  uint8_t tripcont;
  int chargereff;
  int chargerACv;
} EEPROMSettings;

//============ Extern Variables ============
extern const int       ACUR1;                             		//-- from TeslaBMSV2
extern const int       BMBfault;                          		//-- from TeslaBMSV2
extern bool            CPdebug;                           		//-- from TeslaBMSV2
extern int             CSVdebug;                          		//-- from TeslaBMSV2
extern bool            CanOnReq;                          		//-- from TeslaBMSV2
extern bool            CanOnRev;                          		//-- from TeslaBMSV2
extern int             Charged;                           		//-- from TeslaBMSV2
extern int             Discharge;                         		//-- from TeslaBMSV2
extern const int       IN1;                               		//-- from TeslaBMSV2
extern const int       IN2;                               		//-- from TeslaBMSV2
extern const int       IN3;                               		//-- from TeslaBMSV2
extern const int       IN4;                               		//-- from TeslaBMSV2
extern const int       OUT1;                              		//-- from TeslaBMSV2
extern const int       OUT2;                              		//-- from TeslaBMSV2
extern const int       OUT3;                              		//-- from TeslaBMSV2
extern const int       OUT4;                              		//-- from TeslaBMSV2
extern const int       OUT5;                              		//-- from TeslaBMSV2
extern const int       OUT6;                              		//-- from TeslaBMSV2
extern const int       OUT7;                              		//-- from TeslaBMSV2
extern const int       OUT8;                              		//-- from TeslaBMSV2
extern bool            OutputEnable;                      		//-- from TeslaBMSV2
extern float           RawCur;                            		//-- from TeslaBMSV2
extern int             SOC;                               		//-- from TeslaBMSV2
extern int             SOCmem;                            		//-- from TeslaBMSV2
extern int             SOCreset;                          		//-- from TeslaBMSV2
extern int             SOCset;                            		//-- from TeslaBMSV2
extern int             SOCtest;                           		//-- from TeslaBMSV2
extern uint16_t        SOH;                               		//-- from TeslaBMSV2
extern volatile uint16_t accurlim;                          	//-- from TeslaBMSV2
extern float           ampsecond;                         		//-- from TeslaBMSV2
extern int             balancecells;                      		//-- from TeslaBMSV2
extern int             batvcal;                           		//-- from TeslaBMSV2
// extern BMSModuleManager bms;                               		//-- from TeslaBMSV2 Commented out to recolve compiler errors
extern byte            bmsstatus;                         		//-- from TeslaBMSV2
extern Serial_CAN      can;                               		//-- from TeslaBMSV2
extern int             candebug;                          		//-- from TeslaBMSV2
extern int             cellspresent;                      		//-- from TeslaBMSV2
extern uint16_t        chargecurrent;                     		//-- from TeslaBMSV2
extern bool            chargecurrentlimit;                		//-- from TeslaBMSV2
extern float           chargerend;                        		//-- from TeslaBMSV2
extern float           chargerendbulk;                    		//-- from TeslaBMSV2
extern int             chargerid1;                        		//-- from TeslaBMSV2
extern int             chargerid2;                        		//-- from TeslaBMSV2
extern uint16_t        chargerpower;                      		//-- from TeslaBMSV2
extern int             chargertoggle;                     		//-- from TeslaBMSV2
extern uint16_t        chargevoltage;                     		//-- from TeslaBMSV2
extern SerialConsole   console;                           		//-- from TeslaBMSV2
extern int             contctrl;                          		//-- from TeslaBMSV2
extern int             contstat;                          		//-- from TeslaBMSV2
extern float           currentact;                        		//-- from TeslaBMSV2
extern int             currentsense;                      		//-- from TeslaBMSV2
extern int             dashused;                          		//-- from TeslaBMSV2
extern int             debug;                             		//-- from TeslaBMSV2
extern int             debugCur;                          		//-- from TeslaBMSV2
extern int             debugdigits;                       		//-- from TeslaBMSV2
extern int             delim;                             		//-- from TeslaBMSV2
extern uint16_t        discurrent;                        		//-- from TeslaBMSV2
extern uint16_t        disvoltage;                        		//-- from TeslaBMSV2
extern volatile uint16_t duration;                          	//-- from TeslaBMSV2
extern volatile int    dutycycle;                         		//-- from TeslaBMSV2
extern float           filterFrequency;                   		//-- from TeslaBMSV2
extern int             firmver;                           		//-- from TeslaBMSV2
extern int             gaugedebug;                        		//-- from TeslaBMSV2
extern CAN_message_t   inMsg;                             		//-- from TeslaBMSV2
extern uint32_t        inbox;                             		//-- from TeslaBMSV2
extern int             incomingByte;                      		//-- from TeslaBMSV2
extern int             inputcheck;                        		//-- from TeslaBMSV2
extern uint32_t        lastUpdate;                        		//-- from TeslaBMSV2
extern const int       led;                               		//-- from TeslaBMSV2
extern FilterOnePole   lowpassFilter;                     		//-- from TeslaBMSV2
extern int             maxac1;                            		//-- from TeslaBMSV2
extern int             maxac2;                            		//-- from TeslaBMSV2
extern int             menuload;                          		//-- from TeslaBMSV2
extern CAN_message_t   msg;                               		//-- from TeslaBMSV2
extern char            msgString[128];                    		//-- from TeslaBMSV2
extern int             ncharger;                          		//-- from TeslaBMSV2
extern int             outputcheck;                       		//-- from TeslaBMSV2
extern int             outputstate;                       		//-- from TeslaBMSV2
extern volatile uint32_t pilottimer;                        	//-- from TeslaBMSV2
extern int             pulltime;                          		//-- from TeslaBMSV2
extern int             pwmcurmax;                         		//-- from TeslaBMSV2
extern int             pwmcurmid;                         		//-- from TeslaBMSV2
extern int16_t         pwmcurmin;                         		//-- from TeslaBMSV2
extern uint16_t        pwmfreq;                           		//-- from TeslaBMSV2
extern int             renum;                             		//-- from TeslaBMSV2
extern byte            rxBuf[8];                          		//-- from TeslaBMSV2
extern int             sensor;                            		//-- from TeslaBMSV2
extern EEPROMSettings  settings;                          		//-- from TeslaBMSV2
extern int             storagemode;                       		//-- from TeslaBMSV2
extern uint16_t        tempchargecurrent;                 		//-- from TeslaBMSV2
extern int             testcount;                         		//-- from TeslaBMSV2
extern volatile uint16_t timehigh;                          	//-- from TeslaBMSV2
extern int             value;                             		//-- from TeslaBMSV2
extern int             x;                                 		//-- from TeslaBMSV2

//============ Function Prototypes =========
void loadSettings();                                        
void alarmupdate();                                         
void gaugeupdate();                                         
void printbmsstat();                                        
void getcurrent();                                          
void updateSOC();                                           
void SOCcharged(int y);                                     
void Prechargecon();                                        
void contcon();                                             
void calcur();                                              
void VEcan();                                               
void menu();                                                
int pgnFromCANId(int canId);                                
void canread();                                             
void Rx309();                                               
void CAB300();                                              
void CAB500();                                              
void handleVictronLynx();                                   
void currentlimit();                                        
void inputdebug();                                          
void outputdebug();                                         
void resetwdog();                                           
void pwmcomms();                                            
void dashupdate();                                          
void balancing();                                           
void chargercomms();                                        
void isrCP ();                                              
void low_voltage_isr(void);                                 
//-- from BMSUtil.h -----------
static uint8_t genCRC(uint8_t *input, int lenInput);        
static void sendData(uint8_t *data, uint8_t dataLen, bool isWrite);
static int getReply(uint8_t *data, int maxLen);             
static int sendDataWithReply(uint8_t *data, uint8_t dataLen, bool isWrite, uint8_t *retData, int retLen);

#endif // ARDUINOGLUE_H
