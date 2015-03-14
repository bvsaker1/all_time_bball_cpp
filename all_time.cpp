// all_time.cpp : Defines the entry point for the application.
//

#include "stdafx.h"
#include <prsht.h>
#include "..\\..\\builddb\\BballDB.h"
#include <stdio.h>
#include <stdlib.h>
#include <mmsystem.h>
#include "resource.h"
#include "game.h"
#include "season.h"
 
HINSTANCE hInst;
long CALLBACK WndProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);
int CALLBACK NewGameProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);
int CALLBACK SelectTeamProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);
int CALLBACK SelectLineupProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);
int CALLBACK BattingOrderProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);
int CALLBACK PlayBallProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);
int CALLBACK DBChangeProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);
int CALLBACK RegisterProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);
int CALLBACK ReadMeProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);
int CALLBACK ConfigProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);
int CALLBACK SeasonProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);

int PurchaseNow (HWND hwnd);
BOOL CALLBACK AboutProc (HWND hDlg, UINT iMsg, WPARAM wParam, LPARAM lParam);
void NeedToEnterLicense(HWND hwnd);
char szBuffer[MAX_PATH];
char szLicense[20];
char szINI[MAX_PATH];
int LoadGame(HWND hwnd);
BOOL LoadDB();
BOOL CreatePropertySheet (HWND hwndParent);
void VerifyLicense(HWND hwnd);
TEAM *HeadPtr;
TEAM *HeadCustomPtr;
TEAM *tmpTeam;
PLAYER *tmpPlayer;
Season SeasonInfo;

extern BOOL bLicense;
extern BOOL bTrial;
extern Game BallGame;
extern int Position;
extern int Team;
extern DWORD dwEnableSeason;

int APIENTRY WinMain (HINSTANCE hInstance, HINSTANCE hPrevInstance,
						  LPSTR lpszCmdLine, int nCmdShow)
	{
	static char szAppName [] = "AllTime";
	HWND        hwnd ;
	MSG         msg;
	WNDCLASSEX  wndclass;
	HMENU		  hMenu;
	HKEY hRegKey;
	DWORD dwType=REG_SZ, dwLength=2048;

	hInst = hInstance;

	if (!hPrevInstance) {
		 wndclass.cbSize         = sizeof(wndclass);
		 wndclass.style          = CS_HREDRAW | CS_VREDRAW;
		 wndclass.lpfnWndProc    = WndProc; 
		 wndclass.cbClsExtra     = 0;
		 wndclass.cbWndExtra     = DLGWINDOWEXTRA;
		 wndclass.hInstance      = hInstance ;
		 wndclass.hIcon          = LoadIcon (hInstance, szAppName) ;
		 wndclass.hIcon          = LoadIcon (hInstance, MAKEINTRESOURCE(IDI_ICON1));
		 wndclass.hCursor        = LoadCursor (NULL, IDC_ARROW) ;
		 //wndclass.hbrBackground  = (HBRUSH) (COLOR_WINDOW + 1);
		 wndclass.hbrBackground  = (HBRUSH) GetStockObject(LTGRAY_BRUSH);
		 wndclass.lpszMenuName   = NULL ;
		 wndclass.lpszClassName  = szAppName ;
		 wndclass.hIconSm		 = LoadIcon (hInstance, szAppName);

		 RegisterClassEx (&wndclass) ; 
	}

	// open the file
	strcpy(szBuffer,"");
	if (RegOpenKey(HKEY_LOCAL_MACHINE, "Software\\Sakersoft\\All-Time Baseball",
	  &hRegKey) == ERROR_SUCCESS) {
		if (RegQueryValueEx(hRegKey, "Directory", NULL, &dwType, (unsigned char *)
			szBuffer, &dwLength) != ERROR_SUCCESS) {
			strcpy(szBuffer,".");
		} 		
		dwType=REG_DWORD;
		dwLength=sizeof(DWORD);
		RegQueryValueEx(hRegKey, "EnableSeason", NULL, &dwType, 
			(unsigned char *) &dwEnableSeason, &dwLength);
		RegCloseKey(hRegKey);
	}
	strcpy(szINI, szBuffer);
	strcat(szINI, "\\alltime.ini");

	hwnd = CreateDialog (hInstance, MAKEINTRESOURCE (IDD_ALLTIME), 0, NULL);
	hMenu = GetSystemMenu(hwnd, FALSE);
	AppendMenu(hMenu, MF_SEPARATOR, 0, NULL);
	AppendMenu(hMenu, MF_STRING, IDM_REGISTER, "Register...");
	AppendMenu(hMenu, MF_STRING, IDM_ABOUT, "About...");
	ShowWindow (hwnd, nCmdShow);
	UpdateWindow(hwnd);

	while (GetMessage (&msg, NULL, 0, 0))
	{
		 TranslateMessage (&msg) ;
		 DispatchMessage (&msg) ;
	}

	return msg.wParam;
}

