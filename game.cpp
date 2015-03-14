#include <stdafx.h>
#include "game.h"
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
//#include <commdlg.h>
#include "resource.h"

#define BUFFER_SIZE	256

TEAM *FindTeam(TEAM *GenHeadPtr, char *szBuffer);
PLAYER *FindPlayer(TEAM *tmpTeam, char *szBuffer);
BOOL LoadDB(void);
int GetLineupIndex(int Position, PLAYER **tmpLineup);
extern PLAYER *tmpPlayer;
extern TEAM *HeadPtr;
extern DWORD dwEnableSeason;
extern BOOL GameAvailable(PLAYER *player);
TEAM *Team;
int Multigame=0;
BOOL bAutoMode=0;
BOOL bSeasonMode;

Game::Game()
{
	// set up initial variables
	int i;
	for (i=0;i<9;i++) {
		score_inn1[i]=-1;
		score_inn2[i]=-1;
    }
	score_inn1[0] = 0;
	GameStats = NULL;
	hwndScoreboard = NULL;
	strcpy(szMessageBoard, "Top of inning 1\r\n");
	Lineup = Lineup1;
	score1=score2=hits1=hits2=errs1=errs2=0;
	errs2=onBase=oldOnBase=hitter1=hitter2=0;
	for (i=0;i<3;i++) onBaseQueue[i]=0;

	//HighlightBatter(0);
	inning = 1;
	inning_runs = 0;
	outs = 0;
	hitter = 0;
}

void Game::ReinitializeGame()
{
	int i;
	for (i=0;i<9;i++) {
		score_inn1[i]=-1;
		score_inn2[i]=-1;
    }
	score_inn1[0] = 0;
	hwndScoreboard = NULL;
	GameStats = NULL;
	strcpy(szMessageBoard, "Top of inning 1\r\n");
	Lineup = Lineup1;
	score1=score2=hits1=hits2=errs1=errs2=0;
	errs2=onBase=oldOnBase=hitter1=hitter2=0;
	for (i=0;i<3;i++) onBaseQueue[i]=0;

	//HighlightBatter(0);
	inning = 1;
	inning_runs = 0;
	outs = 0;
	hitter = 0;
	PctLineup = 0;

	// Reset Lineup1 and Lineup2 based on GameStats1 and GameStats2
	for (i=0;i<10;i++) {
		Lineup1[i] = 0;
		Lineup2[i] = 0;
	}
	Pos1.Pitcher = Pos2.Pitcher = NULL;
	PitcherOfRecord1 = PitcherOfRecord2 = NULL;
	Pos1.First = Pos2.First = NULL;
	Pos1.Second = Pos2.Second = NULL;
	Pos1.Third = Pos2.Third = NULL;
	Pos1.Short = Pos2.Short = NULL;
	Pos1.Catcher = Pos2.Catcher = NULL;
	Pos1.Outfield1 = Pos2.Outfield1 = NULL;
	Pos1.Outfield2 = Pos2.Outfield2 = NULL;
	Pos1.Outfield3 = Pos2.Outfield3 = NULL;
	Pos1.DHitter = Pos2.DHitter = NULL;
	FreeGameStats();
}

void Game::ResetGame()
{
	// set up initial variables
	int i;
	for (i=0;i<9;i++) {
		score_inn1[i]=-1;
		score_inn2[i]=-1;
    }
	score_inn1[0] = 0;
	GameStats = NULL;
	PitcherOfRecord1 = PitcherOfRecord2 = NULL;
	PctLineup = 0;
	hwndScoreboard = NULL;
	strcpy(szMessageBoard, "Top of inning 1\r\n");
	Lineup = Lineup1;
	Pos = &Pos1;
	score1=score2=hits1=hits2=errs1=errs2=0;
	errs2=onBase=oldOnBase=hitter1=hitter2=0;
	for (i=0;i<3;i++) onBaseQueue[i]=0;

	//HighlightBatter(0);
	inning = 1;
	inning_runs = 0;
	outs = 0;
	hitter = 0;

	// Reset Lineup1 and Lineup2 based on GameStats1 and GameStats2
	for (i=0;i<10;i++) {
		Lineup1[i] = FindPlayer(Team1, GameStats1[i]->Name);
		Lineup2[i] = FindPlayer(Team2, GameStats2[i]->Name);
	}
	ResetPositions();
	FreeGameStats();
	InitGameStats(TRUE);
}

void Game::PutRunnerInQueue(PLAYER *runner)
{
	PLAYER *player;

	for (int i=0;i<3; i++) {
		if (onBaseQueue[i] == 0) {
			onBaseQueue[i] = runner;
			if (GameStats == GameStats1) {
				player = GameStats2[9];
				while (player->nxtPlayer)
					player = player->nxtPlayer;
				onBasePitcherQueue[i] = player;
			} else {
				player = GameStats1[9];
				while (player->nxtPlayer)
					player = player->nxtPlayer;
				onBasePitcherQueue[i] = player;
			}
			break;
		}
	}
}

PLAYER *Game::PullRunnerFromQueue(void)
{
	PLAYER *runner = onBaseQueue[0];

	onBaseQueue[0] = onBaseQueue[1];
	onBaseQueue[1] = onBaseQueue[2];
	onBaseQueue[2] = 0;
	return runner;
}

PLAYER *Game::PullPitcherFromQueue(void)
{
	PLAYER *pitcher = onBasePitcherQueue[0];

	onBasePitcherQueue[0] = onBasePitcherQueue[1];
	onBasePitcherQueue[1] = onBasePitcherQueue[2];
	onBasePitcherQueue[2] = 0;
	return pitcher;
}

int Game::Inning(int hitter)
{
	// take lineup and go through each batter until there are 3 outs
	char szBuffer[3];
	RHE rhe;
	outs = 0;
	onBase = oldOnBase = 0;
	onBaseQueue[0] = onBaseQueue[1] = onBaseQueue[2] = 0;
	while (outs < 3) {
		// go automatically or wait for OK message
	    rhe = AtBat(Lineup[hitter], &PctLineup[hitter]);
		if (rhe.runs > 0) {
		    *score += rhe.runs;
			inning_runs += rhe.runs;
			sprintf(szBuffer, "%d", inning_runs);
			SetWindowText(hwndFrame, szBuffer);
			sprintf(szBuffer, "%d", *score);
			SetWindowText(hwndRuns, szBuffer);
		}
		if (rhe.hits > 0) {
			*hits += rhe.hits;
			sprintf(szBuffer, "%d", *hits);
			SetWindowText(hwndHits, szBuffer);
		}
		if (rhe.errs > 0) {
			*errs += rhe.errs;
			sprintf(szBuffer, "%d", *errs);
			SetWindowText(hwndErrs, szBuffer);
		}
		if (hitter < 8)
			hitter++;
		else
			hitter = 0;
	}
	return hitter;
}

void Game::InningCheck(void)
{
	int  prev_hitter = hitter;

	// take lineup and go through each batter until there are 3 outs
	if (hitter < 8)
		hitter++;
	else
		hitter = 0;
					
	if (Lineup == Lineup1) {
		hitter1 = hitter;
	} else {
		hitter2 = hitter;
	}
	UnHighlightBatter(prev_hitter);
	HighlightBatter(hitter);

	if (outs < 3) {
		//#######SendDlgItemMessage(hwnd, IDC_LINEUP, LB_SETCURSEL, hitter, 0);
		// verify that game was not won in the bottom of the ninth or later
		if (inning >= 9) {
			if (Lineup == Lineup2) {
				if (score2 > score1) {

					EndGame();
					return;
				}
			}
		}
		SetHitterStats(Lineup[hitter]);
	} else {
		// change innings
		EndInningSwitch();
	}
}

void Game::EndInningSwitch(void)
{
	int  prev_hitter = hitter;
	PLAYER *pitcherSeason;

	if (outs == 3) {
		// change innings
		if (!GameOver(FALSE)) {
			outs = 0;
			onBase = oldOnBase = 0;
			onBaseQueue[0] = onBaseQueue[1] = onBaseQueue[2] = 0;
			inning_runs = 0;
			if (Lineup == Lineup1) {
				// change to team2
				Lineup = Lineup2;
				PctLineup = PctLineup2;
				GameStats = GameStats2;
				hitter = hitter2;
				score = &score2;
				hits = &hits2;
				errs = &errs1;
				
				SetPitcherStats(Lineup1[9]);
				pitcherSeason = Lineup1[9];
				PitcherStats = GameStats1[9];
				if (inning > 9) 
					hwndFrame = GetDlgItem(hwnd, IDC_INNB10);
				else 
					hwndFrame = GetDlgItem(hwnd, IDC_INNB1+inning-1);
				hwndRuns = GetDlgItem(hwnd, IDC_RUNS2);
				hwndHits = GetDlgItem(hwnd, IDC_HITS2);
				hwndErrs = GetDlgItem(hwnd, IDC_ERRS1);
				//LogAtBat("\nBottom of inning", "", inning-1, "");
			} else {
				// change to team1
				inning++;
				Lineup = Lineup1;
				PctLineup = PctLineup1;
				GameStats = GameStats1;
				hitter = hitter1;
				score = &score1;
				hits = &hits1;
				errs = &errs2;
				SetPitcherStats(Lineup2[9]);
				pitcherSeason = Lineup2[9];
				PitcherStats = GameStats2[9];

				if (inning > 9)
					hwndFrame = GetDlgItem(hwnd, IDC_INNB10);
				else
					hwndFrame = GetDlgItem(hwnd, IDC_INNT1+inning-1);

				hwndRuns = GetDlgItem(hwnd, IDC_RUNS1);
				hwndHits = GetDlgItem(hwnd, IDC_HITS1);
				hwndErrs = GetDlgItem(hwnd, IDC_ERRS2);
				//LogAtBat("\nTop of inning", "", inning-1, "");
			}
			while(PitcherStats->nxtPlayer)
				PitcherStats=PitcherStats->nxtPlayer;

			HighlightTeam();
			SetWindowText(hwndFrame, "0");
			if (inning <= 9) {
				if (Lineup == Lineup1)
					score_inn1[inning-1]=0;
				else
					score_inn2[inning-1]=0;
			}

			SetLineup(GameStats);
			SetHitterStats(Lineup[hitter]);

			// if pitcher has pitched max innings then make a change with ManageDef
			// make sure that pitcher is changed.
			CheckForcedPitchingChange(PitcherStats, pitcherSeason);
			if (PitcherStats->ptrPitching->IP >= 24) { // make it 2 innings greater than average or too many runs allowed.
				// make a change to pitchers
				SendMessage(hwnd, WM_COMMAND, IDC_MANAGE_DEF, 0);
			} 
		} else {
			// Game Over					
			if (score2 > score1 && Lineup == Lineup1 && inning >= 9) {
			  SetWindowText(GetDlgItem(hwnd, IDC_INNB9), "x");
			  score_inn2[9]=-2;

			}
			EndGame();
		}
	}
}

void Game::CheckForcedPitchingChange(PLAYER *gameStats, PLAYER *seasonStats)
{
	char message[256];
	PLAYER *oldPitcher = seasonStats;

	if (!NumDefensePitchersGameAvailable())
		return;

	// don't move on until pitcher has changed
	do {
		if (gameStats->ptrPitching->IP/3 >= seasonStats->ptrPitching->IP/seasonStats->ptrPitching->G + 2) { // make it 2 innings greater than average or too many runs allowed.
			// make a change to pitchers
			sprintf(message, "%s has exceeded his maximum number of innings and needs to be replaced.", gameStats->Name);
			MessageBox(hwnd, message, "All-Time Baseball", MB_OK);
		} else if (gameStats->ptrPitching->ER >= 6) {
			sprintf(message, "%s has given up too many runs, is ineffective and needs to be replaced.", gameStats->Name);
			MessageBox(hwnd, message, "All-Time Baseball", MB_OK);
		} else {
			return;
		}

		SendMessage(hwnd, WM_COMMAND, IDC_MANAGE_DEF, 0);
		Sleep(2000);
		if (gameStats->nxtPlayer) {
			break;
		}
	} while (1);
}

