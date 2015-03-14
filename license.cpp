#include "stdafx.h"
#include <stdlib.h>
#include <stdio.h>
#include <mmsystem.h>
#include <commdlg.h>
#include "resource.h"
#include <time.h>
#include "esellerate.h"
//#define "/D_WIN32_WINNT=0x0400"

#define  SECS1970_2000	946684800
#define	 SECS1970_2010	1262329200
#define  CMD_LINE_SIZE	256
#define  PUBLISHER_ID	"PUB994983828"
#define	 ESELLER_ID		"ES968989548"
#define  PREVIEW_ID		"PC968989548-0405"

extern char szLicense[];
extern char szBuffer[];
char szUser[256];
BOOL bLicense;
BOOL bTrial;
extern HINSTANCE hInst;
int CALLBACK RegisterProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);

int PurchaseNow(HWND hwnd);

void NeedToEnterLicense(HWND hwnd)
{
	if (MessageBox(hwnd, "Do you have a license/serial number that you need to enter?",
		"All-Time Baseball Purchase", MB_YESNO) == IDYES) {
		if (DialogBox (hInst, MAKEINTRESOURCE(IDD_REGISTER), hwnd,
			(DLGPROC)RegisterProc))
			InvalidateRect (hwnd, NULL, TRUE);
	}
}

unsigned char ConversionNum(char HexDigit)
{
	if (HexDigit <= '9')
		return '0';
	else
		return ('A' - 10);
}

BOOL IsTimeExpired()
{
	DWORD dwSecs, dwDays, dwLicenseDays=0;
	dwSecs = (DWORD)time(NULL);
	dwSecs -= SECS1970_2010;
	dwDays = (dwSecs / (3600 * 24));

	// calculate License Days
	sscanf(szLicense, "%03X", &dwLicenseDays);
	if (dwDays > (dwLicenseDays + 10))
		return TRUE;
	else
		return FALSE;
}

void GenerateLicense()
{
	DWORD dwSecs, dwDays, dwSum=0;
	HKEY hRegKey;
	DWORD dwType=REG_SZ, dwLength=CMD_LINE_SIZE;


	dwSecs = time(NULL);
	dwSecs -= SECS1970_2010;
	dwDays = (dwSecs / (3600 * 24));

	sprintf(szLicense, "%03X", dwDays);
	for (int i=0;i<3;i++)
		dwSum += szLicense[i] - ((szLicense[i] <= '9')?'0':('A'-10));
	sprintf(szLicense, "%03X000000%1X", dwDays, (0xE - dwSum%0xE));
	dwLength = strlen(szLicense) + 1;
	if (RegOpenKey(HKEY_LOCAL_MACHINE, "Software\\Sakersoft\\All-Time Baseball", 
		&hRegKey) == ERROR_SUCCESS) {
		RegSetValueEx(hRegKey, "License", NULL, dwType, 
			(unsigned char *)szLicense, dwLength);
		RegCloseKey(hRegKey);
	}
}

int CALLBACK LicenseProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
	FILE *fptr;
	char szBuffer[2048];
	char szTempStr[2048];
	int iSize;
	HKEY hRegKey;
	DWORD dwType=REG_SZ, dwLength=2048;
    DWORD dwRet;

	switch (message) {
		case WM_INITDIALOG:
            strcpy(szBuffer,"");
	        if (RegOpenKey(HKEY_LOCAL_MACHINE, "Software\\Sakersoft\\All-Time Baseball",
				&hRegKey) == ERROR_SUCCESS) {
				if ((dwRet = RegQueryValueEx(hRegKey, "Directory", NULL, &dwType, (unsigned char *)
					szBuffer, &dwLength)) != ERROR_SUCCESS) {
					strcpy(szBuffer,".");
				} 		
				RegCloseKey(hRegKey);
			}
			strcat(szBuffer, "\\license.txt");
			fptr = fopen(szBuffer, "r");
			if (fptr) {
				iSize = fread(szTempStr, 1, 1024, fptr);
				szTempStr[iSize] = 0;
				char *szTempPtr = szTempStr;
				char *szBufPtr = szBuffer;
				while(*szTempPtr) {
					if (*szTempPtr == 0xa) {
						*szBufPtr++ = 0xd;
						*szBufPtr++ = 0xa;
					} else {
						*szBufPtr++ = *szTempPtr;
					}
					szTempPtr++;
				}
				*szBufPtr = 0;
				SetWindowText(GetDlgItem(hwnd,IDC_EDIT1), szBuffer);
			} else {
				MessageBox(hwnd, "The license agreement, license.txt, is missing.\nPlease report errors to support@sakersoft.com,\nfor assistance.", "All-Time Baseball Error", MB_OK);
				EndDialog(hwnd, FALSE);
				PostQuitMessage(0);
			}
			SetFocus(GetDlgItem(hwnd, IDCANCEL));
			return FALSE;
		case WM_COMMAND:
			if (wParam == IDOK) // agrees with license agreement
				EndDialog(hwnd, TRUE);
			else if (wParam == IDCANCEL)
				EndDialog(hwnd, FALSE);

			return 0;

		default:
			return FALSE;		  
	}
	return 0;
}

