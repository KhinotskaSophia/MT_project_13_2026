/*******************************************************************************
* File Name: Pin_Enc.h  
* Version 2.20
*
* Description:
*  This file contains Pin function prototypes and register defines
*
* Note:
*
********************************************************************************
* Copyright 2008-2015, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions, 
* disclaimers, and limitations in the end user license agreement accompanying 
* the software package with which this file was provided.
*******************************************************************************/

#if !defined(CY_PINS_Pin_Enc_H) /* Pins Pin_Enc_H */
#define CY_PINS_Pin_Enc_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "Pin_Enc_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 Pin_Enc__PORT == 15 && ((Pin_Enc__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    Pin_Enc_Write(uint8 value);
void    Pin_Enc_SetDriveMode(uint8 mode);
uint8   Pin_Enc_ReadDataReg(void);
uint8   Pin_Enc_Read(void);
void    Pin_Enc_SetInterruptMode(uint16 position, uint16 mode);
uint8   Pin_Enc_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the Pin_Enc_SetDriveMode() function.
     *  @{
     */
        #define Pin_Enc_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define Pin_Enc_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define Pin_Enc_DM_RES_UP          PIN_DM_RES_UP
        #define Pin_Enc_DM_RES_DWN         PIN_DM_RES_DWN
        #define Pin_Enc_DM_OD_LO           PIN_DM_OD_LO
        #define Pin_Enc_DM_OD_HI           PIN_DM_OD_HI
        #define Pin_Enc_DM_STRONG          PIN_DM_STRONG
        #define Pin_Enc_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define Pin_Enc_MASK               Pin_Enc__MASK
#define Pin_Enc_SHIFT              Pin_Enc__SHIFT
#define Pin_Enc_WIDTH              1u

/* Interrupt constants */
#if defined(Pin_Enc__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in Pin_Enc_SetInterruptMode() function.
     *  @{
     */
        #define Pin_Enc_INTR_NONE      (uint16)(0x0000u)
        #define Pin_Enc_INTR_RISING    (uint16)(0x0001u)
        #define Pin_Enc_INTR_FALLING   (uint16)(0x0002u)
        #define Pin_Enc_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define Pin_Enc_INTR_MASK      (0x01u) 
#endif /* (Pin_Enc__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define Pin_Enc_PS                     (* (reg8 *) Pin_Enc__PS)
/* Data Register */
#define Pin_Enc_DR                     (* (reg8 *) Pin_Enc__DR)
/* Port Number */
#define Pin_Enc_PRT_NUM                (* (reg8 *) Pin_Enc__PRT) 
/* Connect to Analog Globals */                                                  
#define Pin_Enc_AG                     (* (reg8 *) Pin_Enc__AG)                       
/* Analog MUX bux enable */
#define Pin_Enc_AMUX                   (* (reg8 *) Pin_Enc__AMUX) 
/* Bidirectional Enable */                                                        
#define Pin_Enc_BIE                    (* (reg8 *) Pin_Enc__BIE)
/* Bit-mask for Aliased Register Access */
#define Pin_Enc_BIT_MASK               (* (reg8 *) Pin_Enc__BIT_MASK)
/* Bypass Enable */
#define Pin_Enc_BYP                    (* (reg8 *) Pin_Enc__BYP)
/* Port wide control signals */                                                   
#define Pin_Enc_CTL                    (* (reg8 *) Pin_Enc__CTL)
/* Drive Modes */
#define Pin_Enc_DM0                    (* (reg8 *) Pin_Enc__DM0) 
#define Pin_Enc_DM1                    (* (reg8 *) Pin_Enc__DM1)
#define Pin_Enc_DM2                    (* (reg8 *) Pin_Enc__DM2) 
/* Input Buffer Disable Override */
#define Pin_Enc_INP_DIS                (* (reg8 *) Pin_Enc__INP_DIS)
/* LCD Common or Segment Drive */
#define Pin_Enc_LCD_COM_SEG            (* (reg8 *) Pin_Enc__LCD_COM_SEG)
/* Enable Segment LCD */
#define Pin_Enc_LCD_EN                 (* (reg8 *) Pin_Enc__LCD_EN)
/* Slew Rate Control */
#define Pin_Enc_SLW                    (* (reg8 *) Pin_Enc__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define Pin_Enc_PRTDSI__CAPS_SEL       (* (reg8 *) Pin_Enc__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define Pin_Enc_PRTDSI__DBL_SYNC_IN    (* (reg8 *) Pin_Enc__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define Pin_Enc_PRTDSI__OE_SEL0        (* (reg8 *) Pin_Enc__PRTDSI__OE_SEL0) 
#define Pin_Enc_PRTDSI__OE_SEL1        (* (reg8 *) Pin_Enc__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define Pin_Enc_PRTDSI__OUT_SEL0       (* (reg8 *) Pin_Enc__PRTDSI__OUT_SEL0) 
#define Pin_Enc_PRTDSI__OUT_SEL1       (* (reg8 *) Pin_Enc__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define Pin_Enc_PRTDSI__SYNC_OUT       (* (reg8 *) Pin_Enc__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(Pin_Enc__SIO_CFG)
    #define Pin_Enc_SIO_HYST_EN        (* (reg8 *) Pin_Enc__SIO_HYST_EN)
    #define Pin_Enc_SIO_REG_HIFREQ     (* (reg8 *) Pin_Enc__SIO_REG_HIFREQ)
    #define Pin_Enc_SIO_CFG            (* (reg8 *) Pin_Enc__SIO_CFG)
    #define Pin_Enc_SIO_DIFF           (* (reg8 *) Pin_Enc__SIO_DIFF)
#endif /* (Pin_Enc__SIO_CFG) */

/* Interrupt Registers */
#if defined(Pin_Enc__INTSTAT)
    #define Pin_Enc_INTSTAT            (* (reg8 *) Pin_Enc__INTSTAT)
    #define Pin_Enc_SNAP               (* (reg8 *) Pin_Enc__SNAP)
    
	#define Pin_Enc_0_INTTYPE_REG 		(* (reg8 *) Pin_Enc__0__INTTYPE)
#endif /* (Pin_Enc__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_Pin_Enc_H */


/* [] END OF FILE */
