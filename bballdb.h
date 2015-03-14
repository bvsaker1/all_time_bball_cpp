#ifndef _BBALLDB_H

#define _BBALLDB_H


typedef struct {
	unsigned short ERA;
	unsigned char  W;
	unsigned char  L;
	unsigned char  S;
	unsigned char  G;
	unsigned char  Sho;
	unsigned char  ER;
	unsigned short  IP;
	unsigned short  BB;
	unsigned short K;
	unsigned short BAVG;
} PITCHING;

typedef struct PCT {
	unsigned int Single;
	unsigned int Double;
	unsigned int Triple;
	unsigned int HR;
	unsigned int SB;
	unsigned int BB;
	unsigned int K;
	unsigned int Flyout;
	unsigned int Groundout;
} PCT;

typedef struct PLAYER {
	char           *Name;
	unsigned short  AB;
	unsigned short AVG;
	unsigned char  G;
	unsigned char  R;
	unsigned char  H;
	unsigned char  doubles;
	unsigned char  triples;
	unsigned char  HR;
	unsigned char  RBI;
	unsigned char  SB;
	unsigned char  CS;
	unsigned char  BB;
	unsigned char  K;
	unsigned char  Pos;
	struct PLAYER  *nxtPlayer;
	PITCHING       *ptrPitching;
} PLAYER;

typedef struct TEAM {
	char		  *Name;
	PLAYER        *Player;
	struct TEAM   *nxtTeam;
} TEAM;

typedef struct TMPPITCHING {
	char name[50];
	PITCHING structPITCHING;
} TMPPITCHING;

typedef struct DB_PLAYER {
	char  Name;
	unsigned short AVG;
	unsigned char  G;
	unsigned short  AB;
	unsigned char  H;
	unsigned char  doubles;
	unsigned char  triples;
	unsigned char  HR;
	unsigned char  RBI;
	unsigned char  SB;
	unsigned char  CS;
	unsigned char  BB;
	unsigned char  K;
	unsigned char  Pos;
} DB_PLAYER;

#define PITCHER     1
#define FIRST		2
#define SECOND		4
#define THIRD		8
#define SHORT		16
#define CATCHER		32
#define OUTFIELD	64
#define DH			128
#define LEFT		129
#define CENTER		130
#define RIGHT		131


#endif