BOOL CreatePropertySheet (HWND hwndParent)
{
     PROPSHEETHEADER pshead ;
     PROPSHEETPAGE   pspage[24] ;

     // Initialize property sheet HEADER data
     ZeroMemory (&pshead, sizeof (PROPSHEETHEADER)) ;
     pshead.dwSize  = sizeof (PROPSHEETHEADER) ;
     pshead.dwFlags = (PSH_PROPTITLE     |
                      PSH_PROPSHEETPAGE |
                      PSH_USEHICON | PSH_WIZARD);
     pshead.hwndParent  = hwndParent ;
     pshead.hInstance   = hInst ;
     //pshead.hIcon       = hiconApp ;
     pshead.hIcon       = NULL ;
     pshead.pszCaption  = "All-Time Baseball" ;
     pshead.nPages      = 24;
     pshead.nStartPage  = 1;
     pshead.ppsp        = pspage ;
     //pshead.pfnCallback = PropSheetProc ;

     // Zero out property PAGE data
     ZeroMemory (&pspage,24 * sizeof (PROPSHEETPAGE)) ;
#if 1
     // PAGE 1 -- window style page
     pspage[0].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[0].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[0].hInstance   = hInst ;
     pspage[0].pszTemplate = MAKEINTRESOURCE (IDD_ALLTIME) ;
     pspage[0].pszIcon     = NULL;
     pspage[0].pfnDlgProc  = NewGameProc ;
#endif
     // PAGE 2 -- extended window style page
     pspage[1].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[1].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[1].hInstance   = hInst ;
     pspage[1].pszTemplate = MAKEINTRESOURCE (IDD_NEWGAME) ;
     pspage[1].pszIcon     = NULL;
     pspage[1].pfnDlgProc  = SelectTeamProc ;

     // PAGE 3 -- extended window style page
     pspage[2].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[2].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[2].hInstance   = hInst ;
     pspage[2].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[2].pszIcon     = NULL;
     pspage[2].pfnDlgProc  = SelectLineupProc ;
 
	 // PAGE 4 -- extended window style page
     pspage[3].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[3].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[3].hInstance   = hInst ;
     pspage[3].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[3].pszIcon     = NULL;
     pspage[3].pfnDlgProc  = SelectLineupProc ;
 
	 // PAGE 5 -- extended window style page
     pspage[4].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[4].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[4].hInstance   = hInst ;
     pspage[4].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[4].pszIcon     = NULL;
     pspage[4].pfnDlgProc  = SelectLineupProc ;

     // PAGE 6 -- extended window style page
     pspage[5].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[5].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[5].hInstance   = hInst ;
     pspage[5].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[5].pszIcon     = NULL;
     pspage[5].pfnDlgProc  = SelectLineupProc ;
 
	 // PAGE 7 -- extended window style page
     pspage[6].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[6].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[6].hInstance   = hInst ;
     pspage[6].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[6].pszIcon     = NULL;
     pspage[6].pfnDlgProc  = SelectLineupProc ;

	 // PAGE 8 -- extended window style page
     pspage[7].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[7].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[7].hInstance   = hInst ;
     pspage[7].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[7].pszIcon     = NULL;
     pspage[7].pfnDlgProc  = SelectLineupProc ;

	 // PAGE 9 -- extended window style page
     pspage[8].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[8].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[8].hInstance   = hInst ;
     pspage[8].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[8].pszIcon     = NULL;
     pspage[8].pfnDlgProc  = SelectLineupProc ;

	 // PAGE 10 -- extended window style page
     pspage[9].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[9].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[9].hInstance   = hInst ;
     pspage[9].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[9].pszIcon     = NULL;
     pspage[9].pfnDlgProc  = SelectLineupProc ;

	 // PAGE 11 -- extended window style page
     pspage[10].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[10].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[10].hInstance   = hInst ;
     pspage[10].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[10].pszIcon     = NULL;
     pspage[10].pfnDlgProc  = SelectLineupProc ;

	 // PAGE 12 -- extended window style page
     pspage[11].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[11].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[11].hInstance   = hInst ;
     pspage[11].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[11].pszIcon     = NULL;
     pspage[11].pfnDlgProc  = SelectLineupProc ;

	 // PAGE 13 -- extended window style page
     pspage[12].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[12].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[12].hInstance   = hInst ;
     pspage[12].pszTemplate = MAKEINTRESOURCE (IDD_BATORDER) ;
     pspage[12].pszIcon     = NULL;
     pspage[12].pfnDlgProc  = BattingOrderProc ;

	 // PAGE 14 -- extended window style page
     pspage[13].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[13].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[13].hInstance   = hInst ;
     pspage[13].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[13].pszIcon     = NULL;
     pspage[13].pfnDlgProc  = SelectLineupProc ;
 
	 // PAGE 15 -- extended window style page
     pspage[14].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[14].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[14].hInstance   = hInst ;
     pspage[14].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[14].pszIcon     = NULL;
     pspage[14].pfnDlgProc  = SelectLineupProc ;

     // PAGE 16 -- extended window style page
     pspage[15].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[15].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[15].hInstance   = hInst ;
     pspage[15].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[15].pszIcon     = NULL;
     pspage[15].pfnDlgProc  = SelectLineupProc ;
 
	 // PAGE 17 -- extended window style page
     pspage[16].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[16].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[16].hInstance   = hInst ;
     pspage[16].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[16].pszIcon     = NULL;
     pspage[16].pfnDlgProc  = SelectLineupProc ;

	 // PAGE 18 -- extended window style page
     pspage[17].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[17].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[17].hInstance   = hInst ;
     pspage[17].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[17].pszIcon     = NULL;
     pspage[17].pfnDlgProc  = SelectLineupProc ;

	 // PAGE 19 -- extended window style page
     pspage[18].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[18].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[18].hInstance   = hInst ;
     pspage[18].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[18].pszIcon     = NULL;
     pspage[18].pfnDlgProc  = SelectLineupProc ;

	 // PAGE 20 -- extended window style page
     pspage[19].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[19].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[19].hInstance   = hInst ;
     pspage[19].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[19].pszIcon     = NULL;
     pspage[19].pfnDlgProc  = SelectLineupProc ;

	 // PAGE 21 -- extended window style page
     pspage[20].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[20].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[20].hInstance   = hInst ;
     pspage[20].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[20].pszIcon     = NULL;
     pspage[20].pfnDlgProc  = SelectLineupProc ;

	 // PAGE 22 -- extended window style page
     pspage[21].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[21].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[21].hInstance   = hInst ;
     pspage[21].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[21].pszIcon     = NULL;
     pspage[21].pfnDlgProc  = SelectLineupProc ;

     // PAGE 23 -- extended window style page
     pspage[22].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[22].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[22].hInstance   = hInst ;
     pspage[22].pszTemplate = MAKEINTRESOURCE (IDD_PITCHER) ;
     pspage[22].pszIcon     = NULL;
     pspage[22].pfnDlgProc  = SelectLineupProc ;
 
	 // PAGE 24 -- extended window style page
     pspage[23].dwSize      = sizeof (PROPSHEETPAGE) ;
     pspage[23].dwFlags     = (PSP_USECALLBACK | PSP_USEICONID | 
                             PSH_WIZARD) & ~(PSP_HASHELP);
     pspage[23].hInstance   = hInst ;
     pspage[23].pszTemplate = MAKEINTRESOURCE (IDD_BATORDER) ;
     pspage[23].pszIcon     = NULL;
     pspage[23].pfnDlgProc  = BattingOrderProc ;
     // --------- Create & display property sheet --------- 


     return PropertySheet (&pshead) ;
}

