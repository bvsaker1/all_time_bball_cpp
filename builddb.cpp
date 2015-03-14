// builddb.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "BballDB.h"

TMPPITCHING TempPitching[40];

struct Position {
	char name[100];
	char POS;
} TempPosition[60];

char szBuffer[256];
TEAM *HeadTeam;
TEAM *tmpTeam;
PLAYER *tmpPlayer;
int iPositionCount;
int iPitcherCount;


int main(int argc, char* argv[])
{
	FILE *fptr, *fDB, *fLeague;
	char szFile[100];
	char szleague[10];
	char team[20];
	int league = 0;
	int al=0;
	tmpTeam = NULL;

	// loop through to build database
	if (fDB = fopen("\\brent\\LegendDB", "wb")) {
		// get nl teams then al teams
		while (league < 2) {
			if (league == 0) {
				fLeague = fopen("e:\\bball_data\\nl", "r");
				strcpy(szleague, "nl_data");
			} else if (league == 1) {
				fclose(fLeague);
				fLeague = fopen("e:\\bball_data\\al", "r");
				strcpy(szleague, "al_data");
			} else
				break;

			while (fgets(team, 20, fLeague)) {
				team[strlen(team) - 1] = 0;

				for (int num=1901; num<2002; num++) {
					int argnum=1;
					//while (argnum < argc) {
					//strcpy(szFile, argv[argnum]);
					sprintf(szFile, "e:\\bball_data\\%s\\%s\\%d.dat", szleague, team, num);
					//sprintf(szFile, "%s\\%d.dat", argv[argnum], num);
					//	argnum++;
					if (fptr = fopen(szFile, "r")) {
						if (fgets(szBuffer, 200, fptr)) {
							if (tmpTeam) {
								tmpTeam->nxtTeam = (TEAM *) malloc (sizeof(TEAM));
								tmpTeam = tmpTeam->nxtTeam;
							} else {
								tmpTeam = (TEAM *) malloc (sizeof(TEAM));
								HeadTeam = tmpTeam;
							}
							tmpTeam->nxtTeam = NULL;
							tmpTeam->Name = (char *)malloc(strlen(szBuffer)+1);
							strcpy(tmpTeam->Name, szBuffer);
							tmpTeam->Player = NULL;
							// Get players
							int iPlayerCount = 0;
							while (fgets(szBuffer, 256, fptr)) {
								if (strstr(szBuffer, "AVG")) {
									break;
								} else {
									if (tmpTeam->Player) {
										tmpPlayer->nxtPlayer = (PLAYER *) malloc(sizeof(PLAYER));
										tmpPlayer = tmpPlayer->nxtPlayer;
									} else {
										tmpPlayer = (PLAYER *) malloc(sizeof(PLAYER));
										tmpTeam->Player = tmpPlayer;
									}
									tmpPlayer->nxtPlayer = NULL;
									tmpPlayer->Pos = 0;
									tmpPlayer->Name = (char *) malloc(strlen(szBuffer)+1);
									tmpPlayer->ptrPitching = NULL;
									strcpy(tmpPlayer->Name, szBuffer);
									iPlayerCount++;
								}
							}
							// Get avg
							tmpPlayer = tmpTeam->Player;
							int i;
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
								// strip off .
								char *tmpPtr = strstr(szBuffer,".");
								if (!tmpPtr) {
									tmpPlayer->AVG = 0;
								} else {
									tmpPtr++;
									tmpPlayer->AVG = (unsigned short) strtoul(tmpPtr,NULL, 10);
								}
								tmpPlayer = tmpPlayer->nxtPlayer;
							}
							// Get games
							fgets(szBuffer, 256, fptr); //GAMES
							tmpPlayer = tmpTeam->Player;
							for (int j=0; j<iPlayerCount;j++) {
								fgets(szBuffer, 256, fptr);
								tmpPlayer->G = (unsigned char) strtoul(szBuffer,NULL, 10);
								tmpPlayer = tmpPlayer->nxtPlayer;
							}
							fgets(szBuffer, 256, fptr); // ATBATS
							tmpPlayer = tmpTeam->Player;
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
								tmpPlayer->AB = (unsigned short) strtoul(szBuffer,NULL, 10);
								tmpPlayer = tmpPlayer->nxtPlayer;
							}
							fgets(szBuffer, 256, fptr); // R
							tmpPlayer = tmpTeam->Player;
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
								tmpPlayer->R = (unsigned char) strtoul(szBuffer,NULL, 10);
								tmpPlayer = tmpPlayer->nxtPlayer;
							}
							fgets(szBuffer, 256, fptr); // HITS
							tmpPlayer = tmpTeam->Player;
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
								tmpPlayer->H = (unsigned char) strtoul(szBuffer,NULL, 10);
								tmpPlayer = tmpPlayer->nxtPlayer;
							}
							fgets(szBuffer, 256, fptr); // Doubles
							tmpPlayer = tmpTeam->Player;
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
								tmpPlayer->doubles = (unsigned char) strtoul(szBuffer,NULL, 10);
								tmpPlayer = tmpPlayer->nxtPlayer;
							}
							fgets(szBuffer, 256, fptr); // Triples
							tmpPlayer = tmpTeam->Player;
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
								tmpPlayer->triples = (unsigned char) strtoul(szBuffer,NULL, 10);
								tmpPlayer = tmpPlayer->nxtPlayer;
							}
							fgets(szBuffer, 256, fptr); // HOMERUNS
							tmpPlayer = tmpTeam->Player;
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
								tmpPlayer->HR = (unsigned char) strtoul(szBuffer,NULL, 10);
								tmpPlayer = tmpPlayer->nxtPlayer;
							}
							fgets(szBuffer, 256, fptr); // RBI
							tmpPlayer = tmpTeam->Player;
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
								tmpPlayer->RBI = (unsigned char) strtoul(szBuffer,NULL, 10);
								tmpPlayer = tmpPlayer->nxtPlayer;
							}
							fgets(szBuffer, 256, fptr); // SB
							tmpPlayer = tmpTeam->Player;
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
								tmpPlayer->SB = (unsigned char) strtoul(szBuffer,NULL, 10);
								tmpPlayer = tmpPlayer->nxtPlayer;
							}
							fgets(szBuffer, 256, fptr); // CS
							tmpPlayer = tmpTeam->Player;
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
								tmpPlayer->CS = (unsigned char) strtoul(szBuffer,NULL, 10);
								tmpPlayer = tmpPlayer->nxtPlayer;
							}
							fgets(szBuffer, 256, fptr); // BB
							tmpPlayer = tmpTeam->Player;
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
								tmpPlayer->BB = (unsigned char) strtoul(szBuffer,NULL, 10);
								tmpPlayer = tmpPlayer->nxtPlayer;
							}
							fgets(szBuffer, 256, fptr); // HBP - ignore
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
							}
							fgets(szBuffer, 256, fptr); // STRIKEOUTS
							tmpPlayer = tmpTeam->Player;
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
								tmpPlayer->K = (unsigned char) strtoul(szBuffer,NULL, 10);
								tmpPlayer = tmpPlayer->nxtPlayer;
							}
							fgets(szBuffer, 256, fptr); // GDP
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
							}
							fgets(szBuffer, 256, fptr); // OBP
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
							}
							fgets(szBuffer, 256, fptr); // SLUGGING
							for (i=0; i<iPlayerCount;i++) {
								fgets(szBuffer, 256, fptr);
							}

							// PITCHING section
							iPitcherCount=0;
							while (fgets(szBuffer, 256, fptr)) {
								if (strstr(szBuffer, "ERA")) {
									break;
								} else {
									// search for name already existing
									strcpy(TempPitching[iPitcherCount].name, szBuffer);
									iPitcherCount++;
								}
							}
							// Get ERA
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
								char temp[10];
								int  iTemp;
								strcpy(temp, szBuffer);
								char *szTmpPtr = strstr(temp, ".");
								if (szTmpPtr) {
									iTemp = strtol(temp, NULL, 10);
									iTemp *= 100;
									szTmpPtr++;
									iTemp += strtoul(szTmpPtr, NULL, 10);
									TempPitching[i].structPITCHING.ERA = (unsigned short) iTemp;
								} else {
									TempPitching[i].structPITCHING.ERA = (unsigned short) 9999;
								}
							}
							fgets(szBuffer, 256, fptr); // WINS
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
								TempPitching[i].structPITCHING.W = (unsigned char) strtoul(szBuffer,NULL, 10);
							}
							fgets(szBuffer, 256, fptr); // LOSSES
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
								TempPitching[i].structPITCHING.L = (unsigned char) strtoul(szBuffer,NULL, 10);
							}
							fgets(szBuffer, 256, fptr); // SAVES
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
								TempPitching[i].structPITCHING.S = (unsigned char) strtoul(szBuffer,NULL, 10);
							}
							fgets(szBuffer, 256, fptr); // GAMES
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
								TempPitching[i].structPITCHING.G = (unsigned char) strtoul(szBuffer,NULL, 10);
							}
							fgets(szBuffer, 256, fptr); // GS
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
							}
							fgets(szBuffer, 256, fptr); // CG
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
							}
							fgets(szBuffer, 256, fptr); // ShO
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
								TempPitching[i].structPITCHING.Sho = (unsigned char) strtoul(szBuffer,NULL, 10);
							}
							fgets(szBuffer, 256, fptr); // GF
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
							}
							fgets(szBuffer, 256, fptr); // IP
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
								TempPitching[i].structPITCHING.IP = (unsigned short) strtoul(szBuffer, NULL, 10);
							}
							fgets(szBuffer, 256, fptr); // H
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
							}
							fgets(szBuffer, 256, fptr); // RUNS
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
							}
							fgets(szBuffer, 256, fptr); // ER
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
								TempPitching[i].structPITCHING.ER = (unsigned char) strtoul(szBuffer,NULL,10);
							}
							fgets(szBuffer, 256, fptr); // BB
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
								TempPitching[i].structPITCHING.BB = (unsigned short) strtoul(szBuffer,NULL, 10);
							}
							fgets(szBuffer, 256, fptr); // IBB
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
							}
							fgets(szBuffer, 256, fptr); // K
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
								TempPitching[i].structPITCHING.K = (unsigned short) strtoul(szBuffer,NULL, 10);
							}
							fgets(szBuffer, 256, fptr); // RATIO
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
							}
							fgets(szBuffer, 256, fptr); // BAVG
							for (i=0; i<iPitcherCount;i++) {
								fgets(szBuffer, 256, fptr);
								char *tmpPtr = strstr(szBuffer,".");
								if (!tmpPtr) {
									printf("No BAVG -- %s %d", TempPitching[i].name, num);
									TempPitching[i].structPITCHING.BAVG = 0;
								} else {
									tmpPtr++;
									TempPitching[i].structPITCHING.BAVG = (unsigned short) strtoul(tmpPtr,NULL, 10);
								}
							}

							// now check that all pitchers are in the player list
							int iFound;
							PLAYER *addPlayer;
							for (i=0;i<iPitcherCount;i++) { // search for pitcher match
								iFound =0;
								tmpPlayer = tmpTeam->Player;
								while (tmpPlayer) {
									if (!strcmp(tmpPlayer->Name, TempPitching[i].name))  {
										iFound=1;
										break;
									} 
									addPlayer = tmpPlayer;
									tmpPlayer = tmpPlayer->nxtPlayer;
								}
							
								if (!iFound) {
									addPlayer->nxtPlayer = (PLAYER *)malloc(sizeof(PLAYER));
									tmpPlayer = addPlayer->nxtPlayer;
									tmpPlayer->Name = (char *) malloc(strlen(TempPitching[i].name)+1);
									strcpy(tmpPlayer->Name, TempPitching[i].name);
									tmpPlayer->nxtPlayer = NULL;
									tmpPlayer->Pos = 0;
									tmpPlayer->AB = 0;
								}	
								tmpPlayer->ptrPitching = (PITCHING *)malloc(sizeof(PITCHING));
								*tmpPlayer->ptrPitching = TempPitching[i].structPITCHING;
							}

							// POSITION section
							iPositionCount=0;
							while (fgets(szBuffer, 256, fptr)) {
								if (strstr(szBuffer, "POSITION")) {
									continue;
								} else if (strlen(szBuffer) > 5) {
									strcpy(TempPosition[iPositionCount].name, szBuffer);
									TempPosition[iPositionCount].POS = 0;
									iPositionCount++;
								} else 
									break;
							}
							// Get Position
							for (i=0; i<iPositionCount;i++) {
								if (strstr(szBuffer, "P")) {
									TempPosition[i].POS |= PITCHER;
								} else if (strstr(szBuffer, "1B")) {
									TempPosition[i].POS |= FIRST;
								} else if (strstr(szBuffer, "2B")) {
									TempPosition[i].POS |= SECOND;
								} else if (strstr(szBuffer, "3B")) {
									TempPosition[i].POS |= THIRD;
								} else if (strstr(szBuffer, "SS")) {
									TempPosition[i].POS |= SHORT;
								} else if (strstr(szBuffer, "RF")) {
									TempPosition[i].POS |= OUTFIELD;
								} else if (strstr(szBuffer, "CF")) {
									TempPosition[i].POS |= OUTFIELD;
								} else if (strstr(szBuffer, "LF")) {
									TempPosition[i].POS |= OUTFIELD;
								} else if (strstr(szBuffer, "C")) {
									TempPosition[i].POS |= CATCHER;
								} else {
									TempPosition[i].POS |= DH;
								}
								fgets(szBuffer, 256, fptr);
							}
							// now fill in all positions
							int Found;
							for (i=0;i<iPositionCount;i++) { // search for pitcher match
								tmpPlayer = tmpTeam->Player;
								Found = 0;
								while (tmpPlayer) {
									if (!strcmp(tmpPlayer->Name, TempPosition[i].name))  {
										Found=1;
										break;
									} 
									tmpPlayer = tmpPlayer->nxtPlayer;
								}
							
								if (Found) 
									tmpPlayer->Pos |= TempPosition[i].POS;
							}

						} // end while team parse
						fclose(fptr);
					} // end if open team
				} // end for team
			} // while team
			league++;
		} // end while league

		// Write to the LegendDB
		tmpTeam = HeadTeam;
		while (tmpTeam) {
			int numPlayers=0;
			unsigned char size = (unsigned char) strlen(tmpTeam->Name)-1;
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
					if (strstr(tmpPlayer->Name,"Buddie")) 
						printf ("Found Buddie");
					size = (unsigned char) strlen(tmpPlayer->Name)-1;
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
		// free everything
		while (HeadTeam) {
			tmpTeam = HeadTeam;
			while(tmpTeam->Player) {
				tmpPlayer = tmpTeam->Player;
				tmpTeam->Player = tmpTeam->Player->nxtPlayer;
				if (tmpPlayer->Pos & PITCHER) {
					free(tmpPlayer->ptrPitching);
				}
				free(tmpPlayer->Name);
				free(tmpPlayer);
			}
			HeadTeam = HeadTeam->nxtTeam;
			free(tmpTeam->Name);
			free(tmpTeam);
		}
	} // endif open LegendDB
	return 0;
}
