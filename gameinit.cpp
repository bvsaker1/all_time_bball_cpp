#include <stdafx.h>

//#include "all_time.h"
#include <stdlib.h>
#include <stdio.h>
#include <mmsystem.h>
#include <commctrl.h>
#include "resource.h"
//#include "..\\..\\builddb\\BballDB.h"
#include "game.h"
#include "season.h"
 
extern HINSTANCE hInst;
extern int CALLBACK SelectLineupProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);
int CALLBACK TeamStatsProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);
int CALLBACK SeasonTeamStatsProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);
int CALLBACK SeasonTeamPitchingProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);
int CALLBACK SeasonProc (HWND hwnd, UINT message, UINT wParam, LONG lParam);
void UpdatePitcherChange(PLAYER *prevPlayer);
BOOL LoadDB();
TEAM *FindTeam(TEAM *GenHeadPtr, char *szBuffer);
PLAYER *FindPlayer(TEAM *tmpTeam, char *szBuffer);
BOOL PlayerSearch(TEAM *tmpTeam, char *szPlayer);
void PlayerLBSelect (HWND hwnd);
int PurchaseNow (HWND hwnd);
BOOL IsCustomTeamValid (TEAM *tmpTeam);
BOOL AnyValidCustomTeams ();
extern TEAM *HeadPtr;
extern TEAM *tmpTeam;
extern TEAM *seasonHeadPtr;
extern PLAYER *tmpPlayer;
extern TEAM *HeadCustomPtr;
TEAM *tmpCustomTeam;
PLAYER *srcPlayer;
PLAYER *prevPlayer;
int Position = PITCHER;
int Outfield = LEFT;
int   Team = 1;
Game BallGame;
DWORD dwEnableSeason;
static int multigame=0;

extern Season SeasonInfo;
int  start_num;
extern BOOL bTrial;
extern char szINI[];
char thePlayer[100];
char szSearch[100];
extern char szBuffer[];

#if 1
int CALLBACK NewGameProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
	MessageBox(hwnd, "NewGameProc", "Caption", MB_OK);
	switch (message) {
		case WM_INITDIALOG:
			if (LoadDB())
				MessageBox(hwnd, "LoadDB", "Caption", MB_OK);
			return 0;

		case WM_COMMAND:
			if (wParam == IDC_QUIT) {
				MessageBox(hwnd, "Quit", "Caption", MB_OK);
			}
	}
	return 0;
}
#endif

void ParseOutTeam (char *szBuffer, char *szTeam)
{
	strcpy(szTeam, &szBuffer[5]);
}

void ParseOutYear (char *szBuffer, char *szYear)
{
	strncpy(szYear, szBuffer, 4);
	szYear[4] = 0;
}

void AddPlayer(char *team, char *name, char *pos)
{
	//char szBuffer[100];
	int year = 2001;
	//PLAYER *newPlayer;

	tmpTeam = HeadPtr;
	while(tmpTeam) {
		if (strstr(tmpTeam->Name, "2001")) {
			if (tmpPlayer = FindPlayer(tmpTeam, name)) {
				break;
			}
		}
		tmpTeam = tmpTeam->nxtTeam;
	}
		
	tmpTeam = HeadPtr;
	while(tmpTeam) {
		if (strstr(tmpTeam->Name, "2002") && strstr(tmpTeam->Name, team)) {
			break;
		}
		tmpTeam = tmpTeam->nxtTeam;
	}


}

int CALLBACK DBChangeProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
    char szBuffer[256], szYear[5];
	TEAM *prevTeam;
	PLAYER *tmpPlayerBak;
	TEAM *srcTeam;
	TEAM *dstTeam;
	FILE *fDB;
	int index;
	int iYearID, iTeamID;

	switch (message) {
		case WM_INITDIALOG:
			// Fill Listbox with the year and the team for that year
			tmpTeam = HeadPtr;

			while (tmpTeam) {
				// parse out the year
				strcpy(szBuffer, "");
				//fprintf(fTmp, tmpTeam->Name);
				ParseOutYear(tmpTeam->Name, szBuffer);
				if (szBuffer[0] != 0 &&
				  SendDlgItemMessage(hwnd, IDC_YEAR, LB_FINDSTRING, 0, (LPARAM)szBuffer) == LB_ERR) {
				    SendDlgItemMessage(hwnd, IDC_YEAR, LB_ADDSTRING, 0, (LPARAM)szBuffer);
				    SendDlgItemMessage(hwnd, IDC_YEAR2, LB_ADDSTRING, 0, (LPARAM)szBuffer);
				}
				prevTeam = tmpTeam;
				tmpTeam = tmpTeam->nxtTeam;
			}
			SendDlgItemMessage(hwnd, IDC_YEAR, LB_SETCURSEL, 0, 0);
			wParam = MAKELONG(IDC_YEAR, LBN_SELCHANGE);
			SendMessage(hwnd, WM_COMMAND, wParam, 0);
			SendDlgItemMessage(hwnd, IDC_YEAR2, LB_SETCURSEL, 0, 0);
			wParam = MAKELONG(IDC_YEAR2, LBN_SELCHANGE);
			SendMessage(hwnd, WM_COMMAND, wParam, 0);
			return 0;

		case WM_COMMAND:
			// do this when initialized
			if ((LOWORD(wParam) == IDC_YEAR && HIWORD (wParam) == LBN_SELCHANGE) ||
				(LOWORD(wParam) == IDC_YEAR2 && HIWORD (wParam) == LBN_SELCHANGE)) {
				iYearID = LOWORD(wParam);
				if (LOWORD(wParam) == IDC_YEAR) {
					iTeamID = IDC_TEAM;
				} else {
					iTeamID = IDC_TEAM2;
				}
				strcpy(szYear, "");
				int index;
				if ((index = SendDlgItemMessage(hwnd, iYearID, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, iYearID, LB_GETTEXT, index, (LPARAM)szYear);
				}
				SendDlgItemMessage(hwnd, iTeamID, LB_RESETCONTENT, 0, 0);

				if (!strcmp(szYear, "Custom")) {
					tmpTeam = HeadCustomPtr;
					while (tmpTeam) {
						SendDlgItemMessage(hwnd, iTeamID, LB_ADDSTRING, 0, (LPARAM)tmpTeam->Name);
						tmpTeam = tmpTeam->nxtTeam;
					}
				} else {
					tmpTeam = HeadPtr;
					while (tmpTeam) {
						ParseOutYear(tmpTeam->Name, szBuffer);
						if (!strcmp(szYear, szBuffer)) {
							ParseOutTeam(tmpTeam->Name, szBuffer);
							SendDlgItemMessage(hwnd, iTeamID, LB_ADDSTRING, 0, (LPARAM)szBuffer);
						}
						tmpTeam = tmpTeam->nxtTeam;
					}
				}
			    SendDlgItemMessage(hwnd, iTeamID, LB_SETCURSEL, 0, 0);			
				wParam = MAKELONG(iTeamID, LBN_SELCHANGE);
				SendMessage(hwnd, WM_COMMAND, wParam, 0);
			} else if (LOWORD(wParam) == IDC_TEAM && HIWORD (wParam) == LBN_SELCHANGE) {
				strcpy(szBuffer, "");
				int index;
				if ((index = SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETTEXT, index, (LPARAM)szBuffer);
				}
				strcat(szBuffer, " ");
				if ((index = SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETTEXT, index, (LPARAM)&szBuffer[5]);
				}
				tmpTeam = FindTeam(HeadPtr, szBuffer);
				SendDlgItemMessage(hwnd, IDC_PLAYER, LB_RESETCONTENT, 0, 0);
				tmpPlayer = tmpTeam->Player;
				while (tmpPlayer) {
					SendDlgItemMessage(hwnd, IDC_PLAYER, LB_ADDSTRING, 0, (LPARAM)tmpPlayer->Name);
					tmpPlayer = tmpPlayer->nxtPlayer;
				}
				tmpPlayer = tmpTeam->Player;
			    SendDlgItemMessage(hwnd, IDC_PLAYER, LB_SETCURSEL, 0, 0);
				wParam = MAKELONG(IDC_PLAYER, LBN_SELCHANGE);
				SendMessage(hwnd, WM_COMMAND, wParam, 0);

				SetWindowText(GetDlgItem(hwnd,IDC_TEAMNAME), szBuffer);
				SetWindowText(GetDlgItem(hwnd,IDC_PLAYERNAME), tmpPlayer->Name);
			} else if (LOWORD(wParam) == IDC_TEAM2 && HIWORD (wParam) == LBN_SELCHANGE) {
				strcpy(szBuffer, "");
				int index;
				if ((index = SendDlgItemMessage(hwnd, IDC_YEAR2, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_YEAR2, LB_GETTEXT, index, (LPARAM)szBuffer);
				}
				strcat(szBuffer, " ");
				if ((index = SendDlgItemMessage(hwnd, IDC_TEAM2, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_TEAM2, LB_GETTEXT, index, (LPARAM)&szBuffer[5]);
				}

				SetWindowText(GetDlgItem(hwnd,IDC_TEAMNAME), szBuffer);
				SetWindowText(GetDlgItem(hwnd,IDC_PLAYERNAME), tmpPlayer->Name);
			} else if (LOWORD(wParam) == IDC_PLAYER && HIWORD (wParam) == LBN_SELCHANGE) {
				strcpy(szBuffer, "");
				int index;
				if ((index = SendDlgItemMessage(hwnd, IDC_PLAYER, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_PLAYER, LB_GETTEXT, index, (LPARAM)szBuffer);
				}
				tmpPlayer = FindPlayer(tmpTeam, szBuffer);
				SetWindowText(GetDlgItem(hwnd,IDC_PLAYERNAME), tmpPlayer->Name);
				// fill in stats now
				sprintf(szBuffer, "%d", tmpPlayer->G);
				SetWindowText(GetDlgItem(hwnd, IDC_G), szBuffer);
				sprintf(szBuffer, "%d", tmpPlayer->AVG);
				SetWindowText(GetDlgItem(hwnd, IDC_AVG), szBuffer);
				sprintf(szBuffer, "%d", tmpPlayer->AB);
				SetWindowText(GetDlgItem(hwnd, IDC_AB), szBuffer);
				sprintf(szBuffer, "%d", tmpPlayer->R);
				SetWindowText(GetDlgItem(hwnd, IDC_R), szBuffer);
				sprintf(szBuffer, "%d", HIT_TWEEK(tmpPlayer->AB,tmpPlayer->H));
				SetWindowText(GetDlgItem(hwnd, IDC_H), szBuffer);
				sprintf(szBuffer, "%d", tmpPlayer->doubles);
				SetWindowText(GetDlgItem(hwnd, IDC_2B), szBuffer);
				sprintf(szBuffer, "%d", tmpPlayer->triples);
				SetWindowText(GetDlgItem(hwnd, IDC_3B), szBuffer);
				sprintf(szBuffer, "%d", tmpPlayer->HR);
				SetWindowText(GetDlgItem(hwnd, IDC_HR), szBuffer);
				sprintf(szBuffer, "%d", tmpPlayer->RBI);
				SetWindowText(GetDlgItem(hwnd, IDC_RBI), szBuffer);
				sprintf(szBuffer, "%d", tmpPlayer->K);
				SetWindowText(GetDlgItem(hwnd, IDC_K), szBuffer);
				sprintf(szBuffer, "%d", tmpPlayer->BB);
				SetWindowText(GetDlgItem(hwnd, IDC_BB), szBuffer);
				sprintf(szBuffer, "%d", tmpPlayer->SB);
				SetWindowText(GetDlgItem(hwnd, IDC_SB), szBuffer);
				sprintf(szBuffer, "%d", tmpPlayer->CS);
				SetWindowText(GetDlgItem(hwnd, IDC_CS), szBuffer);

				// set position
				if (tmpPlayer->Pos & PITCHER) 
					SendDlgItemMessage(hwnd, IDC_PITCHER, BM_SETCHECK, 1, 0);
				else 
					SendDlgItemMessage(hwnd, IDC_PITCHER, BM_SETCHECK, 0, 0);

				if (tmpPlayer->Pos & CATCHER) 
					SendDlgItemMessage(hwnd, IDC_CATCHER, BM_SETCHECK, 1, 0);
				else 
					SendDlgItemMessage(hwnd, IDC_CATCHER, BM_SETCHECK, 0, 0);

				if (tmpPlayer->Pos & FIRST) 
					SendDlgItemMessage(hwnd, IDC_FIRST, BM_SETCHECK, 1, 0);
				else 
					SendDlgItemMessage(hwnd, IDC_FIRST, BM_SETCHECK, 0, 0);

				if (tmpPlayer->Pos & SECOND) 
					SendDlgItemMessage(hwnd, IDC_SECOND, BM_SETCHECK, 1, 0);
				else 
					SendDlgItemMessage(hwnd, IDC_SECOND, BM_SETCHECK, 0, 0);

				if (tmpPlayer->Pos & THIRD) 
					SendDlgItemMessage(hwnd, IDC_THIRD, BM_SETCHECK, 1, 0);
				else 
					SendDlgItemMessage(hwnd, IDC_THIRD, BM_SETCHECK, 0, 0);

				if (tmpPlayer->Pos & SHORT) 
					SendDlgItemMessage(hwnd, IDC_SHORT, BM_SETCHECK, 1, 0);
				else 
					SendDlgItemMessage(hwnd, IDC_SHORT, BM_SETCHECK, 0, 0);

				if (tmpPlayer->Pos & OUTFIELD) 
					SendDlgItemMessage(hwnd, IDC_OUTFIELD, BM_SETCHECK, 1, 0);
				else 
					SendDlgItemMessage(hwnd, IDC_OUTFIELD, BM_SETCHECK, 0, 0);
					
				// check if pitcher
				if (tmpPlayer->ptrPitching) {
					sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->G);
					SetWindowText(GetDlgItem(hwnd, IDC_PG), szBuffer);
					sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->W);
					SetWindowText(GetDlgItem(hwnd, IDC_W), szBuffer);
					sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->L);
					SetWindowText(GetDlgItem(hwnd, IDC_L), szBuffer);
					sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->K);
					SetWindowText(GetDlgItem(hwnd, IDC_PK), szBuffer);
					sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->BB);
					SetWindowText(GetDlgItem(hwnd, IDC_PBB), szBuffer);
					sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->ER);
					SetWindowText(GetDlgItem(hwnd, IDC_ER), szBuffer);
					sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->ERA);
					SetWindowText(GetDlgItem(hwnd, IDC_ERA), szBuffer);
					sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->BAVG);
					SetWindowText(GetDlgItem(hwnd, IDC_BAVG), szBuffer);
					sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->Sho);
					SetWindowText(GetDlgItem(hwnd, IDC_SHO), szBuffer);
					sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->S);
					SetWindowText(GetDlgItem(hwnd, IDC_S), szBuffer);
					sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->IP);
					SetWindowText(GetDlgItem(hwnd, IDC_IP), szBuffer);
				} else {
					SetWindowText(GetDlgItem(hwnd, IDC_PG), "");
					SetWindowText(GetDlgItem(hwnd, IDC_W), "");
					SetWindowText(GetDlgItem(hwnd, IDC_L), "");
					SetWindowText(GetDlgItem(hwnd, IDC_PK), "");
					SetWindowText(GetDlgItem(hwnd, IDC_PBB), "");
					SetWindowText(GetDlgItem(hwnd, IDC_ER), "");
					SetWindowText(GetDlgItem(hwnd, IDC_ERA), "");
					SetWindowText(GetDlgItem(hwnd, IDC_BAVG), "");
					SetWindowText(GetDlgItem(hwnd, IDC_SHO), "");
					SetWindowText(GetDlgItem(hwnd, IDC_S), "");
					SetWindowText(GetDlgItem(hwnd, IDC_IP), "");
				}
			} else if (wParam == IDC_NEWTEAM) {
				// Verify that team name does not exist
				GetWindowText(GetDlgItem(hwnd,IDC_TEAMNAME), szBuffer, 256);
				tmpTeam = HeadPtr;
				while (tmpTeam->nxtTeam) {
					if (!strcmp(szBuffer, tmpTeam->Name))
						break;
						
					 // find the end of teams and add to it
					tmpTeam = tmpTeam->nxtTeam;
				}

				if (!strcmp(szBuffer, tmpTeam->Name)) {
					MessageBox(hwnd, 
						"The team already exists.  Please choose a unique name.", 
						"All-Time Baseball", MB_OK);
				} else {
					tmpTeam->nxtTeam = (TEAM *) calloc(1,sizeof(TEAM));
					tmpTeam = tmpTeam->nxtTeam;
					tmpTeam->Name = (char *) calloc(1, strlen(szBuffer)+1);
					strcpy(tmpTeam->Name, szBuffer); 
				}
			} else if (wParam == IDC_DELETETEAM) {
				// Verify that team name does exist
				GetWindowText(GetDlgItem(hwnd,IDC_TEAMNAME), szBuffer, 256);
				tmpTeam = prevTeam = HeadPtr;
				while (tmpTeam->nxtTeam) {
					if (!strcmp(szBuffer, tmpTeam->Name))
						break;
						
					prevTeam = tmpTeam;
					tmpTeam = tmpTeam->nxtTeam;
				}

				if (strcmp(szBuffer, tmpTeam->Name)) {
					MessageBox(hwnd, 
						"The team does not exist.  Please choose a valid team name.", 
						"All-Time Baseball", MB_OK);
				} else {
					if (tmpTeam == HeadPtr) {
						HeadPtr = tmpTeam;
						tmpTeam = tmpTeam->nxtTeam;
					} else {
						prevTeam->nxtTeam = tmpTeam->nxtTeam;
					}
					free(tmpTeam->Name);
					free(tmpTeam);
				}
			} else if (wParam == IDC_NEW) {
				// Verify that team name exists
				GetWindowText(GetDlgItem(hwnd,IDC_TEAMNAME), szBuffer, 256);
				tmpTeam = HeadPtr;
				while (tmpTeam->nxtTeam) {
					if (!strcmp(szBuffer, tmpTeam->Name))
						break;
						
					 // find the end of teams and add to it
					tmpTeam = tmpTeam->nxtTeam;
				}

				if (strcmp(szBuffer, tmpTeam->Name) && tmpTeam->nxtTeam == NULL) {
					if (MessageBox(hwnd, 
						"The team specified does not exist do you want to create it?", 
						"All-Time Baseball", MB_YESNO) == IDYES) {
						tmpTeam->nxtTeam = (TEAM *) calloc(1,sizeof(TEAM));
						tmpTeam = tmpTeam->nxtTeam;
						tmpTeam->Name = (char *) calloc(1, strlen(szBuffer)+1);
						strcpy(tmpTeam->Name, szBuffer); 
					} else {
						MessageBox(hwnd, 
							"Please specify a valid team name before adding a new player",
							"All-Time Baseball", MB_OK);
						return 0;
					}
				}

				// if player == tmpPlayer
				// match player with team
				tmpPlayer = tmpTeam->Player;
				GetWindowText(GetDlgItem(hwnd,IDC_PLAYERNAME), szBuffer, strlen(szBuffer));
				while (tmpPlayer->nxtPlayer) {
					if (!strcmp(szBuffer, tmpPlayer->Name))
						break;
						
					 // find the end of teams and add to it
					tmpPlayer = tmpPlayer->nxtPlayer;
				}
				if (strcmp(szBuffer, tmpPlayer->Name)) {
					// find last player of tmpTeam and add to it
					tmpPlayer->nxtPlayer = (PLAYER *) calloc (1,sizeof(PLAYER));
					tmpPlayer = tmpPlayer->nxtPlayer;
					tmpPlayer->Name = (char *) calloc(1, strlen(szBuffer)+1);
					strcpy(tmpPlayer->Name, szBuffer);
				}

				// add to the database
				GetWindowText(GetDlgItem(hwnd,IDC_AVG), szBuffer, 256);
				tmpPlayer->AVG = (unsigned short)strtol(szBuffer, NULL, 10);
				GetWindowText(GetDlgItem(hwnd, IDC_G), szBuffer, 256);
				tmpPlayer->G = (unsigned char)strtol(szBuffer, NULL, 10);
				GetWindowText(GetDlgItem(hwnd,IDC_AB), szBuffer, 256);
				tmpPlayer->AB = (unsigned short)strtol(szBuffer, NULL, 10);
				GetWindowText(GetDlgItem(hwnd, IDC_R), szBuffer, 256);
				tmpPlayer->R = (unsigned char)strtol(szBuffer, NULL, 10);
				GetWindowText(GetDlgItem(hwnd,IDC_H), szBuffer, 256);
				tmpPlayer->H = (unsigned char)strtol(szBuffer, NULL, 10);
				GetWindowText(GetDlgItem(hwnd, IDC_2B), szBuffer, 256);
				tmpPlayer->doubles = (unsigned char)strtol(szBuffer, NULL, 10);
				GetWindowText(GetDlgItem(hwnd,IDC_3B), szBuffer, 256);
				tmpPlayer->triples = (unsigned char)strtol(szBuffer, NULL, 10);
				GetWindowText(GetDlgItem(hwnd, IDC_HR), szBuffer, 256);
				tmpPlayer->HR = (unsigned char)strtol(szBuffer, NULL, 10);
				GetWindowText(GetDlgItem(hwnd,IDC_RBI), szBuffer, 256);
				tmpPlayer->RBI = (unsigned char)strtol(szBuffer, NULL, 10);
				GetWindowText(GetDlgItem(hwnd, IDC_K), szBuffer, 256);
				tmpPlayer->K = (unsigned char)strtol(szBuffer, NULL, 10);
				GetWindowText(GetDlgItem(hwnd,IDC_BB), szBuffer, 256);
				tmpPlayer->BB = (unsigned char)strtol(szBuffer, NULL, 10);
				GetWindowText(GetDlgItem(hwnd, IDC_SB), szBuffer, 256);
				tmpPlayer->SB = (unsigned char)strtol(szBuffer, NULL, 10);
				GetWindowText(GetDlgItem(hwnd,IDC_CS), szBuffer, 256);
				tmpPlayer->CS = (unsigned char)strtol(szBuffer, NULL, 10);

				// get position
				tmpPlayer->Pos = 0;
				if (SendDlgItemMessage(hwnd, IDC_PITCHER, BM_GETCHECK, 0, 0)) 
					tmpPlayer->Pos |= PITCHER;

				if (SendDlgItemMessage(hwnd, IDC_CATCHER, BM_GETCHECK, 0, 0)) 
					tmpPlayer->Pos |= CATCHER;

				if (SendDlgItemMessage(hwnd, IDC_FIRST, BM_GETCHECK, 0, 0)) 
					tmpPlayer->Pos |= FIRST;

				if (SendDlgItemMessage(hwnd, IDC_SECOND, BM_GETCHECK, 0, 0)) 
					tmpPlayer->Pos |= SECOND;

				if (SendDlgItemMessage(hwnd, IDC_SHORT, BM_GETCHECK, 0, 0)) 
					tmpPlayer->Pos |= SHORT;

				if (SendDlgItemMessage(hwnd, IDC_THIRD, BM_GETCHECK, 0, 0)) 
					tmpPlayer->Pos |= THIRD;

				if (SendDlgItemMessage(hwnd, IDC_OUTFIELD, BM_GETCHECK, 0, 0)) 
					tmpPlayer->Pos |= OUTFIELD;

				// add pitching
				if (tmpPlayer->Pos & PITCHER) {
					tmpPlayer->ptrPitching = (PITCHING *) calloc(1, sizeof(PITCHING));
					GetWindowText(GetDlgItem(hwnd, IDC_PG), szBuffer, 256);
					tmpPlayer->ptrPitching->G = (unsigned char)strtol(szBuffer, NULL, 10);
					GetWindowText(GetDlgItem(hwnd,IDC_W), szBuffer, 256);
					tmpPlayer->ptrPitching->W = (unsigned char)strtol(szBuffer, NULL, 10);
					GetWindowText(GetDlgItem(hwnd, IDC_L), szBuffer, 256);
					tmpPlayer->ptrPitching->L = (unsigned char)strtol(szBuffer, NULL, 10);
					GetWindowText(GetDlgItem(hwnd,IDC_PK), szBuffer, 256);
					tmpPlayer->ptrPitching->K = (unsigned short)strtol(szBuffer, NULL, 10);
					GetWindowText(GetDlgItem(hwnd, IDC_PBB), szBuffer, 256);
					tmpPlayer->ptrPitching->BB = (unsigned short)strtol(szBuffer, NULL, 10);
					GetWindowText(GetDlgItem(hwnd,IDC_ER), szBuffer, 256);
					tmpPlayer->ptrPitching->ER = (unsigned char)strtol(szBuffer, NULL, 10);
					GetWindowText(GetDlgItem(hwnd, IDC_ERA), szBuffer, 256);
					tmpPlayer->ptrPitching->ERA = (unsigned short)strtol(szBuffer, NULL, 10);
					GetWindowText(GetDlgItem(hwnd,IDC_BAVG), szBuffer, 256);
					tmpPlayer->ptrPitching->BAVG = (unsigned short)strtol(szBuffer, NULL, 10);
					GetWindowText(GetDlgItem(hwnd, IDC_SHO), szBuffer, 256);
					tmpPlayer->ptrPitching->Sho = (unsigned char)strtol(szBuffer, NULL, 10);
					GetWindowText(GetDlgItem(hwnd,IDC_S), szBuffer, 256);
					tmpPlayer->ptrPitching->S = (unsigned char)strtol(szBuffer, NULL, 10);
					GetWindowText(GetDlgItem(hwnd, IDC_IP), szBuffer, 256);
					tmpPlayer->ptrPitching->IP = (unsigned short)strtol(szBuffer, NULL, 10);
				}
				index = SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETCURSEL, 0, 0);
			    SendDlgItemMessage(hwnd, IDC_TEAM, LB_SETCURSEL, 0, 0);			
				wParam = MAKELONG(IDC_TEAM, LBN_SELCHANGE);
				SendMessage(hwnd, WM_COMMAND, wParam, 0);
			} else if (wParam == IDC_MOVE) {
				// get source and destination
				int index;
				strcpy(szBuffer, "");
				if ((index = SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETTEXT, index, (LPARAM)szBuffer);
				}
				strcat(szBuffer, " ");
				if ((index = SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETTEXT, index, (LPARAM)&szBuffer[5]);
				}
				srcTeam = FindTeam(HeadPtr, szBuffer);
				strcpy(szBuffer, "");
				if ((index = SendDlgItemMessage(hwnd, IDC_YEAR2, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_YEAR2, LB_GETTEXT, index, (LPARAM)szBuffer);
				}
				strcat(szBuffer, " ");
				if ((index = SendDlgItemMessage(hwnd, IDC_TEAM2, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_TEAM2, LB_GETTEXT, index, (LPARAM)&szBuffer[5]);
				}
				dstTeam = FindTeam(HeadPtr, szBuffer);
				srcPlayer = FindPlayer(srcTeam, tmpPlayer->Name);
				tmpPlayer = dstTeam->Player;

				while (tmpPlayer->nxtPlayer) {
					if (!strcmp(szBuffer, tmpPlayer->Name))
						break;
						
					 // find the end of teams and add to it
					tmpPlayer = tmpPlayer->nxtPlayer;
				}

				if (tmpPlayer->nxtPlayer) { 
					MessageBox(NULL, "Player already exists on destination team", "All-Time Baseball", MB_OK);
				} else {
					if (tmpPlayer->nxtPlayer) {
						srcPlayer->nxtPlayer = tmpPlayer->nxtPlayer->nxtPlayer;
					} else {
						srcPlayer->nxtPlayer = NULL;
					}
					tmpPlayer->nxtPlayer = srcPlayer;

					prevPlayer->nxtPlayer = srcPlayer->nxtPlayer;
				}
			} else if (wParam == IDC_DELETE) {
				// delete selected entry
				tmpPlayerBak = tmpTeam->Player;
				if (tmpPlayerBak == tmpPlayer) {
					tmpPlayerBak = tmpPlayerBak->nxtPlayer;
					free(tmpPlayer);
					//tmpPlayer = tmpPlayerBak;
				} else {
					while(tmpPlayerBak->nxtPlayer) {
						if (tmpPlayerBak->nxtPlayer == tmpPlayer) {
							tmpPlayerBak->nxtPlayer = tmpPlayerBak->nxtPlayer->nxtPlayer;
							free(tmpPlayer);
							//tmpPlayer = tmpPlayerBak;
							break;
						}
						tmpPlayerBak = tmpPlayerBak->nxtPlayer;
					}
					//tmpTeam->Player = tmpPlayerBak;
				}
			    index = SendDlgItemMessage(hwnd, IDC_PLAYER, LB_GETCURSEL, 0, 0);			
			    SendDlgItemMessage(hwnd, IDC_PLAYER, LB_DELETESTRING, index, 0);			
			} else if (wParam == IDC_SAVE) {
				// Write to the LegendDB
				HKEY hRegKey;
				DWORD dwType=REG_SZ, dwLength=2048;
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
				if (!(fDB = fopen(szBuffer, "wb"))) 
					return 0;

				tmpTeam = HeadPtr;
				while (tmpTeam) {
					int numPlayers=0;
					unsigned char size = (unsigned char) strlen(tmpTeam->Name);
					fwrite(&size, 1, 1, fDB); // write team size
					fwrite(tmpTeam->Name, 1, size, fDB);
					tmpPlayer = tmpTeam->Player;
					while (tmpPlayer) {
						if ((tmpPlayer->G >= 10 && tmpPlayer->AB > 0) ||
							(tmpPlayer->Pos & PITCHER && tmpPlayer->ptrPitching->G > 10)) 
							numPlayers++;
						tmpPlayer = tmpPlayer->nxtPlayer;
					}
					fwrite(&numPlayers, 1, 1, fDB);
					tmpPlayer = tmpTeam->Player;
					while (tmpPlayer) {
						if ((tmpPlayer->G >= 10 && tmpPlayer->AB > 0) ||
							(tmpPlayer->Pos & PITCHER && tmpPlayer->ptrPitching->G > 10)) {
							size = (unsigned char) strlen(tmpPlayer->Name);
							fwrite(&size, 1, 1, fDB);
							fwrite(tmpPlayer->Name, 1, size, fDB);
							fwrite(&tmpPlayer->AB, 2, 1, fDB);
							if (tmpPlayer->AB > 0) {
								fwrite(&tmpPlayer->AVG, 2, 1, fDB);
								fwrite(&tmpPlayer->G, 1, 1, fDB);
								fwrite(&tmpPlayer->R, 1, 1, fDB);
								fwrite(&tmpPlayer->H, 1, 1, fDB);
								fwrite(&tmpPlayer->doubles, 1, 1, fDB);
								fwrite(&tmpPlayer->triples, 1, 1, fDB);
								fwrite(&tmpPlayer->HR, 1, 1, fDB);
								fwrite(&tmpPlayer->RBI, 1, 1, fDB);
								fwrite(&tmpPlayer->SB, 1, 1, fDB);
								fwrite(&tmpPlayer->CS, 1, 1, fDB);
								fwrite(&tmpPlayer->BB, 1, 1, fDB);
								fwrite(&tmpPlayer->K, 1, 1, fDB);
							}
							fwrite(&tmpPlayer->Pos, 1, 1, fDB);
							//fwrite(&tmpPlayer->AB, 1, 15, fDB); //all stats to POS
							// if pitcher then add pitching stats
							if (tmpPlayer->Pos & PITCHER && tmpPlayer->ptrPitching) {
								fwrite(&tmpPlayer->ptrPitching->ERA, 2, 1, fDB);			
								fwrite(&tmpPlayer->ptrPitching->W, 1, 1, fDB);			
								fwrite(&tmpPlayer->ptrPitching->L, 1, 1, fDB);			
								fwrite(&tmpPlayer->ptrPitching->S, 1, 1, fDB);			
								fwrite(&tmpPlayer->ptrPitching->G, 1, 1, fDB);			
								fwrite(&tmpPlayer->ptrPitching->Sho, 1, 1, fDB);			
								fwrite(&tmpPlayer->ptrPitching->ER, 1, 1, fDB);			
								fwrite(&tmpPlayer->ptrPitching->IP, 2, 1, fDB);			
								fwrite(&tmpPlayer->ptrPitching->BB, 2, 1, fDB);			
								fwrite(&tmpPlayer->ptrPitching->K, 2, 1, fDB);			
								fwrite(&tmpPlayer->ptrPitching->BAVG, 2, 1, fDB);			
							}
						}
						tmpPlayer = tmpPlayer->nxtPlayer;
					}
					tmpTeam = tmpTeam->nxtTeam;
				}
				fclose(fDB);
			} else if (wParam == IDCANCEL) {
				EndDialog(hwnd, 0);
//			} else if (wParam == IDC_CREATE) {
//				MessageBox(NULL, "Create Team", "DEBUG", MB_OK);
//				EndDialog(hwnd, 0);
			}
			return 0;

	}
	return 0;
}