BOOL LoadDB ()
{
	FILE *fDB;
	int iSize=0;
	int numPlayers=0;
	HKEY hRegKey;
	DWORD dwType=REG_SZ, dwLength=2048;

	// check if DB already loaded
	if (HeadPtr)
		return TRUE;

	// open the file
    strcpy(szBuffer,"");
	if (RegOpenKey(HKEY_LOCAL_MACHINE, "Software\\Sakersoft\\All-Time Baseball",
		&hRegKey) == ERROR_SUCCESS) {
		if (RegQueryValueEx(hRegKey, "Directory", NULL, &dwType, (unsigned char *)
			szBuffer, &dwLength) != ERROR_SUCCESS) {
			strcpy(szBuffer,".");
		} 		
		RegCloseKey(hRegKey);
	}
	strcat(szBuffer, "\\LegendDB");
	if (fDB = fopen(szBuffer, "rb")) {
		// loop tell all data has been read
		while(fread(&iSize, 1, 1, fDB)) { // read team size
			if (!HeadPtr) {
				HeadPtr = tmpTeam = (TEAM *) calloc(1,sizeof(TEAM));
			} else {
				tmpTeam->nxtTeam = (TEAM *) calloc(1, sizeof(TEAM));
				tmpTeam = tmpTeam->nxtTeam;
			}

			tmpTeam->Name = (char *) calloc(1,iSize+1);
			fread(tmpTeam->Name, 1, iSize, fDB);
			fread(&numPlayers, 1, 1, fDB); // read in # of players
			for (int i=0;i < numPlayers; i++) {
				fread(&iSize, 1, 1, fDB); // read player name length
				if (!tmpTeam->Player) {
					tmpTeam->Player = (PLAYER *) calloc (1,sizeof(PLAYER));
					tmpPlayer = tmpTeam->Player;
				} else {
					tmpPlayer->nxtPlayer = (PLAYER *) calloc (1, sizeof(PLAYER));
					tmpPlayer = tmpPlayer->nxtPlayer;
				}
				tmpPlayer->Name = (char *) calloc (1,iSize+1);
				fread(tmpPlayer->Name, 1, iSize, fDB);
				fread(&tmpPlayer->AB, 1, 2, fDB);
				if (tmpPlayer->AB != 0) { // get rest of batting statistics
					fread(&tmpPlayer->AVG, 1, 14, fDB);
				} else {
					fread(&tmpPlayer->Pos, 1, 1, fDB);
				}
				if (tmpPlayer->Pos & PITCHER) {
					tmpPlayer->ptrPitching = (PITCHING *) calloc (1, sizeof(PITCHING));
					fread(tmpPlayer->ptrPitching, 1, 16, fDB);
				}
			}
		}
		fclose(fDB);
		return TRUE;
	} else {
		return FALSE;
	}
}