void Game::TeamLog(char *teamName, PLAYER *stats[], PLAYER *pitcherOfRecord, BOOL bWon) 
{
	char szBuffer[256];
	PLAYER *player;
	char namePos[30];
	char pos[3];
	char pitcherOfRecordTxt[10];

	sprintf(szBuffer, "%s Hitting Stats\r\n", teamName);
	LogInfo(szBuffer);

	sprintf(szBuffer, "%-25s%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s", 
		"Name", "AB", "R", "H", "RBI", "BB", "K", "2B", "3B", "HR", "SB", "CS");
	LogInfo(szBuffer);

	for (int i=0;i<9;i++) {
		player = stats[i];
		while (player) {
			switch (player->Pos) {
			case 0:
				strcpy(pos, "ph");
				break;
			case 1:
				strcpy(pos, "p");
				break;
			case 2:
				strcpy(pos, "c");
				break;
			case 3:
				strcpy(pos, "1b");
				break;
			case 4:
				strcpy(pos, "2b");
				break;
			case 5:
				strcpy(pos, "3b");
				break;
			case 6:
				strcpy(pos, "ss");
				break;
			case 7:
				strcpy(pos, "lf");
				break;
			case 8:
				strcpy(pos, "cf");
				break;
			case 9:
				strcpy(pos, "rf");
				break;
			case 10:
				strcpy(pos, "dh");
				break;
			default:
				strcpy(pos, "");
			}
			sprintf(namePos, "%s (%s)", player->Name, pos);
			sprintf(szBuffer, "%-25s%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d",
			namePos, player->AB, player->R, HIT_TWEEK(player->AB,player->H), player->RBI,
			player->BB, player->K, player->doubles, player->triples, player->HR, player->SB, player->CS);

			LogInfo(szBuffer);
			player = player->nxtPlayer;
		}
	}
	sprintf(szBuffer, "\r\n%s Pitching Stats\r\n",teamName);
	LogInfo(szBuffer);

	sprintf(szBuffer, "%-25s%s\t%s\t%s\t%s\t%s", "Name", "IP", "ER", "H", "K", "BB");
	LogInfo(szBuffer);

	player = stats[9];
	while (player) {
		if (player == pitcherOfRecord) {
			if (bWon) 
				strcpy(pitcherOfRecordTxt, " (WP)");
			else
				strcpy(pitcherOfRecordTxt, " (LP)");
		} else {
			pitcherOfRecordTxt[0] = 0;
		}
		char szTemp[100];
		sprintf(szTemp, "%s%s", player->Name, pitcherOfRecordTxt);
		sprintf(szBuffer, "%-25s%d.%d\t%d\t%d\t%d\t%d",
		  szTemp, player->ptrPitching->IP/3, player->ptrPitching->IP%3, player->ptrPitching->ER, 
		  player->ptrPitching->S, player->ptrPitching->K,
		  player->ptrPitching->BB);

		LogInfo(szBuffer);
		player = player->nxtPlayer;
	}
}

void Game::BuildGameLog()
{
	char szBuffer[256];

	sprintf(szBuffer, "%s %d, %s %d\r\n", Team1->Name, score1, Team2->Name, score2);
	LogInfo(szBuffer, 1);

	TeamLog(Team1->Name, GameStats1, PitcherOfRecord1, score1 > score2);
	LogInfo("\r\n");
	TeamLog(Team2->Name, GameStats2, PitcherOfRecord2, score2 > score1);

	if (Multigame) {
		PostMessage(hwnd, WM_COMMAND, IDC_MULTIGAME, 0);
	} else {
		PostMessage(hwnd, WM_COMMAND, IDC_REPLAY, 0);
	}
}

void Game::EndGame()
{
	char szBuffer[256];

	if (dwEnableSeason && !bGameRecorded) {
		int iGameNum, iTeamGameNum, iTeamCount;
		char szINI[256];
		char szGame[256];
		char szMainDir[256];
		char szTeam[256];
		char szTemp[20];
		char szTemp2[20];
		HKEY hRegKey;
		DWORD dwType=REG_SZ, dwLength=2048;

		bGameRecorded = TRUE;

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

		// get next game number from Season.ini
		iGameNum = GetPrivateProfileInt("Season", "GameCount", 0, szINI);
		iGameNum++;
		WritePrivateProfileString("Season", "GameCount", itoa(iGameNum, szTemp, 10), szINI);

		// store game # in games dir
		sprintf(szGame, "%s\\Season\\Game%d.log", szMainDir, iGameNum);
		FILE *fptr= fopen(szGame, "w");

		// write game stats here and possibly the log also
		Save(szGame);  // later fine tune so not all info has to be saved

		fclose(fptr);

		// verify that team name exists, get TeamCount, check for a team match
		iTeamCount = GetPrivateProfileInt("Season", "TeamCount", 0, szINI);
		*szBuffer=0;
		for (int j=1; j<=iTeamCount; j++) {
			sprintf(szTeam, "Team%d", j);
			GetPrivateProfileString("Season", szTeam, "", szBuffer, BUFFER_SIZE, szINI);
			if (!strcmp(szBuffer, Team1->Name)) 
				break;
			*szBuffer=0;
		}

		if (!*szBuffer) {
			sprintf(szTeam, "Team%d", ++iTeamCount);
			WritePrivateProfileString("Season", szTeam, Team1->Name, szINI);

			// create the directory
			sprintf(szBuffer, "%s\\Season\\%s", szMainDir, Team1->Name);
			CreateDirectory(szBuffer, NULL);

			sprintf(szBuffer, "%s\\Season\\%s\\Season.ini", szMainDir, Team1->Name);
			FILE *fptr = fopen(szBuffer, "w");
			if (fptr) {
				fprintf(fptr, "[Season]\n");
				fprintf(fptr, "GameCount=0\n");
				fprintf(fptr, "PlayerCount=0\n");
				fprintf(fptr, "PitcherCount=0\n");
				fprintf(fptr, "Wins=0\n");
				fprintf(fptr, "Losses=0\n");
				fclose(fptr);
			}
		}

		// get team 1 game num
		sprintf(szINI, "%s\\Season\\%s\\Season.ini", szMainDir, Team1->Name);

		iTeamGameNum = GetPrivateProfileInt("Season", "GameCount", 0, szINI);
		iTeamGameNum++;
		WritePrivateProfileString("Season", "GameCount", itoa(iTeamGameNum, szTemp, 10), szINI);

		// write game # to team1 dir Season.ini
		sprintf(szTemp, "Game%d", iTeamGameNum); 
		WritePrivateProfileString("Season", szTemp, itoa(iGameNum, szTemp2, 10), szINI);
		sprintf(szTemp, "Opponent%d", iTeamGameNum);
		int wins = GetPrivateProfileInt("Season", "Wins", 0, szINI);
		int losses = GetPrivateProfileInt("Season", "Losses", 0, szINI);

		if (score1 < score2) { 
			losses++;
			sprintf(szBuffer, "%d", losses);
			WritePrivateProfileString("Season", "Losses", szBuffer, szINI);
			sprintf(szBuffer, "%s (L %d - %d)", Team2->Name, score1, score2);
		} else {
			wins++;
			sprintf(szBuffer, "%d", wins);
			WritePrivateProfileString("Season", "Wins", szBuffer, szINI);
			sprintf(szBuffer, "%s (W %d - %d)", Team2->Name, score1, score2);
		}

		WritePrivateProfileString("Season", szTemp, szBuffer, szINI);

		// write GameStats to the ini for team 1
		WriteGameStats(szINI, GameStats1);

		// get team 2 game num
		sprintf(szINI, "%s\\Season.ini", szMainDir);
		*szBuffer=0;
		for (int i=1; i<=iTeamCount; i++) {
			sprintf(szTeam, "Team%d", i);
			GetPrivateProfileString("Season", szTeam, "", szBuffer, BUFFER_SIZE, szINI);
			if (!strcmp(szBuffer, Team2->Name)) 
				break;
			*szBuffer=0;
		}

		if (!*szBuffer) {
			sprintf(szTeam, "Team%d", ++iTeamCount);
			sprintf(szINI, "%s\\Season.ini", szMainDir);
			WritePrivateProfileString("Season", szTeam, Team2->Name, szINI);

			// create the directory
			sprintf(szBuffer, "%s\\Season\\%s", szMainDir, Team2->Name);
			CreateDirectory(szBuffer, NULL);

			sprintf(szBuffer, "%s\\Season\\%s\\Season.ini", szMainDir, Team2->Name);
			FILE *fptr = fopen(szBuffer, "w");
			if (fptr) {
				fprintf(fptr, "[Season]\n");
				fprintf(fptr, "GameCount=0\n");
				fprintf(fptr, "PlayerCount=0\n");
				fprintf(fptr, "PitcherCount=0\n");
				fprintf(fptr, "Wins=0\n");
				fprintf(fptr, "Losses=0\n");
				fclose(fptr);
			}
		}
		sprintf(szINI, "%s\\Season\\%s\\Season.ini", szMainDir, Team2->Name);

		iTeamGameNum = GetPrivateProfileInt("Season", "GameCount", 0, szINI);
		iTeamGameNum++;
		WritePrivateProfileString("Season", "GameCount", itoa(iTeamGameNum, szTemp, 10), szINI);

		// write game # to team2 dir Season.ini
		sprintf(szTemp, "Game%d", iTeamGameNum); 
		WritePrivateProfileString("Season", szTemp, itoa(iGameNum, szTemp2, 10), szINI);
		sprintf(szTemp, "Opponent%d", iTeamGameNum); 
		wins = GetPrivateProfileInt("Season", "Wins", 0, szINI);
		losses = GetPrivateProfileInt("Season", "Losses", 0, szINI);
		if (score2 > score1) {
			wins++;
			sprintf(szBuffer, "%d", wins);
			WritePrivateProfileString("Season", "Wins", szBuffer, szINI);
			sprintf(szBuffer, "%s (W %d - %d)", Team1->Name, score2, score1);
		} else {
			losses++;
			sprintf(szBuffer, "%d", losses);
			WritePrivateProfileString("Season", "Losses", szBuffer, szINI);
			sprintf(szBuffer, "%s (L %d - %d)", Team1->Name, score2, score1);
		}

		WritePrivateProfileString("Season", szTemp, szBuffer, szINI);

		// write GameStats to the ini for team 2
		WriteGameStats(szINI, GameStats2);

		sprintf(szINI, "%s\\Season.ini", szMainDir);
		WritePrivateProfileString("Season", "TeamCount", itoa(iTeamCount, szTemp, 10), szINI);
	}
	BuildGameLog();
}