int CALLBACK ReadMeProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
	FILE *fptr;
	char szBuffer[10000];
	char szTempStr[10000];
	int iSize;
	HKEY hRegKey;
	DWORD dwType=REG_SZ, dwLength=10000;
    DWORD dwRet;

	switch (message) {
		case WM_INITDIALOG:
            strcpy(szBuffer,"");
	        if (RegOpenKey(HKEY_LOCAL_MACHINE, "Software\\Sakersoft\\All-Time Baseball",
				&hRegKey) == ERROR_SUCCESS) {
				if ((dwRet = RegQueryValueEx(hRegKey, "Directory", NULL, &dwType, (unsigned char *)
					szBuffer, &dwLength)) != ERROR_SUCCESS) {
					strcpy(szBuffer,".");
				} 		
				RegCloseKey(hRegKey);
			}
			strcat(szBuffer, "\\all_time.txt");
			fptr = fopen(szBuffer, "r");
			if (fptr) {
				iSize = fread(szTempStr, 1, 10000, fptr);
				szTempStr[iSize] = 0;
				char *szTempPtr = szTempStr;
				char *szBufPtr = szBuffer;
				while(*szTempPtr) {
					if (*szTempPtr == 0xa) {
						*szBufPtr++ = 0xd;
						*szBufPtr++ = 0xa;
					} else {
						*szBufPtr++ = *szTempPtr;
					}
					szTempPtr++;
				}
				*szBufPtr = 0;
				SetWindowText(GetDlgItem(hwnd,IDC_EDIT1), szBuffer);
			} else {
				MessageBox(hwnd, "The readme file, all_time.txt, is missing.\nPlease report errors to support@sakersoft.com,\nfor assistance.", "All-Time Baseball Error", MB_OK);
				EndDialog(hwnd, FALSE);
			}
			SetFocus(GetDlgItem(hwnd, IDCANCEL));
			return FALSE;
		case WM_COMMAND:
			if (wParam == IDOK) 
				EndDialog(hwnd, TRUE);

			return 0;

		default:
			return FALSE;		  
	}
	return 0;
}

BOOL LicenseAgreement(HWND hwnd)
{
	if (DialogBox (hInst, MAKEINTRESOURCE(IDD_LICENSE), hwnd,
		(DLGPROC)LicenseProc)) {
		InvalidateRect (hwnd, NULL, TRUE);
		return TRUE;
	} else {
		return FALSE;
	}
}