void DisplayPlayerStats(HWND hwnd, PLAYER *tmpPlayer) 
{
	char szBuffer[256];

	SetWindowText(GetDlgItem(hwnd,IDC_PLAYERNAME), tmpPlayer->Name);

	// fill in stats now
	sprintf(szBuffer, "%d", tmpPlayer->G);
	SetWindowText(GetDlgItem(hwnd, IDC_G), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->AVG);
	SetWindowText(GetDlgItem(hwnd, IDC_AVG), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->AB);
	SetWindowText(GetDlgItem(hwnd, IDC_AB), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->R);
	SetWindowText(GetDlgItem(hwnd, IDC_R), szBuffer);
	sprintf(szBuffer, "%d", HIT_TWEEK(tmpPlayer->AB,tmpPlayer->H));
	SetWindowText(GetDlgItem(hwnd, IDC_H), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->doubles);
	SetWindowText(GetDlgItem(hwnd, IDC_2B), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->triples);
	SetWindowText(GetDlgItem(hwnd, IDC_3B), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->HR);
	SetWindowText(GetDlgItem(hwnd, IDC_HR), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->RBI);
	SetWindowText(GetDlgItem(hwnd, IDC_RBI), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->K);
	SetWindowText(GetDlgItem(hwnd, IDC_K), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->BB);
	SetWindowText(GetDlgItem(hwnd, IDC_BB), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->SB);
	SetWindowText(GetDlgItem(hwnd, IDC_SB), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->CS);
	SetWindowText(GetDlgItem(hwnd, IDC_CS), szBuffer);

	// set position
	if (tmpPlayer->Pos & PITCHER) 
		SendDlgItemMessage(hwnd, IDC_PITCHER, BM_SETCHECK, 1, 0);
	else 
		SendDlgItemMessage(hwnd, IDC_PITCHER, BM_SETCHECK, 0, 0);

	if (tmpPlayer->Pos & CATCHER) 
		SendDlgItemMessage(hwnd, IDC_CATCHER, BM_SETCHECK, 1, 0);
	else 
		SendDlgItemMessage(hwnd, IDC_CATCHER, BM_SETCHECK, 0, 0);

	if (tmpPlayer->Pos & FIRST) 
		SendDlgItemMessage(hwnd, IDC_FIRST, BM_SETCHECK, 1, 0);
	else 
		SendDlgItemMessage(hwnd, IDC_FIRST, BM_SETCHECK, 0, 0);

	if (tmpPlayer->Pos & SECOND) 
		SendDlgItemMessage(hwnd, IDC_SECOND, BM_SETCHECK, 1, 0);
	else 
		SendDlgItemMessage(hwnd, IDC_SECOND, BM_SETCHECK, 0, 0);

	if (tmpPlayer->Pos & THIRD) 
		SendDlgItemMessage(hwnd, IDC_THIRD, BM_SETCHECK, 1, 0);
	else 
		SendDlgItemMessage(hwnd, IDC_THIRD, BM_SETCHECK, 0, 0);

	if (tmpPlayer->Pos & SHORT) 
		SendDlgItemMessage(hwnd, IDC_SHORT, BM_SETCHECK, 1, 0);
	else 
		SendDlgItemMessage(hwnd, IDC_SHORT, BM_SETCHECK, 0, 0);

	if (tmpPlayer->Pos & OUTFIELD) 
		SendDlgItemMessage(hwnd, IDC_OUTFIELD, BM_SETCHECK, 1, 0);
	else 
		SendDlgItemMessage(hwnd, IDC_OUTFIELD, BM_SETCHECK, 0, 0);
		
	// check if pitcher
	if (tmpPlayer->ptrPitching) {
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->G);
		SetWindowText(GetDlgItem(hwnd, IDC_PG), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->W);
		SetWindowText(GetDlgItem(hwnd, IDC_W), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->L);
		SetWindowText(GetDlgItem(hwnd, IDC_L), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->K);
		SetWindowText(GetDlgItem(hwnd, IDC_PK), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->BB);
		SetWindowText(GetDlgItem(hwnd, IDC_PBB), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->ER);
		SetWindowText(GetDlgItem(hwnd, IDC_ER), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->ERA);
		SetWindowText(GetDlgItem(hwnd, IDC_ERA), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->BAVG);
		SetWindowText(GetDlgItem(hwnd, IDC_BAVG), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->Sho);
		SetWindowText(GetDlgItem(hwnd, IDC_SHO), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->S);
		SetWindowText(GetDlgItem(hwnd, IDC_S), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->IP);
		SetWindowText(GetDlgItem(hwnd, IDC_IP), szBuffer);
	} else {
		SetWindowText(GetDlgItem(hwnd, IDC_PG), "");
		SetWindowText(GetDlgItem(hwnd, IDC_W), "");
		SetWindowText(GetDlgItem(hwnd, IDC_L), "");
		SetWindowText(GetDlgItem(hwnd, IDC_PK), "");
		SetWindowText(GetDlgItem(hwnd, IDC_PBB), "");
		SetWindowText(GetDlgItem(hwnd, IDC_ER), "");
		SetWindowText(GetDlgItem(hwnd, IDC_ERA), "");
		SetWindowText(GetDlgItem(hwnd, IDC_BAVG), "");
		SetWindowText(GetDlgItem(hwnd, IDC_SHO), "");
		SetWindowText(GetDlgItem(hwnd, IDC_S), "");
		SetWindowText(GetDlgItem(hwnd, IDC_IP), "");
	}
}

void SetTeamPositions(HWND hwnd, TEAM *tmpTeam)
{
	PLAYER *tmpPlayer = tmpTeam->Player;
	int pitcher = 0;
	int first = 0;
	int second = 0;
	int catcher = 0;
	int shortstop = 0;
	int third = 0;
	int outfield = 0;
	char szBuffer[256];

	while (tmpPlayer) {
		if (tmpPlayer->Pos & PITCHER)
			pitcher++;

		if (tmpPlayer->Pos & CATCHER)
			catcher++;

		if (tmpPlayer->Pos & FIRST)
			first++;

		if (tmpPlayer->Pos & SECOND)
			second++;

		if (tmpPlayer->Pos & SHORT)
			shortstop++;

		if (tmpPlayer->Pos & THIRD)
			third++;

		if (tmpPlayer->Pos & OUTFIELD)
			outfield++;

		tmpPlayer = tmpPlayer->nxtPlayer;
	}

	sprintf(szBuffer, "%d", pitcher);
	SetWindowText(GetDlgItem(hwnd, IDC_POS1), szBuffer);
	sprintf(szBuffer, "%d", catcher);
	SetWindowText(GetDlgItem(hwnd, IDC_POS2), szBuffer);
	sprintf(szBuffer, "%d", first);
	SetWindowText(GetDlgItem(hwnd, IDC_POS3), szBuffer);
	sprintf(szBuffer, "%d", second);
	SetWindowText(GetDlgItem(hwnd, IDC_POS4), szBuffer);
	sprintf(szBuffer, "%d", shortstop);
	SetWindowText(GetDlgItem(hwnd, IDC_POS6), szBuffer);
	sprintf(szBuffer, "%d", third);
	SetWindowText(GetDlgItem(hwnd, IDC_POS5), szBuffer);
	sprintf(szBuffer, "%d", outfield);
	SetWindowText(GetDlgItem(hwnd, IDC_POS7), szBuffer);
}

void SaveCustomDB(HWND hwnd)
{
	char szBuffer[256];
	HKEY hRegKey;
	DWORD dwType=REG_SZ, dwLength=2048;
	FILE *fDB;
	TEAM *tmpTeam;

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
	if (!(fDB = fopen(szBuffer, "wb"))) 
		return;

	tmpTeam = HeadCustomPtr;
	while (tmpTeam) {
		int numPlayers=0;
		unsigned char size = (unsigned char) strlen(tmpTeam->Name);
		if (!IsCustomTeamValid(tmpTeam)) {
			sprintf(szBuffer, "The team: '%s' does not contain \n"
								"either enough players (9) or does not contain a \n"
								"player for each position.  Remember, you need 3 \n"
								"outfielders.\n\n"
								"Until a team is complete it will not be displayed\n"
								"as a valid team selection.", tmpTeam->Name);
			MessageBox (hwnd, szBuffer, "All-Time Baseball", MB_OK);
		}
		fwrite(&size, 1, 1, fDB); // write team size
		fwrite(tmpTeam->Name, 1, size, fDB);
		tmpPlayer = tmpTeam->Player;
		while (tmpPlayer) {
			if ((tmpPlayer->G >= 10 && tmpPlayer->AB > 0) ||
				(tmpPlayer->Pos & PITCHER && tmpPlayer->ptrPitching->G > 10)) 
				numPlayers++;
			tmpPlayer = tmpPlayer->nxtPlayer;
		}
		fwrite(&numPlayers, 1, 1, fDB);
		tmpPlayer = tmpTeam->Player;
		while (tmpPlayer) {
			if ((tmpPlayer->G >= 10 && tmpPlayer->AB > 0) ||
				(tmpPlayer->Pos & PITCHER && tmpPlayer->ptrPitching->G > 10)) {
				size = (unsigned char) strlen(tmpPlayer->Name);
				fwrite(&size, 1, 1, fDB);
				fwrite(tmpPlayer->Name, 1, size, fDB);
				fwrite(&tmpPlayer->AB, 2, 1, fDB);
				if (tmpPlayer->AB > 0) {
					fwrite(&tmpPlayer->AVG, 2, 1, fDB);
					fwrite(&tmpPlayer->G, 1, 1, fDB);
					fwrite(&tmpPlayer->R, 1, 1, fDB);
					fwrite(&tmpPlayer->H, 1, 1, fDB);
					fwrite(&tmpPlayer->doubles, 1, 1, fDB);
					fwrite(&tmpPlayer->triples, 1, 1, fDB);
					fwrite(&tmpPlayer->HR, 1, 1, fDB);
					fwrite(&tmpPlayer->RBI, 1, 1, fDB);
					fwrite(&tmpPlayer->SB, 1, 1, fDB);
					fwrite(&tmpPlayer->CS, 1, 1, fDB);
					fwrite(&tmpPlayer->BB, 1, 1, fDB);
					fwrite(&tmpPlayer->K, 1, 1, fDB);
				}
				fwrite(&tmpPlayer->Pos, 1, 1, fDB);
				//fwrite(&tmpPlayer->AB, 1, 15, fDB); //all stats to POS
				// if pitcher then add pitching stats
				if (tmpPlayer->Pos & PITCHER && tmpPlayer->ptrPitching) {
					fwrite(&tmpPlayer->ptrPitching->ERA, 2, 1, fDB);			
					fwrite(&tmpPlayer->ptrPitching->W, 1, 1, fDB);			
					fwrite(&tmpPlayer->ptrPitching->L, 1, 1, fDB);			
					fwrite(&tmpPlayer->ptrPitching->S, 1, 1, fDB);			
					fwrite(&tmpPlayer->ptrPitching->G, 1, 1, fDB);			
					fwrite(&tmpPlayer->ptrPitching->Sho, 1, 1, fDB);			
					fwrite(&tmpPlayer->ptrPitching->ER, 1, 1, fDB);			
					fwrite(&tmpPlayer->ptrPitching->IP, 2, 1, fDB);			
					fwrite(&tmpPlayer->ptrPitching->BB, 2, 1, fDB);			
					fwrite(&tmpPlayer->ptrPitching->K, 2, 1, fDB);			
					fwrite(&tmpPlayer->ptrPitching->BAVG, 2, 1, fDB);			
				}
			}
			tmpPlayer = tmpPlayer->nxtPlayer;
		}
		tmpTeam = tmpTeam->nxtTeam;
	}
	fclose(fDB);
}

