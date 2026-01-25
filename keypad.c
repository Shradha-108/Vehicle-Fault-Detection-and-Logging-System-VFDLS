/******************************************************************************
 *
 * Module: KEYPAD
 *
 * File Name: keypad.c
 *
 * Description: Source file for the Keypad driver
 *
 * Author: Mohamed Tarek (Modified by Gemini for Non-Blocking Polling)
 *
 *******************************************************************************/
#include "keypad.h"
#include "gpio.h"
#include <util/delay.h>

/*******************************************************************************
 * Functions Prototypes(Private)                          *
 *******************************************************************************/

#if (KEYPAD_NUM_COLS == 3)
/*
 * Function responsible for mapping the switch number in the keypad to
 * its corresponding functional number in the proteus for 4x3 keypad
 */
static uint8 KEYPAD_4x3_adjustKeyNumber(uint8 button_number);
#elif (KEYPAD_NUM_COLS == 4)
/*
 * Function responsible for mapping the switch number in the keypad to
 * its corresponding functional number in the proteus for 4x4 keypad
 */
static uint8 KEYPAD_4x4_adjustKeyNumber(uint8 button_number);
#endif

/*******************************************************************************
 * Functions Definitions                                  *
 *******************************************************************************/

/*
 * Description :
 * Initialize the Keypad module by setting up the pin directions once (STATIC INIT).
 * ROWS are Outputs (used to drive LOW).
 * COLUMNS are Inputs with internal pull-ups (used to read LOW on press).
 */
void KEYPAD_init(void)
{
    uint8 i;

    // 1. Setup ROWS as OUTPUT and set initial value to RELEASED (HIGH)
    // ROWS must be Outputs to drive the LOW signal for scanning.
    for (i = 0; i < KEYPAD_NUM_ROWS; i++) {
        GPIO_setupPinDirection(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID + i, PIN_OUTPUT);
        // Set rows to high (KEYPAD_BUTTON_RELEASED) initially (Deactivate all)
        GPIO_writePin(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID + i, KEYPAD_BUTTON_RELEASED);
    }

    // 2. Setup COLUMNS as INPUT and enable Internal Pull-ups (by writing HIGH)
    // COLUMNS must be Inputs to read the signal.
    for (i = 0; i < KEYPAD_NUM_COLS; i++) {
        GPIO_setupPinDirection(KEYPAD_COL_PORT_ID, KEYPAD_FIRST_COL_PIN_ID + i, PIN_INPUT);
        // Write high to enable internal pull-up resistor (essential for reading a key press as LOW)
        GPIO_writePin(KEYPAD_COL_PORT_ID, KEYPAD_FIRST_COL_PIN_ID + i, LOGIC_HIGH);
    }
}

/*
 * Description :
 * Get the Keypad pressed button (non-blocking scan).
 * It relies on the static DDR configuration done in KEYPAD_init().
 * Returns the ASCII character of the pressed key, or 0xFF if no key is pressed.
 */