void VerifyLicense(HWND hwnd)
{
	// verify a valid license in variable szLicense
	// format is DDD######X where DDD is days since 1/1/2010 in hex,
	// ## is the license number where most sig bit means library priv
	DWORD dwSum=0;
	int   iLength=0;
	bLicense=TRUE;
	bTrial=FALSE;

	HKEY hRegKey;
	DWORD dwType=REG_SZ, dwLength=CMD_LINE_SIZE;

	// Get Last Script from Registry
	dwLength = MAX_PATH;
	int ret;
	if (RegOpenKey(HKEY_LOCAL_MACHINE, "Software\\Sakersoft\\All-Time Baseball", 
		&hRegKey) == ERROR_SUCCESS) {
		dwLength=20;
		RegQueryValueEx(hRegKey, "License", NULL, &dwType, 
			(unsigned char *) szLicense, &dwLength);
		dwLength=256;
		RegQueryValueEx(hRegKey, "UserName", NULL, &dwType, 
			(unsigned char *) szUser, &dwLength);
	} else {
		MessageBox(hwnd, "Unable Open Registry.",
					"All-Time Baseball", MB_OK);
		bLicense = FALSE;
		return;
	}
	RegCloseKey(hRegKey);

	if (!strcmp(szLicense, "")) {
		if (!strcmp(szUser, "")) {
			if (LicenseAgreement(hwnd)) {
				// generate license
				GenerateLicense();
				MessageBox(hwnd, "A 10 day trial license has been generated for you.",
					"All-Time Baseball", MB_OK);
			} else {
				MessageBox(hwnd, "No license generated because License Agreement was \nnot accepted.",
					"All-Time Baseball", MB_OK);
				bLicense = FALSE;
			}
		} else {
			if (MessageBox(hwnd, "A 10 day trial has already been detected on your"
				"computer.\nWould you like to purchase a license/serial number now?",
				"All-Time Baseball Error", MB_YESNO) == IDYES) {
				if (PurchaseNow(hwnd)) {
					bLicense = FALSE;
				} 
			} else {
				NeedToEnterLicense(hwnd);
				bLicense = FALSE;
			}
		}
	} 

	if (bLicense) {
		if ((iLength = strlen(szLicense)) == 10) {
			for (int i=0;i<10;i++) {
				dwSum += szLicense[i] - ConversionNum(szLicense[i]);
			}
		}
		if (dwSum % 0xE || iLength != 10 || szLicense[3] != '0') {
			// License is not valid
			sprintf(szBuffer, "License #%s  is an invalid license.\nWould you like to purchase a license/serial number now?", 
				szLicense);
			if (MessageBox(hwnd, szBuffer, "All-Time Baseball Error", MB_YESNO) == IDYES) {
				if (PurchaseNow(hwnd)) {
					bLicense=FALSE;
				}
			} else {
				NeedToEnterLicense(hwnd);
				bLicense=FALSE;
			}
		} else {
			// check for expired trial version
			dwSum = 0;
			for (int i=3;i<9;i++)
				dwSum += (szLicense[i] - '0');

			if (dwSum == 0) {
			  bTrial=TRUE;
			  if (IsTimeExpired()) {
				if (MessageBox(hwnd, "The All-Time Baseball 10 day trial has expired."
					"\nWould you like to purchase a license/serial number now?",
					"All-Time Baseball Error", MB_YESNO) == IDYES) {
					if (PurchaseNow(hwnd)) {
						bLicense=FALSE;
					}
				} else {
   					NeedToEnterLicense(hwnd);
					bLicense=FALSE;
				}
			  }
			} 
		}
	}
}

BOOL CALLBACK AboutProc (HWND hDlg, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
	switch (iMsg) {
	case WM_INITDIALOG:
		// Get User Name and license #
		char szBuffer[256];
		HKEY hRegKey;
		DWORD dwType, dwLength;

		if (RegOpenKey(HKEY_LOCAL_MACHINE, "Software\\Sakersoft\\All-Time Baseball", 
			&hRegKey) == ERROR_SUCCESS) {
			dwLength=100;
			dwType =REG_SZ;
			strcpy(szBuffer, "Registered to: ");
			RegQueryValueEx(hRegKey, "UserName", NULL, &dwType, 
				(unsigned char *)&szBuffer[strlen(szBuffer)], &dwLength);
			RegCloseKey(hRegKey);
			SetWindowText(GetDlgItem(hDlg, IDC_NAME), szBuffer);
			sprintf(szBuffer, "License #%s", szLicense);
			SetWindowText(GetDlgItem(hDlg, IDC_LICENSE), szBuffer);
		}

		return TRUE;
	case WM_COMMAND:
		switch(LOWORD(wParam)) {
		case IDOK:
		case IDCANCEL:
			EndDialog(hDlg,0);
			return TRUE;
		}
		break;
	}
	return FALSE;
}

int UpdateLicenseNumber(void)
{
	HKEY hRegKey;
	DWORD dwType=REG_SZ;

	if (RegOpenKey(HKEY_LOCAL_MACHINE, "Software\\Sakersoft\\All-Time Baseball", 
		&hRegKey) == ERROR_SUCCESS) {
		RegSetValueEx(hRegKey, "License", NULL, dwType, 
			(unsigned char *)szLicense, 20);
		RegCloseKey(hRegKey);
		return 0;  // success
	}
	return 1;  // failure
}