int CALLBACK CustomTeamProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
    char szBuffer[256], szYear[5];
	TEAM *tmpTeamPtr;
	TEAM *prevTeam;
	//PLAYER *tmpPlayerBak;
	static PLAYER *tmpPlayerSrc;
	//TEAM *srcTeam;
	//TEAM *dstTeam;
	//int index;
	static BOOL bPlayer = FALSE;
	static BOOL bChanged = FALSE;
	//static char szSearch[100];

	switch (message) {
		case WM_INITDIALOG:
			// Fill Listbox with the year and the team for that year
			tmpTeam = HeadPtr;

			while (tmpTeam) {
				// parse out the year
				strcpy(szBuffer, "");
				//fprintf(fTmp, tmpTeam->Name);
				ParseOutYear(tmpTeam->Name, szBuffer);
				if (szBuffer[0] != 0 &&
				  SendDlgItemMessage(hwnd, IDC_YEAR, LB_FINDSTRING, 0, (LPARAM)szBuffer) == LB_ERR) {
				    SendDlgItemMessage(hwnd, IDC_YEAR, LB_ADDSTRING, 0, (LPARAM)szBuffer);
				}
				prevTeam = tmpTeam;
				tmpTeam = tmpTeam->nxtTeam;
			}
			SendDlgItemMessage(hwnd, IDC_YEAR, LB_SETCURSEL, 0, 0);
			wParam = MAKELONG(IDC_YEAR, LBN_SELCHANGE);
			SendMessage(hwnd, WM_COMMAND, wParam, 0);

			tmpTeamPtr = tmpCustomTeam = HeadCustomPtr;
			while (tmpTeamPtr) {
				if (tmpTeamPtr->Name[0] != 0) { 
				    SendDlgItemMessage(hwnd, IDC_CUSTOMTEAMS, CB_ADDSTRING, 0, (LPARAM)tmpTeamPtr->Name);
				}
				tmpTeamPtr = tmpTeamPtr->nxtTeam;
			}
			SendDlgItemMessage(hwnd, IDC_CUSTOMTEAMS, CB_SETCURSEL, 0, (LPARAM)0);
			wParam = MAKELONG(IDC_CUSTOMTEAMS, CBN_SELCHANGE);
			SendMessage(hwnd, WM_COMMAND, wParam, 0);
			return 0;

		case WM_COMMAND:
			// do this when initialized
			if ((LOWORD(wParam) == IDC_YEAR && HIWORD (wParam) == LBN_SELCHANGE)) {
				strcpy(szYear, "");
				int index;
				if ((index = SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETTEXT, index, (LPARAM)szYear);
				}
				SendDlgItemMessage(hwnd, IDC_TEAM, LB_RESETCONTENT, 0, 0);
				tmpTeam = HeadPtr;
				BOOL bFirst = TRUE;
				while (tmpTeam) {
					if (!bPlayer || (bPlayer && PlayerSearch(tmpTeam, szSearch))) { 
						ParseOutYear(tmpTeam->Name, szBuffer);
						if (!strcmp(szYear, szBuffer)) {
							ParseOutTeam(tmpTeam->Name, szBuffer);
							//if (!bPlayer || bFirst) {
								bFirst = FALSE;
								SendDlgItemMessage(hwnd, IDC_TEAM, LB_ADDSTRING, 0, (LPARAM)szBuffer);
						//	}
						}
					}
					tmpTeam = tmpTeam->nxtTeam;
				}
				if (bFirst) {
					MessageBox(hwnd, "No match was found for this player", "All-Time Baseball", MB_OK);
				} else {
					SendDlgItemMessage(hwnd, IDC_TEAM, LB_SETCURSEL, 0, 0);			
					wParam = MAKELONG(IDC_TEAM, LBN_SELCHANGE);
					SendMessage(hwnd, WM_COMMAND, wParam, 0);
				}
			} else if (LOWORD(wParam) == IDC_TEAM && HIWORD (wParam) == LBN_SELCHANGE) {
				strcpy(szBuffer, "");
				int index;
				if ((index = SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETTEXT, index, (LPARAM)szBuffer);
				}
				strcat(szBuffer, " ");
				if ((index = SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETTEXT, index, (LPARAM)&szBuffer[5]);
				}
				tmpTeam = FindTeam(HeadPtr, szBuffer);
				SendDlgItemMessage(hwnd, IDC_PLAYER, LB_RESETCONTENT, 0, 0);
				tmpPlayer = tmpTeam->Player;
				while (tmpPlayer) {
					SendDlgItemMessage(hwnd, IDC_PLAYER, LB_ADDSTRING, 0, (LPARAM)tmpPlayer->Name);
					tmpPlayer = tmpPlayer->nxtPlayer;
				}

				if (bPlayer) {
					PlayerLBSelect(hwnd);
				} else {
					SendDlgItemMessage(hwnd, IDC_PLAYER, LB_SETCURSEL, 0, 0);
				}
				wParam = MAKELONG(IDC_PLAYER, LBN_SELCHANGE);
				SendMessage(hwnd, WM_COMMAND, wParam, 0);

				SetWindowText(GetDlgItem(hwnd,IDC_TEAMNAME), szBuffer);
			} else if (LOWORD(wParam) == IDC_PLAYER && HIWORD (wParam) == LBN_SELCHANGE) {
				strcpy(szBuffer, "");
				int index;
				if ((index = SendDlgItemMessage(hwnd, IDC_PLAYER, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_PLAYER, LB_GETTEXT, index, (LPARAM)szBuffer);
					SetWindowText(GetDlgItem(hwnd,IDC_PLAYERNAME), szBuffer);
				} else {
					return 0;
				}

				// unselect IDC_CUSTOMPLAYERS
				SendDlgItemMessage(hwnd, IDC_CUSTOMPLAYERS, LB_SETCURSEL, -1, 0);

				tmpPlayer = tmpPlayerSrc = FindPlayer(tmpTeam, szBuffer);

				DisplayPlayerStats(hwnd, tmpPlayer);
			} else if (wParam == IDC_FINDBTN) {
				// Find Player and list teams
				bPlayer = TRUE;
				BOOL bFirstTime = 1;
				GetWindowText(GetDlgItem(hwnd, IDC_FINDPLAYER), szSearch, 99);

				if (strlen(szSearch) < 4) {
					SendDlgItemMessage(hwnd, IDC_YEAR, LB_RESETCONTENT, 0, 0);
					SendDlgItemMessage(hwnd, IDC_TEAM, LB_RESETCONTENT, 0, 0);
					MessageBox(hwnd, "Please enter at least 4 characters for the player search", "All-Time Baseball", MB_OK);
					tmpPlayerSrc = NULL;
					return 0;
				}
				tmpTeam = HeadPtr;

				while (tmpTeam) {
					// parse out the year
					if (PlayerSearch(tmpTeam, szSearch)) {
						if (bFirstTime) {
							bFirstTime = 0;
							SendDlgItemMessage(hwnd, IDC_YEAR, LB_RESETCONTENT, 0, 0);
							SendDlgItemMessage(hwnd, IDC_TEAM, LB_RESETCONTENT, 0, 0);
						}
						strcpy(szBuffer, "");
						ParseOutYear(tmpTeam->Name, szBuffer);
						if (szBuffer[0] != 0 &&
						  SendDlgItemMessage(hwnd, IDC_YEAR, LB_FINDSTRING, 0, (LPARAM)szBuffer) == LB_ERR) {
							SendDlgItemMessage(hwnd, IDC_YEAR, LB_ADDSTRING, 0, (LPARAM)szBuffer);
						}
					} 
					prevTeam = tmpTeam;
					tmpTeam = tmpTeam->nxtTeam;
				}

				if (bFirstTime) {
					SendDlgItemMessage(hwnd, IDC_YEAR, LB_RESETCONTENT, 0, 0);
					MessageBox(hwnd, "No match was found for this player", "All-Time Baseball", MB_OK);
					tmpPlayerSrc = NULL;
				} else {
					SendDlgItemMessage(hwnd, IDC_YEAR, LB_SETCURSEL, 0, 0);
					wParam = MAKELONG(IDC_YEAR, LBN_SELCHANGE);
					SendMessage(hwnd, WM_COMMAND, wParam, 0);
				}
			} else if (wParam == IDC_RENAMETEAM) {
				if (tmpCustomTeam) {
					GetWindowText(GetDlgItem(hwnd, IDC_CUSTOMNAME), szBuffer, 256);
					if (tmpCustomTeam->Name) {
						free(tmpCustomTeam->Name);
						tmpCustomTeam->Name = (char *) malloc (strlen(szBuffer) + 1);
						if (tmpCustomTeam->Name) {
							strcpy(tmpCustomTeam->Name, szBuffer);
							bChanged = TRUE;
							SetWindowText(GetDlgItem(hwnd,IDC_CUSTOMGRP), szBuffer);
						} else {
							MessageBox (hwnd, "Memory allocation error.", "All-Time Baseball", MB_OK);
						}
					}
				}
			} else if (wParam == IDC_NEWTEAM) {
				// Verify that team name does not exist
				GetWindowText(GetDlgItem(hwnd,IDC_CUSTOMNAME), szBuffer, 256);
				tmpCustomTeam = HeadCustomPtr;
				while (tmpCustomTeam && tmpCustomTeam->nxtTeam) {
					if (!strcmp(szBuffer, tmpCustomTeam->Name))
						break;
						
					 // find the end of teams and add to it
					tmpCustomTeam = tmpCustomTeam->nxtTeam;
				}

				if (tmpCustomTeam && !strcmp(szBuffer, tmpCustomTeam->Name)) {
					MessageBox(hwnd, 
						"The team already exists.  Please choose a unique name.", 
						"All-Time Baseball", MB_OK);
				} else {
					if (tmpCustomTeam) {
						tmpCustomTeam->nxtTeam = (TEAM *) calloc(1,sizeof(TEAM));
						tmpCustomTeam = tmpCustomTeam->nxtTeam;
					} else {
						tmpCustomTeam = (TEAM *) calloc(1,sizeof(TEAM));
						HeadCustomPtr = tmpCustomTeam;
					}
					tmpCustomTeam->Name = (char *) calloc(1, strlen(szBuffer)+1);
					strcpy(tmpCustomTeam->Name, szBuffer);
					bChanged = TRUE;
					SendDlgItemMessage(hwnd, IDC_CUSTOMTEAMS, CB_ADDSTRING, 0, (LPARAM)szBuffer);
					SendDlgItemMessage(hwnd, IDC_CUSTOMTEAMS, CB_SELECTSTRING, 0, (LPARAM)szBuffer);
					wParam = MAKELONG(IDC_CUSTOMTEAMS, CBN_SELCHANGE);
					SendMessage(hwnd, WM_COMMAND, wParam, 0);
				}
			} else if (LOWORD(wParam) == IDC_CUSTOMTEAMS && HIWORD (wParam) == LBN_SELCHANGE) {
				// set name in group area
				int index = SendDlgItemMessage(hwnd,IDC_CUSTOMTEAMS, CB_GETCURSEL, 0, 0);
				if (index == CB_ERR) {
					return 0;
				}
				//GetWindowText(GetDlgItem(hwnd,IDC_CUSTOMTEAMS), szBuffer, 256);
				SendDlgItemMessage(hwnd, IDC_CUSTOMTEAMS, CB_GETLBTEXT, index, (LPARAM)szBuffer);
				SetWindowText(GetDlgItem(hwnd,IDC_CUSTOMGRP), szBuffer);
				tmpCustomTeam = HeadCustomPtr;
				while (tmpCustomTeam) {
					if (!strcmp(szBuffer, tmpCustomTeam->Name)) {
						break;
					}
						
					tmpCustomTeam = tmpCustomTeam->nxtTeam;
				}

				if (!tmpCustomTeam) {
					MessageBox(hwnd, 
						"The team does not exist.  Please choose a valid team name.", 
						"All-Time Baseball", MB_OK);
				} else {
					SendDlgItemMessage(hwnd, IDC_CUSTOMPLAYERS, LB_RESETCONTENT, 0, 0);

				    // fill players list
					tmpPlayer = tmpCustomTeam->Player;
					while (tmpPlayer) {
						SendDlgItemMessage(hwnd, IDC_CUSTOMPLAYERS, LB_ADDSTRING, 0, (LPARAM) tmpPlayer->Name);
						tmpPlayer = tmpPlayer->nxtPlayer;
					}
				}
				SetTeamPositions(hwnd, tmpCustomTeam);
			} else if (LOWORD(wParam) == IDC_CUSTOMPLAYERS && HIWORD (wParam) == LBN_SELCHANGE) {
				strcpy(szBuffer, "");
				int index;
				if ((index = SendDlgItemMessage(hwnd, IDC_CUSTOMPLAYERS, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_CUSTOMPLAYERS, LB_GETTEXT, index, (LPARAM)szBuffer);
					SetWindowText(GetDlgItem(hwnd,IDC_PLAYERNAME), szBuffer);
				} else {
					return 0;
				}

				// unselect IDC_PLAYER
				SendDlgItemMessage(hwnd, IDC_PLAYER, LB_SETCURSEL, -1, 0);

				tmpPlayer = FindPlayer(tmpCustomTeam, szBuffer);

				DisplayPlayerStats(hwnd, tmpPlayer);
			} else if (wParam == IDC_DELETETEAM) {
				int index = SendDlgItemMessage(hwnd,IDC_CUSTOMTEAMS, CB_GETCURSEL, 0, 0);
				if (index == CB_ERR) {
					MessageBox(hwnd, "Team must be selected before it can be deleted", "All-Time Baseball", MB_OK);
					return 0;
				}
				GetWindowText(GetDlgItem(hwnd,IDC_CUSTOMTEAMS), szBuffer, 256);
				tmpTeam = prevTeam = HeadCustomPtr;
				while (tmpTeam->nxtTeam) {
					if (!strcmp(szBuffer, tmpTeam->Name))
						break;
						
					prevTeam = tmpTeam;
					tmpTeam = tmpTeam->nxtTeam;
				}

				if (strcmp(szBuffer, tmpTeam->Name)) {
					MessageBox(hwnd, 
						"The team does not exist.  Please choose a valid team name.", 
						"All-Time Baseball", MB_OK);
				} else {
					if (tmpTeam == HeadCustomPtr) {
						HeadCustomPtr = tmpTeam->nxtTeam;
					} else {
						prevTeam->nxtTeam = tmpTeam->nxtTeam;
					}
					free(tmpTeam->Name);
					free(tmpTeam);
					bChanged = TRUE;
					SendDlgItemMessage(hwnd, IDC_CUSTOMTEAMS, CB_DELETESTRING, index, 0);
					if (index > 0) {
						SendDlgItemMessage(hwnd, IDC_CUSTOMTEAMS, CB_SETCURSEL, index - 1, 0);
						wParam = MAKELONG(IDC_YEAR, LBN_SELCHANGE);
						SendMessage(hwnd, WM_COMMAND, wParam, 0);
					} else {
						SetWindowText(GetDlgItem(hwnd, IDC_CUSTOMTEAMS), "");
						SetWindowText(GetDlgItem(hwnd, IDC_CUSTOMGRP), "Custom Team");
						SendDlgItemMessage(hwnd, IDC_CUSTOMPLAYERS, LB_RESETCONTENT, 0, 0);
					}
				}
			} else if (wParam == IDC_ADDPLAYER) {
				// add selected entry to the custom player list
				int index = SendDlgItemMessage(hwnd,IDC_PLAYER, LB_GETCURSEL, 0, 0);
				if (index == LB_ERR) {
					MessageBox(hwnd, "No player has been selected", "All-Time Baseball", MB_OK);
					return 0;
				} 

				if (!HeadCustomPtr || !tmpCustomTeam) {
					MessageBox(hwnd, "A Custom Team must first be created before players can be added.", 
						"All-Time Baseball", MB_OK);
					return 0;
				}

				SendDlgItemMessage(hwnd, IDC_PLAYER, LB_GETTEXT, index, (LPARAM)szBuffer);
				PLAYER *newPlayer;
				if (FindPlayer(tmpCustomTeam, szBuffer)) {
					MessageBox(hwnd, "This player already exists on the team", "All-Time Baseball", MB_OK);
				} else {
					SendDlgItemMessage(hwnd,IDC_CUSTOMPLAYERS, LB_ADDSTRING, 0, (LPARAM)szBuffer);

					newPlayer = (PLAYER *) calloc(1, sizeof(PLAYER));

					// copy found player to new location
					*newPlayer = *tmpPlayerSrc;
					newPlayer->nxtPlayer = NULL;
					if (tmpPlayerSrc->ptrPitching) {
						newPlayer->ptrPitching = (PITCHING *) calloc(1, sizeof(PITCHING));
						*newPlayer->ptrPitching = *tmpPlayerSrc->ptrPitching;
					}
					newPlayer->Name = (char *) malloc(strlen(szBuffer)+1);
					strcpy(newPlayer->Name, szBuffer);

					// add to the end of the team
					if (tmpCustomTeam->Player) {
						tmpPlayer = tmpCustomTeam->Player;

						while (tmpPlayer->nxtPlayer) {
							tmpPlayer = tmpPlayer->nxtPlayer;
						}
						tmpPlayer->nxtPlayer = newPlayer;
					} else {
						tmpCustomTeam->Player = newPlayer;
					}
					bChanged = TRUE;
					SetTeamPositions(hwnd, tmpCustomTeam);
				}
			} else if (wParam == IDC_DELETEPLAYER) {
				// delete selected entry
			    int index = SendDlgItemMessage(hwnd, IDC_CUSTOMPLAYERS, LB_GETCURSEL, 0, 0);

				if (index == LB_ERR) {
					MessageBox(hwnd, "A Custom Team Player must be selected to delete", "All-Time Baseball", MB_OK);
				    return 0;
				}

				SendDlgItemMessage(hwnd, IDC_CUSTOMPLAYERS, LB_GETTEXT, index, (LPARAM) szBuffer);
			    SendDlgItemMessage(hwnd, IDC_CUSTOMPLAYERS, LB_DELETESTRING, index, 0);	

				// find player and delete
				PLAYER *prevPlayer = NULL;

				tmpPlayer = tmpCustomTeam->Player;
				while (tmpPlayer) {
					if (!strcmp(tmpPlayer->Name, szBuffer)) 
						break;
					
					prevPlayer = tmpPlayer;
					tmpPlayer = tmpPlayer->nxtPlayer;
				}

				if (tmpPlayer) {
					if (prevPlayer == NULL) {
						tmpCustomTeam->Player = tmpPlayer->nxtPlayer; 
					} else {
						prevPlayer->nxtPlayer = tmpPlayer->nxtPlayer;
					}
					free(tmpPlayer->Name);
					free(tmpPlayer->ptrPitching);
					free(tmpPlayer);
				}
				
				bChanged = TRUE;

				// reset selection
				if (index > 0)
					SendDlgItemMessage(hwnd, IDC_CUSTOMPLAYERS, LB_SETCURSEL, index-1, 0);

				SetTeamPositions(hwnd, tmpCustomTeam);

			} else if (wParam == IDC_SAVEDB) {
				// Write to the CustomDB
				SaveCustomDB(hwnd);
				bChanged = FALSE;

			} else if (wParam == IDCANCEL) {
				if (bChanged) {
					if (MessageBox(hwnd, "Do you want to save your changes?", 
						"All-Time Baseball", MB_YESNO) == IDYES)
						SaveCustomDB(hwnd);
				}
				bChanged = FALSE;
				bPlayer = FALSE;

				EndDialog(hwnd, 0);
			} else if (wParam == IDC_ALLTEAMS) {
				SendDlgItemMessage(hwnd, IDC_YEAR, LB_RESETCONTENT, 0, 0);
				SendDlgItemMessage(hwnd, IDC_TEAM, LB_RESETCONTENT, 0, 0);
				bPlayer = FALSE;
				tmpTeam = HeadPtr;

				while (tmpTeam) {
					// parse out the year
					strcpy(szBuffer, "");
					//fprintf(fTmp, tmpTeam->Name);
					ParseOutYear(tmpTeam->Name, szBuffer);
					if (szBuffer[0] != 0 &&
					  SendDlgItemMessage(hwnd, IDC_YEAR, LB_FINDSTRING, 0, (LPARAM)szBuffer) == LB_ERR) {
						SendDlgItemMessage(hwnd, IDC_YEAR, LB_ADDSTRING, 0, (LPARAM)szBuffer);
						//SendDlgItemMessage(hwnd, IDC_TEAM, LB_ADDSTRING, 0, (LPARAM)&szBuffer[4]);
					}
					prevTeam = tmpTeam;
					tmpTeam = tmpTeam->nxtTeam;
				}
				SendDlgItemMessage(hwnd, IDC_YEAR, LB_SETCURSEL, 0, 0);
				wParam = MAKELONG(IDC_YEAR, LBN_SELCHANGE);
				SendMessage(hwnd, WM_COMMAND, wParam, 0);
				return 0;
			}
			return 0;

	}
	return 0;
}

int CALLBACK SelectTeamProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
    char szBuffer[256], szYear[5], szTeam[256];
	TEAM *prevTeam;
	int  index;
	int  year;
	int  iGenerate=0;

	switch (message) {
		case WM_INITDIALOG:
			// Fill Listbox with the year and the team for that year
			tmpTeam = HeadPtr;

			while (tmpTeam) {
				// parse out the year
				strcpy(szBuffer, "");
				//fprintf(fTmp, tmpTeam->Name);
				ParseOutYear(tmpTeam->Name, szBuffer);
				if (szBuffer[0] != 0 &&
				  SendDlgItemMessage(hwnd, IDC_YEAR, LB_FINDSTRING, 0, (LPARAM)szBuffer) == LB_ERR) {
				    SendDlgItemMessage(hwnd, IDC_YEAR, LB_ADDSTRING, 0, (LPARAM)szBuffer);
				    SendDlgItemMessage(hwnd, IDC_YEAR2, LB_ADDSTRING, 0, (LPARAM)szBuffer);
				}
				prevTeam = tmpTeam;
				tmpTeam = tmpTeam->nxtTeam;
			}

			if (AnyValidCustomTeams ()) {
				SendDlgItemMessage(hwnd, IDC_YEAR, LB_INSERTSTRING, 0, (LPARAM)"Custom");
				SendDlgItemMessage(hwnd, IDC_YEAR2, LB_INSERTSTRING, 0, (LPARAM)"Custom");
			} else {
				if (HeadCustomPtr)
					MessageBox(hwnd, "No valid custom teams have been detected.  This \n"
								 "is usually because a team has been saved without \n"
								 "having at least 9 members and a member for every \n"
								 "position.  \n\n"
								 "This can be fixed by clicking the 'Custom Team'\n"
								 "button and further editing the missing team.",
								 "All-Time Baseball", MB_OK);
			}

			//fclose(fTmp);
			if (bTrial) {
				year = SendDlgItemMessage(hwnd, IDC_YEAR, LB_FINDSTRING, 0, (LPARAM) "2009");
			} else {
				year = 0;
			}

			SendDlgItemMessage(hwnd, IDC_YEAR, LB_SETCURSEL, year, 0);
			wParam = MAKELONG(IDC_YEAR, LBN_SELCHANGE);
			SendMessage(hwnd, WM_COMMAND, wParam, 0);
			SendDlgItemMessage(hwnd, IDC_YEAR2, LB_SETCURSEL, year, 0);
			wParam = MAKELONG(IDC_YEAR2, LBN_SELCHANGE);
			SendMessage(hwnd, WM_COMMAND, wParam, 0);
			return 0;

		case WM_COMMAND:
			// do this when initialized
			if (LOWORD(wParam) == IDC_YEAR && HIWORD (wParam) == LBN_SELCHANGE) {
				strcpy(szYear, "");
				int index, trialIndex;
				trialIndex = SendDlgItemMessage(hwnd, IDC_YEAR, LB_FINDSTRING, 0, (LPARAM) "1970");
				if ((index = SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETTEXT, index, (LPARAM)szYear);
				}

				if (index < trialIndex && bTrial) {
					SendDlgItemMessage(hwnd, IDC_YEAR, LB_SETCURSEL, trialIndex, 0);
					if (MessageBox(hwnd, 
					  "Teams before 1970, AllStar and Custom Teams can only be accessed if the \nprogram is registered.  Do you want to register now?", 
					  "All-Time Baseball", MB_YESNO) == IDYES) {
						PurchaseNow(hwnd);
					} else {
						return 0;
					}
				}
				SendDlgItemMessage(hwnd, IDC_TEAM, LB_RESETCONTENT, 2, 0);
				if (strcmp(szYear, "Custom")) {
					tmpTeam = HeadPtr;
					while (tmpTeam) {
						ParseOutYear(tmpTeam->Name, szBuffer);
						if (!strcmp(szYear, szBuffer)) {
							ParseOutTeam(tmpTeam->Name, szBuffer);
							SendDlgItemMessage(hwnd, IDC_TEAM, LB_ADDSTRING, 0, (LPARAM)szBuffer);
						}
						tmpTeam = tmpTeam->nxtTeam;
					}
				} else {
					int invalidTeam = 0;
					tmpCustomTeam = tmpTeam = HeadCustomPtr;
					while (tmpCustomTeam) {
						if (IsCustomTeamValid(tmpCustomTeam))
							SendDlgItemMessage(hwnd, IDC_TEAM, LB_ADDSTRING, 0, (LPARAM)tmpCustomTeam->Name);
						else
							invalidTeam++;

						tmpCustomTeam = tmpCustomTeam->nxtTeam;
					}

					if (invalidTeam) {
						MessageBox(hwnd, "Invalid custom teams have been detected.  This \n"
								 "is usually because a team has been saved without \n"
								 "having at least 9 members and a member for every \n"
								 "position.\n\n"
								 "This can be fixed by clicking the 'Custom Team' \n"
								 "button and further editing the missing team.",
								 "All-Time Baseball", MB_OK);
					}
				}
			    SendDlgItemMessage(hwnd, IDC_TEAM, LB_SETCURSEL, 2, 0);			
				wParam = MAKELONG(IDC_TEAM, LBN_SELCHANGE);
				SendMessage(hwnd, WM_COMMAND, wParam, 0);
			} else if (LOWORD(wParam) == IDC_YEAR2 && HIWORD (wParam) == LBN_SELCHANGE) {
				strcpy(szYear, "");
				int index, trialIndex;
				trialIndex = SendDlgItemMessage(hwnd, IDC_YEAR2, LB_FINDSTRING, 0, (LPARAM) "1970");
				if ((index = SendDlgItemMessage(hwnd, IDC_YEAR2, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_YEAR2, LB_GETTEXT, index, (LPARAM)szYear);
				}
				if (index < trialIndex && bTrial) {
					SendDlgItemMessage(hwnd, IDC_YEAR2, LB_SETCURSEL, trialIndex, 0);
					if (MessageBox(hwnd, 
					  "Teams before 1970, AllStar and Custom Teams can only be accessed if the \nprogram is registered.  Do you want to register now?", 
					  "All-Time Baseball", MB_YESNO) == IDYES) {
						PurchaseNow(hwnd);
					} else {
						return 0;
					}
				}
				SendDlgItemMessage(hwnd, IDC_TEAM2, LB_RESETCONTENT, 2, 0);
				if (strcmp(szYear, "Custom")) {
					tmpTeam = HeadPtr;
					while (tmpTeam) {
						ParseOutYear(tmpTeam->Name, szBuffer);
						if (!strcmp(szYear, szBuffer)) {
							ParseOutTeam(tmpTeam->Name, szBuffer);
							SendDlgItemMessage(hwnd, IDC_TEAM2, LB_ADDSTRING, 0, (LPARAM)szBuffer);
						}
						tmpTeam = tmpTeam->nxtTeam;
					}
				} else {
					tmpCustomTeam = tmpTeam = HeadCustomPtr;
					while (tmpCustomTeam) {
						if (IsCustomTeamValid(tmpCustomTeam))
							SendDlgItemMessage(hwnd, IDC_TEAM2, LB_ADDSTRING, 0, (LPARAM)tmpCustomTeam->Name);
						tmpCustomTeam = tmpCustomTeam->nxtTeam;
					}
				}
				SendDlgItemMessage(hwnd, IDC_TEAM2, LB_SETCURSEL, 2, 0);
				wParam = MAKELONG(IDC_TEAM2, LBN_SELCHANGE);
				SendMessage(hwnd, WM_COMMAND, wParam, 0);
			} else if (LOWORD(wParam) == IDC_TEAM && HIWORD (wParam) == LBN_SELCHANGE) {
				index = SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETCURSEL, 0, 0);
				SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETTEXT, index, (LPARAM)szTeam);
				if (bTrial && (!strcmp("AllStars AL", szTeam) || !strcmp("AllStars NL", szTeam))) {
					// require registration
					SendDlgItemMessage(hwnd, IDC_TEAM, LB_SETCURSEL, 2, 0);
					if (MessageBox(hwnd, 
					  "Teams before 1970, AllStar and Custom Teams can only be accessed if the \nprogram is registered.  Do you want to register now?", 
					  "All-Time Baseball", MB_YESNO) == IDYES) {
						PurchaseNow(hwnd);
					} else {
						return 0;
					}
				} else {
					index = SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETCURSEL, 0, 0);
					SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETTEXT, index, LPARAM(szBuffer));
					index = SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETCURSEL, 0, 0);
					strcat(szBuffer, " ");
					SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETTEXT, index, LPARAM(&szBuffer[5]));
					if (!strncmp(szBuffer, "Cust", 4)) {
						BallGame.Team1 = FindTeam(HeadCustomPtr, &szBuffer[5]);
					} else {
						BallGame.Team1 = FindTeam(HeadPtr, szBuffer);
					}

					tmpTeam = BallGame.Team1;
					BallGame.displayTeam = 1;
					BallGame.SortAVG(tmpTeam);
					BallGame.SortERA(tmpTeam);
				}
			} else if (LOWORD(wParam) == IDC_TEAM2 && HIWORD (wParam) == LBN_SELCHANGE) {
				index = SendDlgItemMessage(hwnd, IDC_TEAM2, LB_GETCURSEL, 0, 0);
				SendDlgItemMessage(hwnd, IDC_TEAM2, LB_GETTEXT, index, (LPARAM)szTeam);
				if (bTrial && (!strcmp("AllStars AL", szTeam) || !strcmp("AllStars NL", szTeam))) {
					// require registration
					SendDlgItemMessage(hwnd, IDC_TEAM2, LB_SETCURSEL, 2, 0);
					if (MessageBox(hwnd, 
					  "Teams before 1970, AllStar and Custom Teams can only be accessed if the \nprogram is registered.  Do you want to register now?", 
					  "All-Time Baseball", MB_YESNO) == IDYES) {
						PurchaseNow(hwnd);
					} else {
						return 0;
					}
				} else {
					index = SendDlgItemMessage(hwnd, IDC_YEAR2, LB_GETCURSEL, 0, 0);
					SendDlgItemMessage(hwnd, IDC_YEAR2, LB_GETTEXT, index, LPARAM(szBuffer));
					index = SendDlgItemMessage(hwnd, IDC_TEAM2, LB_GETCURSEL, 0, 0);
					strcat(szBuffer, " ");
					SendDlgItemMessage(hwnd, IDC_TEAM2, LB_GETTEXT, index, LPARAM(&szBuffer[5]));
					if (!strncmp(szBuffer, "Cust", 4)) {
						BallGame.Team2 = FindTeam(HeadCustomPtr, &szBuffer[5]);
					} else {
						BallGame.Team2 = FindTeam(HeadPtr, szBuffer);
					}
					tmpTeam = BallGame.Team2;
					BallGame.displayTeam = 2;
					BallGame.SortAVG(tmpTeam);
					BallGame.SortERA(tmpTeam);
				}
			} else if (wParam == IDC_ROSTER1) { 
				BallGame.displayTeam = 1;
				if ((index = SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETTEXT, index, (LPARAM)szBuffer);
				}
				strcat(szBuffer, " ");
				if ((index = SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETTEXT, index, (LPARAM)&szBuffer[5]);
				}
				if (!strncmp(szBuffer, "Cust", 4)) {
					tmpTeam = FindTeam(HeadCustomPtr, &szBuffer[5]);
				} else {
					tmpTeam = FindTeam(HeadPtr, szBuffer);
				}
				BallGame.Team1 = tmpTeam;
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_TEAM_STATS), hwnd,
						(DLGPROC)TeamStatsProc)) {
				}
			} else if (wParam == IDC_ROSTER2) { 
				BallGame.displayTeam = 2;
				if ((index = SendDlgItemMessage(hwnd, IDC_YEAR2, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_YEAR2, LB_GETTEXT, index, (LPARAM)szBuffer);
				}
				strcat(szBuffer, " ");
				if ((index = SendDlgItemMessage(hwnd, IDC_TEAM2, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_TEAM2, LB_GETTEXT, index, (LPARAM)&szBuffer[5]);
				}
				if (!strncmp(szBuffer, "Cust", 4)) {
					tmpTeam = FindTeam(HeadCustomPtr, &szBuffer[5]);
				} else {
					tmpTeam = FindTeam(HeadPtr, szBuffer);
				}
				BallGame.Team2 = tmpTeam;
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_TEAM_STATS), hwnd,
						(DLGPROC)TeamStatsProc)) {
				}
			} else if (wParam == IDC_DBCHANGE) {
				EndDialog(hwnd, 0);
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_DB_FIX), hwnd,
						(DLGPROC)DBChangeProc)) {
				}
			} else if (wParam == IDC_CUSTOMTEAM) {
				//EndDialog(hwnd, 0);
				if (bTrial) {
					if (MessageBox(hwnd, 
						"This is the place to build a team with players from any team\n"
						"or generation.  However, building a custom team requires \n"
						"a permanent license.\n\n"
						"Would you like to register now?",
						"All-Time Baseball", MB_YESNO) == IDYES)
						PurchaseNow(hwnd);
				} else {
					BOOL bValidCustom = AnyValidCustomTeams();

					if (DialogBox (hInst, MAKEINTRESOURCE(IDD_CUSTOMTEAM), hwnd,
							(DLGPROC)CustomTeamProc)) {
					}
					// restore team lists
					if (!bValidCustom && AnyValidCustomTeams ()) {
						SendDlgItemMessage(hwnd, IDC_YEAR, LB_INSERTSTRING, 0, (LPARAM)"Custom");
						SendDlgItemMessage(hwnd, IDC_YEAR2, LB_INSERTSTRING, 0, (LPARAM)"Custom");
					} else if (bValidCustom && !AnyValidCustomTeams()) {
						SendDlgItemMessage(hwnd, IDC_YEAR, LB_DELETESTRING, 0, 0);
						SendDlgItemMessage(hwnd, IDC_YEAR2, LB_DELETESTRING, 0, 0);
					}
					SendDlgItemMessage(hwnd, IDC_YEAR, LB_SETCURSEL, 0, 0);
					wParam = MAKELONG(IDC_YEAR, LBN_SELCHANGE);
					SendMessage(hwnd, WM_COMMAND, wParam, 0);
					SendDlgItemMessage(hwnd, IDC_YEAR2, LB_SETCURSEL, 0, 0);
					wParam = MAKELONG(IDC_YEAR2, LBN_SELCHANGE);
					SendMessage(hwnd, WM_COMMAND, wParam, 0);
				}
			}
			return 0;

		case WM_NOTIFY:
		{
			LPPSHNOTIFY psNotify = (LPPSHNOTIFY) lParam;
			LPNMHDR pnmh = (LPNMHDR) lParam;
			HWND hwndSheet;

			switch (pnmh->code) {
				case PSN_SETACTIVE:
					hwndSheet = GetParent(hwnd);
					PropSheet_SetWizButtons(hwndSheet, PSWIZB_NEXT);
					break;
				case PSN_WIZNEXT:
					// Handle Next Button by setting tmpTeam to selected team
					index = SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETCURSEL, 0, 0);
					SendDlgItemMessage(hwnd, IDC_YEAR, LB_GETTEXT, index, LPARAM(szBuffer));
					index = SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETCURSEL, 0, 0);
					strcat(&szBuffer[4], " ");
					SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETTEXT, index, LPARAM(&szBuffer[5]));
					if (!strncmp(szBuffer, "Cust", 4)) {
						BallGame.Team1 = FindTeam(HeadCustomPtr, &szBuffer[5]);
					} else {
						BallGame.Team1 = FindTeam(HeadPtr, szBuffer);
					}
					
					index = SendDlgItemMessage(hwnd, IDC_YEAR2, LB_GETCURSEL, 0, 0);
					SendDlgItemMessage(hwnd, IDC_YEAR2, LB_GETTEXT, index, LPARAM(szBuffer));
					index = SendDlgItemMessage(hwnd, IDC_TEAM2, LB_GETCURSEL, 0, 0);
					strcat(&szBuffer[4], " ");
					SendDlgItemMessage(hwnd, IDC_TEAM2, LB_GETTEXT, index, LPARAM(&szBuffer[5]));
					if (!strncmp(szBuffer, "Cust", 4)) {
						BallGame.Team2 = FindTeam(HeadCustomPtr, &szBuffer[5]);
					} else {
						BallGame.Team2 = FindTeam(HeadPtr, szBuffer);
					}

					tmpTeam = BallGame.Team1;
					BallGame.Lineup = BallGame.Lineup1;
					BallGame.Pos = &BallGame.Pos1;
					if (SendDlgItemMessage(hwnd, IDC_DH, BM_GETCHECK, 0, 0) == BST_CHECKED) 
						BallGame.dh = 1;
					else
						BallGame.dh = 0;

					return 1;
			}
		}
	}
	return 0;
}