void Game::WriteGameStats(char *szINI, PLAYER *gstats[])
{
	char szBuffer[256];
	char szTemp[256];
	SEASON_PLAYER player;
	PLAYER *tmpPlayer;
	int iPlayerCount, iPitcherCount;

	for (int i=0;i<9;i++) {
		tmpPlayer = gstats[i];
		while (tmpPlayer) {
			// get previous stats for this player
			*szBuffer = 0;
			iPlayerCount = GetPrivateProfileInt("Season", "PlayerCount", 0, szINI);

			for (int j=1;j<=iPlayerCount;j++) { 
				sprintf(szTemp, "Player%d", j);
				*szBuffer=0;
				GetPrivateProfileString(szTemp, "Name", "", szBuffer, 256, szINI);
				if (!strcmp(szBuffer, tmpPlayer->Name)) 
					break;

				*szBuffer = 0;
			}	

			if (!strcmp(szBuffer, "")) { // player was not found
				// [Player1] Stats=
				// Write [Player1]
				iPlayerCount++;
				sprintf(szTemp, "Player%d", iPlayerCount);
				WritePrivateProfileString(szTemp, NULL, NULL, szINI); // write [Player1]
				WritePrivateProfileString(szTemp, "Name", tmpPlayer->Name, szINI);
			}
				

			GetPrivateProfileString(szTemp, "Stats", "", szBuffer, 255, szINI);

			// parse out and add new game stats for this player if stats exist
			if (!strcmp(szBuffer, "")) {
				player.AB = player.R = player.H = player.RBI = player.BB = player.K = 0;
				player.doubles = player.triples = player.HR = player.SB = player.CS = 0;
				player.G = player.IP = player.ER = player.PH = player.PK = player.W = player.L = player.S = 0;
			} else {
				sscanf(szBuffer, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d", 
					&player.G, &player.AB, &player.R, &player.H, &player.RBI, &player.BB, &player.K,
					&player.doubles, &player.triples, &player.HR, &player.SB, &player.CS,
					&player.G, &player.W, &player.L, &player.S, &player.IP, &player.ER, &player.PH,
					&player.K, &player.PBB);
			}

			player.AB += tmpPlayer->AB;
			player.R += tmpPlayer->R;
			player.H += tmpPlayer->H;
			player.RBI += tmpPlayer->RBI;
			player.BB += tmpPlayer->BB;
			player.K += tmpPlayer->K;
			player.doubles += tmpPlayer->doubles;
			player.triples += tmpPlayer->triples;
			player.HR += tmpPlayer->HR;
			player.SB += tmpPlayer->SB;
			player.CS += tmpPlayer->CS;
			player.G++;

			// write out the new game stats
			sprintf(szBuffer, "%d %d %d %d %d %d %d %d %d %d %d %d", 
					player.G, player.AB, player.R, player.H, player.RBI, player.BB,
					player.K, player.doubles, player.triples, player.HR, player.SB,
					player.CS);
			WritePrivateProfileString(szTemp, "Stats", szBuffer, szINI);
			sprintf(szBuffer, "%d", iPlayerCount);
			WritePrivateProfileString("Season", "PlayerCount", szBuffer, szINI);
			tmpPlayer = tmpPlayer->nxtPlayer;
		}
	}

	// now do the pitcher
	int outs = 0;
	tmpPlayer = gstats[9];
	while (tmpPlayer) {
		outs += tmpPlayer->ptrPitching->IP;

		// get previous stats for this player
		*szBuffer = 0;
		iPitcherCount = GetPrivateProfileInt("Season", "PitcherCount", 0, szINI);

		for (int j=1;j<=iPitcherCount;j++) { 
			sprintf(szTemp, "Pitcher%d", j);
			*szBuffer=0;
			GetPrivateProfileString(szTemp, "Name", "", szBuffer, 256, szINI);
			if (!strcmp(szBuffer, tmpPlayer->Name)) 
				break;

			*szBuffer = 0;
		}	

		if (!strcmp(szBuffer, "")) { // player was not found
			// [Player1] Stats=
			// Write [Player1]
			iPitcherCount++;
			sprintf(szTemp, "Pitcher%d", iPitcherCount);
			WritePrivateProfileString(szTemp, NULL, NULL, szINI); // write [Player1]
			WritePrivateProfileString(szTemp, "Name", tmpPlayer->Name, szINI);
		}
			
		GetPrivateProfileString(szTemp, "Stats", "", szBuffer, 255, szINI);

		// parse out and add new game stats for this player if stats exist
		if (!strcmp(szBuffer, "")) {
			player.G = player.W = player.L = player.S = player.IP = player.ER = player.PH = player.PK = player.PBB = 0;
		} else {
			sscanf(szBuffer, "%hd %hd %hd %hd %hd %hd %hd %hd %hd", 
				&player.G, &player.W, &player.L, &player.S, &player.IP, &player.ER,
				&player.PH, &player.PK, &player.PBB);
		}

		if ((score1 > score2 && tmpPlayer == PitcherOfRecord1) ||
			(score2 > score1 && tmpPlayer == PitcherOfRecord2)) {
			// verify that was in game after the 5th inning
			if (outs >= 15)
				player.W++;
			else {
				if (score1 > score2)
					PitcherOfRecord1 = tmpPlayer->nxtPlayer;
				else
					PitcherOfRecord2 = tmpPlayer->nxtPlayer;
			}
		} else if ((score2 > score1 && tmpPlayer == PitcherOfRecord1) ||
				   (score1 > score2 && tmpPlayer == PitcherOfRecord2)) {
			player.L++;
		}

		if (tmpPlayer->ptrPitching != NULL) {
			player.G ++;
			player.W += tmpPlayer->ptrPitching->W;
			player.L += tmpPlayer->ptrPitching->L;
			player.S = 0;
			player.IP += tmpPlayer->ptrPitching->IP;
			player.ER += tmpPlayer->ptrPitching->ER;
			player.PH += tmpPlayer->ptrPitching->S;
			player.K += tmpPlayer->ptrPitching->K;
			player.PBB += tmpPlayer->ptrPitching->BB;
		} 

		// write out the new game stats
		sprintf(szBuffer, "%d %d %d %d %d %d %d %d %d", 
			player.G, player.W, player.L, 0, player.IP, player.ER, 
				player.PH, player.K, player.PBB);

		WritePrivateProfileString(szTemp, "Stats", szBuffer, szINI);
		sprintf(szBuffer, "%d", iPitcherCount);
		WritePrivateProfileString("Season", "PitcherCount", szBuffer, szINI);
		tmpPlayer = tmpPlayer->nxtPlayer;
	}
}

void Game::SetPitcherStats(PLAYER *pitcher)
{
	char szTemp[20];
	SetWindowText(GetDlgItem(hwnd, IDC_PITCHER), pitcher->Name);
	sprintf(szTemp, "%d", pitcher->ptrPitching->W);
	SetWindowText(GetDlgItem(hwnd, IDC_WINS), szTemp);
	sprintf(szTemp, "%d", pitcher->ptrPitching->L);
	SetWindowText(GetDlgItem(hwnd, IDC_LOSSES), szTemp);
	sprintf(szTemp, "%d", pitcher->ptrPitching->K);
	SetWindowText(GetDlgItem(hwnd, IDC_K), szTemp);
	sprintf(szTemp, ".%03d", pitcher->ptrPitching->BAVG);
	SetWindowText(GetDlgItem(hwnd, IDC_BAVG), szTemp);
	sprintf(szTemp, "%1.2f", pitcher->ptrPitching->ERA/100.0);
	SetWindowText(GetDlgItem(hwnd, IDC_ERA), szTemp);
}

void Game::SetHitterStats(PLAYER *hitter)
{
	char szTemp[20];
	SetWindowText(GetDlgItem(hwnd, IDC_HITTER), hitter->Name);
	sprintf(szTemp, "%3d", hitter->AB);
	SetWindowText(GetDlgItem(hwnd, IDC_AB), szTemp);
	sprintf(szTemp, "%3d", hitter->R);
	SetWindowText(GetDlgItem(hwnd, IDC_RUNS), szTemp);
	sprintf(szTemp, "%2d", hitter->HR);
	SetWindowText(GetDlgItem(hwnd, IDC_HR), szTemp);
	sprintf(szTemp, "%3d", hitter->RBI);
	SetWindowText(GetDlgItem(hwnd, IDC_RBI), szTemp);
	sprintf(szTemp, ".%03d", hitter->AVG);
	SetWindowText(GetDlgItem(hwnd, IDC_AVG), szTemp);
}

void Game::ResetPositions ()
{
	// may need to do this from the Game Stats page
	int i=0;
	Lineup = Lineup1;
	PctLineup = PctLineup1;
	Pos = &Pos1;
	GameStats = GameStats1;
	TEAM *Team = Team1;

	while (i<10) {
		switch (GameStats[i]->Pos) {
		case 1:
			Pos->Pitcher = FindPlayer(Team, GameStats[i]->Name);
			break;
		case 2:
			Pos->Catcher = FindPlayer(Team, GameStats[i]->Name);
			break;
		case 3:
			Pos->First = FindPlayer(Team, GameStats[i]->Name);
			break;
		case 4:
			Pos->Second = FindPlayer(Team, GameStats[i]->Name);
			break;
		case 5:
			Pos->Third = FindPlayer(Team, GameStats[i]->Name);
			break;
		case 6:
			Pos->Short = FindPlayer(Team, GameStats[i]->Name);
			break;
		case 7:
			Pos->Outfield1 = FindPlayer(Team, GameStats[i]->Name);
			break;
		case 8:
			Pos->Outfield2 = FindPlayer(Team, GameStats[i]->Name);
			break;
		case 9:
			Pos->Outfield3 = FindPlayer(Team, GameStats[i]->Name);
			break;
		case 10:
			Pos->DHitter = FindPlayer(Team, GameStats[i]->Name);
			break;
		}

		if (i == 9 && Lineup == Lineup1) {
			Team = Team2;
			GameStats = GameStats2;
			Lineup = Lineup2;
			PctLineup = PctLineup2;
			Pos = &Pos2;
			i = 0;
		} else {
			i++;
		}
	}
}

// 
// InitGameStats takes a BOOL parameter which if set names are stored and 
// position is set
//
void Game::InitGameStats(BOOL bName=FALSE)
{
	// init GameStats1 and GameStats2
	int index;

	for (int i=0;i<10;i++) {
		GameStats1[i] = (PLAYER *) calloc(1,sizeof(PLAYER));
		GameStats2[i] = (PLAYER *) calloc(1,sizeof(PLAYER));
		if (bName) {
			GameStats1[i]->Name = Lineup1[i]->Name;
			GameStats2[i]->Name = Lineup2[i]->Name;
		}
		if (i == 9) {
			GameStats1[i]->ptrPitching = (PITCHING *) calloc(1, sizeof(PITCHING));
			GameStats2[i]->ptrPitching = (PITCHING *) calloc(1, sizeof(PITCHING));
			PitcherOfRecord1 = GameStats1[9];
			PitcherOfRecord2 = GameStats2[9];
		}
	}
	if (bName) {
		for (int position=1;position<11;position++) {
			Pos = &Pos1;
			if ((index = GetLineupIndex(position, Lineup1)) !=10) 
				GameStats1[index]->Pos=  position;

			Pos = &Pos2;
			if ((index = GetLineupIndex(position, Lineup2)) != 10) {
				GameStats2[index]->Pos = position;
			}
		}
	}
	Pos = &Pos1;
	Lineup = Lineup1;
	GameStats = GameStats1;
}

void Game::FreeGameStats(void)
{
	PLAYER *tmpPlayer;

	// free GameStats1 and GameStats2
	for (int i=0;i<9;i++) {
		// free GameStats1
		while(GameStats1[i]) {
			tmpPlayer = GameStats1[i];
			GameStats1[i] = GameStats1[i]->nxtPlayer;
			if (tmpPlayer->ptrPitching)
				free(tmpPlayer->ptrPitching);

			free(tmpPlayer);
		}
		while(GameStats2[i]) {
			tmpPlayer = GameStats2[i];
			GameStats2[i] = GameStats2[i]->nxtPlayer;
			if (tmpPlayer->ptrPitching)
				free(tmpPlayer->ptrPitching);

			free(tmpPlayer);
		}
	}
}

void Game::HighlightTeam()
{
	// code to highlight current hitting team
	SetWindowText(GetDlgItem(hwnd,IDC_TEAM1_NAME), Team1->Name);
	SetWindowText(GetDlgItem(hwnd,IDC_TEAM2_NAME), Team2->Name);
}

void Game::HighlightBatter(int hitter)
{
	// code to highlight current hitter done in gameinit CTLCOLORSTATIC message
	char szBuffer[50];
	GetWindowText(GetDlgItem(hwnd,IDC_HITTER1 + hitter), szBuffer, 50);
	SetWindowText(GetDlgItem(hwnd,IDC_HITTER1 + hitter), szBuffer);
}

void Game::UnHighlightBatter(int hitter)
{
	// code to unhighlight previous batter and update stats
	char szBuffer[50];

	GetWindowText(GetDlgItem(hwnd,IDC_HITTER1 + hitter), szBuffer, 50);
	SetWindowText(GetDlgItem(hwnd,IDC_HITTER1 + hitter), szBuffer);
}

void Game::SetLineup(PLAYER *GameStats[])
{
	char szTemp[20];
	PLAYER *tmpGStats;

	for (int i=0;i<9;i++) {
		tmpGStats = GameStats[i];
		while(tmpGStats->nxtPlayer) {
			tmpGStats = tmpGStats->nxtPlayer;
		}
		SetWindowText(GetDlgItem(hwnd, IDC_HITTER1 + i), tmpGStats->Name);
		SetWindowText(GetDlgItem(hwnd, IDC_HITTER1 + i), tmpGStats->Name); // do twice to make right color
		sprintf(szTemp, "%d", tmpGStats->AB);
		SetWindowText(GetDlgItem(hwnd, IDC_HITTER1_AB + i), szTemp);
		sprintf(szTemp, "%d", tmpGStats->R);
		SetWindowText(GetDlgItem(hwnd, IDC_HITTER1_R + i), szTemp);
		sprintf(szTemp, "%d", tmpGStats->H);
		SetWindowText(GetDlgItem(hwnd, IDC_HITTER1_H + i), szTemp);
		sprintf(szTemp, "%d", tmpGStats->RBI);
		SetWindowText(GetDlgItem(hwnd, IDC_HITTER1_RBI + i), szTemp);
	}
}

