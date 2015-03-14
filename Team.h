#include "BballDB.h"

#pragma once
class CTeam
{
public:
	CTeam(void);
	~CTeam(void);

	TEAM *team;				// pointer to the actual team from db list
	int seasonWins; 
	int seasonLosses;
	PLAYER *lineup[10];		// lineup season stats
	PLAYER *gameStats[10];	// game time stats for lineup and pitcher
	PLAYER *allTimeStats;	// linked list of all time stats with year, team, stats and total
	PLAYER *hitter;			// index of current hitter
	PLAYER *pitcher;		// should be the same as last player at Lineup[9]

	void addPlayerToLineup(int slot, PLAYER *player); //adds to Lineup and GameStats
	void resetToOriginalLineup();
};