TEAM *FindTeam(TEAM *GenHeadPtr, char *szBuffer)
{
	tmpTeam = GenHeadPtr;
	while (tmpTeam) {
		if (!strcmp(szBuffer, tmpTeam->Name)) {
			break;
		}
		tmpTeam = tmpTeam->nxtTeam;
	}
	return tmpTeam;
}

PLAYER *FindPlayer(TEAM *tmpTeam, char *szBuffer)
{
	if (!tmpTeam)
		return 0;

	PLAYER *tmpPlayer = tmpTeam->Player;
	prevPlayer = tmpPlayer;

	while (tmpPlayer) {
		if (!strcmp(szBuffer, tmpPlayer->Name)) {
			break;
		}
		prevPlayer = tmpPlayer;
		tmpPlayer = tmpPlayer->nxtPlayer;
	}
	prevPlayer = tmpPlayer;

	return tmpPlayer;
}

BOOL GameAvailable(PLAYER *tmpPlayer)
{
	int i;
	PLAYER **GameStats;
	PLAYER *gamePlayer;

	if (BallGame.displayTeam == 1)
		GameStats = BallGame.GameStats1;
	else
		GameStats = BallGame.GameStats2;

	// compare tmpPlayer with GameStats players
	for (i=0;i<10;i++) {
		gamePlayer = GameStats[i];
		while (gamePlayer) {
			if (!strcmp(gamePlayer->Name, tmpPlayer->Name))
				return FALSE;

			gamePlayer = gamePlayer->nxtPlayer;
		}
	}
	return TRUE;
}

BOOL Available (BOOL bInclusive)
{
	if (BallGame.Pos->Pitcher) {
		if ((bInclusive && Position != PITCHER) || !bInclusive) {
		    if (!strcmp(BallGame.Pos->Pitcher->Name, tmpPlayer->Name))
			    return FALSE;
		}
	}
	if (BallGame.Pos->Catcher) {
		if ((bInclusive && Position != CATCHER) || !bInclusive) {
			if (!strcmp(BallGame.Pos->Catcher->Name, tmpPlayer->Name))
				return FALSE;
		}
	}
	if (BallGame.Pos->First) {
		if ((bInclusive && Position != FIRST) || !bInclusive) {
			if (!strcmp(BallGame.Pos->First->Name, tmpPlayer->Name))
				return FALSE;
		}
	}
	if (BallGame.Pos->Second) {
		if ((bInclusive && Position != SECOND) || !bInclusive) {
			if (!strcmp(BallGame.Pos->Second->Name, tmpPlayer->Name))
				return FALSE;
		}
	}
	if (BallGame.Pos->Short) {
		if ((bInclusive && Position != SHORT) || !bInclusive) {
			if (!strcmp(BallGame.Pos->Short->Name, tmpPlayer->Name))
				return FALSE;
		}
	}
	if (BallGame.Pos->Third) {
		if ((bInclusive && Position != THIRD) || !bInclusive) {
			if (!strcmp(BallGame.Pos->Third->Name, tmpPlayer->Name))
				return FALSE;
		}
	}
	if (BallGame.Pos->Outfield1) {
		if ((bInclusive && (Position != OUTFIELD || Outfield != LEFT)) || !bInclusive) {
			if (!strcmp(BallGame.Pos->Outfield1->Name, tmpPlayer->Name))
				return FALSE;
		}
	}
	if (BallGame.Pos->Outfield2) {
		if ((bInclusive && (Position != OUTFIELD || Outfield != CENTER)) || !bInclusive) {
			if (!strcmp(BallGame.Pos->Outfield2->Name, tmpPlayer->Name))
				return FALSE;
		}
	}
	if (BallGame.Pos->Outfield3) {
		if ((bInclusive && (Position != OUTFIELD || Outfield != RIGHT)) || !bInclusive) {
			if (!strcmp(BallGame.Pos->Outfield3->Name, tmpPlayer->Name))
				return FALSE;
		}
	}
	if (BallGame.Pos->DHitter) {
		if ((bInclusive && Position != DH) || !bInclusive) {
			if (!strcmp(BallGame.Pos->DHitter->Name, tmpPlayer->Name))
				return FALSE;
		}
	}
    return TRUE;
}

void HidePitcherStats (HWND hwnd, int nShow)
{
	ShowWindow(GetDlgItem(hwnd, IDC_T_ERA), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_T_G), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_T_W), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_T_L), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_T_S), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_T_SHO), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_T_PK), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_T_PBB), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_T_BAVG), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_T_IP), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_ERA), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_G), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_W), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_L), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_S), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_SHO), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_PK), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_PBB), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_BAVG), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_IP), nShow);
	ShowWindow(GetDlgItem(hwnd, IDC_GRP_PITCH), nShow);
}