void Game::InitGame(HWND dlgHwnd)
{
	char szBuffer[256];

	bGameRecorded = FALSE;

	if (hwndScoreboard == NULL) {
		hwndScoreboard = GetDlgItem(dlgHwnd, IDC_MSG_BOARD);
		hwndGraphic = GetDlgItem(dlgHwnd, IDC_PICTURE);
		hwndOuts = GetDlgItem(dlgHwnd, IDC_OUTS);
		hwndInning = GetDlgItem(dlgHwnd, IDC_INNING);
		hwndRuns = GetDlgItem(dlgHwnd, IDC_RUNS1);
		hwndHits = GetDlgItem(dlgHwnd, IDC_HITS1);
		hwndErrs = GetDlgItem(dlgHwnd, IDC_ERRS2);
	}

	// if loaded game
	if (inning > 9) {
		hwndFrame = GetDlgItem(dlgHwnd, IDC_INNB10);
	} else {
		if (Lineup == Lineup1) {
			hwndFrame = GetDlgItem(dlgHwnd, IDC_INNT1 + inning-1);
		} else {
			hwndFrame = GetDlgItem(dlgHwnd, IDC_INNB1 + inning-1);
		}
	}

	if (!PctLineup) {
		Lineup = Lineup1;
		PctLineup = PctLineup1;

		// CalculatePct will preserve Lineup and PctLineup
		CalculatePct(1, Lineup2[9]);
		CalculatePct(2, Lineup1[9]);

		// play at least 9 innings until we have a winner
		sprintf(szBuffer, "Pitcher for the %s is %s", 
			Team1->Name, Lineup1[9]->Name);
		//LogInfo(szBuffer);
		sprintf(szBuffer, "Pitcher for the %s is %s\n", 
			Team2->Name, Lineup2[9]->Name);
		//LogInfo(szBuffer);
		LogAtBat("\nTop of inning", "", inning-1, "");
	}
}

void Game::PlayBall(HWND dlgHwnd)
{
	char szBuffer[256];
	RHE rhe;

	if (GameOver(TRUE))
		return;

	hwnd = dlgHwnd;
	// only need to do this at beginning of game 
	// pitching change will recalculate Pct but not reset inning, out, hitter
	//InitGame(hwnd);
	
	do {
		// check if combo box selection is made
		int special_plays = 1;
		int index = SendDlgItemMessage(hwnd, IDC_PITCH_CHOICES, CB_GETCURSEL, 0, 0);
		switch(index) {
		case INTENTIONAL_WALK:
			if (Intentional_BB())
				break;
			else
				return; // don't want to advance to next batter if failed intentional walk
		case INFIELD_IN:
			Infield_In();
			break;
		}

		rhe.runs = 0;
		rhe.hits = 0;
		rhe.errs = 0;

		if (index != INTENTIONAL_WALK) {
			int val;
			index = SendDlgItemMessage(hwnd, IDC_HIT_CHOICES, CB_GETCURSEL, 0, 0);

			switch(index) {
			case BUNT:
				val = Sacrifice();
				if (val == 7) {
					rhe.hits++;
				}
				if (val > 0)
					break;
				else
					continue;
			case STEAL:
				Steal();
				SendDlgItemMessage(hwnd, IDC_HIT_CHOICES, CB_SETCURSEL, 0, 0);
				EndInningSwitch();  // check for 3rd out
				return;
			case SQUEEZE:
				val = Squeeze();
				if (val == 1)
					rhe.runs++;
				else if (val == 2)
					continue;
				else if (val == 3)
					return; // no atbat for this case

				break;
			default:
				special_plays = 0;
			}
		}

		if (!special_plays) {
			rhe = AtBat(Lineup[hitter], &PctLineup[hitter]);
		}
	    *score += rhe.runs;
		inning_runs += rhe.runs;
		if (Lineup == Lineup1 && inning < 10)
			score_inn1[inning-1]=inning_runs;
		else if (inning < 10) 
			score_inn2[inning-1]=inning_runs;

		if (rhe.runs > 0) {
			sprintf(szBuffer, "%d", inning_runs);
			SetWindowText(hwndFrame, szBuffer);

			sprintf(szBuffer, "%d", *score);
			SetWindowText(hwndRuns, szBuffer);
		}
		if (rhe.hits > 0) {
			*hits += rhe.hits;
			sprintf(szBuffer, "%d", *hits);
			SetWindowText(hwndHits, szBuffer);
		}
		if (rhe.errs > 0) {
			*errs += rhe.errs;
			sprintf(szBuffer, "%d", *errs);
			SetWindowText(hwndErrs, szBuffer);
		}
		
		if (pinch_hitter) {
			UnHighlightBatter(hitter);
			HighlightBatter(hitter);
			MessageBox(hwnd, "Pinch Hitter must be replaced by position player when returning to the field.", "All-Time Baseball", MB_OK);
			SendMessage(hwnd, WM_COMMAND, IDC_MANAGE_OFF, 0);
			pinch_hitter = 0;
		}
		InningCheck();
		SendDlgItemMessage(hwnd, IDC_HIT_CHOICES, CB_SETCURSEL, 0, 0);
		SendDlgItemMessage(hwnd, IDC_PITCH_CHOICES, CB_SETCURSEL, 0, 0);
	} while (bAutoMode && !GameOver(TRUE));

}

int DecStats (int original, int decrement) 
{
	if (original - (decrement * 2)< 0)
		return 0;
	else 
		return (original - decrement);
}

void Game::AdjustPct(PCT *pctPlayer, int action) {
	// decrease action passed in by 10 % and increase other fields by 1 to 2 percent
	// exact calculation would be different
	// For example HR-50, 3b-25(75), 2B-60(135), 1B-165(300), BB-100(400), K-200(600), Flyout-200(800), Groundout-200(1000)
	// for HR in 1st atbat, HR-43, 3B-26(69), 2B-61(130), 1B-166(296), BB-101(397), K-201(598), Flyout-201(799), Groundout-201(1000)
	switch (action) {
	case HOMERUN:
		// get
		pctPlayer->HR = DecStats(pctPlayer->HR, 7);
		pctPlayer->Triple = DecStats(pctPlayer->Triple, 6);
		pctPlayer->Double = DecStats(pctPlayer->Double, 5);
		pctPlayer->Single = DecStats(pctPlayer->Single, 4);
		pctPlayer->BB = DecStats(pctPlayer->BB, 3);
		pctPlayer->K = DecStats(pctPlayer->K, 2);
		pctPlayer->Flyout = DecStats(pctPlayer->Flyout, 1);
		break;
	case TRIPLE:
		//pctPlayer->HR++;
		pctPlayer->HR += 2;
		pctPlayer->Triple = DecStats(pctPlayer->Triple, 6);
		pctPlayer->Double = DecStats(pctPlayer->Double, 5);
		pctPlayer->Single = DecStats(pctPlayer->Single, 4);
		pctPlayer->BB = DecStats(pctPlayer->BB, 3);
		pctPlayer->K = DecStats(pctPlayer->K, 2);
		pctPlayer->Flyout = DecStats(pctPlayer->Flyout, 1);
		break;
	case DOUBLE:
		pctPlayer->HR += 2;
		pctPlayer->Triple += 4;
		pctPlayer->Double = DecStats(pctPlayer->Double, 5);
		pctPlayer->Single = DecStats(pctPlayer->Single, 4);
		pctPlayer->BB = DecStats(pctPlayer->BB, 3);
		pctPlayer->K = DecStats(pctPlayer->K, 2);
		pctPlayer->Flyout = DecStats(pctPlayer->Flyout, 1);
		break;
	case SINGLE:
		pctPlayer->HR += 2;
		pctPlayer->Triple += 4;
		pctPlayer->Double += 6;
		pctPlayer->Single = DecStats(pctPlayer->Single, 4);
		pctPlayer->BB = DecStats(pctPlayer->BB, 3);
		pctPlayer->K = DecStats(pctPlayer->K, 2);
		pctPlayer->Flyout = DecStats(pctPlayer->Flyout, 1);
		break;
	case WALK:
		pctPlayer->HR += 2;
		pctPlayer->Triple += 4;
		pctPlayer->Double += 6;
		pctPlayer->Single += 8;
		pctPlayer->BB = DecStats(pctPlayer->BB, 3);
		pctPlayer->K = DecStats(pctPlayer->K, 2);
		pctPlayer->Flyout = DecStats(pctPlayer->Flyout, 1);
		break;
	case STRIKEOUT:
		pctPlayer->HR++;
		pctPlayer->Triple += 2;
		pctPlayer->Double += 3;
		pctPlayer->Single += 4;
		pctPlayer->BB += 5;
		pctPlayer->K = DecStats(pctPlayer->K, 2);
		pctPlayer->Flyout = DecStats(pctPlayer->Flyout, 1);
		break;
	case FLYOUT:
		pctPlayer->HR += 2;
		pctPlayer->Triple += 4;
		pctPlayer->Double += 6;
		pctPlayer->Single += 8;
		pctPlayer->BB += 10;
		pctPlayer->K += 12;
		pctPlayer->Flyout = DecStats(pctPlayer->Flyout, 1);
		break;
	case GROUNDOUT:
		pctPlayer->HR += 2;
		pctPlayer->Triple += 4;
		pctPlayer->Double += 6;
		pctPlayer->Single += 8;
		pctPlayer->BB += 10;
		pctPlayer->K += 12;
		pctPlayer->Flyout += 14;
		break;
	}
}

void Game::CalculatePct(int iTeamNum, PLAYER *pitcher)
{
	// calculate percentage to get a hit, 2B etc.
	// take total atbats + BB and divide by BB, 1B, 2B, 3B, HR
	// 0<HR, HR-3B, 3B-2B, 2B-1B, 1B-BB, BB-OUT
	// take opposing pitcher into account ERA or BAVG. If BAVG
	// Batting AVG of .260.  Do +/- for the pitcher add to BAVG
	// take percentage of actual BAVG and apply each category percentage
	int    pitcherOffset;
	float  offsetPCT;
	int    atbats;
	int    numberPCT;
	PCT    *pctPlayer;
	PLAYER *player;
	PLAYER **tmpLineup; // to save current state and restore when done
	PCT    *tmpPct;
	int		pitcherPCT = pitcher->ptrPitching->ERA;

	// save initial Lineup and PctLineup
	tmpLineup = Lineup;
	tmpPct = PctLineup;

	// calculate K average of .5 per inning or 3 outs
	// IP lists number of outs pitcher->ps not innings pitched.
	float   offsetK = ((float)pitcher->ptrPitching->K / pitcher->ptrPitching->IP) * (float) 1.1;
	//float   offsetK = ((float)pitcher->ptrPitching->K / pitcher->ptrPitching->IP) * (float)2.0;

	if (iTeamNum == 1) {
		PctLineup = PctLineup1;
		Lineup = Lineup1;
	} else {
		PctLineup = PctLineup2;
		Lineup = Lineup2;
	}

	//player = teamptr->Player;
	for (int i=0;i<9;i++) {
		// calculate player pct.
		player = Lineup[i];
		pctPlayer = &PctLineup[i];
		if (pitcherPCT == 0)
			pitcherPCT = 260;

		// change from ERA to BAVG
		//1.12 to 6.00  make average 4.00
		// case studies pitcherPCT = 4.00, ERA_AVG=4.00
		//pitcherOffset = (int)(pitcherPCT - BASE_ERA)/2; // pts +/- BASE_AVG

		pitcherOffset = (int)(pitcherPCT - BASE_ERA)/4; // pts +/- BASE_AVG

		offsetPCT = ((float)player->AVG/(player->AVG - pitcherOffset)) - 1; // % above BASE_AVG
		if (offsetPCT > 1.0)
			offsetPCT = 1.0;
		
		//pitcherOffset = pitcherPCT - BASE_AVG; // pts +/- BASE_AVG
		//offsetPCT = ((float)player->AVG/(player->AVG - pitcherOffset)) - 1; // % above BASE_AVG
		atbats = player->AB + player->BB;
		// temporary for AL pitchers with no atbats
		if (atbats == 0) {
			// create default settings 50
		    atbats = 1;
		}

		numberPCT = player->HR*1000/atbats;
		pctPlayer->HR = (int) (numberPCT + numberPCT * offsetPCT);
		numberPCT = player->triples*1000/atbats;
		pctPlayer->Triple = (int)((numberPCT + numberPCT * offsetPCT) + pctPlayer->HR);
		numberPCT = player->doubles*1000/atbats;
		pctPlayer->Double = (int)((numberPCT + numberPCT * offsetPCT) + pctPlayer->Triple);
		numberPCT = (HIT_TWEEK(player->AB,player->H) - player->doubles - player->triples - player->HR)*1000/atbats;
		pctPlayer->Single = (int)((numberPCT + numberPCT * offsetPCT) + pctPlayer->Double);
		if (pctPlayer->Single <= 0) {
			pctPlayer->Single = 50;  // need minimum chance of hit
		}
		numberPCT = player->BB*1000/atbats;
		pctPlayer->BB = (int)((numberPCT + numberPCT * offsetPCT) + pctPlayer->Single);
		numberPCT = player->K*1000/atbats;
		pctPlayer->K = (int)((numberPCT * offsetK) + pctPlayer->BB);
		if (pctPlayer->K > 1000)
			pctPlayer->K = 1000;
		pctPlayer->Flyout = (1000 - pctPlayer->K)/2 + pctPlayer->K;
		if (pctPlayer->Flyout > 1000)
			pctPlayer->Flyout = 1000;

		if (atbats <= 1) {
			// set minimums
			pctPlayer->Single = 75;
			pctPlayer->BB = 100;
			pctPlayer->K = 500;
			pctPlayer->Flyout = 750;
		}

		char szTemp[256];
		sprintf(szTemp, "%s: HR=%d, 3B=%d, 2B=%d, 1B=%d, BB=%d, K=%d, FO=%d", player->Name,
			pctPlayer->HR, pctPlayer->Triple, pctPlayer->Double, pctPlayer->Single, pctPlayer->BB, pctPlayer->K, pctPlayer->Flyout);
		//MessageBox(NULL, szTemp, "DEBUG", MB_OK);
		// the other half will be ground outs

	}
	Lineup = tmpLineup;

	if (tmpPct == PctLineup1 || tmpPct == PctLineup2) { // only restore if was valid
		PctLineup = tmpPct;
	}
}
 