BOOL LoadCustomDB ()
{
	FILE *fDB;
	int iSize=0;
	int numPlayers=0;
	HKEY hRegKey;
	DWORD dwType=REG_SZ, dwLength=2048;

	// check if DB already loaded
	if (HeadCustomPtr)
		return TRUE;

	// open the file
    strcpy(szBuffer,"");
	if (RegOpenKey(HKEY_LOCAL_MACHINE, "Software\\Sakersoft\\All-Time Baseball",
		&hRegKey) == ERROR_SUCCESS) {
		if (RegQueryValueEx(hRegKey, "Directory", NULL, &dwType, (unsigned char *)
			szBuffer, &dwLength) != ERROR_SUCCESS) {
			strcpy(szBuffer,".");
		} 		
		RegCloseKey(hRegKey);
	}
	strcat(szBuffer, "\\CustomDB");
	if (fDB = fopen(szBuffer, "rb")) {
		// loop tell all data has been read
		while(fread(&iSize, 1, 1, fDB)) { // read team size
			if (!HeadCustomPtr) {
				HeadCustomPtr = tmpTeam = (TEAM *) calloc(1,sizeof(TEAM));
			} else {
				tmpTeam->nxtTeam = (TEAM *) calloc(1, sizeof(TEAM));
				tmpTeam = tmpTeam->nxtTeam;
			}

			tmpTeam->Name = (char *) calloc(1,iSize+1);
			fread(tmpTeam->Name, 1, iSize, fDB);
			fread(&numPlayers, 1, 1, fDB); // read in # of players
			for (int i=0;i < numPlayers; i++) {
				fread(&iSize, 1, 1, fDB); // read player name length
				if (!tmpTeam->Player) {
					tmpTeam->Player = (PLAYER *) calloc (1,sizeof(PLAYER));
					tmpPlayer = tmpTeam->Player;
				} else {
					tmpPlayer->nxtPlayer = (PLAYER *) calloc (1, sizeof(PLAYER));
					tmpPlayer = tmpPlayer->nxtPlayer;
				}
				tmpPlayer->Name = (char *) calloc (1,iSize+1);
				fread(tmpPlayer->Name, 1, iSize, fDB);
				fread(&tmpPlayer->AB, 1, 2, fDB);
				if (tmpPlayer->AB != 0) { // get rest of batting statistics
					fread(&tmpPlayer->AVG, 1, 14, fDB);
				} else {
					fread(&tmpPlayer->Pos, 1, 1, fDB);
				}
				if (tmpPlayer->Pos & PITCHER) {
					tmpPlayer->ptrPitching = (PITCHING *) calloc (1, sizeof(PITCHING));
					fread(tmpPlayer->ptrPitching, 1, 16, fDB);
				}
			}
		}
		fclose(fDB);
  		return TRUE;
	} else {
		return FALSE;
	}
}

