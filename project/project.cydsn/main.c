#include "project.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// ФІЗИЧНІ КОНСТАНТИ ПЛАТФОРМИ  
#define WHEEL_DIAMETER_CM   6.5f      
#define PI_VAL              3.1415926f
#define WHEEL_CIRCUMF_CM    (PI_VAL * WHEEL_DIAMETER_CM)
#define PULSES_PER_REV      20.0f      
#define CM_PER_PULSE        (WHEEL_CIRCUMF_CM / PULSES_PER_REV) 

// НАЛАШТУВАННЯ РУХУ ТА ЗАХИСТУ  
#define PWM_SPEED_LEFT      130         
#define PWM_SPEED_RIGHT     130         
#define MAX_DIST_CM         600.0f     
#define STALL_TIMEOUT_TICKS 10        

// ГЛОБАЛЬНІ ЗМІННІ  
#define RX_BUF_SIZE 32
volatile char rxBuffer[RX_BUF_SIZE];
volatile uint8_t rxIndex = 0;
volatile bool cmdReady = false;

volatile bool isMoving = false;         
volatile uint16_t stallTicks = 0;       
volatile uint16_t prevPulses = 0;     
volatile bool diagPrintFlag = false;    
volatile uint8_t diagDivider = 0;

float targetDistanceCm = 0.0f;          
uint16_t targetPulses = 0;             

void Motors_Forward(void) {
    Pin_IN1_Write(0);
    Pin_IN2_Write(1);
    Pin_IN3_Write(1);
    Pin_IN4_Write(0);

    PWM_WriteCompare1(PWM_SPEED_LEFT);
    PWM_WriteCompare2(PWM_SPEED_RIGHT);
}

void Motors_Brake(void) {
    PWM_WriteCompare1(0);
    PWM_WriteCompare2(0);

    Pin_IN1_Write(1);
    Pin_IN2_Write(1);
    Pin_IN3_Write(1);
    Pin_IN4_Write(1);

    isMoving = false;
}

void Distance_Reset(void) {
    Counter_WriteCounter(0);
    prevPulses = 0;
    stallTicks = 0;
}

//  ПЕРЕРИВАННЯ UART
CY_ISR(ISR_UART_Handler) {
    uint8_t status = UART_ReadRxStatus();
    if (status & UART_RX_STS_FIFO_NOTEMPTY) {
        char ch = UART_GetChar();
        if (ch == '\r' || ch == '\n') {
            if (rxIndex > 0) {
                rxBuffer[rxIndex] = '\0';
                cmdReady = true;
                rxIndex = 0;
            }
        } else if (rxIndex < (RX_BUF_SIZE - 1)) {
            rxBuffer[rxIndex++] = ch;
        } else {
            rxIndex = 0;
        }
    }
}

//  ПЕРЕРИВАННЯ TIMER 
CY_ISR(ISR_Timer_Handler) {
    Timer_ReadStatusRegister(); 

    uint16_t currentPulses = Counter_ReadCounter();

    if (isMoving) {
        if (currentPulses == prevPulses) {
            stallTicks++;
            if (stallTicks >= STALL_TIMEOUT_TICKS) {
                Motors_Brake();
                UART_PutString("\r\n[ERROR] Stall detected! No encoder pulses. Emergency stop.\r\n");
            }
        } else {
            stallTicks = 0;
        }
    } else {
        stallTicks = 0;
    }
    prevPulses = currentPulses;

    diagDivider++;
    if (diagDivider >= 2) {
        diagDivider = 0;
        diagPrintFlag = true;
    }
}

void Process_Command(const char *cmd) {
    char msg[96];

    if (strncmp(cmd, "GO ", 3) == 0) {
        if (isMoving) {
            UART_PutString("[WARN] Platform is already moving. Send STOP first.\r\n");
            return;
        }

        char *endPtr;
        float dist = strtof(cmd + 3, &endPtr);

        if (endPtr == (cmd + 3) || dist <= 0.0f || dist > MAX_DIST_CM) {
            UART_PutString("[ERROR] Invalid distance. Use: GO <1..500> (in cm)\r\n");
            return;
        }

        Distance_Reset();
        targetDistanceCm = dist;
        targetPulses = (uint16_t)((dist / CM_PER_PULSE) + 0.5f); 

        if (targetPulses == 0) {
            UART_PutString("[ERROR] Distance too small for encoder resolution.\r\n");
            return;
        }

        snprintf(msg, sizeof(msg), "[INFO] Start moving: target = %.1f cm (%u pulses)\r\n",
                 targetDistanceCm, targetPulses);
        UART_PutString(msg);

        isMoving = true;
        Motors_Forward();

    } else if (strcmp(cmd, "STOP") == 0) {
        Motors_Brake();
        UART_PutString("[INFO] Stopped by user command.\r\n");

    } else if (strcmp(cmd, "RESET") == 0) {
        if (isMoving) {
            Motors_Brake();
        }
        Distance_Reset();
        UART_PutString("[INFO] Distance counter reset to 0.\r\n");

    } else if (strcmp(cmd, "STATUS") == 0) {
        uint16_t pulses = Counter_ReadCounter();
        float revs = (float)pulses / PULSES_PER_REV;
        float dist = (float)pulses * CM_PER_PULSE;
        snprintf(msg, sizeof(msg), "[STATUS] Pulses: %u | Revs: %.2f | Dist: %.2f cm | Moving: %d\r\n",
                 pulses, revs, dist, isMoving ? 1 : 0);
        UART_PutString(msg);

    } else {
        UART_PutString("[ERROR] Unknown cmd. Available: GO <cm>, STOP, RESET, STATUS\r\n");
    }
}

