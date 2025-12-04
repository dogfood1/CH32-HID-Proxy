#include "usbd_passthrough.h"

/* Mouse Data Packet Buffer */
uint8_t MS_Data_Pack[4] = {0};

/* Keyboard LED Status (Required by USBFS Driver) */
volatile uint8_t KB_LED_Cur_Status = 0x00;
volatile uint8_t KB_LED_Last_Status = 0x00;

/* Stub for Sleep Operation called by Driver */
void MCU_Sleep_Wakeup_Operate(void)
{
    /* Not implemented for Pass-through */
    printf("USBFS Sleep Request\r\n");
}

void USBFS_Passthrough_Init(void)
{
    /* Initialize USBFS interface to communicate with the PC */
    printf("USBFS Passthrough Init\r\n");
    USBFS_Device_RCC_Init();
    USBFS_Device_Init(ENABLE);
}

void USBFS_Send_Mouse_Report(uint8_t *report, uint16_t len)
{
    /* 
     * Protocol Translation:
     * Host Mouse Report (from your log): 
     * [0]: Report ID (0x01)
     * [1]: Buttons
     * [2]: X-Low
     * [3]: X-High
     * [4]: Y-Low
     * [5]: Y-High
     * [6]: Wheel
     * 
     * Device Descriptor Expects (Standard 4-byte):
     * [0]: Buttons
     * [1]: X (8-bit)
     * [2]: Y (8-bit)
     * [3]: Wheel
     */
    
    if (len >= 7 && report[0] == 0x01) 
    {
        /* It looks like a report with ID */
        MS_Data_Pack[0] = report[1]; // Buttons
        MS_Data_Pack[1] = report[2]; // X (Truncating 16-bit to 8-bit)
        MS_Data_Pack[2] = report[4]; // Y (Truncating 16-bit to 8-bit)
        MS_Data_Pack[3] = report[6]; // Wheel
        
        USBFS_Endp_DataUp(DEF_UEP2, MS_Data_Pack, 4, DEF_UEP_CPY_LOAD);
    }
    else if (len >= 4)
    {
        /* Fallback for standard 4-byte reports (without ID) */
        memcpy(MS_Data_Pack, report, 4);
        USBFS_Endp_DataUp(DEF_UEP2, MS_Data_Pack, 4, DEF_UEP_CPY_LOAD);
    }
}
