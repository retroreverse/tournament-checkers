#ifdef GCWINNT
/***************************************************************************
 *                                                                         *
 *   CHECKERS.H                                                            *
 *                                                                         *
 *   Tournament Checkers 3.20 for Worldgroup 3 (NT), by Tessier            *
 *   Technologies: what CHECKERS.C, the game, and CHKAGENT.C, its          *
 *   client/server agent, share.  (TTICHEK.H holds the message numbers     *
 *   that WGSMSX makes of TTICHEK.MSG.)                                    *
 *                                                                         *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   CHECKERS.H                                                            *
 *                                                                         *
 *   Tournament Checkers 3.20 for Worldgroup 3 (DOS), by Tessier           *
 *   Technologies: what CHECKERS.C, the game, and CHKAGENT.C, its          *
 *   client/server agent, share.  (TTICHEK.H holds the message numbers     *
 *   that WGSMSX makes of TTICHEK.MSG.)                                    *
 *                                                                         *
 ***************************************************************************/
#endif

#define BOARDSIZE 8               /* rows, and columns, of the board       */
#define MAXDEPTH  32              /* longest chain of jumps looked at      */
#define MOVESIZE  100             /* length of a typed move                */
#define TEXTSIZE  30              /* length of the last move, as text      */
#define DATESIZE  11              /* length of a date                      */
#define FIRSTPIECES 12            /* pieces of a player at the start       */
#define MINGAMES  5L              /* games needed for the high score list  */
#define HIGHROWS  10              /* rows of the client's high score list  */
#define NOBODY    "---------"     /* user-id of the missing second player  */
#define NOBODYCH  '-'             /*   and its first letter                */

                                  /* struct game board[][]                 */
#define EMPTY     0               /*   no piece                            */
#define BLACK     1               /*   piece of player 0, moves up         */
#define RED       2               /*   piece of player 1, moves down       */
#define BLACKKING 10              /*   king of player 0                    */
#define REDKING   11              /*   king of player 1                    */
#define PIECEOF(side) ((side)+1)
#define KINGOF(side) ((side)+10)

                                  /* directions on the board               */
#define DOWNRIGHT 0
#define DOWNLEFT  1
#define UPLEFT    2
#define UPRIGHT   3
#define DIRECTIONS 4

                                  /* send_to(): who gets the text          */
#define TOGAME    1               /*   the others in the game              */
#define TOGAMETALK 2              /*   the same, what the user typed       */
#define TOWHOLEGAME 3             /*   everyone in the game                */
#define TOALL     4               /*   everyone in the module              */
#define TOTHIRD   5               /*   the game, without othusn            */
#define TOOTHER   6               /*   othusn only                         */
#define TOALLTALK 7               /*   TOALL, what the user typed          */

                                  /* add_score(): how the game ended       */
#define LOST      0
#define WON       1
#define DRAWN     2

struct player {
#ifdef GCWINNT
     SHORT pieces;                /*   pieces left, kings included         */
     SHORT kings;                 /*   kings left                          */
     SHORT draw;                  /*   1 = wants a draw                    */
#else
     int pieces;                  /*   pieces left, kings included         */
     int kings;                   /*   kings left                          */
     int draw;                    /*   1 = wants a draw                    */
#endif
     char userid[UIDSIZ];
};

struct game {                     /* record of TTICHEKG.DAT                */
     struct player player[2];
#ifdef GCWINNT
     SHORT number;                /*   game number (key 0)                 */
     SHORT joined;                /*   1 = has two players                 */
     SHORT over;                  /*   1 = the game is over                */
     SHORT board[BOARDSIZE][BOARDSIZE];
#else
     int number;                  /*   game number (key 0)                 */
     int joined;                  /*   1 = has two players                 */
     int over;                    /*   1 = the game is over                */
     int board[BOARDSIZE][BOARDSIZE];
#endif
     char turn[UIDSIZ];           /*   whose turn it is (key 2)            */
     char last_date[DATESIZE];    /*   date of the last move               */
     char last_move[TEXTSIZE];    /*   the last move, as text              */
};

struct score {                    /* record of TTICHEKH.DAT                */
     long rating;                 /*   percentage, a draw is half (key 1)  */
     long games;
     long won;
     long draw;
     char userid[UIDSIZ];         /*   (key 0)                             */
};

