#include <stdafx.h>
#include "game.h"
#include "season.h"
#include <stdlib.h>
#include <stdio.h>
//#include <commdlg.h>
#include "resource.h"

TEAM *FindTeam(TEAM *GenHeadPtr, char *szBuffer);
TEAM *seasonTeam;
TEAM *seasonTeamNxt;
TEAM *seasonHeadPtr;
PLAYER *seasonPlayer;
PLAYER *seasonPlayerNxt;

Season::Season()
{
	HKEY hRegKey;
	DWORD dwType=REG_SZ, dwLength=256;

	// open the file
	if (RegOpenKey(HKEY_LOCAL_MACHINE, "Software\\Sakersoft\\All-Time Baseball",
		&hRegKey) == ERROR_SUCCESS) {
		if (RegQueryValueEx(hRegKey, "Directory", NULL, &dwType, (unsigned char *)
			szMainDir, &dwLength) != ERROR_SUCCESS) {
		} 		
		RegCloseKey(hRegKey);
	}
}

void Season::LoadSeasonTeams(HWND hwnd)
{
	// read the Season dir to get all of the directories (ie Season Teams)
	// read Team Count
	char szBuffer[256];
	char szTemp[256];
	char szINI[256];
	char szMainDir[256];
	int iTeamCount;
	HKEY hRegKey;
	DWORD dwType=REG_SZ, dwLength=256;

	// open the file
	strcpy(szBuffer,"");
	if (RegOpenKey(HKEY_LOCAL_MACHINE, "Software\\Sakersoft\\All-Time Baseball",
		&hRegKey) == ERROR_SUCCESS) {
		if (RegQueryValueEx(hRegKey, "Directory", NULL, &dwType, (unsigned char *)
			szMainDir, &dwLength) != ERROR_SUCCESS) {
			strcpy(szBuffer,".");
		} 		
		RegCloseKey(hRegKey);
	}
		
	sprintf(szINI, "%s\\Season.ini", szMainDir);

	iTeamCount = GetPrivateProfileInt("Season", "TeamCount", 0, szINI);

	int wins, losses;
	for (int j=1;j<=iTeamCount;j++) { 
		sprintf(szTemp, "Team%d", j);
		*szBuffer=0;
		sprintf(szINI, "%s\\Season.ini", szMainDir);
		GetPrivateProfileString("Season", szTemp, "", szBuffer, 256, szINI);
		sprintf(szINI, "%s\\Season\\%s\\Season.ini", szMainDir, szBuffer);
		wins = GetPrivateProfileInt("Season", "Wins", 0, szINI);
		losses = GetPrivateProfileInt("Season", "Losses", 0, szINI);
		if (strcmp(szBuffer, "")) {
			sprintf(&szBuffer[strlen(szBuffer)], " ( %d - %d )", wins, losses);
			SendDlgItemMessage(hwnd, IDC_TEAM, LB_ADDSTRING, 0, (LPARAM)szBuffer);
		}

		*szBuffer = 0;
	}	
}

void Season::LoadTeamGames(HWND hwnd, char *szTeam)
{
	// read each game per the game count, index 0 based determines the game
	// read the Season dir to get all of the directories (ie Season Teams)
	// read Team Count
	char szBuffer[256];
	char szTemp[256];
	char szINI[256];
	int iGameCount;
	DWORD dwType=REG_SZ, dwLength=256;

	SendDlgItemMessage(hwnd, IDC_GAME, LB_RESETCONTENT, 0, 0);

	sprintf(szINI, "%s\\Season\\%s\\Season.ini", szMainDir, szTeam);
	iGameCount = GetPrivateProfileInt("Season", "GameCount", 0, szINI);

	for (int j=1;j<=iGameCount;j++) { 
		sprintf(szTemp, "Opponent%d", j);
		*szBuffer=0;
		GetPrivateProfileString("Season", szTemp, "", szBuffer, 256, szINI);
		if (strcmp(szBuffer, "")) {
			SendDlgItemMessage(hwnd, IDC_GAME, LB_ADDSTRING, 0, (LPARAM)szBuffer);
		}

		*szBuffer = 0;
	}	

}
