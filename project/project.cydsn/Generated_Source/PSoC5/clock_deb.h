/*******************************************************************************
* File Name: clock_deb.h
* Version 2.20
*
*  Description:
*   Provides the function and constant definitions for the clock component.
*
*  Note:
*
********************************************************************************
* Copyright 2008-2012, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions, 
* disclaimers, and limitations in the end user license agreement accompanying 
* the software package with which this file was provided.
*******************************************************************************/

#if !defined(CY_CLOCK_clock_deb_H)
#define CY_CLOCK_clock_deb_H

#include <cytypes.h>
#include <cyfitter.h>


/***************************************
* Conditional Compilation Parameters
***************************************/

/* Check to see if required defines such as CY_PSOC5LP are available */
/* They are defined starting with cy_boot v3.0 */
#if !defined (CY_PSOC5LP)
    #error Component cy_clock_v2_20 requires cy_boot v3.0 or later
#endif /* (CY_PSOC5LP) */


/***************************************
*        Function Prototypes
***************************************/

void clock_deb_Start(void) ;
void clock_deb_Stop(void) ;

#if(CY_PSOC3 || CY_PSOC5LP)
void clock_deb_StopBlock(void) ;
#endif /* (CY_PSOC3 || CY_PSOC5LP) */

void clock_deb_StandbyPower(uint8 state) ;
void clock_deb_SetDividerRegister(uint16 clkDivider, uint8 restart) 
                                ;
uint16 clock_deb_GetDividerRegister(void) ;
void clock_deb_SetModeRegister(uint8 modeBitMask) ;
void clock_deb_ClearModeRegister(uint8 modeBitMask) ;
uint8 clock_deb_GetModeRegister(void) ;
void clock_deb_SetSourceRegister(uint8 clkSource) ;
uint8 clock_deb_GetSourceRegister(void) ;
#if defined(clock_deb__CFG3)
void clock_deb_SetPhaseRegister(uint8 clkPhase) ;
uint8 clock_deb_GetPhaseRegister(void) ;
#endif /* defined(clock_deb__CFG3) */

#define clock_deb_Enable()                       clock_deb_Start()
#define clock_deb_Disable()                      clock_deb_Stop()
#define clock_deb_SetDivider(clkDivider)         clock_deb_SetDividerRegister(clkDivider, 1u)
#define clock_deb_SetDividerValue(clkDivider)    clock_deb_SetDividerRegister((clkDivider) - 1u, 1u)
#define clock_deb_SetMode(clkMode)               clock_deb_SetModeRegister(clkMode)
#define clock_deb_SetSource(clkSource)           clock_deb_SetSourceRegister(clkSource)
#if defined(clock_deb__CFG3)
#define clock_deb_SetPhase(clkPhase)             clock_deb_SetPhaseRegister(clkPhase)
#define clock_deb_SetPhaseValue(clkPhase)        clock_deb_SetPhaseRegister((clkPhase) + 1u)
#endif /* defined(clock_deb__CFG3) */


/***************************************
*             Registers
***************************************/

/* Register to enable or disable the clock */
#define clock_deb_CLKEN              (* (reg8 *) clock_deb__PM_ACT_CFG)
#define clock_deb_CLKEN_PTR          ((reg8 *) clock_deb__PM_ACT_CFG)

/* Register to enable or disable the clock */
#define clock_deb_CLKSTBY            (* (reg8 *) clock_deb__PM_STBY_CFG)
#define clock_deb_CLKSTBY_PTR        ((reg8 *) clock_deb__PM_STBY_CFG)

/* Clock LSB divider configuration register. */
#define clock_deb_DIV_LSB            (* (reg8 *) clock_deb__CFG0)
#define clock_deb_DIV_LSB_PTR        ((reg8 *) clock_deb__CFG0)
#define clock_deb_DIV_PTR            ((reg16 *) clock_deb__CFG0)

/* Clock MSB divider configuration register. */
#define clock_deb_DIV_MSB            (* (reg8 *) clock_deb__CFG1)
#define clock_deb_DIV_MSB_PTR        ((reg8 *) clock_deb__CFG1)

/* Mode and source configuration register */
#define clock_deb_MOD_SRC            (* (reg8 *) clock_deb__CFG2)
#define clock_deb_MOD_SRC_PTR        ((reg8 *) clock_deb__CFG2)

#if defined(clock_deb__CFG3)
/* Analog clock phase configuration register */
#define clock_deb_PHASE              (* (reg8 *) clock_deb__CFG3)
#define clock_deb_PHASE_PTR          ((reg8 *) clock_deb__CFG3)
#endif /* defined(clock_deb__CFG3) */


/**************************************
*       Register Constants
**************************************/

/* Power manager register masks */
#define clock_deb_CLKEN_MASK         clock_deb__PM_ACT_MSK
#define clock_deb_CLKSTBY_MASK       clock_deb__PM_STBY_MSK

/* CFG2 field masks */
#define clock_deb_SRC_SEL_MSK        clock_deb__CFG2_SRC_SEL_MASK
#define clock_deb_MODE_MASK          (~(clock_deb_SRC_SEL_MSK))

#if defined(clock_deb__CFG3)
/* CFG3 phase mask */
#define clock_deb_PHASE_MASK         clock_deb__CFG3_PHASE_DLY_MASK
#endif /* defined(clock_deb__CFG3) */

#endif /* CY_CLOCK_clock_deb_H */


/* [] END OF FILE */