struct session {                  /* volatile data of a terminal user      */
#ifdef GCWINNT
     SHORT game;                  /*   number of the game, 0 = none        */
     SHORT entering;              /*   1 = clicks a move on the RIP board  */
     SHORT rip;                   /*   1 = has RIP graphics                */
#else
     int game;                    /*   number of the game, 0 = none        */
     int entering;                /*   1 = clicks a move on the RIP board  */
     int rip;                     /*   1 = has RIP graphics                */
#endif
     char moves[MOVESIZE];        /*   the move so far                     */
};

#define ses       ((struct session *)vdaptr)
#define othses(usn) ((struct session *)vdaoff(usn))

#ifdef GCWINNT
extern char last_move_text[TEXTSIZE];/* result of move_text()              */
#endif
extern HMCVFILE messages;         /* TTICHEK.MCV                           */
extern DFAFILE *score_file;       /* TTICHEKH.DAT                          */
extern DFAFILE *game_file;        /* TTICHEKG.DAT                          */
extern struct score score;        /* record of the score file              */
extern struct game game;          /* record of the game file               */
#ifdef GCWINNT
extern int   checkers_state;      /* module number                         */
extern int   max_days;            /* option MAXDAYS                        */
extern int   taken_piece[MAXDEPTH]; /* longest_jump(): pieces jumped so far*/
extern int   long_row;            /* the piece a king jumps from afar      */
extern int   long_col;
extern int   other;               /* the opponent, 0 or 1                  */
extern int   me;                  /* the current user, 0 or 1              */
extern int   pieces_taken;        /* taken by this move                    */
extern int   kings_taken;
extern int   taken_row[MAXDEPTH]; /* longest_jump(): where they stood      */
extern int   taken_col[MAXDEPTH];
extern int   old_board[BOARDSIZE][BOARDSIZE];/* the board before the move  */
extern SHORT is_jump;             /* this step is a jump                   */
extern SHORT must_jump;           /* can_go(): there is a piece to jump    */
extern SHORT is_long_jump;        /* this step is a king's jump from afar  */
extern SHORT has_moved;           /* this is not the first step            */
#else
extern int checkers_state;        /* module number                         */
extern int max_days;              /* option MAXDAYS                        */
extern int taken_piece[MAXDEPTH]; /* longest_jump(): pieces jumped so far  */
extern int long_row;              /* the piece a king jumps from afar      */
extern int long_col;
extern int other;                 /* the opponent, 0 or 1                  */
extern int me;                    /* the current user, 0 or 1              */
extern int pieces_taken;          /* taken by this move                    */
extern int kings_taken;
extern int taken_row[MAXDEPTH];   /* longest_jump(): where they stood      */
extern int taken_col[MAXDEPTH];
extern int old_board[BOARDSIZE][BOARDSIZE];/* the board before the move    */
extern int is_jump;               /* this step is a jump                   */
extern int must_jump;             /* can_go(): there is a piece to jump    */
extern int is_long_jump;          /* this step is a king's jump from afar  */
extern int has_moved;             /* this is not the first step            */
#endif
extern char rip_digits[10];       /* result of rip_number()                */
extern char activation[15];       /* option ACTCOD                         */
extern char jump_row;             /* the piece a jump takes                */
extern char jump_col;
extern char from_row;             /* the step as typed: 'A'-'H', '0'-'7'   */
extern char to_row;
extern char from_col;
extern char to_col;
extern char last_row;             /* where the step before ended           */
extern char last_col;
#ifdef GCWINNT
extern SHORT *client_game;        /* game of each client program           */
#else
extern int *client_game;          /* game of each client program           */
#endif

void add_score(char *userid,int result);
#ifdef GCWINNT
void send_to(int who,SHORT number);
SHORT free_number(void);
void new_game(SHORT number);
SHORT is_player(char *userid);
#else
void send_to(int who,int number);
int free_number(void);
void new_game(int number);
int is_player(char *userid);
#endif
int side_of(char *userid);
#ifdef GCWINNT
void load_game(SHORT number);
void save_game(SHORT number);
SHORT make_move(void);
SHORT is_activated(void);
#else
void load_game(int number);
void save_game(int number);
int make_move(void);
int is_activated(void);
#endif

void init_agent(void);
#ifdef GCWINNT
SHORT send_clients(int who,SHORT number);
#else
int send_clients(int who,int number);
#endif
void update_clients(struct game *record);
