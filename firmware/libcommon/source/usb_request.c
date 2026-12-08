#include "board.h"
#include "simtrace.h"

#include <USBDDriver.h>
#include <USBRequests.h>
#include <USBDescriptors.h>

#ifndef APPLICATION_dfu

/* USB vendor request handler */
void usb_vendor_request_handler(const USBGenericRequest *pRequest)
{
	if (USBGenericRequest_GetRecipient(pRequest) == USBGenericRequest_DEVICE) {
		switch (USBGenericRequest_GetRequest(pRequest)) {
		case 0x42:
			UART_EnableRx(true);
			TRACE_INFO("Enabled Debug UART receiver\n\r");
				break;
		default:
			TRACE_WARNING("vendor_request_handler: Unsupported vendor device request (%d)\n\r",
				      USBGenericRequest_GetRequest(pRequest));
			USBD_Stall(0);
			break;
		}
	} else {
		TRACE_WARNING("vendor_request_handler: Unsupported vendor request (%d)\n\r",
			      USBGenericRequest_GetRequest(pRequest));
		USBD_Stall(0);
	}
}

/* weak implementation of USB class request handler; can be overridden by non-weak symbol */
WEAK void usb_class_request_handler(const USBGenericRequest *request)
{
	USBD_Stall(0);
}

void USBDCallbacks_RequestReceived(const USBGenericRequest *pRequest)
{
	if (USBGenericRequest_GetType(pRequest) == USBGenericRequest_CLASS) {
		/* Forward request to the class-specific handler (weak above or overridden) */
		usb_class_request_handler(pRequest);
	} else if (USBGenericRequest_GetType(pRequest) == USBGenericRequest_STANDARD) {
		/* Forward request to the standard handler provide by USBDDriver */
		USBDDriver_RequestHandler(USBD_GetDriver(), pRequest);
	} else if (USBGenericRequest_GetType(pRequest) == USBGenericRequest_VENDOR) {
		/* Forward request to the vendor specific handler above */
		usb_vendor_request_handler(pRequest);
	} else {
		/* Unsupported request type */
		TRACE_WARNING("USBDCallbacks_RequestHandler: Unsupported request type (%d)\n\r",
		              USBGenericRequest_GetType(pRequest));
		USBD_Stall(0);
	}
}

#endif /* APPLICATION_dfu */