void Game::UpdatePitcherStats (int fields, PLAYER *pitcher=NULL)
{
	if (pitcher == NULL)
		pitcher = PitcherStats;

	if (fields & IP_BIT)
		PitcherStats->ptrPitching->IP++;

	if (fields & K_BIT)
		PitcherStats->ptrPitching->K++;

	if (fields & BB_BIT)
		PitcherStats->ptrPitching->BB++;

	if (fields & ER_BIT)
		pitcher->ptrPitching->ER++;

	if (fields & H_BIT)
		PitcherStats->ptrPitching->S++;  // normally Saves but using for hits
}

RHE Game::AtBat(PLAYER *player, PCT *pctPlayer)
{
	// get random number
	static unsigned randNumber;
	PLAYER *tmpGStats;

	tmpGStats = GameStats[hitter];
	while(tmpGStats->nxtPlayer) {
		tmpGStats = tmpGStats->nxtPlayer;
	}

	if (randNumber == 0) {
		randNumber = time(NULL);
	    srand(randNumber);
	}

	unsigned randNum = rand();
	unsigned number = (randNum % 1000);
	int debug=0;
	if (debug) {
		FILE *fptr = fopen("debug.log", "a");
		if (fptr) {
		    // player name, random number, random mod number
			fprintf(fptr, "%s, randNum=%d, number=%d\n", tmpGStats->Name, randNum, number);
			// player percentage
			fprintf(fptr, "HR=%d, 3B=%d, 2B=%d, 1B=%d, BB=%d, K=%d, FO=%d, GO=%d\n",
			  pctPlayer->HR, pctPlayer->Triple, pctPlayer->Double, pctPlayer->Single,
			  pctPlayer->BB, pctPlayer->K, pctPlayer->Flyout, pctPlayer->Groundout);
			fclose(fptr);
		}
	}

	RHE rhe = {0, 0, 0};

	if (number < pctPlayer->HR) {
		// Home Run, batter and all runners score
		rhe.runs = 1 + (onBase & ON_FIRST ? 1:0) + (onBase & ON_SECOND ? 1:0) + 
			(onBase & ON_THIRD ? 1:0);
		rhe.hits = 1;
		onBase = 0;
		//teamStats.runs += runs;	pctPlayer->HR	7

		tmpGStats->AB++;
		tmpGStats->H++;
		tmpGStats->HR++;
		tmpGStats->R++;
		tmpGStats->RBI += rhe.runs;
		UpdatePitcherStats(H_BIT | ER_BIT);
		UpdateRunnerRuns(rhe.runs - 1);
		LogAtBat(player->Name, " hit a Home Run.", rhe.runs, "runs scored");
		//AdjustPct(pctPlayer, HOMERUN);
		// also record player stats and log
	} else if (number < pctPlayer->Triple) {
		// Triple, all runners score batter is on third
		rhe.runs = (onBase & ON_FIRST ? 1:0) + (onBase & ON_SECOND ? 1:0) + 
			(onBase & ON_THIRD ? 1:0);
		//teamStats.runs += runs;
		rhe.hits = 1;
		onBase = ON_THIRD;
		tmpGStats->AB++;
		tmpGStats->H++;
		tmpGStats->triples++;
		tmpGStats->RBI += rhe.runs;
		UpdatePitcherStats(H_BIT);
		UpdateRunnerRuns(rhe.runs);
		PutRunnerInQueue(tmpGStats);
		LogAtBat(player->Name, " hit a Triple.", rhe.runs, "runs scored");
		//AdjustPct(pctPlayer, TRIPLE);
	} else if (number < pctPlayer->Double) {
		// double, all runners advance at least two bases
		rhe.runs = (onBase & ON_SECOND ? 1:0) + (onBase & ON_THIRD ? 1:0);
		if (number % 2 && onBase & ON_FIRST) {
			rhe.runs += 1;
			onBase = ON_SECOND;
		} else if (onBase & ON_FIRST) {
		    onBase = ON_SECOND | ON_THIRD;
		} else {
			onBase = ON_SECOND;
		}
		rhe.hits = 1;
		tmpGStats->AB++;
		tmpGStats->H++;
		tmpGStats->doubles++;
		tmpGStats->RBI += rhe.runs;
		UpdatePitcherStats(H_BIT);
		UpdateRunnerRuns(rhe.runs);
		PutRunnerInQueue(tmpGStats);
		LogAtBat(player->Name, " hit a Double.", rhe.runs, "runs scored");
		//AdjustPct(pctPlayer, DOUBLE);
	} else if (number < pctPlayer->Single) {
		// single, all runners advance one base
		rhe.runs = (onBase & ON_THIRD ? 1:0);
		if (number % 2 && onBase & ON_SECOND) {
			rhe.runs += 1;
			if (number % 4 && onBase & ON_FIRST)
				onBase = ON_FIRST | ON_THIRD;
			else 
				onBase = ON_FIRST | (onBase & ON_FIRST ? ON_SECOND : 0);
		} else {
 		    onBase = ON_FIRST | (onBase & ON_FIRST ? ON_SECOND : 0) | 
				(onBase & ON_SECOND ? ON_THIRD : 0);
		}
		rhe.hits = 1;
		tmpGStats->AB++;
		tmpGStats->H++;
		tmpGStats->RBI += rhe.runs;
		UpdatePitcherStats(H_BIT);
		UpdateRunnerRuns(rhe.runs);
		PutRunnerInQueue(tmpGStats);
		LogAtBat(player->Name, " hit a Single.", rhe.runs, "runs scored");
		//AdjustPct(pctPlayer, SINGLE);
	} else if (number < pctPlayer->BB) {
		// walk, runners are forced if necessary one base
		rhe.runs = (onBase == BASES_LOADED) ? 1 : 0;
		//teamStats.runs += runs;
		onBase = ON_FIRST | (onBase & ON_FIRST || onBase & ON_SECOND ? ON_SECOND : 0) 
			| (onBase & ON_FIRST && onBase & ON_SECOND || onBase & ON_THIRD ? ON_THIRD : 0);
		tmpGStats->BB++;
		tmpGStats->RBI += rhe.runs;
		UpdatePitcherStats(BB_BIT);
		UpdateRunnerRuns(rhe.runs);
		PutRunnerInQueue(tmpGStats);
		//AdjustPct(pctPlayer, WALK);
		LogAtBat(player->Name, " Walked.", rhe.runs, "runs scored");
	} else if (number < pctPlayer->K) {
		// strikeout, no one advances
		outs++;
		tmpGStats->AB++;
		tmpGStats->K++;
		UpdatePitcherStats(K_BIT | IP_BIT);
		LogAtBat(player->Name, " Struckout.", 0, "");
		//AdjustPct(pctPlayer, STRIKEOUT);
	} else if (number < pctPlayer->Flyout) {
		// flyout, runner on third can advance half the time
		if (outs < 2 && number % 2 && onBase & ON_THIRD) {
			//teamStats.runs++;
			rhe.runs = 1;
			onBase &= ~ON_THIRD;
			if (number % 4 && onBase & ON_SECOND) {
				onBase &= ~ON_SECOND;
				onBase |= ON_THIRD;
			}
			UpdateRunnerRuns(rhe.runs);
		}
		outs++;
		UpdatePitcherStats(IP_BIT);
		tmpGStats->AB++;
		tmpGStats->RBI += rhe.runs;
		if (!(number % 2))
			LogAtBat(player->Name, " Popped out.", rhe.runs, "runs scored");
		else
			LogAtBat(player->Name, " Flied out.", rhe.runs, "runs scored");
		//AdjustPct(pctPlayer, FLYOUT);
	} else {
		char szAction[50];

		// ground out, runners can advance half the time
		if (number > 970 && outs == 2) { // there is an error
		  if (number > 994) { // there is an error
			if (number > 997) 
				strcpy(szAction, " Safe at second on infield error. ");
			else
				strcpy(szAction, " Safe at second on outfield error. ");
			
			rhe.runs = (onBase & ON_SECOND ? 1:0) + (onBase & ON_THIRD ? 1:0);
			if (onBase & ON_FIRST) {
				onBase = ON_SECOND | ON_THIRD;
			} else {
				onBase = ON_SECOND;
			}
		  } else if (number > 900 && outs == 2) {
			strcpy(szAction, " Safe at first on infield error. ");
			rhe.runs = onBase & ON_THIRD ? 1:0;
			onBase = ON_FIRST | (onBase & ON_FIRST?ON_SECOND:0) | (onBase & ON_SECOND?ON_THIRD:0);
		  }
		  rhe.errs++;
		  tmpGStats->AB++;
		  UpdateRunnerRuns(rhe.runs, rhe.errs);
		  PutRunnerInQueue(tmpGStats);
		  LogAtBat(player->Name, szAction, rhe.runs, "runs scored");
		  return rhe;
		}

		strcpy(szAction, " Grounded out.");
		if (outs < 2 && onBase & ON_THIRD && number % 2) {
			//teamStats.runs++;
			rhe.runs = 1;
			onBase = (onBase & ON_FIRST ? ON_SECOND : 0) 
			| (onBase & ON_SECOND ? ON_THIRD : 0);
			UpdateRunnerRuns(rhe.runs);
		} else if (outs < 2 && onBase & ON_FIRST && number % 2) { // double play
		//} else if (outs < 2 && onBase & ON_FIRST && onBase & ON_THIRD && !(number % 2)) { // double play, note no rbi here
			// need to allow a runner to score if  0 outs on a double play
			// remove doubled up runner out of the back of the queue
			if (onBaseQueue[2] != 0)
				onBaseQueue[2] = 0;
			else if (onBaseQueue[1] != 0)
				onBaseQueue[1] = 0;
			else
				onBaseQueue[0] = 0;
	
			onBase = (onBase & ON_SECOND ? ON_THIRD : 0); 
			outs++;
			strcpy(szAction, " Grounded into double play. ");
			UpdatePitcherStats(IP_BIT);
		}
		outs++;
		UpdatePitcherStats(IP_BIT);
		tmpGStats->AB++;
		tmpGStats->RBI += rhe.runs;
		LogAtBat(player->Name, szAction, rhe.runs, "runs scored");
		//AdjustPct(pctPlayer, GROUNDOUT);
	}

	// update all lineup stats
	SetLineup(GameStats);
	return rhe;
}

PLAYER *Game::GetRunner(int base)
{
	if (base & ON_THIRD) {
		return onBaseQueue[0];
	} else if (base & ON_SECOND && onBase & ON_THIRD) {
		return onBaseQueue[1];
	} else if (base & ON_SECOND) {
		return onBaseQueue[0];
	} else if (base & ON_FIRST && onBase & ON_THIRD && onBase & ON_SECOND) {
		return onBaseQueue[2];
	} else if (base & ON_FIRST && (onBase & ON_THIRD || onBase & ON_SECOND)) {
		return onBaseQueue[1];
	} else if (base & ON_FIRST) {
		return onBaseQueue[0];
	} else {
		return 0;
	}
}

void Game::UpdateRunnerRuns(int runs, int errors)
{
	char szBuffer[3];
	int i=0;
	PLAYER *pitcher;
	PLAYER *runner;
	int offset=0;
	while (runs-- > 0) {
		runner = PullRunnerFromQueue();
		pitcher = PullPitcherFromQueue();

		// make sure to update Pitcher Stats for the right pitcher responsible for the run
		if (!errors) { 
			UpdatePitcherStats(ER_BIT, pitcher);
		}
		runner->R++;
		SetPitcherOfRecord(pitcher, offset);
		offset++;
	}
}