void ShowPositions (HWND hwnd)
{
	if (BallGame.Pos->Pitcher)
		SetWindowText(GetDlgItem(hwnd,IDC_POS_P), BallGame.Pos->Pitcher->Name);
	if (BallGame.Pos->Catcher)
		SetWindowText(GetDlgItem(hwnd,IDC_POS_C), BallGame.Pos->Catcher->Name);
	if (BallGame.Pos->First)
		SetWindowText(GetDlgItem(hwnd,IDC_POS_1B), BallGame.Pos->First->Name);
	if (BallGame.Pos->Second)
		SetWindowText(GetDlgItem(hwnd,IDC_POS_2B), BallGame.Pos->Second->Name);
	if (BallGame.Pos->Short)
		SetWindowText(GetDlgItem(hwnd,IDC_POS_SS), BallGame.Pos->Short->Name);
	if (BallGame.Pos->Third)
		SetWindowText(GetDlgItem(hwnd,IDC_POS_3B), BallGame.Pos->Third->Name);
	if (BallGame.Pos->Outfield1)
		SetWindowText(GetDlgItem(hwnd,IDC_POS_LF), BallGame.Pos->Outfield1->Name);
	if (BallGame.Pos->Outfield2)
		SetWindowText(GetDlgItem(hwnd,IDC_POS_CF), BallGame.Pos->Outfield2->Name);
	if (BallGame.Pos->Outfield3)
		SetWindowText(GetDlgItem(hwnd,IDC_POS_RF), BallGame.Pos->Outfield3->Name);
	if (BallGame.Pos->DHitter)
		SetWindowText(GetDlgItem(hwnd,IDC_POS_DH), BallGame.Pos->DHitter->Name);
}

void FillInHitting (HWND hwnd, char *szBuffer)
{
	sprintf(szBuffer, ".%03d", tmpPlayer->AVG);
	SetWindowText(GetDlgItem(hwnd, IDC_AVG), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->AB);
	SetWindowText(GetDlgItem(hwnd, IDC_AB), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->R);
	SetWindowText(GetDlgItem(hwnd, IDC_R), szBuffer);
	sprintf(szBuffer, "%d", HIT_TWEEK(tmpPlayer->AB,tmpPlayer->H));
	SetWindowText(GetDlgItem(hwnd, IDC_H), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->doubles);
	SetWindowText(GetDlgItem(hwnd, IDC_2B), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->triples);
	SetWindowText(GetDlgItem(hwnd, IDC_3B), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->HR);
	SetWindowText(GetDlgItem(hwnd, IDC_HR), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->RBI);
	SetWindowText(GetDlgItem(hwnd, IDC_RBI), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->BB);
	SetWindowText(GetDlgItem(hwnd, IDC_BB), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->K);
	SetWindowText(GetDlgItem(hwnd, IDC_K), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->SB);
	SetWindowText(GetDlgItem(hwnd, IDC_SB), szBuffer);
	sprintf(szBuffer, "%d", tmpPlayer->CS);
	SetWindowText(GetDlgItem(hwnd, IDC_CS), szBuffer);
}

void FillInPitching (HWND hwnd, char *szBuffer)
{
	if (tmpPlayer->ptrPitching) {
		sprintf(szBuffer, "%1.2f", (float)tmpPlayer->ptrPitching->ERA/100.0);
		SetWindowText(GetDlgItem(hwnd, IDC_ERA), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->W);
		SetWindowText(GetDlgItem(hwnd, IDC_W), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->L);
		SetWindowText(GetDlgItem(hwnd, IDC_L), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->S);
		SetWindowText(GetDlgItem(hwnd, IDC_S), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->G);
		SetWindowText(GetDlgItem(hwnd, IDC_G), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->K);
		SetWindowText(GetDlgItem(hwnd, IDC_PK), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->BB);
		SetWindowText(GetDlgItem(hwnd, IDC_PBB), szBuffer);
		sprintf(szBuffer, ".%03d", tmpPlayer->ptrPitching->BAVG);
		SetWindowText(GetDlgItem(hwnd, IDC_BAVG), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->Sho);
		SetWindowText(GetDlgItem(hwnd, IDC_SHO), szBuffer);
		sprintf(szBuffer, "%d", tmpPlayer->ptrPitching->IP);
		SetWindowText(GetDlgItem(hwnd, IDC_IP), szBuffer);
	}
}

int CALLBACK SelectLineupProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
    char szBuffer[256];
	PLAYER **ERA;
	//int  index;

	switch (message) {
		case WM_INITDIALOG:
			return 0;

		case WM_COMMAND:
			int index;

			if (LOWORD(wParam) == IDC_POS_LIST && HIWORD (wParam) == LBN_SELCHANGE) {
				if ((index = SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETTEXT, index, (LPARAM)szBuffer);
				}
				tmpPlayer = tmpTeam->Player;
				while (tmpPlayer) {
					if (!strcmp(tmpPlayer->Name, szBuffer)) { // fill in hitting
						FillInHitting(hwnd, szBuffer);

						if (Position == PITCHER) { // fill in pitching
							FillInPitching(hwnd, szBuffer);
						}
						switch (Position) {
						case PITCHER:
							SetWindowText(GetDlgItem(hwnd,IDC_POS_P), tmpPlayer->Name);
							if (BallGame.dh) {
								SetWindowText(GetDlgItem(hwnd,IDC_POS_DH), "");
								BallGame.Pos->DHitter = NULL;
							}

							BallGame.Pos->Pitcher = tmpPlayer;
							// depending on the team set player
							if (Team == 1) {
								BallGame.Lineup1[9] = tmpPlayer;
							} else {
								BallGame.Lineup2[9] = tmpPlayer;
							}
							break;
						case CATCHER:
							SetWindowText(GetDlgItem(hwnd,IDC_POS_C), tmpPlayer->Name);
							BallGame.Pos->Catcher = tmpPlayer;
							break;
						case FIRST:
							SetWindowText(GetDlgItem(hwnd,IDC_POS_1B), tmpPlayer->Name);
							BallGame.Pos->First = tmpPlayer;
							break;
						case SECOND:
							SetWindowText(GetDlgItem(hwnd,IDC_POS_2B), tmpPlayer->Name);
							BallGame.Pos->Second = tmpPlayer;
							break;
						case THIRD:
							SetWindowText(GetDlgItem(hwnd,IDC_POS_3B), tmpPlayer->Name);
							BallGame.Pos->Third = tmpPlayer;
							break;
						case SHORT:
							SetWindowText(GetDlgItem(hwnd,IDC_POS_SS), tmpPlayer->Name);
							BallGame.Pos->Short = tmpPlayer;
							break;
						case OUTFIELD:
						case LEFT:
						case CENTER:
						case RIGHT:
							//if (!BallGame.Pos->Outfield1) {
							if (Outfield == LEFT) {
								SetWindowText(GetDlgItem(hwnd,IDC_POS_LF), tmpPlayer->Name);
								BallGame.Pos->Outfield1 = tmpPlayer;
							//} else if (!Pos->Outfield2) {
							} else if (Outfield == CENTER) {
								SetWindowText(GetDlgItem(hwnd,IDC_POS_CF), tmpPlayer->Name);
								BallGame.Pos->Outfield2 = tmpPlayer;
							//} else if (!Pos->Outfield3) {
							} else if (Outfield == RIGHT) {
								SetWindowText(GetDlgItem(hwnd,IDC_POS_RF), tmpPlayer->Name);
								BallGame.Pos->Outfield3 = tmpPlayer;
							}
							break;
						case DH:
							SetWindowText(GetDlgItem(hwnd,IDC_POS_DH), tmpPlayer->Name);
							BallGame.Pos->DHitter = tmpPlayer;
							//Position = 0;
							break;
						}
						break;
					}
					tmpPlayer = tmpPlayer->nxtPlayer;
				}
				if (!tmpPlayer) {
					// reset everything
					strcpy(szBuffer, "");
					SetWindowText(GetDlgItem(hwnd, IDC_AVG), szBuffer);
					SetWindowText(GetDlgItem(hwnd, IDC_AB), szBuffer);
					SetWindowText(GetDlgItem(hwnd, IDC_R), szBuffer);
					SetWindowText(GetDlgItem(hwnd, IDC_H), szBuffer);
					SetWindowText(GetDlgItem(hwnd, IDC_2B), szBuffer);
					SetWindowText(GetDlgItem(hwnd, IDC_3B), szBuffer);
					SetWindowText(GetDlgItem(hwnd, IDC_HR), szBuffer);
					SetWindowText(GetDlgItem(hwnd, IDC_RBI), szBuffer);
					SetWindowText(GetDlgItem(hwnd, IDC_BB), szBuffer);
					SetWindowText(GetDlgItem(hwnd, IDC_K), szBuffer);
					SetWindowText(GetDlgItem(hwnd, IDC_SB), szBuffer);
					SetWindowText(GetDlgItem(hwnd, IDC_CS), szBuffer);
					if (Position == PITCHER) { // fill in pitching
						SetWindowText(GetDlgItem(hwnd, IDC_ERA), szBuffer);
						SetWindowText(GetDlgItem(hwnd, IDC_W), szBuffer);
						SetWindowText(GetDlgItem(hwnd, IDC_L), szBuffer);
						SetWindowText(GetDlgItem(hwnd, IDC_S), szBuffer);
						SetWindowText(GetDlgItem(hwnd, IDC_G), szBuffer);
						SetWindowText(GetDlgItem(hwnd, IDC_PK), szBuffer);
						SetWindowText(GetDlgItem(hwnd, IDC_PBB), szBuffer);
						SetWindowText(GetDlgItem(hwnd, IDC_BAVG), szBuffer);
						SetWindowText(GetDlgItem(hwnd, IDC_SHO), szBuffer);
						SetWindowText(GetDlgItem(hwnd, IDC_IP), szBuffer);
					}
				}
			}
			return 0;
		case WM_NOTIFY:
		{
			LPPSHNOTIFY psNotify = (LPPSHNOTIFY) lParam;
			LPNMHDR pnmh = (LPNMHDR) lParam;

			switch (pnmh->code) {
				case PSN_WIZNEXT:
					// Handle Next Button by setting player to the correct position
					// and incrementing the position
					switch (Position) {
					case PITCHER:
						Outfield = LEFT;
						Position = CATCHER;
						break;
					case CATCHER:
						Position = FIRST;
						break;
					case FIRST:
						Position = SECOND;
						break;
					case SECOND:
						Position = SHORT;
						break;
					case SHORT:
						Position = THIRD;
						break;
					case THIRD:
						Position = OUTFIELD;
						break;
					case OUTFIELD:
						if (Outfield == LEFT)
							Outfield = CENTER;
						else if (Outfield == CENTER)
							Outfield = RIGHT;
						else if (Outfield == RIGHT) {
							Outfield = LEFT;
							if (BallGame.dh) 
								Position = DH;
							else {
								Position = 0;
								//return(IDD_BATORDER);
								SetWindowLong(hwnd, DWL_MSGRESULT, IDD_BATORDER);
								return TRUE;
							}
						}

						break;
					case DH:
						Position = 0;
						break;
					}

					return 0;

				case PSN_WIZBACK:
					// Handle Next Button by setting player to the correct position
					// and incrementing the position
					switch (Position) {
					case CATCHER:
						Position = PITCHER;
						break;
					case FIRST:
						Position = CATCHER;
						break;
					case SECOND:
						Position = FIRST;
						break;
					case SHORT:
						Position = SECOND;
						break;
					case THIRD:
						Position = SHORT;
						break;
					case OUTFIELD:
						if (Outfield == LEFT)
							Position = SHORT;
						else if (Outfield == CENTER)
							Outfield = LEFT;
						else if (Outfield == RIGHT)
							Outfield = CENTER;
						break;
					case DH:
						Position = OUTFIELD;
						Outfield = RIGHT;
						break;
					}

					return 0;

				case PSN_SETACTIVE:
					// initialize
					SendDlgItemMessage(hwnd,IDC_POS_LIST, LB_RESETCONTENT, 0, 0);
					if (Position == PITCHER) {
						if (BallGame.Lineup == BallGame.Lineup1)
							ERA = BallGame.ERA1;
						else
							ERA = BallGame.ERA2;

						for (int i=0;i<30;i++) {
							if (ERA[i]) {
								if (Available(TRUE) && ERA[i]->Pos & PITCHER && 
									(ERA[i]->ptrPitching->G > 0 && 
									  (ERA[i]->ptrPitching->IP/ERA[i]->ptrPitching->G) >= 3)) {
									SendDlgItemMessage(hwnd,IDC_POS_LIST, LB_ADDSTRING, 0, 
										(LPARAM)ERA[i]->Name);
								}
							}
						}
					} else {
						tmpPlayer = tmpTeam->Player;
						while (tmpPlayer) {
							if (Available(TRUE) && ((tmpPlayer->Pos & Position) ||
								(BallGame.dh && Position == DH))) {
								SendDlgItemMessage(hwnd,IDC_POS_LIST, LB_ADDSTRING, 0, 
									(LPARAM)tmpPlayer->Name);
							}
							tmpPlayer = tmpPlayer->nxtPlayer;
						}
					}
					if (SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETCOUNT, 0, 0) == 0) {
						tmpPlayer = tmpTeam->Player;
						while (tmpPlayer) {
							if (Available(TRUE) && ((tmpPlayer->Pos & 
								(Position | FIRST | SECOND | SHORT | THIRD)) ||
								(BallGame.dh && Position == DH))) {
								SendDlgItemMessage(hwnd,IDC_POS_LIST, LB_ADDSTRING, 0, 
									(LPARAM)tmpPlayer->Name);
							}
							tmpPlayer = tmpPlayer->nxtPlayer;
						}
					}

					HWND hwndSheet = GetParent(hwnd);

					if (SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETCOUNT, 0, 0) == 0) {
						char szPosition[20];
						char szBuffer[100];

						switch (Position) {
						case PITCHER:
							strcpy (szPosition, "pitcher");
							break;
						case CATCHER:
							strcpy (szPosition, "catcher");
							break;
						case FIRST:
							strcpy (szPosition, "first base");
							break;
						case SECOND:
							strcpy (szPosition, "second base");
							break;
						case SHORT:
							strcpy (szPosition, "shortstop");
							break;
						case THIRD:
							strcpy (szPosition, "third base");
							break;
						case OUTFIELD:
							strcpy (szPosition, "outfield");
							break;
						}
						sprintf(szBuffer, "There are no players left to play %s.\nPlease try again.", szPosition);
						MessageBox(hwnd, szBuffer, "All-Time Baseball", MB_OK);
						PropSheet_PressButton(hwndSheet, PSBTN_CANCEL);
						return 0;
					}

					ShowPositions(hwnd);
					SetWindowText(GetDlgItem(hwnd, IDC_TEAMNAME),tmpTeam->Name);
						
					//PropSheet_SetWizButtons(hwndSheet, PSWIZB_BACK | PSWIZB_NEXT);
					PropSheet_SetWizButtons(hwndSheet, PSWIZB_NEXT);

					if (Position == PITCHER) {
						PropSheet_SetWizButtons(hwndSheet, PSWIZB_NEXT);
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Starting Pitcher");
					} else if (Position == CATCHER)
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Starting Catcher");
					else if (Position == FIRST)
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Starting First Baseman");
					else if (Position == SECOND)
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Starting Second Baseman");
					else if (Position == SHORT)
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Starting Shortstop");
					else if (Position == THIRD)
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Starting Third Baseman");
					else if (Position == OUTFIELD) {
						if (!BallGame.Pos->Outfield1)
							SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Starting Left Fielder");
						else if (!BallGame.Pos->Outfield2)
							SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Starting Center Fielder");
						else if (!BallGame.Pos->Outfield3)
							SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Starting Right Fielder");
					} else if (Position == DH)
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Designated Hitter");

					if (Position != PITCHER) {
						HidePitcherStats(hwnd, SW_HIDE);
					}

					// only set cur sel to 0 if not selected previously
					tmpPlayer = NULL;

					if ((Position == PITCHER && !BallGame.Pos->Pitcher) ||
						(Position == CATCHER && !BallGame.Pos->Catcher) ||
						(Position == FIRST && !BallGame.Pos->First) ||
						(Position == SECOND && !BallGame.Pos->Second) ||
						(Position == SHORT && !BallGame.Pos->Short) ||
						(Position == THIRD && !BallGame.Pos->Third) ||
						(Position == OUTFIELD && Outfield == LEFT && !BallGame.Pos->Outfield1) || 
						(Position == OUTFIELD && Outfield == CENTER && !BallGame.Pos->Outfield2) || 
						(Position == OUTFIELD && Outfield == RIGHT && !BallGame.Pos->Outfield3) ||
						(Position == DH && !BallGame.Pos->DHitter))
						SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_SETCURSEL, 0, 0);
					else if (Position == PITCHER && BallGame.Pos->Pitcher) 
						tmpPlayer = BallGame.Pos->Pitcher;
					else if (Position == CATCHER && BallGame.Pos->Catcher) 
						tmpPlayer = BallGame.Pos->Catcher;
					else if (Position == FIRST && BallGame.Pos->First)
						tmpPlayer = BallGame.Pos->First;
					else if (Position == SECOND && BallGame.Pos->Second)
						tmpPlayer = BallGame.Pos->Second;
					else if (Position == THIRD && BallGame.Pos->Third)
						tmpPlayer = BallGame.Pos->Third;
					else if (Position == SHORT && BallGame.Pos->Short)
						tmpPlayer = BallGame.Pos->Short;
					else if (Position == OUTFIELD && Outfield == LEFT && BallGame.Pos->Outfield1)
						tmpPlayer = BallGame.Pos->Outfield3;
					else if (Position == OUTFIELD && Outfield == CENTER && BallGame.Pos->Outfield2)
						tmpPlayer = BallGame.Pos->Outfield2;
					else if (Position == OUTFIELD && Outfield == RIGHT && BallGame.Pos->Outfield3)
						tmpPlayer = BallGame.Pos->Outfield3;
					else if (Position == DH && BallGame.Pos->DHitter)
						tmpPlayer = BallGame.Pos->DHitter;

					if (tmpPlayer) {
						int index = SendDlgItemMessage(hwnd, IDC_POS_LIST, 
							LB_FINDSTRING, -1, (LPARAM)tmpPlayer->Name);
						if (index != LB_ERR)
							SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_SETCURSEL, 
							index, 0);

					}

					wParam = MAKELONG(IDC_POS_LIST, LBN_SELCHANGE);
					SendMessage(hwnd, WM_COMMAND, wParam, 0);
							PostMessage(hwnd, WM_USER, 0, 0);
							return TRUE;
					}
				}
			}
	return 0;
}

int GetLineupIndex(int Position, PLAYER **tmpLineup)
{
	PLAYER *Player=NULL;
	int i;

	switch (Position) {
	case 0:
		Player = tmpLineup[BallGame.hitter];
		break;
	case 1:
		Player = BallGame.Pos->Pitcher;
		break;
	case 2:
		Player = BallGame.Pos->Catcher;
		break;
	case 3:
		Player = BallGame.Pos->First;
		break;
	case 4:
		Player = BallGame.Pos->Second;
		break;
	case 5:
		Player = BallGame.Pos->Third;
		break;
	case 6:
		Player = BallGame.Pos->Short;
		break;
	case 7:
		Player = BallGame.Pos->Outfield1;
		break;
	case 8:
		Player = BallGame.Pos->Outfield2;
		break;
	case 9:
		Player = BallGame.Pos->Outfield3;
		break;
	case 10:
		Player = BallGame.Pos->DHitter;
		break;
		// DH
	}

	// substitution problem for pinch hitter since position player is not replaced and tmpLineup is
	for (i=0;i<10;i++) {
		if (tmpLineup[i] == Player)
			break;
	}
	return i;
}

int GetPosition (int PositionNumber)
{
	int Position = 0;

	switch (PositionNumber) {
	case 0:
		Position = 0;
		break;
	case 1:
		Position = PITCHER;
		break;
	case 2:
		Position = CATCHER;
		break;
	case 3:
		Position = FIRST;
		break;
	case 4:
		Position = SECOND;
		break;
	case 6:
		Position = SHORT;
		break;
	case 5:
		Position = THIRD;
		break;
	case 7:
		Position = OUTFIELD;
		break;
	case 8:
		Position = OUTFIELD;
		break;
	case 9:
		Position = OUTFIELD;
		break;
	case 10:
		Position = DH;
		break;
	}
	return Position;
}

void ChangePosition(HWND hwnd, int Position, PLAYER **tmpLineup, PLAYER **tmpGameStats) {
	// find Lineup/GameStats index for the position being replaced

	PLAYER *tmpGStats;
	PLAYER *prevPlayer;

	int index = GetLineupIndex(Position, tmpLineup);
	if (index > 9) {
		MessageBox(hwnd, "Player replacement error", "All-Time Error", MB_OK);
	} else {
		// set new position player
		tmpLineup[index] = tmpPlayer;

		// only update here if no designated hitter (ie index != 9)
/*		if (index != 9) {
			tmpGStats = tmpGameStats[index]; 
			prevPlayer = NULL;
			while(tmpGStats) {
				prevPlayer = tmpGStats;
				tmpGStats = tmpGStats->nxtPlayer;
			}
			// need to allocate Player structure to go on the end
			tmpGStats = prevPlayer->nxtPlayer = (PLAYER *) calloc(1, sizeof(PLAYER));
			tmpGStats->Name = tmpLineup[index]->Name;
			tmpGStats->Pos = prevPlayer->Pos;
			//BallGame.SetPitcherStats(tmpLineup[index]); // only for defense replacement
		} */ // this is added somewhere when pinch hitter is selected and causes a duplicate entry

		if (Position == PITCHER) {
			BallGame.Pos->Pitcher = tmpPlayer;
			tmpLineup[9] = tmpPlayer;

			// also update slot 9 designated for the pitching stats
			tmpGStats = tmpGameStats[9];
			while(tmpGStats) {
				prevPlayer = tmpGStats;
				tmpGStats = tmpGStats->nxtPlayer;
			}
		
			// need to allocate Player structure to go on the end
			tmpGStats = prevPlayer->nxtPlayer = (PLAYER *) calloc(1, sizeof(PLAYER));
			tmpGStats->Name = tmpLineup[index]->Name;
			tmpGStats->ptrPitching = (PITCHING *) calloc(1, sizeof(PITCHING));
			BallGame.CalculatePct(1, BallGame.Lineup2[9]);
			BallGame.CalculatePct(2, BallGame.Lineup1[9]);
			UpdatePitcherChange(prevPlayer);
		}
		//BallGame.PitcherStats =tmpGStats; // don't change pitcher for offense change
	}
}