int PurchaseNow (HWND hwnd)
{
	int iRetVal=1;  // failed state
	int errorCode;
    eSellerate_OutputString serialNumberArray [1]; // just one serial number expected
    eSellerate_ArraySize    serialNumberCount = 0;
    eSellerate_OutputString returnData = NULL;
#if 0
eSellerate_ArraySize eSellerate_IndexSerialNumberData ( /* build array access to serial numbers output by the Engine ***/
  eSellerate_ResultData   resultData,                   /* handle to the output from the call to the Engine            */
  eSellerate_OutputString productIDArray[],             /* array to be filled for access to product ID codes           */
  eSellerate_OutputString serialNumberArray[],          /* array to be filled for access to associated serial numbers  */
  eSellerate_OutputString nameBasedKeyArray[],          /* array to be filled for access to associated name-based keys */
  eSellerate_ArraySize    arraySize                     /* size of arrays provided                                     */
);
eSellerate_ErrorCode eSellerate_Purchase ( /* call on the Engine to perform a purchase ******************/
  eSellerate_InputString publisherID,      /* publisher ID code (always needed)                         */
  eSellerate_InputString esellerID,        /* eSeller ID code (always needed)                           */
  eSellerate_InputString previewID,        /* preview certificate ID code                               */
  eSellerate_InputString errorURL,         /* URL to show in case of error                              */
  eSellerate_InputString extraData,        /* extra information, for instance for custom serial numbers */
  eSellerate_InputString trackingID,       /* tracking ID code                                          */
  eSellerate_InputString affiliateID,      /* affiliate ID code                                         */
  eSellerate_InputString couponID,         /* coupon ID code                                            */
  eSellerate_TrueOrFalse openFolder,       /* have the Engine open a window to display downloaded files */
  eSellerate_ResultData* resultData        /* handle to memory to be allocated and filled by the Engine */
);
eSellerate_Purchase (                  /* call on the Engine to perform a purchase ******************/
  eSellerate_InputString publisherID,  /* publisher ID code (always needed)                         */
  eSellerate_InputString esellerID,    /* eSeller ID code (always needed)                           */
  eSellerate_InputString previewID,    /* preview certificate ID code                               */
  eSellerate_InputString errorURL,     /* URL to show in case of error                              */
  eSellerate_InputString openingTitle, /* custom title of the opening page of the Wizard            */
  eSellerate_InputString openingText,  /* custom first paragraph of the opening page of the Wizard  */
  eSellerate_TrueOrFalse showFolder,   /* have the Engine open a window to display downloaded files */
  eSellerate_InputString trackingID,   /* tracking ID code                                          */
  eSellerate_InputString affiliateID,  /* affiliate ID code                                         */
  eSellerate_InputString couponID,     /* coupon ID code                                            */
  eSellerate_InputString activationID, /* activation ID code, to activate serial number             */
  eSellerate_InputString extraData,    /* extra information, for instance for custom serial numbers */
  eSellerate_ResultData* resultData    /* handle to memory to be allocated and filled by the Engine */
);

#endif
#if 1
	//errorCode = eSellerate_Purchase (PUBLISHER_ID, ESELLER_ID, PREVIEW_ID, "http://www.sakersoft.com",
	//	"",  "", "", "", FALSE, (void **) &returnData);
	errorCode = eSellerate_InstallEngine();
	if (errorCode == eSellerate_SUCCESS)
		//MessageBox(hwnd, 
		//	"eSellerateEngine.dll was installed or is already installed.", 
		//	"All-Time Baseball Message", MB_OK);
	//else if (errorCode == eSellerate_FAILURE)
	if (errorCode == eSellerate_FAILURE)
				MessageBox(hwnd, 
			"eSellerateEngine.dll could not be installed.  All-Time Baseball may need to be reinstalled.", 
			"All-Time Baseball Error", MB_OK);

	errorCode = eSellerate_Purchase (PUBLISHER_ID, ESELLER_ID, PREVIEW_ID, "http://www.sakersoft.com",
		"",  "", FALSE, "", "", "", "", "", (void **) &returnData);
	if (errorCode == eSellerate_NOENGINE) {
		MessageBox(hwnd, 
			"eSellerateEngine.dll could not be found.  All-Time Baseball may need to be reinstalled.", 
			"All-Time Baseball Error", MB_OK);
	} else if (errorCode == eSellerate_SUCCESS) {
		serialNumberCount = eSellerate_IndexSerialNumberData (
			returnData, // data to be referenced
			NULL, // no Product ID needed, since just one serial number is expected
			serialNumberArray, // reference array
			NULL, // no Name-Based Key expected, since None set in the Sales Manager
			1     // size of reference array
		);

		if ( serialNumberCount ) {
			strcpy(szLicense, serialNumberArray[0]);
			if (UpdateLicenseNumber()) {
				MessageBox(hwnd, "License/Serial number was not"
				" updated properly.  All-Time Baseball may need to be"
				" reinstalled.  Use the serial number that will"
				" be emailed to you to manually enable "
				"All-Time Baseball with a permanent license", 
				"All-Time Baseball Error", MB_OK);
			} else {
				MessageBox(hwnd, "All-Time Baseball is now permanently"
					" enabled", "All-Time Baseball Purchase", MB_OK);
				iRetVal = 0;
				bLicense=TRUE;
				bTrial=FALSE;
			}
		}

		eSellerate_DeleteResultData (returnData);
	}
#endif
	return iRetVal;
}