void Game::SetPitcherOfRecord(PLAYER *pitcher, int offset)
{
	// check the score
	// if score was tied set current Pitchers of Record
	// if team 1 goes on over team 2 set both pitchers of record
	// if team 1 goes 2 or more over team 2 do not change pitcher of record
	// Make sure that winning pitcher of record was in the game after 5 innings
	// if team 2 goes on over team 1 set both pitchers of record
	// if team 2 goes 2 or more over team 1 do not change pitcher of record
	// Remember that only the pitcher of Record for the 
	PLAYER *player;
	int newscore1;
	int newscore2;
	if (GameStats == GameStats1) {
		newscore1 = score1 + offset;
		if (newscore1 <= score2 && (newscore1 + 1) > score2) {
			PitcherOfRecord2 = pitcher; // losing pitcher
			player = GameStats1[9];
			while(player->nxtPlayer)
				player = player->nxtPlayer;
			PitcherOfRecord1 = player;
		}
	} else {
		newscore2 = score2 + offset;
		if (newscore2 <= score1 && (newscore2 + 1) > score1) {
			PitcherOfRecord1 = pitcher;
			// also set new winning pitcher
			player = GameStats2[9];
			while(player->nxtPlayer)
				player = player->nxtPlayer;
			PitcherOfRecord2 = player;
		}
	}
}

void Game::LogAtBat(char *Name, char *Action, int runs, char *LastAction)
{
	//FILE *fptr;
	char szBuffer[256];
	char szTempStr[20];

	//if (fptr = fopen("GameLog", "a")) {
		if (runs) {
			if (strstr(LastAction, "runs") && runs == 1) {
				sprintf(szBuffer, "%s %s %d %s", Name, Action, runs, "run scored");
			} else {
				sprintf(szBuffer, "%s %s %d %s", Name, Action, runs, LastAction);
			}
		} else {
		    sprintf(szBuffer, "%s %s", Name, Action, runs, LastAction);
		}
		if (!strstr(szBuffer, "Top of inning")) {
			sprintf(&szMessageBoard[strlen(szMessageBoard)], "%s\r\n", szBuffer);
		}
		//fprintf(fptr, "%s\n", szBuffer);
		if (outs == 1) {
			SetWindowText(hwndOuts, "Outs: 1");
		} else if (outs == 2) {
			SetWindowText(hwndOuts, "Outs: 2");
		} else {
			
			if (outs == 3) {
				if (Lineup != Lineup1) {
					if (score1 == score2 || inning < 9) {
						sprintf(&szMessageBoard[strlen(szMessageBoard)], "\r\nTop of inning %d.\r\n", 
							inning+1);
						sprintf(szTempStr, "INNING: %d (top)", inning + 1);
						SetWindowText(hwndInning, szTempStr);
					}
				} else {
					if (score2 == score1 || inning < 9 || (score2 < score1 && inning >= 9)) {
					  sprintf(&szMessageBoard[strlen(szMessageBoard)], "\r\nBottom of inning %d.\r\n", inning);
					  sprintf(szTempStr, "INNING: %d (bottom)", inning);
					  SetWindowText(hwndInning, szTempStr);
					}
				}
			} 
			SetWindowText(hwndOuts, "Outs: 0");
		}
		if (hwndScoreboard) {
			if (!SetWindowText(hwndScoreboard, szMessageBoard)) {
				char buf[50];
				sprintf(buf, "Error: %d", GetLastError());
				MessageBox(hwnd, buf, "ERROR", MB_OK);
			}

		  int lines = SendMessage(hwndScoreboard, EM_GETLINECOUNT, 0, 0);
		  SendMessage(hwndScoreboard, EM_LINESCROLL, 0, lines - 6);
		}
        //InvalidateRect(hwndGraphic, NULL, TRUE);
		PostMessage(hwnd, WM_PAINT, 0, 0);
		//fclose(fptr);
	//}
}

void Game::LogInfo(char *szInfo, BOOL bNew)
{
	char szMode[2];

	if (bNew)
		strcpy(szMode, "w");
	else
		strcpy(szMode, "a");

	FILE *fptr;
	if (fptr = fopen("GameLog", szMode)) {
		fprintf(fptr, "%s\r\n", szInfo);
		fclose(fptr);
	}
}

int Game::Sacrifice()
{
	// check if bases are loaded and warn if so
	int ret=0;
	srand(time(NULL));
	unsigned randNumber = rand();
	unsigned modNum = randNumber % 10;
	bool bHit = (modNum == 7);
	bool bError = (modNum == 6);
	bool bFailed = (modNum >= 8);
	bool bSuccess = (modNum < 8);

	PLAYER *tmpGStats = GameStats[hitter];
	while(tmpGStats->nxtPlayer) {
		tmpGStats = tmpGStats->nxtPlayer;
	}

	if (onBase == BASES_LOADED) {
		MessageBox(hwnd, "You can't sacrifice with the bases loaded.", "All-Time Baseball",
			MB_OK);
	} else if (onBase & ON_THIRD) {
		MessageBox(hwnd, "You can't sacrifice with a runner on third.", "All-Time Baseball",
			MB_OK);
	} else if (onBase == 0) {
		MessageBox(hwnd, "You can't sacrifice with no runners on base.", "All-Time Baseball",
			MB_OK);
	} else if (outs == 2) {
		MessageBox(hwnd, "You can't sacrifice with 2 outs.", "All-Time Baseball",
			MB_OK);
	} else if (bSuccess) {
		ret=1;
		if (bHit) {
			if (onBase == ON_FIRST) {
				onBase = ON_FIRST | ON_SECOND;
			} else if (onBase == ON_SECOND) {
				onBase = ON_FIRST | ON_THIRD;
			} else if (onBase == (ON_FIRST | ON_SECOND)) {
				onBase = ON_FIRST | ON_SECOND | ON_THIRD;
			}
			tmpGStats->AB++;
			tmpGStats->H++;
			UpdatePitcherStats(H_BIT);
			PutRunnerInQueue(tmpGStats);
			LogAtBat(Lineup[hitter]->Name, " safe at first on sacrifice bunt.", 0, "runs scored");
			SetLineup(GameStats);
			return 7; // signifies hit make define
		} else {
			// runners on 1st and 2nd will advance batter is out
			outs++;
			if (onBase == ON_FIRST) {
				onBase = ON_SECOND;
			} else if (onBase == ON_SECOND) {
				onBase = ON_THIRD;
			} else if (onBase == (ON_FIRST | ON_SECOND)) {
				onBase = ON_SECOND | ON_THIRD;
			}
			LogAtBat(Lineup[hitter]->Name, " layed down a sacrifice bunt.", 0, "runs scored");
		}
		UpdatePitcherStats(IP_BIT);
	} else {
		ret=1;
		outs++;
		tmpGStats->AB++;
		LogAtBat(Lineup[hitter]->Name, " out failing to sacrifice.", 0, "runs scored");
		UpdatePitcherStats(IP_BIT);
	}
	SetLineup(GameStats);
	return ret;
}

PLAYER *Game::getCurrentRunner(int runner)
{
	PLAYER *tmpStats = GameStats[runner]->nxtPlayer;
	while (tmpStats->nxtPlayer) {
		tmpStats = tmpStats->nxtPlayer;
	}
	return tmpStats;
}

void Game::Steal()
{
	PLAYER *runner;
	PLAYER *tmpGameStats;

	// check if bases are loaded or a man is on third
	if (onBase == BASES_LOADED) {
		MessageBox(hwnd, "You can't steal with the bases loaded.", "All-Time Baseball",
			MB_OK);
	} else if (onBase == ON_THIRD) {
		MessageBox(hwnd, "You can't steal with a runner only on third.", "All-Time Baseball",
			MB_OK);
	} else if (onBase == (ON_THIRD | ON_SECOND)) {
		MessageBox(hwnd, "You can't steal with a runner only on second and third.", "All-Time Baseball",
			MB_OK);
	} else if (onBase == 0) {
		MessageBox(hwnd, "You can't steal with no runners on base.", "All-Time Baseball",
			MB_OK);
	} else {
		// runners on 1st and 2nd will advance batter is out
		unsigned randNum = rand();
		unsigned number = (randNum % 2);
		if (number == 0) {
			outs++;
			UpdatePitcherStats(IP_BIT);
		} 
		if (onBase == ON_FIRST) {
			runner = GetRunner(ON_FIRST);
			if (number == 0) {
				onBase = 0;
				runner->CS++;
				LogAtBat(runner->Name, "was caught stealing second base.", 0, "runs scored");
				PullRunnerFromQueue();
				PullPitcherFromQueue();
			} else {
				onBase = ON_SECOND;
				runner->SB++;
				LogAtBat(runner->Name, "stole second base.", 0, "runs scored");
			}
		} else if (onBase == ON_SECOND) {
			runner = GetRunner(ON_SECOND);
			if (number == 0) {
				onBase = 0;
				runner->CS++;
				LogAtBat(runner->Name, "was caught stealing third base.", 0, "runs scored");
				PullRunnerFromQueue();
				PullPitcherFromQueue();
			} else {
				onBase = ON_THIRD;
				runner->SB++;
				LogAtBat(runner->Name, "stole third base.", 0, "runs scored");
			}
		} else if (onBase == (ON_FIRST | ON_SECOND)) {
			if (number == 0) {
				runner = GetRunner(ON_SECOND);
				runner->CS++;
				LogAtBat(runner->Name, "was caught stealing third base.", 0, "runs scored");
				runner = GetRunner(ON_FIRST);
				runner->SB++;
				LogAtBat(runner->Name, "stole second base.", 0, "runs scored");
				onBase = ON_SECOND;
				PullRunnerFromQueue();
				PullPitcherFromQueue();
			} else {
				runner = GetRunner(ON_SECOND);
				runner->SB++;
				LogAtBat(runner->Name, "stole third base.", 0, "runs scored");
				runner = GetRunner(ON_FIRST);
				runner->SB++;
				LogAtBat(runner->Name, "stole second base.", 0, "runs scored");
				onBase = ON_SECOND | ON_THIRD;
			}
		} else if (onBase == (ON_FIRST | ON_THIRD)) {
			number = (randNum % 6);
			if (number == 1 || number == 3) {
				runner = GetRunner(ON_FIRST);
				runner->SB++;
				LogAtBat(runner->Name, "stole second base.", 0, "runs scored");
				onBase = ON_SECOND | ON_THIRD;
			} else if (number == 2 || number == 4 || number == 0) {
				runner = GetRunner(ON_THIRD);
				runner->CS++;
				LogAtBat(runner->Name, "was caught stealing home.", 0, "runs scored");
				if (outs != 3) {
					runner = GetRunner(ON_FIRST);
					runner->SB++;
					LogAtBat(runner->Name, "stole second base.", 0, "runs scored");
					onBase = ON_SECOND;
				}
				PullRunnerFromQueue();
				PullPitcherFromQueue();
			} else {
				runner = GetRunner(ON_THIRD);
				runner->SB++;
				LogAtBat(runner->Name, "stole home.", 1, "runs scored");
				runner = GetRunner(ON_FIRST);
				runner->SB++;
				LogAtBat(runner->Name, "stole second base.", 0, "runs scored");
				onBase = ON_SECOND;
				UpdateRunnerRuns(1);
			}
		}
	}
}

int Game::Squeeze()
{
	int ret = 2;
	if (onBase == BASES_LOADED) {
		MessageBox(hwnd, "You can't do a squeeze play with the bases loaded.", "All-Time Baseball",
			MB_OK);
	} else if (outs == 2) {
		MessageBox(hwnd, "You can't do a squeeze play with 2 outs.", "All-Time Baseball",
			MB_OK);
	} else if (onBase == 0) {
		MessageBox(hwnd, "You can't do a squeeze play with no runners on base.", "All-Time Baseball",
			MB_OK);
	} else if (!(onBase & ON_THIRD)) {
		MessageBox(hwnd, "You can't do a squeeze play without a runner on third base.", "All-Time Baseball",
			MB_OK);
	} else {
		ret = 0;
		unsigned number = (rand() % 4);
		outs++;
		UpdatePitcherStats(IP_BIT);
		PLAYER *tmpGStats = GameStats[hitter];
		if (number == 0) {
			ret = 3;
			LogAtBat(Lineup[hitter]->Name, "missed ball.  Squeeze play failed. Runner on third out at the plate.", 0, "runs scored");
		} else if (number == 1) {
			LogAtBat(Lineup[hitter]->Name, "put down a squeeze bunt. Runner on third out at the plate.", 0, "runs scored");
			tmpGStats->AB++;
			PutRunnerInQueue(tmpGStats);
		} else {
			tmpGStats->RBI++;
			UpdateRunnerRuns(1);
			ret = 1;
			LogAtBat(Lineup[hitter]->Name, "put down a successful squeeze bunt and is out at first.", 1, "run scored");
		}
		if (onBase == ON_THIRD) {
			if (number == 0 || number == 1)
				onBase = ON_FIRST;
			else
				onBase = 0;
			
		} else if (onBase == (ON_THIRD | ON_SECOND)) {
			if (number == 0 || number == 1)
				onBase = ON_FIRST | ON_THIRD;
			else
				onBase = ON_THIRD;

		} else if (onBase == (ON_THIRD | ON_FIRST)) {
			if (number == 0 || number == 1)
				onBase = ON_FIRST | ON_SECOND;
			else
				onBase = ON_SECOND;

		}
	}
	return ret;
}