int CALLBACK ManageOffenseProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
    char szBuffer[256];
	int  index, count, replacePos;
	PLAYER **tmpLineup;
	PLAYER **tmpGameStats;
	PLAYER *tmpGStats;
	PLAYER *prevPlayer;
	PLAYER **ERA;

	switch (message) {
		case WM_INITDIALOG:
			// Fill Replace Listbox with batter or positions
			switch (BallGame.pinch_hitter) {
			case 1:
				SendDlgItemMessage(hwnd, IDC_POSITION, CB_ADDSTRING, 0, (LPARAM)"Pitcher");
				SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Pitcher");
				Position = PITCHER;
				break;
			case 2:
				SendDlgItemMessage(hwnd, IDC_POSITION, CB_ADDSTRING, 0, (LPARAM)"Catcher");
				SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Catcher");
				Position = CATCHER;
				break;
			case 3:
				SendDlgItemMessage(hwnd, IDC_POSITION, CB_ADDSTRING, 0, (LPARAM)"First Base");
				SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A First Baseman");
				Position = FIRST;
				break;
			case 4:
				SendDlgItemMessage(hwnd, IDC_POSITION, CB_ADDSTRING, 0, (LPARAM)"Second Base");
				SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Second Baseman");
				Position = SECOND;
				break;
			case 5:
				SendDlgItemMessage(hwnd, IDC_POSITION, CB_ADDSTRING, 0, (LPARAM)"Third Base");
				SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Third Baseman");
				Position = THIRD;
				break;
			case 6:
				SendDlgItemMessage(hwnd, IDC_POSITION, CB_ADDSTRING, 0, (LPARAM)"Shortstop");
				SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Shortstop");
				Position = SHORT;
				break;
			case 7:
				SendDlgItemMessage(hwnd, IDC_POSITION, CB_ADDSTRING, 0, (LPARAM)"Left Field");
				SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Left Fielder");
				Position = OUTFIELD;
				break;
			case 8:
				SendDlgItemMessage(hwnd, IDC_POSITION, CB_ADDSTRING, 0, (LPARAM)"Center Field");
				SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Center Fielder");
				Position = OUTFIELD;
				break;
			case 9:
				SendDlgItemMessage(hwnd, IDC_POSITION, CB_ADDSTRING, 0, (LPARAM)"Right Field");
				SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Right Fielder");
				Position = OUTFIELD;
				break;
			case 10:
				SendDlgItemMessage(hwnd, IDC_POSITION, CB_ADDSTRING, 0, (LPARAM)"Designated Hitter");
				SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Designated Hitter");
				Position = DH;
				break;
			default:
				SendDlgItemMessage(hwnd, IDC_POSITION, CB_ADDSTRING, 0, (LPARAM)"Batter");
				strcpy(szBuffer, "");
				switch (BallGame.GameStats[BallGame.hitter]->Pos) {
				case 1:
					strcpy(szBuffer, "Pitcher");
					break;
				case 2:
					strcpy(szBuffer, "Catcher");
					break;
				case 3:
					strcpy(szBuffer, "First Base");
					break;
				case 4:
					strcpy(szBuffer, "Second Base");
					break;
				case 5:
					strcpy(szBuffer, "Third Base");
					break;
				case 6:
					strcpy(szBuffer, "Shortstop");
					break;
				case 7:
					strcpy(szBuffer, "Left Field");
					break;
				case 8:
					strcpy(szBuffer, "Center Field");
					break;
				case 9:
					strcpy(szBuffer, "Right Field");
					break;
				case 10:
					strcpy(szBuffer, "Designated Hitter");
					break;
				}
				if (strcmp(szBuffer, "")) {
					SendDlgItemMessage(hwnd, IDC_POSITION, CB_ADDSTRING, 0, (LPARAM)szBuffer);
				}
			}

			// List all of the positions
			if (BallGame.displayTeam == 1) {
				BallGame.Pos = &BallGame.Pos1;
				tmpPlayer = BallGame.Team1->Player;
				SetWindowText(GetDlgItem(hwnd,IDC_TEAMNAME),BallGame.Team1->Name);
			} else { 
				BallGame.Pos = &BallGame.Pos2;
				tmpPlayer = BallGame.Team2->Player;
				SetWindowText(GetDlgItem(hwnd, IDC_TEAMNAME), BallGame.Team2->Name);
			}

			ShowPositions(hwnd);

			// initialize
			SendDlgItemMessage(hwnd,IDC_POS_LIST, CB_RESETCONTENT, 0, 0);

			if (!BallGame.pinch_hitter) {
				// list all players for pinch hitting
				while (tmpPlayer) {
					if (((tmpPlayer->Pos & Position) ||	(BallGame.dh && Position == DH) ||							
						Position == 0) && GameAvailable(tmpPlayer)) {

						SendDlgItemMessage(hwnd,IDC_POS_LIST, LB_ADDSTRING, 0, 
							(LPARAM)tmpPlayer->Name);
					}
				
					tmpPlayer = tmpPlayer->nxtPlayer;
				}
			}

			// Highlight Batter selection
			PostMessage(GetDlgItem(hwnd, IDC_POSITION), CB_SETCURSEL, 0, 0);
			wParam = MAKELONG(IDC_POSITION, CBN_SELCHANGE);
			PostMessage(hwnd, WM_COMMAND, wParam, 0);

			return 0;

		case WM_COMMAND:
			// do this when initialized
			if (LOWORD(wParam) == IDC_POSITION && HIWORD (wParam) == CBN_SELCHANGE) {
				int index;
				if ((index = SendDlgItemMessage(hwnd, IDC_POSITION, CB_GETCURSEL, 0, 0)) >= 0) {
					if (BallGame.pinch_hitter)
						index = BallGame.pinch_hitter;
					else if (index == 1)
						index = BallGame.GameStats[BallGame.hitter]->Pos;

					switch (index) {
					case 0:
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Pinch Hitter");
						Position = 0;
						break;
					case 1:
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Pitcher");
						Position = PITCHER;
						break;
					case 2:
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Catcher");
						Position = CATCHER;
						break;
					case 3:
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A First Baseman");
						Position = FIRST;
						break;
					case 4:
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Second Baseman");
						Position = SECOND;
						break;
					case 6:
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Shortstop");
						Position = SHORT;
						break;
					case 5:
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Third Baseman");
						Position = THIRD;
						break;
					case 7:
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Left Fielder");
						Position = OUTFIELD;
						break;
					case 8:
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Center Fielder");
						Position = OUTFIELD;
						break;
					case 9:
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Right Fielder");
						Position = OUTFIELD;
						break;
					case 10:
						SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Designated Hitter");
						Position = DH;
						break;
					}
					SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_RESETCONTENT, 0, 0);

					// for Manage button print message box if can't pinch hit also do message box if can't find replacement
					// but not for each failed position
					// list all players for pinch hitting
					if (BallGame.displayTeam == 1) 
						tmpPlayer = BallGame.Team1->Player;
					else 
						tmpPlayer = BallGame.Team2->Player;

					count=0;
					// if player or position can't be replaced change to another position
					// still do message box but don't exit the dialog

					// get position of current hitter that will be pinch hit for
					replacePos = GetPosition(BallGame.GameStats[BallGame.hitter]->Pos);
					if (Position == PITCHER) {
						if (BallGame.displayTeam == 1)
							ERA = BallGame.ERA1;
						else
							ERA = BallGame.ERA2;

						for (int i=0;i<MAX_PITCHERS;i++) {
							if (ERA[i]) {
								if (GameAvailable(ERA[i]) && ERA[i]->Pos & PITCHER) {
									SendDlgItemMessage(hwnd,IDC_POS_LIST, LB_ADDSTRING, 0, 
										(LPARAM)ERA[i]->Name);
									count++;
								}
							}
						}
					} else {
						while (tmpPlayer) {
							if (((tmpPlayer->Pos & Position) ||	(BallGame.dh && Position == DH) ||							
								Position == 0) && GameAvailable(tmpPlayer)) {

								if (tmpPlayer->Pos & Position || Position == DH || 
									(Position == 0 && (replacePos & tmpPlayer->Pos || replacePos == DH)))
									count++;

								SendDlgItemMessage(hwnd,IDC_POS_LIST, LB_ADDSTRING, 0, 
									(LPARAM)tmpPlayer->Name);
							}
						
							tmpPlayer = tmpPlayer->nxtPlayer;
						}
					}
					if (!count) {
						// no replacement at that position
						MessageBox(hwnd, "This player or position cannot be substituted for"
							" because there are no replacements left at that position.", 
							"All-Time Error", MB_OK);

						EndDialog(hwnd, 0);
					}

					if (Position != PITCHER) {
						HidePitcherStats(hwnd, SW_HIDE);
					}
					SendDlgItemMessage(hwnd,IDC_POS_LIST, LB_SETCURSEL, 0, 0);
					wParam = MAKELONG(IDC_POS_LIST, LBN_SELCHANGE);
					PostMessage(hwnd, WM_COMMAND, wParam, 0);
				} 
			} else if (LOWORD(wParam) == IDC_POS_LIST && HIWORD (wParam) == LBN_SELCHANGE) {
				if ((index = SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETTEXT, index, (LPARAM)szBuffer);
				}
				if (BallGame.displayTeam == 1)
					tmpPlayer = BallGame.Team1->Player;
				else
					tmpPlayer = BallGame.Team2->Player;

				while (tmpPlayer) {
					if (!strcmp(tmpPlayer->Name, szBuffer)) { // fill in hitting
						FillInHitting(hwnd, szBuffer);

						if (Position == PITCHER) { // fill in pitching
							HidePitcherStats(hwnd, SW_SHOW);
							FillInPitching(hwnd, szBuffer);
						} else {
							HidePitcherStats(hwnd, SW_HIDE);
						}

						break;
					}
					tmpPlayer = tmpPlayer->nxtPlayer;
				}
			} else if (wParam == IDCANCEL) {
				EndDialog(hwnd, 0);
			} else if (wParam == IDOK) {
				// get position and player and make the change
				// if displayTeam equals 1 then use GameStats1
				// Note: Position below is not the true Position
				//if (SendDlgItemMessage(hwnd, IDC_POSITION, CB_GETCURSEL, 0, 0) > 0 || BallGame.pinch_hitter) {
					GetWindowText(GetDlgItem(hwnd, IDC_POS_PROMPT), szBuffer, 256);
					if (strstr(szBuffer, "Pitcher"))
						Position = 1;
					else if (strstr(szBuffer, "Catcher"))
						Position = 2;
					else if (strstr(szBuffer, "First"))
						Position = 3;
					else if (strstr(szBuffer, "Second"))
						Position = 4;
					else if (strstr(szBuffer, "Third"))
						Position = 5;
					else if (strstr(szBuffer, "Short"))
						Position = 6;
					else if (strstr(szBuffer, "Left"))
						Position = 7;
					else if (strstr(szBuffer, "Center"))
						Position = 8;
					else if (strstr(szBuffer, "Right"))
						Position = 9;
					else if (strstr(szBuffer, "Designated"))
						Position = 10;
					else
						Position = 0;
				//}
				index = SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETCURSEL, 0, 0);
				if (index < 0)
					return 0;

				SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETTEXT, index, (LPARAM)szBuffer);
				if (BallGame.displayTeam == 1) {
					// update Lineup1 and GameStats1
					tmpLineup = BallGame.Lineup1;
					tmpGameStats = BallGame.GameStats1;
					tmpPlayer = BallGame.Team1->Player;
					BallGame.Pos = &BallGame.Pos1;
				} else {
					tmpLineup = BallGame.Lineup2;
					tmpGameStats = BallGame.GameStats2;
					tmpPlayer = BallGame.Team2->Player;
					BallGame.Pos = &BallGame.Pos2;
				}
				// find match for selected player
				while (tmpPlayer) {
					if (!strcmp(tmpPlayer->Name, szBuffer)) {
						break;
					}
					tmpPlayer = tmpPlayer->nxtPlayer;
				}
				// find Lineup/GameStats index for the position being replaced

				int index = GetLineupIndex(Position, tmpLineup);
				if (index > 10) {
					MessageBox(hwnd, "Player replacement error", "All-Time Error", MB_OK);
				} else {
					// set new position player
					if (Position == 0) {
						Position = BallGame.GameStats[BallGame.hitter]->Pos;
						// lookup position of current hitter
						// set Pinch Hitter Flag and store position to be changed
						if ((tmpPlayer->Pos & GetPosition(Position)) == 0) {
							if (GetPosition(BallGame.GameStats[BallGame.hitter]->Pos) != DH) {
								BallGame.pinch_hitter = BallGame.GameStats[BallGame.hitter]->Pos;
							}
						} else { // add statement that asks if same position do you want to sub in field
							if (MessageBox(hwnd, "Do you want this pinch hitter to play in the field?", "All-Time Baseball", 
								MB_YESNO) == IDYES) {
								// if pitcher then replace pitcher here
								ChangePosition(hwnd, Position, tmpLineup, tmpGameStats);
							} else {
								BallGame.pinch_hitter = BallGame.GameStats[BallGame.hitter]->Pos;
							}
						}
					} else if (Position == 1) { // Pitcher, this should update the pitching stats
						ChangePosition(hwnd, Position, tmpLineup, tmpGameStats);
					}
					switch (Position) {
					case 1:
						BallGame.Pos->Pitcher = tmpPlayer;
						break;
					case 2:
						BallGame.Pos->Catcher = tmpPlayer;
						break;
					case 3:
						BallGame.Pos->First = tmpPlayer;
						break;
					case 4:
						BallGame.Pos->Second = tmpPlayer;
						break;
					case 5:
						BallGame.Pos->Third = tmpPlayer;
						break;
					case 6:
						BallGame.Pos->Short = tmpPlayer;
						break;
					case 7:
						BallGame.Pos->Outfield1 = tmpPlayer;
						break;
					case 8:
						BallGame.Pos->Outfield2 = tmpPlayer;
						break;
					case 9:
						BallGame.Pos->Outfield3 = tmpPlayer;
						break;
					case 10:
						BallGame.Pos->DHitter = tmpPlayer;
						break;
					}
					tmpLineup[index] = tmpPlayer;
					tmpGStats = tmpGameStats[index];
					prevPlayer = NULL;
					while(tmpGStats) {
						prevPlayer = tmpGStats;
						tmpGStats = tmpGStats->nxtPlayer;
					}
					// need to allocate Player structure to go on the end
					tmpGStats = prevPlayer->nxtPlayer = (PLAYER *) calloc(1, sizeof(PLAYER));
					tmpGStats->Name = tmpLineup[index]->Name;
					//tmpGStats->Pos = prevPlayer->Pos;
					if (BallGame.pinch_hitter && prevPlayer->Pos) {
						tmpGStats->Pos = 0;
					} else {
						tmpGStats->Pos = BallGame.GameStats[index]->Pos;
					}
#if 0
					if (Position == 1 && tmpPlayer->Pos == PITCHER) {
						tmpLineup[9] = tmpPlayer;
						tmpGStats = tmpGameStats[9];
						prevPlayer = NULL;
						while(tmpGStats) {
							prevPlayer = tmpGStats;
							tmpGStats = tmpGStats->nxtPlayer;
						}
						tmpGStats = prevPlayer->nxtPlayer = (PLAYER *) calloc(1, sizeof(PLAYER));
						tmpGStats->Name = tmpLineup[index]->Name;
						tmpGStats->Pos = 1;
						tmpGStats->ptrPitching = (PITCHING *) calloc(1, sizeof(PITCHING));
					//} else {
					//	BallGame.pinch_hitter = 0;
					}
#endif
					if (tmpLineup == BallGame.Lineup) {
						// hitter should be updated not the replacement
						BallGame.SetLineup(tmpGameStats);
						BallGame.SetHitterStats(tmpLineup[BallGame.hitter]);

						// recalculate new lineup stats because there has been a change, needed twice
						BallGame.CalculatePct(2, BallGame.Lineup1[9]);
						BallGame.CalculatePct(2, BallGame.Lineup1[9]);
					}
				}
				EndDialog(hwnd, 0);
			}	
	}
	return 0;
}

int CALLBACK ManageDefenseProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
    char szBuffer[256];
	int  index;
	PLAYER **tmpLineup;
	PLAYER **tmpGameStats;
	//PLAYER *tmpGStats;
	//PLAYER *prevPlayer;
	PLAYER **ERA;
	int    i;

	switch (message) {
		case WM_INITDIALOG:
			// Fill Replace Listbox with batter or positions
			SendDlgItemMessage(hwnd, IDC_POSITION, CB_ADDSTRING, 0, (LPARAM)"Pitcher");
			SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Select A Pitcher");

			// List all of the positions
			if (BallGame.displayTeam == 1) {
				BallGame.Pos = &BallGame.Pos1;
				tmpPlayer = BallGame.Team1->Player;
				ERA = BallGame.ERA1;
				SetWindowText(GetDlgItem(hwnd,IDC_TEAMNAME),BallGame.Team1->Name);
			} else {
				BallGame.Pos = &BallGame.Pos2;
				tmpPlayer = BallGame.Team2->Player;
				ERA = BallGame.ERA2;
				SetWindowText(GetDlgItem(hwnd,IDC_TEAMNAME),BallGame.Team2->Name);
			}

			ShowPositions(hwnd);

			// initialize
			SendDlgItemMessage(hwnd,IDC_POS_LIST, CB_RESETCONTENT, 0, 0);
			// list all available pitchers
			for (i=0;i<MAX_PITCHERS;i++) {
				if (ERA[i]) {
					if (GameAvailable(ERA[i]) && ERA[i]->Pos & PITCHER &&
						(BallGame.inning > 4 || 
						(ERA[i]->ptrPitching->G && ERA[i]->ptrPitching->IP/ERA[i]->ptrPitching->G > 3))) {
						SendDlgItemMessage(hwnd,IDC_POS_LIST, LB_ADDSTRING, 0, 
							(LPARAM)ERA[i]->Name);
					}
				}
			}
			SendDlgItemMessage(hwnd,IDC_POSITION, CB_SETCURSEL, 0, 0);
			SendDlgItemMessage(hwnd,IDC_POS_LIST, LB_SETCURSEL, 0, 0);
			wParam = MAKELONG(IDC_POS_LIST, LBN_SELCHANGE);
			PostMessage(hwnd, WM_COMMAND, wParam, 0);

			return 0;

		case WM_COMMAND:
			// do this when initialized
			Position = PITCHER;
			if (LOWORD(wParam) == IDC_POS_LIST && HIWORD (wParam) == LBN_SELCHANGE) {
				if ((index = SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETTEXT, index, (LPARAM)szBuffer);
				}
				if (BallGame.Lineup == BallGame.Lineup2) {
					tmpPlayer = BallGame.Team1->Player;
				} else {
					tmpPlayer = BallGame.Team2->Player;
				}

				while (tmpPlayer) {
					if (!strcmp(tmpPlayer->Name, szBuffer)) { // fill in hitting
						FillInHitting(hwnd, szBuffer);

						HidePitcherStats(hwnd, SW_SHOW);
						FillInPitching(hwnd, szBuffer);
					}
					tmpPlayer = tmpPlayer->nxtPlayer;
				}
			} else if (wParam == IDCANCEL) {
				EndDialog(hwnd, 0);
			} else if (wParam == IDOK) {
				// get pitcher and make the change
				index = SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETCURSEL, 0, 0);
				if (index < 0)
					return 0;

				SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETTEXT, index, (LPARAM)szBuffer);
				if (BallGame.Lineup == BallGame.Lineup2) {
					// update Lineup1 and GameStats1
					tmpLineup = BallGame.Lineup1;
					tmpGameStats = BallGame.GameStats1;
					tmpPlayer = BallGame.Team1->Player;
					BallGame.Pos = &BallGame.Pos1;
				} else {
					tmpLineup = BallGame.Lineup2;
					tmpGameStats = BallGame.GameStats2;
					tmpPlayer = BallGame.Team2->Player;
					BallGame.Pos = &BallGame.Pos2;
				}
				// find match for selected player
				while (tmpPlayer) {
					if (!strcmp(tmpPlayer->Name, szBuffer)) {
						break;
					}
					tmpPlayer = tmpPlayer->nxtPlayer;
				}

				BallGame.SetPitcherStats(tmpPlayer);
				ChangePosition(hwnd, Position, tmpLineup, tmpGameStats);

				// update GameStats pitcher
				PLAYER *tmpGStats = tmpGameStats[9];
				while (tmpGStats->nxtPlayer)
					tmpGStats = tmpGStats->nxtPlayer;

				BallGame.PitcherStats =tmpGStats;

				// add new node to GameStats

				int index = GetLineupIndex(Position, tmpLineup); // if pitcher is hitting, replace lineup, GameStats

				if (index >= 0 && index < 9) {
					// replace in defense lineup
					PLAYER *tmpGStats = tmpGameStats[index];
					tmpLineup[index] = tmpPlayer;
					prevPlayer = NULL;
					while(tmpGStats) {
						prevPlayer = tmpGStats;
						tmpGStats = tmpGStats->nxtPlayer;
					}

					// need to allocate Player structure to go on the end
					tmpGStats = prevPlayer->nxtPlayer = (PLAYER *) calloc(1, sizeof(PLAYER));
					tmpGStats->Name = tmpLineup[index]->Name;
					tmpGStats->Pos = PITCHER;
				}
