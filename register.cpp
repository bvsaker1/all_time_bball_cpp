#include <stdafx.h>
#include <stdlib.h>
#include <stdio.h>
#include "resource.h"

extern char szLicense[];

BOOL IsLicenseValid()
{
    DWORD dwSum=0;

	if (szLicense[0] != 0) {
		for (int i=0;i<10;i++)
			dwSum += (szLicense[i] - (szLicense[i] <= '9'?'0':('A'-10)));
	}

	if (dwSum % 0xE == 0)
		return TRUE;
	else
		return FALSE;
}

int CALLBACK RegisterProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
	char szBuffer[100];

	switch (message) {
		case WM_INITDIALOG:
			SendDlgItemMessage(hwnd, IDC_NAME, EM_LIMITTEXT, 99, 0);
			SendDlgItemMessage(hwnd, IDC_LICENSE, EM_LIMITTEXT, 10, 0);
			HKEY hRegKey;
			DWORD dwType, dwLength;

			strcpy(szBuffer, "");
			if (RegOpenKey(HKEY_LOCAL_MACHINE, "Software\\Sakersoft\\All-Time Baseball", 
				&hRegKey) == ERROR_SUCCESS) {
				dwType=REG_SZ;
				dwLength=100;
				RegQueryValueEx(hRegKey, "UserName", NULL, &dwType, 
					(unsigned char *)szBuffer, &dwLength);
				RegCloseKey(hRegKey);
				SetWindowText(GetDlgItem(hwnd, IDC_NAME), szBuffer);
				//if (IsLicenseValid()) {
				    SetWindowText(GetDlgItem(hwnd, IDC_LICENSE), szLicense);
				//}
			}

			SetFocus(GetDlgItem(hwnd,IDC_NAME));
			return 0;

		case WM_COMMAND:
			switch (wParam) {
			case IDOK:
				GetWindowText(GetDlgItem(hwnd,IDC_NAME), szBuffer, 100);
				GetWindowText(GetDlgItem(hwnd,IDC_LICENSE), szLicense, 11);
				if (!szBuffer[0])
					MessageBox(hwnd, "Name must be entered to continue.", 
					"All-Time Baseball Error", MB_OK);
				else if (!IsLicenseValid()) {
					MessageBox(hwnd, "License # entered is not valid.\nPlease check the number and retype \nif necessary.  If problems persist, email \nName and License # to support@sakersoft.com",
						"All-Time Baseball Error", MB_OK);
				} else { // must be valid
					// write information to the registry
					HKEY hRegKey;
					DWORD dwType=REG_SZ;

					if (RegOpenKey(HKEY_LOCAL_MACHINE, "Software\\Sakersoft\\All-Time Baseball", 
						&hRegKey) == ERROR_SUCCESS) {
						RegSetValueEx(hRegKey, "UserName", NULL, dwType, 
							(unsigned char *)szBuffer, sizeof(szBuffer));
						RegSetValueEx(hRegKey, "License", NULL, dwType, 
							(unsigned char *)szLicense, 20);
						RegCloseKey(hRegKey);
					}
					MessageBox(hwnd, "The License # entered is valid and \nhas been recorded.  The application will\nneed to be restarted.",
						"All-Time Baseball", MB_OK);
					EndDialog(hwnd, 0);
				}
				break;
			case IDCANCEL:
				EndDialog(hwnd, 0);
				break;
			}
			break;
	}
	return 0;
}