uint8 KEYPAD_getPressedKey(void)
{
	uint8 col,row;

	for(row=0 ; row<KEYPAD_NUM_ROWS ; row++)
	{
        /*
         * Step 1: Deactivate ALL rows (set all row pins to HIGH/RELEASED)
         * This step is crucial and must be done first to ensure only one row is active.
         */
        for (uint8 i = 0; i < KEYPAD_NUM_ROWS; i++) {
            GPIO_writePin(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID + i, KEYPAD_BUTTON_RELEASED);
        }

		/* Step 2: Activate the current row: set pin to KEYPAD_BUTTON_PRESSED (LOW) */
		GPIO_writePin(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID + row, KEYPAD_BUTTON_PRESSED);

		/* Step 3: Scan COLUMNS (which are permanently INPUT with PULL-UPs) */
		for(col=0 ; col<KEYPAD_NUM_COLS ; col++)
		{
			/* Check if the switch is pressed in this column (KEYPAD_BUTTON_PRESSED = LOGIC_LOW) */
			if(GPIO_readPin(KEYPAD_COL_PORT_ID, KEYPAD_FIRST_COL_PIN_ID + col) == KEYPAD_BUTTON_PRESSED)
			{
                // Key found, immediately deactivate ALL rows (HIGH) before returning
                for (uint8 i = 0; i < KEYPAD_NUM_ROWS; i++) {
                    GPIO_writePin(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID + i, KEYPAD_BUTTON_RELEASED);
                }

				#if (KEYPAD_NUM_COLS == 3)
					return KEYPAD_4x3_adjustKeyNumber((row*KEYPAD_NUM_COLS)+col+1);
				#elif (KEYPAD_NUM_COLS == 4)
					return KEYPAD_4x4_adjustKeyNumber((row*KEYPAD_NUM_COLS)+col+1);
				#endif
			}
		}

        /*
         * Note: No need to explicitly deactivate the current row here,
         * as Step 1 of the next iteration will handle it.
         */
	}

    // Ensure ALL rows are HIGH (deactivated) upon function exit in case no key was pressed
    for (uint8 i = 0; i < KEYPAD_NUM_ROWS; i++) {
        GPIO_writePin(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID + i, KEYPAD_BUTTON_RELEASED);
    }

    // If no key is pressed after scanning all rows and columns, return 0xFF.
    return 0xFF;
}
// باقي الدوال كما هي...
#if (KEYPAD_NUM_COLS == 3)
/*
 * Description :
 * Update the keypad pressed button value with the correct one in keypad 4x3 shape
 */
static uint8 KEYPAD_4x3_adjustKeyNumber(uint8 button_number)
{
	uint8 keypad_button = 0;
	switch(button_number)
	{
		case 10: keypad_button = '*'; // ASCII Code of *
				 break;
		case 11: keypad_button = '0'; // Map 11 to '0' ASCII
				 break;
		case 12: keypad_button = '#'; // ASCII Code of #
				 break;
		default:
            // Convert numeric key values (1-9) to ASCII characters ('1'-'9')
            if (button_number >= 1 && button_number <= 9) {
                keypad_button = button_number + '0';
            } else {
                keypad_button = button_number;
            }
				break;
	}
	return keypad_button;
}

#elif (KEYPAD_NUM_COLS == 4)

/*
 * Description :
 * Update the keypad pressed button value with the correct one in keypad 4x4 shape
 */
static uint8 KEYPAD_4x4_adjustKeyNumber(uint8 button_number)
{
	uint8 keypad_button = 0;
	switch(button_number)
	{
		case 1: keypad_button = '7'; // ASCII Code
				break;
		case 2: keypad_button = '8'; // ASCII Code
				break;
		case 3: keypad_button = '9'; // ASCII Code
				break;
		case 4: keypad_button = '%'; // ASCII Code of %
				break;
		case 5: keypad_button = '4'; // ASCII Code (HMI Command 4)
				break;
		case 6: keypad_button = '5'; // ASCII Code
				break;
		case 7: keypad_button = '6'; // ASCII Code
				break;
		case 8: keypad_button = '*'; /* ASCII Code of '*' */
				break;
		case 9: keypad_button = '1'; // ASCII Code (HMI Command 1)
				break;
		case 10: keypad_button = '2'; // ASCII Code (HMI Command 2)
				break;
		case 11: keypad_button = '3'; // ASCII Code (HMI Command 3)
				break;
		case 12: keypad_button = '-'; /* ASCII Code of '-' */
				break;
		case 13: keypad_button = 13;  /* ASCII of Enter (Can be mapped to any non-HMI command) */
				break;
		case 14: keypad_button = '0'; // ASCII Code
				break;
		case 15: keypad_button = '='; /* ASCII Code of '=' */
				break;
		case 16: keypad_button = '+'; /* ASCII Code of '+' */
				break;
		default: keypad_button = button_number;
				break;
	}
	return keypad_button;
}

#endif