#if 0
				// find Lineup/GameStats index for the position being replaced

				int index = GetLineupIndex(Position, tmpLineup);
				if (index > 10) {
					MessageBox(hwnd, "Player replacement error", "All-Time Error", MB_OK);
				} else {
					// set new position player
					BallGame.Pos->Pitcher = tmpPlayer;
					tmpLineup[index] = tmpLineup[9] = tmpPlayer;

					// only update here if no designated hitter (ie index != 9)
					if (index != 9) {
						tmpGStats = tmpGameStats[index]; 
						prevPlayer = NULL;
						while(tmpGStats) {
							prevPlayer = tmpGStats;
							tmpGStats = tmpGStats->nxtPlayer;
						}
						// need to allocate Player structure to go on the end
						tmpGStats = prevPlayer->nxtPlayer = (PLAYER *) calloc(1, sizeof(PLAYER));
						tmpGStats->Name = tmpLineup[index]->Name;
						tmpGStats->Pos = prevPlayer->Pos;
						BallGame.SetPitcherStats(tmpLineup[index]);
					}

					// also update slot 9 designated for the pitching stats
					tmpGStats = tmpGameStats[9];
					while(tmpGStats) {
						prevPlayer = tmpGStats;
						tmpGStats = tmpGStats->nxtPlayer;
					}
					
					// need to allocate Player structure to go on the end
					tmpGStats = prevPlayer->nxtPlayer = (PLAYER *) calloc(1, sizeof(PLAYER));
					tmpGStats->Name = tmpLineup[index]->Name;
					tmpGStats->ptrPitching = (PITCHING *) calloc(1, sizeof(PITCHING));
					UpdatePitcherChange(prevPlayer);
					BallGame.PitcherStats =tmpGStats;
				}
#endif
				EndDialog(hwnd, 0);
			}
		
	}
	return 0;
}

int CALLBACK BattingOrderProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
    char szBuffer[256];
	int  i, resourceid;

	switch (message) {
		case WM_INITDIALOG:
		case WM_USER:
			// according to the state set the position captions
			SetWindowText(GetDlgItem(hwnd,IDC_POS_PROMPT), "Set Batting Order");
			SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_RESETCONTENT, 0, 0);
			// if DH then pitcher is not Lineup0
			if (BallGame.dh) {
				SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_ADDSTRING, 0, 
					(LPARAM)BallGame.Pos->DHitter->Name);
				BallGame.Lineup[0] = BallGame.Pos->DHitter;
			} else {
				SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_ADDSTRING, 0, 
					(LPARAM)BallGame.Pos->Pitcher->Name);
				BallGame.Lineup[0] = BallGame.Pos->Pitcher;
			}
			BallGame.Lineup[9] = BallGame.Pos->Pitcher;
			SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_ADDSTRING, 0, 
				(LPARAM)BallGame.Pos->Catcher->Name);
			BallGame.Lineup[1] = BallGame.Pos->Catcher;
			SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_ADDSTRING, 0, 
				(LPARAM)BallGame.Pos->First->Name);
			BallGame.Lineup[2] = BallGame.Pos->First;
			SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_ADDSTRING, 0, 
				(LPARAM)BallGame.Pos->Second->Name);
			BallGame.Lineup[3] = BallGame.Pos->Second;
			SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_ADDSTRING, 0, 
				(LPARAM)BallGame.Pos->Short->Name);
			BallGame.Lineup[4] = BallGame.Pos->Short;
			SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_ADDSTRING, 0, 
				(LPARAM)BallGame.Pos->Third->Name);
			BallGame.Lineup[5] = BallGame.Pos->Third;
			SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_ADDSTRING, 0, 
				(LPARAM)BallGame.Pos->Outfield1->Name);
			BallGame.Lineup[6] = BallGame.Pos->Outfield1;
			SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_ADDSTRING, 0, 
				(LPARAM)BallGame.Pos->Outfield2->Name);
			BallGame.Lineup[7] = BallGame.Pos->Outfield2;
			SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_ADDSTRING, 0, 
				(LPARAM)BallGame.Pos->Outfield3->Name);
			BallGame.Lineup[8] = BallGame.Pos->Outfield3;
			SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_SETCURSEL, 0, 0);
			wParam = MAKELONG(IDC_POS_LIST, LBN_SELCHANGE);
			SendMessage(hwnd, WM_COMMAND, wParam, 0);
			SetWindowText(GetDlgItem(hwnd, IDC_TEAMNAME),tmpTeam->Name);
			return 0;

		case WM_COMMAND:
			int index;
			if (LOWORD(wParam) == IDC_POS_LIST && HIWORD (wParam) == LBN_SELCHANGE) {
				if ((index = SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETTEXT, index, (LPARAM)szBuffer);
				}
				resourceid = IDC_NAME_1ST;
				for (i=0;i<9;i++) {
					resourceid = 1100 + i*100;
					SetWindowText(GetDlgItem(hwnd, resourceid), BallGame.Lineup[i]->Name);
					sprintf(szBuffer, ".%03d", BallGame.Lineup[i]->AVG);
					SetWindowText(GetDlgItem(hwnd, resourceid+1), szBuffer);
					sprintf(szBuffer, "%d", BallGame.Lineup[i]->AB);
					SetWindowText(GetDlgItem(hwnd, resourceid+2), szBuffer);
					sprintf(szBuffer, "%d", BallGame.Lineup[i]->R);
					SetWindowText(GetDlgItem(hwnd, resourceid+3), szBuffer);
					sprintf(szBuffer, "%d", HIT_TWEEK(BallGame.Lineup[i]->AB,BallGame.Lineup[i]->H));
					SetWindowText(GetDlgItem(hwnd, resourceid+4), szBuffer);
					sprintf(szBuffer, "%d", BallGame.Lineup[i]->doubles);
					SetWindowText(GetDlgItem(hwnd, resourceid+5), szBuffer);
					sprintf(szBuffer, "%d", BallGame.Lineup[i]->triples);
					SetWindowText(GetDlgItem(hwnd, resourceid+6), szBuffer);
					sprintf(szBuffer, "%d", BallGame.Lineup[i]->HR);
					SetWindowText(GetDlgItem(hwnd, resourceid+7), szBuffer);
					sprintf(szBuffer, "%d", BallGame.Lineup[i]->RBI);
					SetWindowText(GetDlgItem(hwnd, resourceid+8), szBuffer);
					sprintf(szBuffer, "%d", BallGame.Lineup[i]->BB);
					SetWindowText(GetDlgItem(hwnd, resourceid+9), szBuffer);
					sprintf(szBuffer, "%d", BallGame.Lineup[i]->K);
					SetWindowText(GetDlgItem(hwnd, resourceid+10), szBuffer);
					sprintf(szBuffer, "%d", BallGame.Lineup[i]->SB);
					SetWindowText(GetDlgItem(hwnd, resourceid+11), szBuffer);
					sprintf(szBuffer, "%d", BallGame.Lineup[i]->CS);
					SetWindowText(GetDlgItem(hwnd, resourceid+12), szBuffer);
				}
			} else if (wParam == IDC_DOWN) {
				// get selected item and move it down one
				index = SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETCURSEL, 0, 0);
				if (index < 8) {
					tmpPlayer = BallGame.Lineup[index];
					BallGame.Lineup[index] = BallGame.Lineup[index+1];
					BallGame.Lineup[index+1] = tmpPlayer;
					SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_DELETESTRING, index, 0);
					SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_INSERTSTRING, index+1, (LPARAM) tmpPlayer->Name);
					SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_SETCURSEL, index+1, 0);
					wParam = MAKELONG(IDC_POS_LIST, LBN_SELCHANGE);
					SendMessage(hwnd, WM_COMMAND, wParam, 0);
				}
			} else if (wParam == IDC_UP) {
				// get selected item and move it up one
				index = SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_GETCURSEL, 0, 0);
				if (index > 0) {
					tmpPlayer = BallGame.Lineup[index];
					BallGame.Lineup[index] = BallGame.Lineup[index-1];
					BallGame.Lineup[index-1] = tmpPlayer;
					SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_DELETESTRING, index, 0);
					SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_INSERTSTRING, index-1, (LPARAM) tmpPlayer->Name);
					SendDlgItemMessage(hwnd, IDC_POS_LIST, LB_SETCURSEL, index-1, 0);
					wParam = MAKELONG(IDC_POS_LIST, LBN_SELCHANGE);
					SendMessage(hwnd, WM_COMMAND, wParam, 0);
				}
			}
			return 0;
		case WM_NOTIFY:
		{
			LPPSHNOTIFY psNotify = (LPPSHNOTIFY) lParam;
			LPNMHDR pnmh = (LPNMHDR) lParam;

			switch (pnmh->code) {
				case PSN_WIZNEXT:
					Position = PITCHER;
					tmpTeam = BallGame.Team2;
					Team = 2;
				    BallGame.Lineup = BallGame.Lineup2;
					BallGame.Pos = &BallGame.Pos2;
					BallGame.displayTeam = 2;

					// start game dialog
					//DestroyWindow(hwnd);
					return 0;

				case PSN_WIZFINISH:
					BallGame.Lineup = BallGame.Lineup1;
					return 0;

				case PSN_SETACTIVE:
					// initialize
					HWND hwndSheet = GetParent(hwnd);
					if (Team == 2) {
						PropSheet_SetWizButtons(hwndSheet, PSWIZB_FINISH);
						PostMessage(hwnd, WM_USER, 0, 0);
					} else {
						PropSheet_SetWizButtons(hwndSheet, PSWIZB_NEXT);
					}
					return TRUE;
			}
		}
	}
	return 0; 
}


int CALLBACK TeamPitchingProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
    char szBuffer[256];
	PLAYER **ERA;
	int i;

	switch (message) {
		case WM_INITDIALOG:
			// according to the state set the position captions
			if (BallGame.displayTeam == 1) {
				//tmpPlayer = BallGame.Team1->Player;
				ERA = BallGame.ERA1;
				SetWindowText(GetDlgItem(hwnd, IDC_TEAMNAME),BallGame.Team1->Name);
			} else {
				//tmpPlayer = BallGame.Team2->Player;
				ERA = BallGame.ERA2;
				SetWindowText(GetDlgItem(hwnd, IDC_TEAMNAME),BallGame.Team2->Name);
			}

			i = 0;
			while (i < start_num + 25 && ERA[i + start_num]) {
				int j = i + start_num;
				// build stat string
				SetWindowText(GetDlgItem(hwnd, IDC_STAT_NAME1 + i), ERA[j]->Name);
				sprintf(szBuffer, "%1.2f\t%3d\t%3d\t%3d\t%2d\t%2d\t%3d\t%3d\t%3d\t%3d\t.%03d", 
					ERA[j]->ptrPitching->ERA/100.0, ERA[j]->ptrPitching->G, 
					ERA[j]->ptrPitching->W, ERA[j]->ptrPitching->L, 
					ERA[j]->ptrPitching->S, ERA[j]->ptrPitching->Sho,
					ERA[j]->ptrPitching->K, ERA[j]->ptrPitching->BB, 
					ERA[j]->ptrPitching->ER, ERA[j]->ptrPitching->IP, 
					ERA[j]->ptrPitching->BAVG);
				SetWindowText(GetDlgItem(hwnd, IDC_STAT1 + i), szBuffer);
				i++;
			}

			if (start_num >= 25) {
				ShowWindow(GetDlgItem(hwnd, IDC_PREV), SW_SHOW);
				EnableWindow(GetDlgItem(hwnd, IDC_PREV), TRUE);
			}

			if (ERA[i + start_num]) {
				ShowWindow(GetDlgItem(hwnd, IDC_NEXT), SW_SHOW);
				EnableWindow(GetDlgItem(hwnd, IDC_NEXT), TRUE);
			}
			return 0;

		case WM_COMMAND:
			if (wParam == IDC_HITTING) {
				EndDialog(hwnd, 0);
				start_num = 0;
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_TEAM_STATS), hwnd,
						(DLGPROC)TeamStatsProc)) {
				}
			} else if (wParam == IDC_STATS_MORE) {
				EndDialog(hwnd, 0);	
			} else if (wParam == IDC_NEXT) {
				start_num += 25;
				EndDialog(hwnd, 0);	
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_TEAM_PITCHING), hwnd,
					(DLGPROC)TeamPitchingProc)) {
				}
			} else if (wParam == IDC_PREV) {
				start_num -= 25;
				EndDialog(hwnd, 0);
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_TEAM_PITCHING), hwnd,
						(DLGPROC)TeamPitchingProc)) {
				}
			} else if (wParam == IDCANCEL) {
				EndDialog(hwnd, 0);
			}
	}
	return 0;
}
int CALLBACK SeasonTeamPitchingProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
    char szBuffer[256];
	char szTemp[256];
	SEASON_PLAYER player;
	int i, iPitcherCount;
	BOOL bSorted = FALSE;

	// do an array of season players and sort it, then print out he stats
	struct sortPitching {
		char stats[50];
		char name[50];
	} tmpSeason, *seasonPtr;

	switch (message) {
		case WM_INITDIALOG:
			// get season team
			SetWindowText(GetDlgItem(hwnd, IDC_TEAMNAME),SeasonInfo.TeamName);

			// Get Pitcher Count
			sprintf(szINI, "%s\\Season\\%s\\season.ini", SeasonInfo.szMainDir, SeasonInfo.TeamName);
			iPitcherCount = GetPrivateProfileInt("Season", "PitcherCount", 0, szINI);
			
			if (iPitcherCount > 0) 
				seasonPtr = (struct sortPitching *) malloc(iPitcherCount * sizeof(struct sortPitching));

			if (!seasonPtr) 
				return 0;
			for (i=0;i<iPitcherCount;i++) {
				sprintf(szTemp, "Pitcher%d", start_num + i + 1);
				GetPrivateProfileString(szTemp, "Name", "", seasonPtr[i].name, 50, szINI);
				GetPrivateProfileString(szTemp, "Stats", "", szBuffer, 256, szINI);
				// scan in the stats and then print them out
				sscanf(szBuffer, "%hd %hd %hd %hd %hd %hd %hd %hd %hd", 
					&player.G, &player.W, &player.L, &player.S, &player.IP, &player.ER, &player.PH, &player.PK,
					&player.PBB);
				// figure out saves
				sprintf(seasonPtr[i].stats, "%1.2f\t%3d\t%3d\t%3d\t%3d\t%3d\t%3d\t%3d\t%3d\t%3.1f\t.%03d", 
					player.IP?((player.ER * 27.0)/player.IP):0, player.G, player.W, player.L, player.S, 0,
					player.PK, player.PBB, player.ER, (player.IP/3.0), player.IP?(player.PH*1000/player.IP):0);
			}

			// sort the list now
			while (!bSorted) {
				bSorted = TRUE;
				for (i=0;i<iPitcherCount-1;i++) {
					if(strcmp(seasonPtr[i].stats, seasonPtr[i+1].stats) < 0) {
						tmpSeason = seasonPtr[i];
						seasonPtr[i] = seasonPtr[i+1];
						seasonPtr[i+1] = tmpSeason;
						bSorted = FALSE;
					}
				}
			}

			i = 1;
			while (i <= start_num + 25 && iPitcherCount >= start_num) {
				if (i >= start_num && i <= iPitcherCount) {
					// build stat string
					SetWindowText(GetDlgItem(hwnd, IDC_STAT_NAME1 + i - 1 - start_num), seasonPtr[i-1].name);
					SetWindowText(GetDlgItem(hwnd, IDC_STAT1 + i - 1 - start_num), seasonPtr[i-1].stats);
				}
				i++;
			}
			free(seasonPtr);

			if (start_num >= 25) {
				ShowWindow(GetDlgItem(hwnd, IDC_PREV), SW_SHOW);
				EnableWindow(GetDlgItem(hwnd, IDC_PREV), TRUE);
			}
			if ((iPitcherCount - start_num) > 25) {
				ShowWindow(GetDlgItem(hwnd, IDC_NEXT), SW_SHOW);
				EnableWindow(GetDlgItem(hwnd, IDC_NEXT), TRUE);
			}
			return 0;

		case WM_COMMAND:
			if (wParam == IDC_HITTING) {
				EndDialog(hwnd, 0);
				start_num = 0;
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_SEASON_TEAM_STATS), hwnd,
					(DLGPROC)SeasonTeamStatsProc)) {
				}
			} else if (wParam == IDC_NEXT) {
				start_num += 25;
				EndDialog(hwnd, 0);	
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_SEASON_TEAM_PITCHING), hwnd,
					(DLGPROC)SeasonTeamPitchingProc)) {
				}
			} else if (wParam == IDC_PREV) {
				start_num -= 25;
				EndDialog(hwnd, 0);
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_SEASON_TEAM_STATS), hwnd,
						(DLGPROC)SeasonTeamStatsProc)) {
				}
			} else if (wParam == IDCANCEL) {
				EndDialog(hwnd, 0);
			}
	}
	return 0;

}

int CALLBACK SeasonGameLogProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
    //char szBuffer[256];
	switch (message) {
		case WM_INITDIALOG:
			// fill in the edit control with the GameLog
			BallGame.LoadGameLog(GetDlgItem(hwnd, IDC_GAMELOG));

			// if season log then hide the replay button and the Game Over text
			SetWindowText(GetDlgItem(hwnd, IDC_GAMESTATS), "Game Statistics");
			ShowWindow(GetDlgItem(hwnd, IDC_REPLAY), SW_HIDE);
			SetFocus(GetDlgItem(hwnd, IDCANCEL));
			return 0;

		case WM_COMMAND:
			if (wParam == IDCANCEL) {
				BallGame.ReinitializeGame();
				Position = 1;
				Team = 1;
				EndDialog(hwnd, 0);
			}
	}
	return 0;
}


int CALLBACK GameLogProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
    //char szBuffer[256];
	switch (message) {
		case WM_INITDIALOG:
			// fill in the edit control with the GameLog
			BallGame.LoadGameLog(GetDlgItem(hwnd, IDC_GAMELOG));
			SetFocus(GetDlgItem(hwnd,IDC_REPLAY));

			return 0;

		case WM_COMMAND:
			if (wParam == IDC_REPLAY) {
				// remove GameLog file
				EndDialog(hwnd, 1);
			} else if (wParam == IDC_SAVELOG) {
				// Save Log
				BallGame.Save(BallGame.NameFile(hwnd, SAVEFILE_TYPE, szBuffer));
			} else if (wParam == IDCANCEL) {
				EndDialog(hwnd, 0);
			}
	}
	return 0;
}

int CALLBACK TeamStatsProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
    char szBuffer[256];
	PLAYER *tmpPlayer;
	int i;

	switch (message) {
		case WM_INITDIALOG:
			// according to the state set the position captions
			if (BallGame.displayTeam == 1) {
				tmpPlayer = BallGame.Team1->Player;
				tmpTeam = BallGame.Team1;
				SetWindowText(GetDlgItem(hwnd, IDC_TEAMNAME),BallGame.Team1->Name);
			} else {
				tmpPlayer = BallGame.Team2->Player;
				tmpTeam = BallGame.Team2;
				SetWindowText(GetDlgItem(hwnd, IDC_TEAMNAME),BallGame.Team2->Name);
			}

			i = 0;
			while (i < start_num + 25 && tmpPlayer) {
				if (i >= start_num) {
					// build stat string
					SetWindowText(GetDlgItem(hwnd, IDC_STAT_NAME1 + i - start_num), tmpPlayer->Name);
					sprintf(szBuffer, ".%03d\t%3d\t%3d\t%3d\t%2d\t%2d\t%2d\t%3d\t%3d\t%3d\t%3d\t%3d", 
						tmpPlayer->AVG, tmpPlayer->AB, tmpPlayer->R, HIT_TWEEK(tmpPlayer->AB,tmpPlayer->H),
						tmpPlayer->doubles, tmpPlayer->triples, tmpPlayer->HR, 
						tmpPlayer->RBI, tmpPlayer->BB, tmpPlayer->K, tmpPlayer->SB,
						tmpPlayer->CS);
					SetWindowText(GetDlgItem(hwnd, IDC_STAT1 + i - start_num), szBuffer);
				}
				i++;
				tmpPlayer = tmpPlayer->nxtPlayer;
			}
			if (start_num >= 25) {
				ShowWindow(GetDlgItem(hwnd, IDC_PREV), SW_SHOW);
				EnableWindow(GetDlgItem(hwnd, IDC_PREV), TRUE);
			}
			if (tmpPlayer) {
				ShowWindow(GetDlgItem(hwnd, IDC_NEXT), SW_SHOW);
				EnableWindow(GetDlgItem(hwnd, IDC_NEXT), TRUE);
			}
			return 0;

		case WM_COMMAND:
			if (wParam == IDC_PITCHING) {
				EndDialog(hwnd, 0);
				start_num = 0;
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_TEAM_PITCHING), hwnd,
					(DLGPROC)TeamPitchingProc)) {
				}
			} else if (wParam == IDC_NEXT) {
				start_num += 25;
				EndDialog(hwnd, 0);	
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_TEAM_STATS), hwnd,
					(DLGPROC)TeamStatsProc)) {
				}
			} else if (wParam == IDC_PREV) {
				start_num -= 25;
				EndDialog(hwnd, 0);
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_TEAM_STATS), hwnd,
						(DLGPROC)TeamStatsProc)) {
				}
			} else if (wParam == IDCANCEL) {
				EndDialog(hwnd, 0);
			}
	}
	return 0;
}