int main(void) {
    CyGlobalIntEnable; 

    UART_Start();
    PWM_Start();
    Counter_Start();
    Timer_Start();

    isr_UART_StartEx(ISR_UART_Handler);
    isr_Timer_StartEx(ISR_Timer_Handler);

    Motors_Brake();
    Distance_Reset();

    UART_PutString("\r\n=== Project 13: Robot Platform Odometer Ready ===\r\n");
    UART_PutString("Commands: GO <cm>, STOP, RESET, STATUS\r\n");

    char localCmd[RX_BUF_SIZE];
    char teleMsg[80];

    for (;;) {
        if (isMoving) {
            uint16_t currentPulses = Counter_ReadCounter();
            if (currentPulses >= targetPulses) {
                Motors_Brake();
                float actualDist = (float)currentPulses * CM_PER_PULSE;
                float revs = (float)currentPulses / PULSES_PER_REV;
                snprintf(teleMsg, sizeof(teleMsg),
                         "[DONE] Target reached! Pulses: %u | Revs: %.2f | Calc Dist: %.2f cm\r\n",
                         currentPulses, revs, actualDist);
                UART_PutString(teleMsg);
            }
        }

        if (cmdReady) {
            CyGlobalIntDisable;
            strncpy(localCmd, (const char *)rxBuffer, RX_BUF_SIZE);
            cmdReady = false;
            CyGlobalIntEnable;

            Process_Command(localCmd);
        }

        if (diagPrintFlag) {
            diagPrintFlag = false;
            if (isMoving) {
                uint16_t p = Counter_ReadCounter();
                float d = (float)p * CM_PER_PULSE;
                snprintf(teleMsg, sizeof(teleMsg), "Run -> Pulses: %u / %u | Dist: %.1f cm\r\n",
                         p, targetPulses, d);
                UART_PutString(teleMsg);
            }
        }
    }
}
/*
// ТЕСТ 3
#include "project.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

volatile char rxBuf[32];
volatile uint8_t rxIdx = 0;
volatile uint8_t lineReady = 0;

CY_ISR(ISR_UART_Test) {
    if (UART_ReadRxStatus() & UART_RX_STS_FIFO_NOTEMPTY) {
        char c = UART_GetChar();
        if (c == '\r' || c == '\n') {
            if (rxIdx > 0) {
                rxBuf[rxIdx] = '\0';
                lineReady = 1;
                rxIdx = 0;
            }
        } else if (rxIdx < sizeof(rxBuf) - 1) {
            rxBuf[rxIdx++] = c;
        } else {
            rxIdx = 0;
        }
    }
}

int main(void) {
    CyGlobalIntEnable;
    UART_Start();
    isr_UART_StartEx(ISR_UART_Test);

    char local[32];
    char out[64];

    UART_PutString("2.3 UART commands ready (GO <cm>, RESET)\r\n");

    for (;;) {
        if (lineReady) {
            CyGlobalIntDisable;
            strcpy(local, (const char *)rxBuf);
            lineReady = 0;
            CyGlobalIntEnable;

            if (strncmp(local, "GO ", 3) == 0) {
                int d = atoi(local + 3);
                if (d > 0 && d <= 500) {
                    snprintf(out, sizeof(out), "OK: distance = %d cm\r\n", d);
                } else {
                    snprintf(out, sizeof(out), "ERR: bad distance\r\n");
                }
                UART_PutString(out);
            } else if (strcmp(local, "RESET") == 0) {
                UART_PutString("OK: reset\r\n");
            } else {
                UART_PutString("ERR: unknown command\r\n");
            }
        }
    }
}

// ТЕСТ 2

#include "project.h"

int main(void) {
    CyGlobalIntEnable;
    PWM_Start();

    for (;;) {
        Pin_IN1_Write(0);
        Pin_IN2_Write(1);
        Pin_IN3_Write(1);
        Pin_IN4_Write(0);
        PWM_WriteCompare1(150);
        PWM_WriteCompare2(150);
        CyDelay(2000);

        PWM_WriteCompare1(0);
        PWM_WriteCompare2(0);
        Pin_IN1_Write(1);
        Pin_IN2_Write(1);
        Pin_IN3_Write(1);
        Pin_IN4_Write(1);
        CyDelay(2000);
    }
}
    
// ТЕСТ 1
 #include "project.h"
#include <stdio.h>

int main(void) {
    CyGlobalIntEnable;
    UART_Start();
    Counter_Start();

    char buf[32];
    uint16_t prev = 0;

    UART_PutString("Test 1: Rotate wheel by hand...\r\n");

    for (;;) {
        uint16_t count = Counter_ReadCounter();
        if (count != prev) {
            snprintf(buf, sizeof(buf), "Pulses: %u\r\n", count);
            UART_PutString(buf);
            prev = count;
        }
        CyDelay(50);
    }
}
*/