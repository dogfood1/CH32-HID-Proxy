#ifndef __USBD_PASSTHROUGH_H
#define __USBD_PASSTHROUGH_H

#include "debug.h"
#include "string.h"
#include "usbd_desc.h"
#include "ch32v30x_usbfs_device.h"

void USBFS_Passthrough_Init(void);
void USBFS_Send_Mouse_Report(uint8_t *report, uint16_t len);

#endif