long CALLBACK WndProc (HWND hwnd, UINT message, UINT wParam,
															LONG lParam)
{

	switch (message) {
	case WM_CREATE:
		VerifyLicense(hwnd);
		if (!bLicense)
			PostMessage(hwnd, WM_COMMAND, IDC_QUIT, 0);
		else if (!bTrial)
			PostMessage(hwnd, WM_USER, 0, 0);

		return 0;
	case WM_COMMAND:
		switch (wParam) {
		case IDC_CONFIG:
			LoadCustomDB();
			if (LoadDB()) {
				while (DialogBox (hInst, MAKEINTRESOURCE(IDD_CONFIG), hwnd,
					(DLGPROC)ConfigProc));
			} else {
				MessageBox(hwnd, "Database Load failed", "All-Time Baseball Error", MB_OK);
			}
			break;
		case IDC_SEASON:
			if (bTrial) {
				if (MessageBox(hwnd, "The season stats feature is only available to registered users.  This feature accumulates stats for games played, records of teams played and also provides access to game logs of previous games.\n\n"
					"Would you like to register now?", "All-Time Baseball", MB_YESNO) == IDYES) {
					// register
					PurchaseNow(hwnd);
				}
			} else {
				SeasonInfo.LoadSeasonTeams(hwnd);
				DialogBox (hInst, MAKEINTRESOURCE(IDD_SEASON), hwnd,
						(DLGPROC)SeasonProc);
			}
			break;
		case IDC_LOAD:
			if (LoadGame(hwnd)) {
				while (DialogBox (hInst, MAKEINTRESOURCE(IDD_PLAYBALL), hwnd,
					(DLGPROC)PlayBallProc));
			} else {
				MessageBox(hwnd, "Game Load failed", "All-Time Baseball Error", MB_OK);
			}
			break;
		case IDC_NEW:
			LoadCustomDB();
			if (LoadDB()) {
				//Modify DB
				//DialogBox (hInst, MAKEINTRESOURCE(IDD_DB_FIX), hwnd,
				//		(DLGPROC)DBChangeProc);
				if (CreatePropertySheet(hwnd)) {
					while (DialogBox (hInst, MAKEINTRESOURCE(IDD_PLAYBALL), hwnd,
						(DLGPROC)PlayBallProc));
				} 
				BallGame.ReinitializeGame();
				Position=1;
				Team=1;
			} else {
				MessageBox(hwnd, "Database Load failed", "All-Time Baseball Error", MB_OK);
			}
			break;
		case IDC_QUIT:
			PostMessage(hwnd, WM_QUIT, 0, 0);
			break;
		case IDC_README:
			DialogBox (hInst, MAKEINTRESOURCE(IDD_README), hwnd,
				(DLGPROC)ReadMeProc);
			break;

		case IDC_REGISTER:
			if (MessageBox(hwnd, "This product can now be purchased from "
			  "Sakersoft.  You must first be connected to the internet"
			  " (ie dialed into your ISP).  Sakersoft will then take "
			  "your credit card information (via a secure interface) and"
			  " retrieve/install a license/serial number that will "
			  "permanently enable your All-Time Baseball program.  If you already"
			  " have a license number and need to enter it, click No. "
			  "Do you wish to continue?", "Purchase All-Time Baseball", MB_YESNO) == IDYES) {
				PurchaseNow(hwnd);
			} else {
				NeedToEnterLicense(hwnd);
			}
			return 0;
			
		}
		break;
	case WM_SYSCOMMAND:
		if (IDM_ABOUT == LOWORD(wParam)) {
			if (DialogBox (hInst, MAKEINTRESOURCE(IDD_ABOUT), hwnd,
										(DLGPROC)AboutProc))
				InvalidateRect (hwnd, NULL, TRUE) ;
			return 0;
		} else if (IDM_REGISTER == LOWORD(wParam)) {
			if (DialogBox (hInst, MAKEINTRESOURCE(IDD_REGISTER), hwnd,
				(DLGPROC)RegisterProc))
				InvalidateRect (hwnd, NULL, TRUE);
			return 0;
		} else {
			break; // don't return need to process other SYSCOMMANDS
		}
	case WM_USER:
		ShowWindow(GetDlgItem(hwnd, IDC_REGISTER), SW_HIDE);
		break;

	case WM_DESTROY:
		PostMessage(hwnd, WM_QUIT, 0, 0);
		break;
	}
	return DefWindowProc(hwnd, message, wParam, lParam);
	//return 0;
}