int Game::Intentional_BB()
{
	// check if bases are loaded or a man is on third
	PLAYER *tmpGStats = GameStats[hitter];
	while(tmpGStats->nxtPlayer) {
		tmpGStats = tmpGStats->nxtPlayer;
	}

	if (onBase == BASES_LOADED) {
		MessageBox(hwnd, "You can't intentional walk with the bases loaded.", 
			"All-Time Baseball", MB_OK);
		return 0;
	} else {
		tmpGStats->BB++;
		UpdatePitcherStats(BB_BIT);
		switch (onBase) {
		case ON_THIRD:
			onBase = ON_FIRST | ON_THIRD;
			break;
		case ON_SECOND:
		case ON_FIRST:
			onBase = ON_FIRST | ON_SECOND;
			break;
		case ON_SECOND | ON_THIRD:
		case ON_FIRST | ON_THIRD:
		case ON_FIRST | ON_SECOND:
			onBase = BASES_LOADED;
			break;
		default:
			onBase = ON_FIRST;
		}
	}
	
	PutRunnerInQueue(tmpGStats);
		
	LogAtBat(tmpGStats->Name, " was intentionally walked.", 0, "runs scored");

}

void Game::Infield_In()
{
	// Pass on to regular processing, one third of ground ball outs now turn to singles
	// but no one scores on a ground out
	// Process as an AtBat and follow above comment
}

void Game::SetBasesBMP(HDC hdc)
{
	int ID;
	
	switch (onBase) {
	case ON_FIRST:
		ID = IDB_BASES1;
		break;
	case ON_SECOND:
		ID = IDB_BASES2;
		break;
	case ON_THIRD:
		ID = IDB_BASES3;
		break;
	case (ON_FIRST | ON_SECOND):
		ID = IDB_BASES12;
		break;
	case (ON_FIRST | ON_THIRD):
		ID = IDB_BASES13;
		break;
	case (ON_SECOND | ON_THIRD):
		ID = IDB_BASES23;
		break;
	case (ON_FIRST | ON_SECOND | ON_THIRD):
		ID = IDB_BASES123;
		break;
	default:
		ID = IDB_BASES0;
	}
	DrawBitmap(hdc, ID);
}

void Game::DrawBitmap(HDC hdc, int ID)
{
	// Bitmap processing
	HBITMAP hBitmap = LoadBitmap(hInstance, MAKEINTRESOURCE(ID));
	BITMAP bm;
	HDC hMemDC;
	POINT pt;
	RECT rect;

	InvalidateRect(hwndGraphic, NULL, TRUE);
	UpdateWindow(hwndGraphic);
	hdc = GetDC(hwndGraphic);
	hMemDC = CreateCompatibleDC(hdc);
	SelectObject(hMemDC, hBitmap);
	GetObject(hBitmap, sizeof(BITMAP), (PSTR) &bm);
	pt.x = bm.bmWidth;
	pt.y = bm.bmHeight;
	GetClientRect(hwndGraphic, &rect);
	BitBlt(hdc, rect.left, rect.top, pt.x, pt.y, hMemDC, 0, 0, SRCCOPY);
	DeleteDC(hMemDC);
	DeleteObject(hBitmap);
	ReleaseDC(hwndGraphic, hdc);
} 

void Game::Save(char *szFileName)
{
	// Save all member variables
	if (szFileName) {
		FILE *fptr = fopen(szFileName, "w");
		if (fptr) {
			fprintf(fptr, "%s\n", Team1->Name);
			fprintf(fptr, "%s\n", Team2->Name);
			int i=0;
			PLAYER **tmpPlayer = GameStats1;
			PLAYER *player=NULL;
			while (i < 10) {
				if (player == NULL)
					player = tmpPlayer[i];

				if (i < 9) {
					fprintf(fptr, "%s\n%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n", 
						player->Name,
						player->AB,
						player->R,
						player->H,
						player->doubles,
						player->triples,
						player->HR,
						player->RBI,
						player->SB,
						player->CS,
						player->BB,
						player->K,
						player->Pos);

					player = player->nxtPlayer;
					if (player) {
						// substitution has occured
						fprintf(fptr, "%d\n", 1); // substitution or pinch hitter
					} else {
						fprintf(fptr, "%d\n", 0); // no sub
						i++;
						if (i == 9) {
							continue;
						}
					}
				}

				if (i == 9) { // save pitching stats
					PITCHING *tmpPitching = player->ptrPitching;
					fprintf(fptr, "%s\n%d,%d,%d,%d,%d\n", player->Name, tmpPitching->IP, 
						tmpPitching->ER, tmpPitching->S, tmpPitching->K, tmpPitching->BB);

					player = player->nxtPlayer;
					if (player) {
						// substitution has occured
						fprintf(fptr, "%d\n", 1); // substitution or pinch hitter
					} else {
						fprintf(fptr, "%d\n", 0); // no sub
						i++;
					}
				}

				if(tmpPlayer == GameStats1 && i == 10) {
					// now do GameStat2
					tmpPlayer = GameStats2;
					i=0;
				}
			}

			if (Lineup == Lineup1) 
				fprintf(fptr, "%d\n", 0); // visitors up
			else
				fprintf(fptr, "%d\n", 1); // home up

			fprintf(fptr, "%d\n", hitter1); 
			fprintf(fptr, "%d\n", hitter2); 
			fprintf(fptr, "%d\n", score1); 
			fprintf(fptr, "%d\n", score2); 
			fprintf(fptr, "%d\n", hits1); 
			fprintf(fptr, "%d\n", hits2); 
			fprintf(fptr, "%d\n", errs1); 
			fprintf(fptr, "%d\n", errs2); 
			fprintf(fptr, "%d\n", onBase); 
			fprintf(fptr, "%d\n", oldOnBase); 
			fprintf(fptr, "%d,%d,%d\n", onBaseQueue[0], onBaseQueue[1], onBaseQueue[2]);
			fprintf(fptr, "%s\n%s\n%s\n", onBasePitcherQueue[0]?onBasePitcherQueue[0]->Name:"", 
				onBasePitcherQueue[1]?onBasePitcherQueue[1]->Name:"", 
				onBasePitcherQueue[2]?onBasePitcherQueue[2]->Name:"");
			fprintf(fptr, "%s\n", PitcherOfRecord1->Name);
			fprintf(fptr, "%s\n", PitcherOfRecord2->Name);
			fprintf(fptr, "%d\n", inning); 
			fprintf(fptr, "%d\n", outs); 
			fprintf(fptr, "%d\n", inning_runs); 
			for (i=0;i<9;i++) {
				fprintf(fptr, "%d", score_inn1[i]);
				if (i != 8)
					fprintf(fptr, ",");
				else
					fprintf(fptr, "\n");
			}
			for (i=0;i<9;i++) {
				fprintf(fptr, "%d", score_inn2[i]);
				if (i != 8)
					fprintf(fptr, ",");
				else
					fprintf(fptr, "\n");
			}
	
			fprintf(fptr, "%s", szMessageBoard); 

			fclose(fptr);
		}
	}
}


char *Game::NameFile(HWND hwnd, int type, char *szFilename)
{
	//char *szCmdLine=NULL;
	char *szCmdLine="c:\\sakersoft\\Legends Baseball\\all_time\\";
	OPENFILENAME ofn;
	char szPath[MAX_PATH];
	char szFilter[] = "Baseball Game (*.gam)\0*.gam\0" "All Files (*.*)\0*.*\0";
    char szDrive[_MAX_DRIVE];   
	char szDir[_MAX_DIR];
	char szFname[_MAX_FNAME];   
	char szExt[_MAX_EXT];
	_splitpath(szCmdLine, szDrive, szDir, szFname, szExt);		
	strcpy(szPath, szDrive);
	strcat(szPath, szDir);
	szFname[0] = 0;

	//strcpy(szFname, "script.qwz");
	ofn.lStructSize = sizeof(OPENFILENAME);
	ofn.hwndOwner = hwnd;
	ofn.hInstance	= NULL;
	ofn.lpstrFilter = szFilter;
	//ofn.lpstrFilter = NULL;
	ofn.lpstrCustomFilter = NULL;
	ofn.nFilterIndex = 0;
	ofn.lpstrFile	= szFname;
	//ofn.lpstrFile	= NULL;
	ofn.nMaxFile	= _MAX_PATH;
	//ofn.lpstrFileTitle = "default.qwz";
	ofn.lpstrFileTitle = NULL;
	//ofn.nMaxFileTitle = _MAX_FNAME + _MAX_EXT;
	ofn.lpstrInitialDir = szPath;
	ofn.lpstrTitle	= "Saved Game Name";
	ofn.Flags		= 0;
	ofn.nFileOffset	= 0;
	ofn.nFileExtension = 0;
	ofn.lpstrDefExt	= "gam";
	ofn.lCustData	= 0L;
	ofn.lpfnHook	= NULL;
	ofn.lpTemplateName = ".gam";

	while (1) {
		if (type == SAVEFILE_TYPE) {
			if (GetSaveFileName(&ofn)) {
				strcpy(szFilename, ofn.lpstrFile);
				return szFilename;
			}
			if (MessageBox(hwnd, "The game was not saved.  Do you want to save before exiting?",
					"All-Time Baseball", MB_YESNO) == IDNO)
				return NULL;
		} else {
			if (GetOpenFileName(&ofn)) {
				strcpy(szFilename, ofn.lpstrFile);
				return szFilename;
			}
			if (MessageBox(hwnd, "The game was not loaded.  Do you want to try again?",
					"All-Time Baseball", MB_YESNO) == IDNO)
				return NULL;

		}
	}
}

BOOL Game::LoadGameLog(HWND hwnd)
{
	char szBuffer[10000];

	FILE *fptr = fopen("GameLog", "r");
	if (fptr) {
		int size = 0;

		while(fgets(&szBuffer[size], 10000-size, fptr) && size != 10000) {
			size = strlen(szBuffer);
		}

		fclose(fptr);
		SetWindowText(hwnd, szBuffer);
		return TRUE;
	}
	return FALSE;
}