int CALLBACK SeasonTeamStatsProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
    char szBuffer[256];
	char szTemp[256];
	SEASON_PLAYER player;
	int i, iPlayerCount;
	BOOL bSorted = FALSE;

	// do an array of season players and sort it, then print out he stats
	struct sortHitting {
		char stats[50];
		char name[50];
	} tmpSeason, *seasonPtr;

	switch (message) {
		case WM_INITDIALOG:
			// get season team
			SetWindowText(GetDlgItem(hwnd, IDC_TEAMNAME),SeasonInfo.TeamName);

			// Get Player Count
			sprintf(szINI, "%s\\Season\\%s\\season.ini", SeasonInfo.szMainDir, SeasonInfo.TeamName);
			iPlayerCount = GetPrivateProfileInt("Season", "PlayerCount", 0, szINI);
			
			if (iPlayerCount > 0) 
				seasonPtr = (struct sortHitting *) malloc(iPlayerCount * sizeof(struct sortHitting));

			if (!seasonPtr) 
				return 0;

			for (i=0;i<iPlayerCount;i++) {
				sprintf(szTemp, "Player%d", start_num + i + 1);
				GetPrivateProfileString(szTemp, "Name", "", seasonPtr[i].name, 50, szINI);
				GetPrivateProfileString(szTemp, "Stats", "", szBuffer, 256, szINI);
				// scan in the stats and then print them out
				sscanf(szBuffer, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d", 
					&player.G, &player.AB, &player.R, &player.H, &player.RBI, &player.BB,
					&player.K, &player.doubles, &player.triples, &player.HR, &player.SB,
					&player.CS);
				// we'll add in games later
				int bavg = 0;
				if (player.AB > 0)
					bavg = player.H * 1000/player.AB;

				sprintf(seasonPtr[i].stats, ".%03d\t%3d\t%3d\t%3d\t%2d\t%2d\t%2d\t%3d\t%3d\t%3d\t%3d\t%3d", 
					bavg, player.AB, player.R, HIT_TWEEK(player.AB,player.H),
					player.doubles, player.triples, player.HR, 
					player.RBI, player.BB, player.K, player.SB, player.CS);
			}

			// sort the list now
			while (!bSorted) {
				bSorted = TRUE;
				for (i=0;i<iPlayerCount-1;i++) {
					if(strcmp(seasonPtr[i].stats, seasonPtr[i+1].stats) < 0) {
						tmpSeason = seasonPtr[i];
						seasonPtr[i] = seasonPtr[i+1];
						seasonPtr[i+1] = tmpSeason;
						bSorted = FALSE;
					}
				}
			}
			i = 1;
			while (i <= start_num + 25 && iPlayerCount >= start_num) {
				if (i >= start_num && i <= iPlayerCount) {
					// build stat string
					SetWindowText(GetDlgItem(hwnd, IDC_STAT_NAME1 + i - 1 - start_num), seasonPtr[i-1].name);
					SetWindowText(GetDlgItem(hwnd, IDC_STAT1 + i - 1 - start_num), seasonPtr[i-1].stats);
				}
				i++;
			}
			free(seasonPtr);
			
			if (start_num >= 25) {
				ShowWindow(GetDlgItem(hwnd, IDC_PREV), SW_SHOW);
				EnableWindow(GetDlgItem(hwnd, IDC_PREV), TRUE);
			}
			if (iPlayerCount - start_num > 25) {
				ShowWindow(GetDlgItem(hwnd, IDC_NEXT), SW_SHOW);
				EnableWindow(GetDlgItem(hwnd, IDC_NEXT), TRUE);
			}
			return 0;

		case WM_COMMAND:
			if (wParam == IDC_PITCHING) {
				EndDialog(hwnd, 0);
				start_num = 0;
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_SEASON_TEAM_PITCHING), hwnd,
					(DLGPROC)SeasonTeamPitchingProc)) {
				}
			} else if (wParam == IDC_NEXT) {
				start_num += 25;
				EndDialog(hwnd, 0);	
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_SEASON_TEAM_STATS), hwnd,
					(DLGPROC)TeamStatsProc)) {
				}
			} else if (wParam == IDC_PREV) {
				start_num -= 25;
				EndDialog(hwnd, 0);
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_SEASON_TEAM_STATS), hwnd,
						(DLGPROC)TeamStatsProc)) {
				}
			} else if (wParam == IDCANCEL) {
				EndDialog(hwnd, 0);
			}
	}
	return 0;
}

int CALLBACK SeasonProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
    char szBuffer[256];
	char szTemp[256];
	//PLAYER *tmpPlayer;
	//int i;

	// just use Head Season Pointer for now, later will use FindTeam
	switch (message) {
		case WM_INITDIALOG:
			// according to the state set the position captions
			if (dwEnableSeason) 
				SendDlgItemMessage(hwnd, IDC_ENABLE_SEASON, BM_SETCHECK, 1, 0);

			// get season teams
			SeasonInfo.LoadSeasonTeams(hwnd);
			SendDlgItemMessage(hwnd, IDC_TEAM, LB_SETCURSEL, 0, 0);
			wParam = MAKELONG(IDC_TEAM, LBN_SELCHANGE);
			SendMessage(hwnd, WM_COMMAND, wParam, 0);
			return 0;

		case WM_COMMAND:
			if (wParam == IDC_OK) {
				// write information to the registry
				HKEY hRegKey;
				DWORD dwType=REG_DWORD, dwLength;

				dwLength = sizeof(DWORD);
				if (SendDlgItemMessage(hwnd, IDC_ENABLE_SEASON, BM_GETCHECK, 0, 0)) 
					dwEnableSeason = 1;
				else
					dwEnableSeason = 0;

				// get check mark and update the registry
				if (RegOpenKey(HKEY_LOCAL_MACHINE, "Software\\Sakersoft\\All-Time Baseball", 
					&hRegKey) == ERROR_SUCCESS) {
					RegSetValueEx(hRegKey, "EnableSeason", NULL, dwType, 
						(unsigned char *)&dwEnableSeason, dwLength);
					RegCloseKey(hRegKey);
				}
				EndDialog(hwnd, 0);

			} else if (wParam == IDC_RESET) {
				// reset the season by deleting all of the Season dir files and dirs except Season.ini and SeasonTemp.ini
				// move these files into the root dir and just delete the season dir and subdirs
				if (MessageBox(hwnd, "Are you sure you want to delete all of the season stats?", 
					"All-Time Baseball", MB_YESNO) == IDYES) {
					sprintf(szBuffer, "cmd /c \"rd /s /q %s\\Season\"", 
						SeasonInfo.szMainDir);
					WinExec(szBuffer, SW_HIDE);
					Sleep(2000); // sometimes has trouble deleting and creating
					sprintf(szBuffer, "cmd /c \"md %s\\Season\"", 
						SeasonInfo.szMainDir);
					WinExec(szBuffer, SW_HIDE);

					// get Team Count
					sprintf(szINI, "%s\\Season.ini", SeasonInfo.szMainDir);
					WritePrivateProfileString("Season", NULL, NULL, szINI);
					WritePrivateProfileString("Season", "GameCount", "0", szINI);
					WritePrivateProfileString("Season", "TeamCount", "0", szINI);
					EndDialog(hwnd, 0);
				}
			} else if (wParam == IDC_PREV) {
				start_num -= 25;
				EndDialog(hwnd, 0);
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_TEAM_STATS), hwnd,
						(DLGPROC)TeamStatsProc)) {
				}
			} else if (wParam == IDC_CANCEL) {
				EndDialog(hwnd, 0);
			
			} else if (LOWORD(wParam) == IDC_TEAM && HIWORD (wParam) == LBN_SELCHANGE) {
				int index;
				if ((index = SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETCURSEL, 0, 0)) >= 0) {
				    SendDlgItemMessage(hwnd, IDC_TEAM, LB_GETTEXT, index, (LPARAM)szBuffer);
					// parse out wins losses
					char *szTmp = strstr(szBuffer, " (");
					if (szTmp) {
						*szTmp = 0;
					}
					strcpy(SeasonInfo.TeamName, szBuffer);
				}
				SeasonInfo.LoadTeamGames(hwnd, szBuffer);
				sprintf(szINI, "%s\\Season\\%s\\season.ini", SeasonInfo.szMainDir, SeasonInfo.TeamName);
			} else if (LOWORD(wParam) == IDC_GAME && HIWORD (wParam) == LBN_SELCHANGE) {
				int index;
				if ((index = SendDlgItemMessage(hwnd, IDC_GAME, LB_GETCURSEL, 0, 0)) >= 0) {
					sprintf(szTemp, "Game%d", index  + 1);
					GetPrivateProfileString("Season", szTemp, "", szBuffer, 256, szINI);
					sprintf(szTemp, "%s\\Season\\Game%s.log", SeasonInfo.szMainDir, szBuffer);
					strcpy(SeasonInfo.Game, szTemp);
				}
			} else if (wParam == IDC_STATS) {
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_SEASON_TEAM_STATS), hwnd,
						(DLGPROC)SeasonTeamStatsProc)) {
				}
			} else if (wParam == IDC_LOG) {
				// load the game stats here, highlight team
				if (!BallGame.Load(SeasonInfo.Game)) {
					return 0;
				} 
				BallGame.BuildGameLog();
				
				if (DialogBox (hInst, MAKEINTRESOURCE(IDD_GAMELOG), hwnd,
						(DLGPROC)SeasonGameLogProc)) {
				}
			}
	}
	return 0;
}

void GameSetup(HWND hwnd) {
	SetWindowText(GetDlgItem(hwnd, IDC_TEAM1_NAME), BallGame.Team1->Name);
	SetWindowText(GetDlgItem(hwnd, IDC_TEAM2_NAME), BallGame.Team2->Name);
	if (!BallGame.GameStats) {
		BallGame.Lineup = BallGame.Lineup1;
		BallGame.InitGameStats(TRUE);
	}
	BallGame.hwnd = hwnd;
	BallGame.hwndGraphic = GetDlgItem(hwnd, IDC_PICTURE);
	BallGame.hInstance = hInst;
	SendDlgItemMessage(hwnd, IDC_HIT_CHOICES, CB_ADDSTRING, 0, (LPARAM) "Normal Play");
	SendDlgItemMessage(hwnd, IDC_HIT_CHOICES, CB_ADDSTRING, 0, (LPARAM) "Sacrifice");
	SendDlgItemMessage(hwnd, IDC_HIT_CHOICES, CB_ADDSTRING, 0, (LPARAM) "Steal");
	SendDlgItemMessage(hwnd, IDC_HIT_CHOICES, CB_ADDSTRING, 0, (LPARAM) "Squeeze Play");
	SendDlgItemMessage(hwnd, IDC_HIT_CHOICES, CB_SETCURSEL, 0, 0);
	SendDlgItemMessage(hwnd, IDC_PITCH_CHOICES, CB_ADDSTRING, 0, (LPARAM) "Normal Play");
	SendDlgItemMessage(hwnd, IDC_PITCH_CHOICES, CB_ADDSTRING, 0, (LPARAM) "Intentional Walk");
	SendDlgItemMessage(hwnd, IDC_PITCH_CHOICES, CB_ADDSTRING, 0, (LPARAM) "Play Infield In");
	SendDlgItemMessage(hwnd, IDC_PITCH_CHOICES, CB_SETCURSEL, 0, 0);
	BallGame.InitializeScoreboard();
}

int GetDisplayTeam (void)
{
	if (BallGame.Lineup == BallGame.Lineup1) {
		return 1;
	} else {
		return 2;
	}
}
	
int CALLBACK PlayBallProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
	int i;
	static HBRUSH hBrushStatic;
	HDC hdc;

	switch(message) {
	case WM_INITDIALOG:
		hdc = GetDC(hwnd);
		hBrushStatic = CreateSolidBrush(GetSysColor(COLOR_BTNFACE));

		// may want to skip this since it is already loaded for a Load
		// I may have to still calculate percents
		GameSetup(hwnd);
		BallGame.InitGame(hwnd);
		return TRUE;
	case WM_COMMAND:
		// do this when initialized
		if (wParam == IDC_PITCH) {
			//for (i=0;i<100;i++) // test Lou Gehrig
			//if (!BallGame.GameOver(1)) 
				BallGame.PlayBall(hwnd);
		} else if (wParam == IDC_MANAGE_OFF) {
			BallGame.displayTeam = GetDisplayTeam();
			if (DialogBox (hInst, MAKEINTRESOURCE(IDD_MANAGE), hwnd,
					(DLGPROC)ManageOffenseProc)) {
					InvalidateRect (hwnd, NULL, TRUE) ;
			}
			return 0;
		} else if (wParam == IDC_MANAGE_DEF) {
			BallGame.displayTeam = GetDisplayTeam() == 1? 2: 1;
			if (DialogBox (hInst, MAKEINTRESOURCE(IDD_MANAGE), hwnd,
					(DLGPROC)ManageDefenseProc)) {
					InvalidateRect (hwnd, NULL, TRUE) ;
			}
			return 0;
		} else if (wParam == IDC_STATS_OFF) {
			BallGame.displayTeam = GetDisplayTeam();
			if (DialogBox (hInst, MAKEINTRESOURCE(IDD_TEAM_STATS), hwnd,
					(DLGPROC)TeamStatsProc)) {
					InvalidateRect (hwnd, NULL, TRUE) ;
			}
			return 0;
		} else if (wParam == IDC_STATS_DEF) {
			BallGame.displayTeam = GetDisplayTeam() == 1? 2: 1;
			if (DialogBox (hInst, MAKEINTRESOURCE(IDD_TEAM_STATS), hwnd,
					(DLGPROC)TeamStatsProc)) {
					InvalidateRect (hwnd, NULL, TRUE) ;
			}
			return 0;
		} else if (wParam == IDC_SAVE) {
			BallGame.Save(BallGame.NameFile(hwnd, SAVEFILE_TYPE, szBuffer));
		} else if (wParam == IDC_REPLAY) {
			if (DialogBox (hInst, MAKEINTRESOURCE(IDD_GAMELOG), hwnd,
				(DLGPROC)GameLogProc)) {
				//PostMessage(hwnd, WM_COMMAND, IDC_REPLAY, 0);
				BallGame.ResetGame();
				BallGame.PctLineup=0;
				GameSetup(hwnd);
				BallGame.displayTeam = 1;
				tmpTeam = BallGame.Team1;
				BallGame.SortAVG(tmpTeam);
				BallGame.SortERA(tmpTeam);
				BallGame.displayTeam = 2;
				tmpTeam = BallGame.Team2;
				BallGame.SortAVG(tmpTeam);
				BallGame.SortERA(tmpTeam);
				EndDialog(hwnd, 1);
			}
		} else if (wParam == IDC_MULTIGAME) {
			BallGame.ResetGame();
			GameSetup(hwnd);
			BallGame.displayTeam = 1;
			tmpTeam = BallGame.Team1;
			BallGame.SortAVG(tmpTeam);
			BallGame.SortERA(tmpTeam);
			BallGame.displayTeam = 2;
			tmpTeam = BallGame.Team2;
			BallGame.SortAVG(tmpTeam);
			BallGame.SortERA(tmpTeam);
			if (multigame++ < 162) {
				PostMessage(hwnd, WM_COMMAND, IDC_PITCH, 0);
			} else {
				// Display Season Log
				//if (DialogBox (hInst, MAKEINTRESOURCE(IDD_TEAM_STATS), hwnd,
				//		(DLGPROC)SeasonStatsProc)) {
				//		InvalidateRect (hwnd, NULL, TRUE) ;
				//}
			}
		} else if (wParam == IDC_QUIT) {
			// free or at least reinitialize key values
			BallGame.ReinitializeGame();
			Position = 1;
			Team = 1;
			EndDialog(hwnd, 0);
		}

		return 0;
	case WM_CTLCOLORSTATIC:
		i = GetWindowLong ((HWND) lParam, GWL_ID);
		if ((i == IDC_TEAM1_NAME && BallGame.Lineup == BallGame.Lineup1) ||
		    (i == IDC_TEAM2_NAME && BallGame.Lineup == BallGame.Lineup2)) {
			SetTextColor((HDC) wParam, 0xFF0000);
			SetBkColor((HDC) wParam, GetSysColor(COLOR_BTNFACE));
			return (LRESULT) hBrushStatic;
		}

		switch(i) {
		case IDC_HITTER1:
		case IDC_HITTER2:
		case IDC_HITTER3:
		case IDC_HITTER4:
		case IDC_HITTER5:
		case IDC_HITTER6:
		case IDC_HITTER7:
		case IDC_HITTER8:
		case IDC_HITTER9:
			if (i == (BallGame.hitter + IDC_HITTER1)) {
				SetTextColor((HDC) wParam, 0xFF0000);
				SetBkColor((HDC) wParam, GetSysColor(COLOR_BTNFACE));
				return (LRESULT) hBrushStatic;
			}				
		}
		return 0; 
	case WM_PAINT:
		BallGame.SetBasesBMP((HDC) wParam);
		return 0;
	}
	return FALSE;
}

int CALLBACK ConfigProc (HWND hwnd, UINT message, UINT wParam, LONG lParam)
{
	//int i;
	static HBRUSH hBrushStatic;
	//HDC hdc;
#if 0
	switch(message) {
	case WM_INITDIALOG:
		multigame=0;
		hdc = GetDC(hwnd);
		hBrushStatic = CreateSolidBrush(GetSysColor(COLOR_BTNFACE));
		GameSetup(hwnd);
		return TRUE;
	case WM_COMMAND:
		// do this when initialized
		if (wParam == IDC_QUIT) {
			MessageBox(hwnd, "ConfigProc Quit", "All-Time Baseball", MB_OK);
			EndDialog(hwnd, 0);
		}

		return 0;
	}
#endif
	return FALSE;
}

int LoadGame(HWND hwnd)
{
	if (!BallGame.Load(BallGame.NameFile(hwnd, OPENFILE_TYPE, szBuffer))) {
		return 0;
	} 
	return 1; // success
}

BOOL PlayerSearch (TEAM *tmpTeam, char *szPlayer)
{
	PLAYER *tmpPlayer;
    char szUpprPlayer[100];
	char szUpprSearch[100];
	
	for (unsigned i=0; i<strlen(szPlayer); i++) {
		szUpprSearch[i] = toupper(szPlayer[i]);
	}
	szUpprSearch[strlen(szPlayer)] = 0;
	tmpPlayer = tmpTeam->Player;
	while (tmpPlayer) {
		for (unsigned i=0; i<strlen(tmpPlayer->Name); i++) {
			szUpprPlayer[i] = toupper(tmpPlayer->Name[i]);
		}
		szUpprPlayer[strlen(tmpPlayer->Name)] = 0;
		if (strstr(szUpprPlayer, szUpprSearch)) {
			strcpy(thePlayer, tmpPlayer->Name);
			break;
		}

		tmpPlayer = tmpPlayer->nxtPlayer;
	}

	if (tmpPlayer)
		return TRUE;
	else 
		return FALSE;
}

void PlayerLBSelect (HWND hwnd)
{
    char szUpprPlayer[100];
	char szUpprSearch[100];
	char szBuffer[100];
	
	for (unsigned i=0; i<strlen(szSearch); i++) {
		szUpprSearch[i] = toupper(szSearch[i]);
	}
	szUpprSearch[strlen(szSearch)] = 0;

	int count = SendDlgItemMessage(hwnd, IDC_PLAYER, LB_GETCOUNT, 0, 0);
	if (count != LB_ERR) {
		for (int i=0; i<count; i++) {
			SendDlgItemMessage(hwnd, IDC_PLAYER, LB_GETTEXT, i, (LPARAM)&szBuffer);
			for (unsigned j=0; j<strlen(szBuffer); j++) {
				szUpprPlayer[j] = toupper(szBuffer[j]);
			}
			szUpprPlayer[strlen(szBuffer)] = 0;

			if (strstr(szUpprPlayer, szUpprSearch)) {
				SendDlgItemMessage(hwnd, IDC_PLAYER, LB_SETCURSEL, i, 0);
				break;
			}
		}
	}
}

BOOL IsCustomTeamValid (TEAM *tmpTeam)
{
	PLAYER *tmpPlayer;
	int count = 0;
	int pitcher=0, catcher=0, first=0, second=0, third=0, shortstop=0, outfield=0;

	if (tmpTeam) {
		tmpPlayer = tmpTeam->Player;

		// check if each position is filled
		while (tmpPlayer) {
			if (tmpPlayer->Pos & PITCHER)
				pitcher++;

			if (tmpPlayer->Pos & CATCHER)
				catcher++;

			if (tmpPlayer->Pos & FIRST)
				first++;

			if (tmpPlayer->Pos & SECOND)
				second++;

			if (tmpPlayer->Pos & SHORT)
				shortstop++;

			if (tmpPlayer->Pos & THIRD)
				third++;

			if (tmpPlayer->Pos & OUTFIELD)
				outfield++;
				
			count++;
			tmpPlayer = tmpPlayer->nxtPlayer;
		}
		
		if (count		>= 9	&&
			outfield	>= 3	&&
			pitcher		>= 1	&&
			first		>= 1	&&
			second		>= 1	&&
			third		>= 1	&&
			shortstop	>= 1	&&
			catcher		>= 1	) {
			return TRUE;
		}
	}
	return FALSE;
}

BOOL AnyValidCustomTeams ()
{
	TEAM *tmpTeam = HeadCustomPtr;

	while (tmpTeam) {
		if (IsCustomTeamValid(tmpTeam))
			return TRUE;

		tmpTeam = tmpTeam->nxtTeam;
	}
	return FALSE;
}

void UpdatePitcherChange(PLAYER *prevPlayer)
{
	// set PrevPitcher if still has runners on base

	// also set an array of onbase for each pitcher that has runners on base

	// when a baserunner leaves then this array is cleared

	// look at score and determine pitcher of record, this probably needs to be checked after each play, cleared at inning end

	// also need to preserve this on a saved game and reloaded game probably can be saved for another release
}