BOOL Game::Load(char *szFileName)
{
	char szBuffer[256];
	TEAM *Team;

	if (!szFileName)
		return FALSE;

	// Read all member variables
	strcpy(szBuffer, szFileName); // temp fix because szFileName gets overwritten by fopen call
	if (!LoadDB()) {
		return FALSE;
	}

	if (szFileName) {
		FILE *fptr = fopen(szBuffer, "r");
		if (fptr) {
			fgets(szBuffer, 256, fptr);
			if (strlen(szBuffer) > 0)
				szBuffer[strlen(szBuffer)-1] = 0;

			// Find Team1
			Team = Team1 = FindTeam(HeadPtr, szBuffer);
			GameStats = GameStats1;

			fgets(szBuffer, 256, fptr);
			if (strlen(szBuffer) > 0)
				szBuffer[strlen(szBuffer)-1] = 0;

			// Find Team2
			Team2 = FindTeam(HeadPtr, szBuffer);

			// Sort Teams before Setting Lineup
			displayTeam = 1;
			SortAVG(Team1);
			SortERA(Team1);
			displayTeam = 2;
			SortAVG(Team2);
			SortERA(Team2);

			// Lineups contain season stats and GameStats contain game stats
			// InitGameStats assumes Lineups are already set
			// InitGameStats here
			// SetLineup
			InitGameStats(FALSE);
			PLAYER *tmpPlayer;
			Lineup = Lineup1;

			int i=0;
			int sub=0;
			tmpPlayer = GameStats[0];
			Pos = &Pos1;
			while (i < 10) {
				fgets(szBuffer, 256, fptr);
				if (strlen(szBuffer) > 0)
					szBuffer[strlen(szBuffer)-1] = 0;

				if (i < 9) {
					fscanf(fptr, "%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n%d\n", 
						&tmpPlayer->AB,
						&tmpPlayer->R,
						&tmpPlayer->H,
						&tmpPlayer->doubles,
						&tmpPlayer->triples,
						&tmpPlayer->HR,
						&tmpPlayer->RBI,
						&tmpPlayer->SB,
						&tmpPlayer->CS,
						&tmpPlayer->BB,
						&tmpPlayer->K,
						&tmpPlayer->Pos,
							&sub);
				} else {
						tmpPlayer->ptrPitching = (PITCHING *) calloc(1, sizeof(PITCHING));
						PITCHING *ptrPitching = tmpPlayer->ptrPitching;
						int iIP, iER, iH, iK, iBB;
						fscanf(fptr, "%d,%d,%d,%d,%d\n%d\n", 
							&iIP, &iER, &iH, &iK, &iBB, &sub); 
						ptrPitching->IP = iIP;
						ptrPitching->ER = iER;
						ptrPitching->S = iH;
						ptrPitching->K = iK;
						ptrPitching->BB = iBB;
						tmpPlayer->Pos = 1; // we know it is the pitcher
				}

				// check for NULL player found here
				if ((Lineup[i] = FindPlayer(Team, szBuffer)) == NULL) {
					return FALSE;
				}

				tmpPlayer->Name = Lineup[i]->Name;
				
				if (sub) {
					// substitution has occured
					tmpPlayer->nxtPlayer = (PLAYER *) calloc (1, sizeof(PLAYER));
					tmpPlayer = tmpPlayer->nxtPlayer;
				}

				if (!sub) {
					switch(tmpPlayer->Pos) {
					case 1:
						Pos->Pitcher = Lineup[i];
						break;
					case 2:
						Pos->Catcher = Lineup[i];
						break;
					case 3:
						Pos->First = Lineup[i];
						break;
					case 4:
						Pos->Second = Lineup[i];
						break;
					case 5:
						Pos->Third = Lineup[i];
						break;
					case 6:
						Pos->Short = Lineup[i];
						break;
					case 7:
						Pos->Outfield1 = Lineup[i];
						break;
					case 8:
						Pos->Outfield2 = Lineup[i];
						break;
					case 9:
						Pos->Outfield3 = Lineup[i];
						break;
					case 10:
						Pos->DHitter = Lineup[i];
						break;
					}

					if(Team == Team1 && i == 9) {
						// now do Team2
						Team = Team2;
						GameStats = GameStats2;
						Lineup = Lineup2;
						Pos = &Pos2;
						i=-1; // will increment to 0
					}

					i++;
					if (i < 10)
						tmpPlayer = GameStats[i];
				}
			}

			// pitcher1 and pitcher2 need to be stored
			int hometeam;
			char pitcher[3][100];
			char pitcherOfRecord1[100];
			char pitcherOfRecord2[100];
			fscanf(fptr, "%d\n", &hometeam); // visitors=0, home=1
			fscanf(fptr, "%d\n", &hitter1); 
			fscanf(fptr, "%d\n", &hitter2); 
			fscanf(fptr, "%d\n", &score1); 
			fscanf(fptr, "%d\n", &score2); 
			fscanf(fptr, "%d\n", &hits1); 
			fscanf(fptr, "%d\n", &hits2); 
			fscanf(fptr, "%d\n", &errs1); 
			fscanf(fptr, "%d\n", &errs2); 
			fscanf(fptr, "%d\n", &onBase); 
			fscanf(fptr, "%d\n", &oldOnBase); 
			fscanf(fptr, "%d,%d,%d\n", &onBaseQueue[0], &onBaseQueue[1], &onBaseQueue[2]);
			fgets(pitcher[0], 100, fptr);
			fgets(pitcher[1], 100, fptr);
			fgets(pitcher[2], 100, fptr);
			fgets(pitcherOfRecord1, 100, fptr);
			fgets(pitcherOfRecord2, 100, fptr);
			fscanf(fptr, "%d\n", &inning); 
			fscanf(fptr, "%d\n", &outs); 
			fscanf(fptr, "%d\n", &inning_runs); 
			
			// load onBasePitcherQueue from GameStats
			PLAYER *gameStatsPitcher;
			if (GameStats == GameStats1) 
				gameStatsPitcher = GameStats2[9];
			else
				gameStatsPitcher = GameStats1[9];

			onBasePitcherQueue[0] = onBasePitcherQueue[1] = onBasePitcherQueue[2] = NULL;
			while (gameStatsPitcher) {
				if (strstr(pitcherOfRecord1, gameStatsPitcher->Name)) {
					PitcherOfRecord1 = gameStatsPitcher;
				} else if (strstr(pitcherOfRecord2, gameStatsPitcher->Name)) {
					PitcherOfRecord2 = gameStatsPitcher;
				}
				if (strstr(gameStatsPitcher->Name, pitcher[0])) {
					onBasePitcherQueue[0] = gameStatsPitcher;
				} else if (strstr(gameStatsPitcher->Name, pitcher[1])) {
					onBasePitcherQueue[1] = gameStatsPitcher;
				} else if (strstr(gameStatsPitcher->Name, pitcher[2])) {
					onBasePitcherQueue[2] = gameStatsPitcher;
				}
				gameStatsPitcher = gameStatsPitcher->nxtPlayer;
			}
			
			PLAYER *tmpPitcher;
			if (hometeam) {
				hitter = hitter2;
				score = &score2;
				hits = &hits2;
				Lineup = Lineup2;
				GameStats = GameStats2;
				tmpPitcher = GameStats1[9];
			} else {
				hitter = hitter1;
				score = &score1;
				hits = &hits1;
				Lineup = Lineup1;
				GameStats = GameStats1;
				tmpPitcher = GameStats2[9];
			}
			while (tmpPitcher) {
				PitcherStats = tmpPitcher;
				tmpPitcher = tmpPitcher->nxtPlayer;
			}  

			// read in inning scores top and then bottom
			fscanf(fptr,"%d,%d,%d,%d,%d,%d,%d,%d,%d\n", &score_inn1[0], 
				&score_inn1[1],&score_inn1[2],&score_inn1[3],&score_inn1[4],
				&score_inn1[5],&score_inn1[6],&score_inn1[7],&score_inn1[8]);
			fscanf(fptr,"%d,%d,%d,%d,%d,%d,%d,%d,%d\n", &score_inn2[0], 
				&score_inn2[1],&score_inn2[2],&score_inn2[3],&score_inn2[4],
				&score_inn2[5],&score_inn2[6],&score_inn2[7],&score_inn2[8]);
			int size = 0;
			while(fgets(&szMessageBoard[size], 10000-size, fptr) && size != 10000) {
				size = strlen(szMessageBoard);
			}

			fclose(fptr);
			CalculatePct(1, Lineup2[9]);
			CalculatePct(2, Lineup1[9]);
			return TRUE;
		} 
	}
	return FALSE;

}

void Game::InitializeScoreboard(void)
{
	char szBuffer[20];

	if (Lineup == Lineup1) {
		SetPitcherStats(Lineup2[9]);
		PitcherStats=GameStats2[9];
		score = &score1;
		hitter = hitter1;
		hits = &hits1;
		errs = &errs2;
		sprintf(szBuffer, "INNING: %d (top)", inning);
	} else {
		SetPitcherStats(Lineup1[9]);
		PitcherStats=GameStats1[9];
		score = &score2;
		hitter = hitter2;
		hits = &hits2;
		errs = &errs1;
		sprintf(szBuffer, "Bottom of inning %d", inning);
	}
	
	while(PitcherStats->nxtPlayer)
		PitcherStats=PitcherStats->nxtPlayer;

	SetWindowText(GetDlgItem(hwnd, IDC_INNING), szBuffer);
	SetWindowText(GetDlgItem(hwnd, IDC_MSG_BOARD), szMessageBoard);
	SendMessage(GetDlgItem(hwnd, IDC_MSG_BOARD), EM_LINESCROLL, 0, 1000);

	// set inning frames
	for(int i=0;i<9;i++) {
		hwndFrame = GetDlgItem(hwnd, IDC_INNT1 + i);
		if (score_inn1[i] == -1)
			strcpy(szBuffer, "");
		else
			sprintf(szBuffer, "%d", score_inn1[i]);

		SetWindowText(hwndFrame, szBuffer);

		hwndFrame = GetDlgItem(hwnd, IDC_INNB1 + i);
		if (score_inn2[i] == -1)
			strcpy(szBuffer, "");
		else
			sprintf(szBuffer, "%d", score_inn2[i]);

		SetWindowText(hwndFrame, szBuffer);

		//if (Lineup == Lineup1)
		//	score_inn1[inning]=0;
		//else
		//	score_inn2[inning]=0;

	}

	if (!GameStats)
		GameStats = GameStats1;

	SetLineup(GameStats);
	SetHitterStats(Lineup[hitter]);
	hwndRuns = GetDlgItem(hwnd, IDC_RUNS1);
	hwndHits = GetDlgItem(hwnd, IDC_HITS1);
	sprintf(szBuffer, "%d", score1);
	SetWindowText(hwndRuns, szBuffer);
	sprintf(szBuffer, "%d", hits1);
	SetWindowText(hwndHits, szBuffer);
	hwndRuns = GetDlgItem(hwnd, IDC_RUNS2);
	sprintf(szBuffer, "%d", score2);
	SetWindowText(hwndRuns, szBuffer);
	hwndHits = GetDlgItem(hwnd, IDC_HITS2);
	sprintf(szBuffer, "%d", hits2);
	SetWindowText(hwndHits, szBuffer);

	sprintf(szBuffer, "Outs: %d", outs);
	SetWindowText(GetDlgItem(hwnd, IDC_OUTS), szBuffer);

	// set score pointer

	HighlightTeam();
}

BOOL Game::GameOver(BOOL bEndGame)
{
	BOOL bRet = FALSE;

	// this is checked prior changing the Lineups
	// end of the top of the 9th and home team is ahead or
	// bottom of 9th or greater and home team is ahead or
	// end of the bottom of the 9th or greater and visiting team is ahead
	//if ((inning >= 9) && (Lineup == Lineup1) && ((score2 > score1) || 
	//	(score1 > score2 && outs == 3))) {
	if (inning >= 9 && 
		((Lineup == Lineup1 && outs == 3 && score2 > score1) || 
		(Lineup == Lineup2 && score2 > score1) ||
		(Lineup == Lineup2 && outs == 3 && score1 > score2))) {
		bRet = TRUE;
		if (bEndGame) {
			EndGame();
		}
	}
		return bRet;
}

bool Game::NumDefensePitchersGameAvailable() {
	PLAYER **ERA;
	if (GameStats == GameStats1)
		ERA = ERA2;
	else
		ERA = ERA1;

	for (int i=0;i<MAX_PITCHERS;i++) {
		if (!ERA[i]) {
			break;
		}
		if (GameAvailable(ERA[i])) {
			return true;
		}
	}
	return false;
}

void Game::SortERA(TEAM *tmpTeam)
{
	PLAYER **ERA;
	PLAYER *tmpPlayer = tmpTeam->Player;

	if (!tmpPlayer)
		return;

	if (displayTeam == 1)
		ERA = ERA1;
	else
		ERA = ERA2;

	int i;
	for (i=0;i<MAX_PITCHERS;i++) ERA[i]=0; // initialize;

	i = 0;
	while (tmpPlayer) {
		if (tmpPlayer->ptrPitching)
			ERA[i++] = tmpPlayer;

		if (i == 29)
			break;

		tmpPlayer =  tmpPlayer->nxtPlayer;
	}

	int change;
	do {
		change = 0;
		for (i=0;i<29;i++) {
			if (!ERA[i] || !ERA[i+1])
				continue;

			if (ERA[i]->ptrPitching->ERA > ERA[i+1]->ptrPitching->ERA) {
				tmpPlayer = ERA[i];
				ERA[i] = ERA[i+1];
				ERA[i+1] = tmpPlayer;
				change = 1;
			} 
		}
	} while (change);
}

void Game::SortAVG(TEAM *tmpTeam) 
{
	PLAYER *tmpPlayer = tmpTeam->Player;
	PLAYER *prvPlayer=tmpPlayer;
	PLAYER  tmpPlayer2;
	PLAYER  *prvNxtPtr, *tmpNxtPtr;

	if (!tmpPlayer)
		return;

	tmpPlayer = tmpPlayer->nxtPlayer;
	
	int change;
	do {
		change = 0;
		while (tmpPlayer) {
			if (prvPlayer->AVG < tmpPlayer->AVG) {
				prvNxtPtr = prvPlayer->nxtPlayer;
				tmpNxtPtr = tmpPlayer->nxtPlayer;
				tmpPlayer2 = *prvPlayer;	
				*prvPlayer = *tmpPlayer;
				*tmpPlayer = tmpPlayer2;
				prvPlayer->nxtPlayer = prvNxtPtr;
				tmpPlayer->nxtPlayer = tmpNxtPtr;
				change = 1;
			}
			prvPlayer = tmpPlayer;
			tmpPlayer = tmpPlayer->nxtPlayer;
		}
		tmpPlayer = prvPlayer = tmpTeam->Player;
	} while (change);
}
