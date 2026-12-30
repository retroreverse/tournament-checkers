#ifdef GCWINNT
/***************************************************************************
 *                                                                         *
 *   CHECKERS.C                                                            *
 *                                                                         *
 *   Tournament Checkers 3.20 for Worldgroup 3 (NT), by Tessier            *
 *   Technologies: the game, for terminals with and without ANSI or RIP.   *
 *                                                                         *
 *   Rebuilt from TTICHEK.DLL.  The names and comments are ours; message   *
 *   names come from TTICHEK.MSG.  "Original:" marks behaviour that looks  *
 *   like a mistake and is kept.                                           *
 *                                                                         *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   CHECKERS.C                                                            *
 *                                                                         *
 *   Tournament Checkers 3.20 for Worldgroup 3 (DOS), by Tessier           *
 *   Technologies: the game, for terminals with and without ANSI or RIP.   *
 *                                                                         *
 *   Rebuilt from TTICHEK.DLL.  The names and comments are ours; message   *
 *   names come from TTICHEK.MSG.  "Original:" marks behaviour that looks  *
 *   like a mistake and is kept.                                           *
 *                                                                         *
 ***************************************************************************/
#endif

#include "gcomm.h"
#include "majorbbs.h"
#include "ttichek.h"
#include "checkers.h"

GBOOL checkers_input(void);
void checkers_hangup(void);
void checkers_finish(void);
void claim_session(void);
void no_setup(void);
void delete_old_games(void);
void delete_if_old(void);
int leader(void);
void start_session(void);
#ifdef GCWINNT
SHORT is_in_game(int usn,SHORT number);
#else
int is_in_game(int usn,int number);
#endif
void show_company(void);
void leave_module(void);
void enter_module(void);
void list_open_games(void);
void list_own_games(void);
void start_game(void);
void show_game_line(void);
#ifdef GCWINNT
void enter_game(SHORT number);
SHORT is_game(SHORT number);
#else
void enter_game(int number);
int is_game(int number);
#endif
void list_all_games(void);
void join_game(void);
#ifdef GCWINNT
void delete_game(SHORT number);
#else
void delete_game(int number);
#endif
void place_black(void);
void set_square(int row,int col,int piece);
void place_red(void);
void scan_users(void);
void show_board(int usn);
#ifdef GCWINNT
SHORT is_square(char *text);
SHORT check_move(int i);
#else
int is_square(char *text);
int check_move(int i);
#endif
void move_piece(void);
void tell_turn(void);
#ifdef GCWINNT
SHORT check_king(void);
#else
int check_king(void);
#endif
void take_long_jump(void);
void announce_move(void);
#ifdef GCWINNT
SHORT any_move(int side);
SHORT can_move(int row,int col,int side);
SHORT can_go(int row,int col,int side,int direction);
#else
int any_move(int side);
int can_move(int row,int col,int side);
int can_go(int row,int col,int side,int direction);
#endif
int is_game_over(void);
int longest_jump(int side);
int piece_jumps(int startrow,int startcol,int side);
#ifdef GCWINNT
SHORT try_jump(int row,int col,int side,int direction,int count);
#else
int try_jump(int row,int col,int side,int direction,int count);
#endif
int landing_row(int direction,int count);
int landing_col(int direction,int count);
void show_high_scores(void);
void store_move_text(void);
void resign_game(void);
int king_jumps(int startrow,int startcol,int side);
#ifdef GCWINNT
SHORT is_free(int row,int col,int direction);
#else
int is_free(int row,int col,int direction);
#endif
int next_row(int row,int direction);
int next_col(int col,int direction);
void offer_draw(void);
void next_game(void);
void list_open_and_own(void);
char *move_text(char *text);
char *first_line(char *text);
char *rip_number(int value);
void draw_square(int row,int col,int piece);
void update_rip_boards(void);
void checkers_cleanup(void);

struct module checkers_module = { /* module interface block                */
     "",                          /*   name, from TTICHEK.MDF at start     */
     NULL,                        /*   user logon supplemental routine     */
     checkers_input,              /*   input routine if selected           */
     dfsthn,                      /*   status-input routine if selected    */
     NULL,                        /*   "injoth" routine for this module    */
     NULL,                        /*   user logoff supplemental routine    */
     checkers_hangup,             /*   hangup (lost carrier) routine       */
     checkers_cleanup,            /*   midnight cleanup routine            */
     NULL,                        /*   delete-account routine              */
     checkers_finish              /*   finish-up (sys shutdown) routine    */
};

#ifdef GCWINNT
char last_move_text[TEXTSIZE];    /* result of move_text()                 */
#else
char last_move_text[TEXTSIZE]={0};/* result of move_text()                 */
#endif

HMCVFILE messages;                /* TTICHEK.MCV                           */
DFAFILE *score_file;              /* TTICHEKH.DAT                          */
DFAFILE *game_file;               /* TTICHEKG.DAT                          */
struct score score;               /* record of the score file              */
struct game game;                 /* record of the game file               */
#ifdef GCWINNT
int   checkers_state;             /* module number                         */
int   max_days;                   /* option MAXDAYS                        */
int   taken_piece[MAXDEPTH];      /* longest_jump(): pieces jumped so far  */
int   long_row;                   /* the piece a king jumps from afar      */
int   long_col;
int   other;                      /* the opponent, 0 or 1                  */
int   me;                         /* the current user, 0 or 1              */
int   pieces_taken;               /* taken by this move                    */
int   kings_taken;
int   taken_row[MAXDEPTH];        /* longest_jump(): where they stood      */
int   taken_col[MAXDEPTH];
int   old_board[BOARDSIZE][BOARDSIZE];/* the board before the move         */
SHORT is_jump;                    /* this step is a jump                   */
SHORT must_jump;                  /* can_go(): there is a piece to jump    */
SHORT is_long_jump;               /* this step is a king's jump from afar  */
SHORT has_moved;                  /* this is not the first step            */
#else
int checkers_state;               /* module number                         */
int max_days;                     /* option MAXDAYS                        */
int taken_piece[MAXDEPTH];        /* longest_jump(): pieces jumped so far  */
int long_row;                     /* the piece a king jumps from afar      */
int long_col;
int other;                        /* the opponent, 0 or 1                  */
int me;                           /* the current user, 0 or 1              */
int pieces_taken;                 /* taken by this move                    */
int kings_taken;
int taken_row[MAXDEPTH];          /* longest_jump(): where they stood      */
int taken_col[MAXDEPTH];
int old_board[BOARDSIZE][BOARDSIZE];/* the board before the move           */
int is_jump;                      /* this step is a jump                   */
int must_jump;                    /* can_go(): there is a piece to jump    */
int is_long_jump;                 /* this step is a king's jump from afar  */
int has_moved;                    /* this is not the first step            */
#endif
char rip_digits[10];              /* result of rip_number()                */
char activation[15];              /* option ACTCOD                         */
char jump_row;                    /* the piece a jump takes                */
char jump_col;
char from_row;                    /* the step as typed: 'A'-'H', '0'-'7'   */
char to_row;
char from_col;
char to_col;
char last_row;                    /* where the step before ended           */
char last_col;

void EXPORT
init__ttichek(void)               /* start the module up                   */
{
     stzcpy(checkers_module.descrp,gmdnam("ttichek.mdf"),MNMSIZ);
     checkers_state=register_module(&checkers_module);
     messages=opnmsg("ttichek.mcv");
     score_file=dfaOpen("ttichekh.dat",sizeof(struct score),NULL);
     game_file=dfaOpen("ttichekg.dat",sizeof(struct game),NULL);
     setmbk(messages);
     max_days=numopt(MAXDAYS,0,32000);
     claim_session();
     no_setup();
     stlcpy(activation,rawmsg(ACTCOD),sizeof(activation));
     if (is_activated()) {
          shocst(spr("Checkers v%s/%s active.","3.20","1.11"),
                 "Checkers v%s/%s.","3.20","1.11");
     }
     else {
          shocst(spr("Checkers v%s not registered.","3.20"),
                 "Checkers v%s.","3.20");
     }
     init_agent();
}

GBOOL
checkers_input(void)              /* input from a user of the module       */
{
     setmbk(messages);
     switch (usrptr->substt) {
     case 0:
          if (!is_activated()) {
               if (usrptr->flags&MASTER) {
                    prfmlt(SYSREG);
#ifdef GCWINNT
                    outmlt(usrnum);
#endif
               }
               else {
                    prfmlt(NOTREG);
#ifdef GCWINNT
                    outmlt(usrnum);
#endif
               }
#ifndef GCWINNT
               outmlt(usrnum);
#endif
               return(0);
          }
          ses->rip=samein("/RIP",languages[clingo]->name);
          prfmlt(GOTHER,usaptr->userid);
          send_to(TOGAME,ses->game);
          start_session();
          if (ses->rip) {
               prfmlt(CHKBORD);
          }
          else {
               list_open_and_own();
          }
          enter_module();
          break;
     case TELECO:
          if (margc == 0) {
               show_company();
               prfmlt(TELECO);
               break;
          }
          if (sameas("YELL",margv[0]) && margc > 1) {
               send_to(TOALLTALK,ses->game);
               break;
          }
          if (ses->entering) {
               if (margc == 2 && sameas(margv[0],"RIPMOVE")) {
                    if (strlen(ses->moves) == 0) {
                         strcpy(ses->moves,margv[1]);
                    }
                    else {
                         strcat(ses->moves,spr(" %s",margv[1]));
                    }
                    prfmlt(RIPPMOV,ses->moves);
                    break;
               }
               if (margc == 1 && sameas(margv[0],"RIPDONE")) {
                    ses->entering=0;
                    prfmlt(DONRIP);
                    outmlt(usrnum);
                    clrmlt();
                    sprintf(input,"MOVE %s",ses->moves);
                    parsin();
                    if (margc < 3) {
                         prfmlt(NOTNUFF);
                         break;
                    }
                    if (make_move()) {
                         return(1);
                    }
                    break;
               }
               if (margc == 1 && sameas(margv[0],"RIPUNDO")) {
                    if (strlen(ses->moves) == 0) {
                         prfmlt(BEEP);
                         break;
                    }
                    if (strlen(ses->moves) == 2) {
                         memset(ses->moves,0,MOVESIZE);
#ifdef GCWINNT
                         prfmlt(RIPPMOV,ses->moves);
                         break;
#endif
                    }
#ifdef GCWINNT
                    ses->moves[strlen(ses->moves)-3]='\0';
#else
                    else {
                         ses->moves[strlen(ses->moves)-3]='\0';
                    }
#endif
                    prfmlt(RIPPMOV,ses->moves);
                    break;
               }
#ifdef GCWINNT
               send_to(TOGAMETALK,ses->game);
               break;
#endif
          }
          else {
               if (margc == 1) {
                    if (sameas(margv[0],"RIPMOVE") && ses->rip) {
                         prfmlt(RIPMOVE);
                         memset(ses->moves,0,MOVESIZE);
                         ses->entering=1;
                         break;
                    }
                    if (atoi(margv[0])) {
                         enter_game(atoi(margv[0]));
                         break;
                    }
                    if (sameas("LIST",margv[0])) {
                         list_own_games();
                         break;
                    }
                    if (sameas("NEXT",margv[0]) || sameas("N",margv[0])) {
                         next_game();
                         break;
                    }
                    if (sameas("HELP",margv[0]) || sameas("?",margv[0])) {
                         prfmlt(HELPME);
                         break;
                    }
                    if (sameas("HIGH",margv[0])) {
                         show_high_scores();
                         break;
                    }
                    if (sameas("OPEN",margv[0])) {
                         list_open_games();
                         break;
                    }
                    if (sameas("SCAN",margv[0])) {
                         scan_users();
                         break;
                    }
                    if (sameas("START",margv[0])) {
                         start_game();
                         break;
                    }
                    if (sameas("X",margv[0])) {
                         leave_module();
                         return(0);
                    }
               }
               if (margc == 2) {
                    if (sameas("HELP",margv[0]) && sameas("COMMANDS",margv[1])) {
                         prfmlt(HLPCMD);
                         break;
                    }
                    if (sameas("LIST",margv[0]) && sameas("ALL",margv[1])) {
                         list_all_games();
                         break;
                    }
               }
               if (ses->game) {
                    if (margc == 1) {
                         if (sameas("BOARD",margv[0]) || sameas("B",margv[0])) {
                              load_game(ses->game);
                              show_board(usrnum);
                              break;
                         }
                         if (sameas("DRAW",margv[0])) {
                              offer_draw();
                              break;
                         }
                         if (sameas("JOIN",margv[0])) {
                              join_game();
                              break;
                         }
                         if (sameas("RESIGN",margv[0])) {
                              resign_game();
                              break;
                         }
                    }
                    if (margc >= 3) {
                         if (sameas("MOVE",margv[0]) || sameas("M",margv[0])) {
                              if (make_move()) {
                                   return(1);
                              }
                              break;
                         }
                    }
               }
          }
          send_to(TOGAMETALK,ses->game);
          break;
     }
     pmlt("\33[35m");
     outmlt(usrnum);
     clrmlt();
     return(1);
}

void
checkers_hangup(void)             /* a user loses his connection           */
{
     setmbk(messages);
     if (usrptr->state == checkers_state) {
          prfmlt(ZAPPED,usaptr->userid);
          send_to(TOGAME,ses->game);
     }
}

void
checkers_finish(void)             /* shut the module down                  */
{
     dfaClose(game_file);
     dfaClose(score_file);
     clsmsg(messages);
}

void
claim_session(void)               /* reserve the users' volatile data      */
{
     dclvda(nterms*sizeof(struct session));
}

void
no_setup(void)                    /* nothing to do                         */
{
}

void
delete_old_games(void)            /* delete the games nobody plays         */
{
     dfaSetBlk(game_file);
     if (dfaQueryLO(0)) {
          do {
               dfaGetAbs(&game,dfaAbs(),0);
               delete_if_old();
          } while (dfaQueryNX());
     }
}

void
delete_if_old(void)               /* delete this game if it is too old     */
{
     int winner;

     if (cofdat(today())-cofdat(dcdate(game.last_date)) >= max_days) {
          dfaDelete();
          if (game.player[1].userid[0] != NOBODYCH) {
               winner=leader();
               if (winner == -1) {
                    add_score(game.player[0].userid,DRAWN);
                    add_score(game.player[1].userid,DRAWN);
               }
               else {
                    add_score(game.player[winner].userid,WON);
                    add_score(game.player[abs(winner-1)].userid,LOST);
               }
          }
     }
}

int
leader(void)                      /* who has more pieces?  -1 = neither    */
{
     /* Original: player 0 also wins when player 1 has more pieces. */
#ifdef GCWINNT
     if (game.player[0].pieces > game.player[1].pieces
      || game.player[0].pieces < game.player[1].pieces) {
#else
     if (game.player[0].pieces > game.player[1].pieces) {
          return(0);
     }
     if (game.player[0].pieces < game.player[1].pieces) {
#endif
          return(0);
     }
     return(-1);
}

void
add_score(                        /* count a finished game                 */
char *userid,
int result)                       /*   LOST, WON or DRAWN                  */
{
     dfaSetBlk(score_file);
     if (!dfaQueryEQ(userid,0)) {
          memset(&score,0,sizeof(struct score));
          strcpy(score.userid,userid);
          score.rating=0L;
          score.games=0L;
          score.won=0L;
          score.draw=0L;
          dfaInsert(&score);
     }
     dfaGetAbs(&score,dfaAbs(),0);
     score.games++;
     if (result == WON) {
          score.won++;
     }
     else if (result == DRAWN) {
          score.draw++;
     }
     if (score.won == 0L && score.draw == 0L) {
          score.rating=0L;
     }
     else {
          score.rating=(score.won*100L+score.draw*50L)/score.games;
     }
     dfaUpdate(&score);
     dfaSetBlk(game_file);
}

void
start_session(void)               /* the user has just come in             */
{
     ses->game=0;
     ses->entering=0;
     btumil(usrnum,150);
     if (ses->rip == 0) {
          btupmt(usrnum,':');
     }
}

void
send_to(                          /* send the multilingual text to others  */
int who,                          /*   TOGAME...                           */
#ifdef GCWINNT
SHORT number)                     /*   number of the game                  */
#else
int number)                       /*   number of the game                  */
#endif
{
     int i;
#ifdef GCWINNT
     GBOOL heard;
     GBOOL client;
#else
     int heard;
     int client;
#endif

     if (who == TOGAMETALK) {
          heard=0;
          rstrin();
          prfmlt(DISPLA,usaptr->userid,margv[0]);
     }
     if (who == TOALLTALK) {
          who=TOALL;
          heard=0;
          rstrin();
          prfmlt(YDISPLA,usaptr->userid,margv[1]);
     }
     pmlt("\33[35m");
     for (i=0 ; i < nterms ; i++) {
          switch (who) {
          case TOGAME:
               if (is_in_game(i,number) && usrnum != i) {
                    outmlt(i);
               }
               break;
          case TOGAMETALK:
               if (is_in_game(i,number) && usrnum != i) {
                    heard=1;
                    outmlt(i);
               }
               break;
          case TOWHOLEGAME:
               if (is_in_game(i,number)) {
                    outmlt(i);
               }
               break;
          case TOALL:
               if (usroff(i)->state == checkers_state && usrnum != i
                && usroff(i)->substt == TELECO) {
                    heard=1;
                    outmlt(i);
               }
               break;
          case TOTHIRD:
               if (is_in_game(i,number) && othusn != i && usrnum != i) {
                    outmlt(i);
               }
               break;
          case TOOTHER:
               if (othusn == i) {
                    outmlt(i);
               }
               break;
          }
     }
     client=send_clients(who,number);
     clrmlt();
     if (who == TOGAMETALK) {
          if (heard == 0 && client == 0) {
               prfmlt(ONYHRE);
          }
          else {
               prfmlt(MESENT);
          }
     }
     else if (who == TOALL) {
          if (heard == 0 && client == 0) {
               prfmlt(ONYGAM);
          }
          else {
               prfmlt(YLSENT);
          }
     }
}

#ifdef GCWINNT
SHORT
#else
int
#endif
is_in_game(                       /* is this terminal user in this game?   */
int usn,
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
#ifdef GCWINNT
     return(!(usroff(usn)->flags&ISGCSU)
         && usroff(usn)->state == checkers_state
         && usroff(usn)->substt == TELECO
         && othses(usn)->game == number);
#else
     if (!(usroff(usn)->flags&ISGCSU)
      && usroff(usn)->state == checkers_state
      && usroff(usn)->substt == TELECO
      && othses(usn)->game == number) {
          return(1);
     }
     return(0);
#endif
}

void
show_company(void)                /* who else is in this user's game       */
{
     int count=0;
     int i;

     for (i=0 ; i < nterms ; i++) {
          othuap=uacoff(i);
          if (usrnum != i && is_in_game(i,ses->game)) {
               count++;
               if (count > 1) {
                    prfmlt(WHOHR2,othuap->userid);
               }
               else {
                    prfmlt(WHOHR1,ses->game,othuap->userid);
               }
          }
          else if ((usroff(i)->flags&ISGCSU) && client_game[i] == ses->game) {
               count++;
               if (count > 1) {
                    prfmlt(WHOHR2,othuap->userid);
               }
               else {
                    prfmlt(WHOHR1,ses->game,othuap->userid);
               }
          }
     }
     if (count == 0) {
          prfmlt(ONYHRE);
     }
     else {
          prfmlt(PERIOD);
     }
}

void
leave_module(void)                /* the user goes back to the menu        */
{
     prfmlt(EXTUSR,usaptr->userid);
     send_to(TOGAME,ses->game);
     prfmlt(EXITIN);
     ses->game=0;
     btupmt(usrnum,'\0');
     outmlt(usrnum);
}

void
enter_module(void)                /* welcome the user                      */
{
     prfmlt(WELCOM);
     show_company();
     prfmlt(usrptr->substt=TELECO);
}

void
list_open_games(void)             /* list the games without an opponent    */
{
#ifdef GCWINNT
     GBOOL found=0;
#else
     int found=0;
#endif
     int last;
     int i;

     dfaSetBlk(game_file);
     btupmt(usrnum,'\0');
     prfmlt(RIPHDR);
     prfmlt(SHOOPN);
     if (dfaAcqHI(&game,0)) {
          last=game.number;
          for (i=0 ; i < last+1 ; i++) {
               if (dfaAcqEQ(&game,&i,0) && game.joined == 0) {
                    found=1;
                    show_game_line();
               }
          }
          if (found == 0) {
               prfmlt(NOOGAM);
          }
     }
     else {
          prfmlt(NOOGAM);
     }
     if (ses->rip == 0) {
          btupmt(usrnum,':');
     }
     prfmlt(RIPEDR);
}

void
list_own_games(void)              /* list the games of this user           */
{
#ifdef GCWINNT
     GBOOL found=0;
#else
     int found=0;
#endif
     int last;
     int i;

     dfaSetBlk(game_file);
     btupmt(usrnum,'\0');
     prfmlt(RIPHDR);
     prfmlt(SHOYOR);
     if (dfaAcqHI(&game,0)) {
          last=game.number;
          for (i=0 ; i < last+1 ; i++) {
               if (dfaAcqEQ(&game,&i,0) && is_player(usaptr->userid)) {
                    found=1;
                    show_game_line();
               }
          }
          if (found == 0) {
               prfmlt(NOYGAM);
          }
     }
     else {
          prfmlt(NOYGAM);
     }
     if (ses->rip == 0) {
          btupmt(usrnum,':');
     }
     prfmlt(RIPEDR);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
is_player(                        /* does this user play in the game?      */
char *userid)
{
#ifdef GCWINNT
     return(sameas(userid,game.player[0].userid)
         || sameas(userid,game.player[1].userid));
#else
     if (sameas(userid,game.player[0].userid)
      || sameas(userid,game.player[1].userid)) {
          return(1);
     }
     return(0);
#endif
}

void
start_game(void)                  /* start a new game and enter it         */
{
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif

     number=free_number();
     new_game(number);
     prfmlt(JUSSTA,usaptr->userid,number);
     send_to(TOGAME,ses->game);
     prfmsg(NEWGAM,number);
     outprf(usrnum);
     clrprf();
     enter_game(number);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
free_number(void)                 /* the first game number not in use      */
{
#ifdef GCWINNT
     SHORT number=1;
#else
     int number=1;
#endif

     dfaSetBlk(game_file);
     while (dfaQueryEQ(&number,0)) {
          number++;
     }
     return(number);
}

void
new_game(                         /* store a new game                      */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     dfaSetBlk(game_file);
     memset(&game,0,sizeof(struct game));
     game.number=number;
     game.joined=0;
     game.player[0].pieces=FIRSTPIECES;
     game.player[1].pieces=FIRSTPIECES;
     game.player[0].kings=0;
     game.player[1].kings=0;
     game.player[0].draw=0;
     game.player[1].draw=0;
     strcpy(game.player[0].userid,usaptr->userid);
     strcpy(game.player[1].userid,NOBODY);
     strcpy(game.turn,usaptr->userid);
     strcpy(game.last_date,ncdate(today()));
     strcpy(game.last_move,"START OF GAME");
     place_red();
     place_black();
     dfaInsert(&game);
}

void
show_game_line(void)              /* one line of a list of games           */
{
     outmlt(usrnum);
     clrmlt();
     prfmlt(PRNGAM,game.number,game.player[0].userid,game.player[1].userid);
     if (game.over) {
          prfmlt(PRNOVR);
     }
     else if (sameas(game.turn,usaptr->userid)) {
          prfmlt(PRNYTRN);
     }
     else if (game.joined == 0) {
          prfmlt(PRNOPN);
     }
     else {
          prfmlt(PRNOTRN,game.turn);
     }
}

void
enter_game(                       /* the user turns to this game           */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     if (ses->game == number) {
          prfmlt(ALRGAM,ses->game);
     }
     else if (is_game(number)) {
          prfmlt(UCHANG,usaptr->userid,number);
          send_to(TOGAME,ses->game);
          ses->game=number;
          load_game(ses->game);
          show_board(usrnum);
          outmlt(usrnum);
          clrmlt();
          prfmlt(CCHANG,usaptr->userid);
          send_to(TOGAME,ses->game);
          prfmlt(TCHANG,ses->game);
          show_company();
          if (is_player(usaptr->userid)) {
               me=side_of(usaptr->userid);
               other=abs(me-1);
               if (game.player[other].draw) {
                    prfmlt(HEDRAW,game.player[other].userid);
               }
          }
     }
     else {
          prfmlt(NOTVAL);
     }
}

#ifdef GCWINNT
SHORT
#else
int
#endif
is_game(                          /* is there a game of this number?       */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     dfaSetBlk(game_file);
     return(dfaQueryEQ(&number,0));
}

void
list_all_games(void)              /* list every game                       */
{
#ifdef GCWINNT
     SHORT last;
     SHORT i;
#else
     int last;
     int i;
#endif

     dfaSetBlk(game_file);
     btupmt(usrnum,'\0');
     prfmlt(SHOALL);
     if (dfaAcqHI(&game,0)) {
          last=game.number;
          for (i=0 ; i < last+1 ; i++) {
               if (dfaAcqEQ(&game,&i,0)) {
                    show_game_line();
               }
          }
     }
     else {
          prfmlt(NOGAME);
     }
     if (ses->rip == 0) {
          btupmt(usrnum,':');
     }
}

int
side_of(                          /* 0 or 1, or -1 = not a player          */
char *userid)
{
     if (sameas(userid,game.player[0].userid)) {
          return(0);
     }
     if (sameas(userid,game.player[1].userid)) {
          return(1);
     }
     return(-1);
}

void
join_game(void)                   /* the user becomes the second player    */
{
     load_game(ses->game);
     if (is_player(usaptr->userid)) {
          prfmlt(INGAME);
     }
     else if (game.joined) {
          prfmlt(CNTJOI);
     }
     else if (game.over) {
          prfmlt(GAMOVR);
     }
     else {
          stzcpy(game.player[1].userid,usaptr->userid,UIDSIZ);
          game.joined=1;
          if (game.turn[0] == NOBODYCH) {
               stzcpy(game.turn,usaptr->userid,UIDSIZ);
          }
          save_game(ses->game);
          prfmlt(HEJOIN,usaptr->userid);
          send_to(TOGAME,ses->game);
          prfmlt(YOJOIN);
          update_clients(&game);
     }
}

void
load_game(                        /* read a game into the record           */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     dfaSetBlk(game_file);
     dfaAcqEQ(&game,&number,0);
}

void
delete_game(                      /* not used                              */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     dfaSetBlk(game_file);
     if (dfaAcqEQ(NULL,&number,0)) {
          dfaDelete();
     }
}

void
save_game(                        /* write the record back                 */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     dfaSetBlk(game_file);
     if (dfaAcqEQ(NULL,&number,0)) {
          dfaUpdate(&game);
     }
}

void
place_black(void)                 /* the pieces of player 0                */
{
     set_square(7,0,BLACK);
     set_square(6,1,BLACK);
     set_square(5,0,BLACK);
     set_square(7,2,BLACK);
     set_square(6,3,BLACK);
     set_square(5,2,BLACK);
     set_square(7,4,BLACK);
     set_square(6,5,BLACK);
     set_square(5,4,BLACK);
     set_square(7,6,BLACK);
     set_square(6,7,BLACK);
     set_square(5,6,BLACK);
}

void
set_square(                       /* put a piece on the board              */
int row,
int col,
int piece)
{
     game.board[row][col]=piece;
}

void
place_red(void)                   /* the pieces of player 1                */
{
     set_square(0,1,RED);
     set_square(1,0,RED);
     set_square(2,1,RED);
     set_square(0,3,RED);
     set_square(1,2,RED);
     set_square(2,3,RED);
     set_square(0,5,RED);
     set_square(1,4,RED);
     set_square(2,5,RED);
     set_square(0,7,RED);
     set_square(1,6,RED);
     set_square(2,7,RED);
}

void
scan_users(void)                  /* list the users and their games        */
{
     int i;

     prfmlt(SCANAL);
     for (i=0 ; i < nterms ; i++) {
          othuap=uacoff(i);
          if (usroff(i)->state == checkers_state
           && usroff(i)->substt == TELECO) {
               prfmlt(SCAHR,othuap->userid,othses(i)->game);
          }
          else if ((usroff(i)->flags&ISGCSU) && client_game[i]) {
               prfmlt(SCAHR,othuap->userid,client_game[i]);
          }
     }
     prfmlt(ENDING);
}

void
show_board(                       /* show the board to a user              */
int usn)
{
     int row;
     int col;
     int half_row;
     int half_col;

     btupmt(usn,'\0');
     if (usrnum != usn) {
          pmlt("\n");
     }
     othuap=uacoff(usn);
     if (othses(usn)->rip) {
          for (row=0 ; row < BOARDSIZE ; row++) {
               for (col=0 ; col < BOARDSIZE ; col++) {
                    draw_square(row,col,game.board[row][col]);
               }
          }
          prfmlt(RIPRNAME,game.player[1].userid);
          prfmlt(RIPBNAME,game.player[0].userid);
          prfmlt(RIPGAME,game.number);
          prfmlt(RIPLDAT,game.last_date);
          prfmlt(RIPLMOVE,move_text(game.last_move));
          if (sameas(game.turn,game.player[0].userid)) {
               prfmlt(RIPBTURN);
          }
          else {
               prfmlt(RIPRTURN);
          }
     }
     else if (othuap->ansifl&ANSON) {
          prfmlt(TOPLIN);
          for (row=0 ; row < BOARDSIZE ; row++) {
               half_row=(row+2)/2;
               prfmlt(LSIDE);
               for (col=0 ; col < BOARDSIZE ; col++) {
                    half_col=(col+2)/2;
                    if (half_row*2 == row+2) {
                         if (half_col*2 == col+2) {
                              prfmlt(BLNWHIT);
                         }
                         else if (game.board[row][col] == EMPTY) {
                              prfmlt(BLNBLAT);
                         }
                         else if (game.board[row][col] == BLACK) {
                              prfmlt(PICBLAT,32);
                         }
                         else if (game.board[row][col] == RED) {
                              prfmlt(PICBLAT,36);
                         }
                         else if (game.board[row][col] == BLACKKING) {
                              prfmlt(PICBLKT,32);
                         }
                         else {
                              prfmlt(PICBLKT,36);
                         }
                    }
                    else {
                         if (half_col*2 != col+2) {
                              prfmlt(BLNWHIT);
                         }
                         else if (game.board[row][col] == EMPTY) {
                              prfmlt(BLNBLAT);
                         }
                         else if (game.board[row][col] == BLACK) {
                              prfmlt(PICBLAT,32);
                         }
                         else if (game.board[row][col] == RED) {
                              prfmlt(PICBLAT,36);
                         }
                         else if (game.board[row][col] == BLACKKING) {
                              prfmlt(PICBLKT,32);
                         }
                         else {
                              prfmlt(PICBLKT,36);
                         }
                    }
               }
               prfmlt(RSIDE,' ');
               switch (row) {
               case 3:
                    prfmlt(PLAYBOA);
                    break;
               case 4:
                    prfmlt(BPLAY2,game.player[1].userid,
                           game.player[1].pieces,game.player[1].kings);
                    break;
               case 5:
                    prfmlt(WHOTRN,game.turn);
                    break;
               case 6:
                    prfmlt(LASDAT,game.last_date);
                    break;
               default:
                    prfmlt(RETURN);
                    break;
               }
               prfmlt(LSIDE);
               for (col=0 ; col < BOARDSIZE ; col++) {
                    half_col=(col+2)/2;
                    if (half_row*2 == row+2) {
                         if (half_col*2 == col+2) {
                              prfmlt(BLNWHIB);
                         }
                         else if (game.board[row][col] == EMPTY) {
                              prfmlt(BLNBLAT);
                         }
                         else if (game.board[row][col] == BLACK) {
                              prfmlt(PICBLAB,32);
                         }
                         else if (game.board[row][col] == RED) {
                              prfmlt(PICBLAB,36);
                         }
                         else if (game.board[row][col] == BLACKKING) {
                              prfmlt(PICBLKB,32);
                         }
                         else {
                              prfmlt(PICBLKB,36);
                         }
                    }
                    else {
                         if (half_col*2 != col+2) {
                              prfmlt(BLNWHIB);
                         }
                         else if (game.board[row][col] == EMPTY) {
                              prfmlt(BLNBLAT);
                         }
                         else if (game.board[row][col] == BLACK) {
                              prfmlt(PICBLAB,32);
                         }
                         else if (game.board[row][col] == RED) {
                              prfmlt(PICBLAB,36);
                         }
                         else if (game.board[row][col] == BLACKKING) {
                              prfmlt(PICBLKB,32);
                         }
                         else {
                              prfmlt(PICBLKB,36);
                         }
                    }
               }
               prfmlt(RSIDE,row+'A');
               switch (row) {
               case 0:
                    prfmlt(BGNUM,game.number);
                    break;
               case 2:
                    prfmlt(BPLAYER);
                    break;
               case 3:
                    prfmlt(BPLAY1,game.player[0].userid,
                           game.player[0].pieces,game.player[0].kings);
                    break;
               case 6:
                    prfmlt(LASMOV,move_text(game.last_move));
                    break;
               default:
                    prfmlt(RETURN);
                    break;
               }
               outmlt(usn);
               clrmlt();
          }
          prfmlt(BOTLIN);
     }
     else {
          prfmlt(TIPLIN);
          prfmlt(ENDING);
          for (row=0 ; row < BOARDSIZE ; row++) {
               prfmlt(SIDE);
               for (col=0 ; col < BOARDSIZE ; col++) {
                    if (game.board[row][col] == EMPTY) {
                         prfmlt(BLNA);
                    }
                    else if (game.board[row][col] == BLACK) {
                         prfmlt(BLAK);
                    }
                    else if (game.board[row][col] == RED) {
                         prfmlt(WHIT);
                    }
                    else if (game.board[row][col] == BLACKKING) {
                         prfmlt(BLAKK);
                    }
                    else {
                         prfmlt(WHITK);
                    }
                    prfmlt(SIDE);
               }
               prfmlt(LETT,row+'A');
               switch (row) {
               case 3:
                    prfmlt(PLAYBOA);
                    break;
               case 4:
                    prfmlt(BPLAY2,game.player[1].userid,
                           game.player[1].pieces,game.player[1].kings);
                    break;
               case 5:
                    prfmlt(WHOTRN,game.turn);
                    break;
               case 6:
                    prfmlt(LASDAT,game.last_date);
                    break;
               default:
                    pmlt("\n");
                    break;
               }
               prfmlt(TIPLIN);
               prfmlt(LETT,' ');
               switch (row) {
               case 0:
                    prfmlt(BGNUM,game.number);
                    break;
               case 2:
                    prfmlt(BPLAYER);
                    break;
               case 3:
                    prfmlt(BPLAY1,game.player[0].userid,
                           game.player[0].pieces,game.player[0].kings);
                    break;
               case 6:
                    prfmlt(LASMOV,move_text(game.last_move));
                    break;
               default:
                    pmlt("\n");
                    break;
               }
               outmlt(usn);
               clrmlt();
          }
          prfmlt(NUMBER);
     }
     if (ses->rip == 0) {
          btupmt(usn,':');
     }
}

#ifdef GCWINNT
SHORT
#else
int
#endif
make_move(void)                   /* the MOVE command; 1 = the move counts */
{
     int i;
     int needed;
     int jumps=0;
     int result;

     is_long_jump=0;
     has_moved=0;
     pieces_taken=0;
     kings_taken=0;
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmlt(NOTGAM);
          return(0);
     }
     if (!sameas(game.turn,usaptr->userid)) {
          prfmlt(NOTTRN);
          return(0);
     }
     if (game.over) {
          prfmlt(GAMOVR);
          return(0);
     }
     needed=longest_jump(side_of(usaptr->userid));
     load_game(ses->game);
#ifdef GCWINNT
     /* Original: old_board has ints, game.board has shorts, so the squares do */
     /* not match, and update_rip_boards() redraws too many or too few.       */
     memcpy(old_board,game.board,sizeof(game.board));
#else
     memcpy(old_board,game.board,sizeof(old_board));
#endif
     for (i=1 ; i < margc-1 ; i++) {
          is_jump=0;
          if (!is_square(margv[i]) || !is_square(margv[i+1])) {
               prfmlt(INVINP);
               return(0);
          }
          if (!check_move(i)) {
               prfmlt(INVMOV);
               return(0);
          }
          if (is_jump || is_long_jump) {
               jumps++;
          }
          move_piece();
          last_row=to_row;
          last_col=to_col;
          has_moved=1;
     }
     if (me == 0) {
#ifdef GCWINNT
          if (to_row == 'A') {
               if (game.board[to_row-'A'][to_col-'0'] != KINGOF(me)) {
                    game.board[to_row-'A'][to_col-'0']=KINGOF(me);
                    game.player[me].kings++;
               }
#else
          if (to_row == 'A'
           && game.board[to_row-'A'][to_col-'0'] != KINGOF(me)) {
               game.board[to_row-'A'][to_col-'0']=KINGOF(me);
               game.player[me].kings++;
#endif
          }
     }
     else {
#ifdef GCWINNT
          if (to_row == 'H') {
               if (game.board[to_row-'A'][to_col-'0'] != KINGOF(me)) {
                    game.board[to_row-'A'][to_col-'0']=KINGOF(me);
                    game.player[me].kings++;
               }
#else
          if (to_row == 'H'
           && game.board[to_row-'A'][to_col-'0'] != KINGOF(me)) {
               game.board[to_row-'A'][to_col-'0']=KINGOF(me);
               game.player[me].kings++;
#endif
          }
     }
     if (jumps != needed) {
          prfmlt(JUMTAK,needed);
          return(0);
     }
     store_move_text();
     stzcpy(game.turn,game.player[other].userid,UIDSIZ);
     game.player[other].draw=0;
     for (i=0 ; i < nterms ; i++) {
          if (is_in_game(i,ses->game) && othses(i)->rip == 0) {
               show_board(i);
               outmlt(i);
          }
     }
     update_rip_boards();
     announce_move();
     if (!(usrptr->flags&ISGCSU)) {
          prfmlt(MOVACC);
          outmlt(usrnum);
          clrmlt();
     }
     if (is_game_over() == 0) {
          tell_turn();
     }
     else {
          result=is_game_over();
          if (result == -1) {
               prfmlt(DRAW);
               send_to(TOGAME,ses->game);
               prfmlt(DRAWY);
               /* Original: counts the draw twice for player 0. */
               add_score(game.player[0].userid,DRAWN);
               add_score(game.player[0].userid,DRAWN);
          }
          else {
               prfmlt(HEWIN,usaptr->userid);
               send_to(TOGAME,ses->game);
               prfmlt(YOUWIN);
               add_score(game.player[me].userid,WON);
               add_score(game.player[other].userid,LOST);
          }
          game.over=1;
     }
     update_clients(&game);
     save_game(ses->game);
     return(1);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
is_square(                        /* is this the name of a square, "A0"?   */
char *text)
{
     char row;
     char col;

     row=toupper(text[0]);
     col=text[1];
#ifdef GCWINNT
     return(strlen(text) == 2 && row >= 'A' && row <= 'H' && isdigit(col));
#else
     if (strlen(text) == 2 && row >= 'A' && row <= 'H' && isdigit(col)) {
          return(1);
     }
     return(0);
#endif
}

#ifdef GCWINNT
SHORT
#else
int
#endif
check_move(                       /* may the piece go from word i to i+1?  */
int i)
{
     from_row=toupper(margv[i][0]);
     to_row=toupper(margv[i+1][0]);
     from_col=margv[i][1];
     to_col=margv[i+1][1];
     me=side_of(usaptr->userid);
     other=abs(me-1);
     if (to_row == from_row) {
          return(0);
     }
     if (abs(to_row-from_row) != abs(to_col-from_col)) {
          return(0);
     }
     if (has_moved) {
#ifdef GCWINNT
          if (from_row != last_row || from_col != last_col) {
               return(0);
          }
          if (abs(to_row-from_row) == 1) {
#else
          if (from_row != last_row || from_col != last_col
           || abs(to_row-from_row) == 1) {
#endif
               return(0);
          }
     }
     if (game.board[from_row-'A'][from_col-'0'] != PIECEOF(me)
      && game.board[from_row-'A'][from_col-'0'] != KINGOF(me)) {
          return(0);
     }
     if (game.board[to_row-'A'][to_col-'0'] != EMPTY) {
          return(0);
     }
     if (game.board[from_row-'A'][from_col-'0'] == PIECEOF(me)) {
          if (abs(to_row-from_row) > 2) {
               return(0);
          }
          if (abs(to_row-from_row) == 1) {
               if (me == 0) {
                    if (to_row > from_row) {
                         return(0);
                    }
#ifndef GCWINNT
                    return(1);
#endif
               }
#ifdef GCWINNT
               else {
                    if (to_row < from_row) {
                         return(0);
                    }
               }
          }
          else {
               is_jump=1;
               jump_row=(from_row+to_row)/2;
               jump_col=(from_col+to_col)/2;
               if (PIECEOF(abs(me-1)) != game.board[jump_row-'A'][jump_col-'0']
                && KINGOF(abs(me-1)) != game.board[jump_row-'A'][jump_col-'0']) {
#else
               if (to_row < from_row) {
#endif
                    return(0);
               }
#ifndef GCWINNT
               return(1);
#endif
          }
#ifdef GCWINNT
     }
     else {
          if (!check_king()) {
#else
          is_jump=1;
          jump_row=(from_row+to_row)/2;
          jump_col=(from_col+to_col)/2;
          if (PIECEOF(abs(me-1)) != game.board[jump_row-'A'][jump_col-'0']
           && KINGOF(abs(me-1)) != game.board[jump_row-'A'][jump_col-'0']) {
#endif
               return(0);
          }
#ifndef GCWINNT
          return(1);
     }
     if (!check_king()) {
          return(0);
#endif
     }
     return(1);
}

void
move_piece(void)                  /* make the step that was checked        */
{
     game.board[to_row-'A'][to_col-'0']=game.board[from_row-'A'][from_col-'0'];
     game.board[from_row-'A'][from_col-'0']=EMPTY;
     if (game.board[to_row-'A'][to_col-'0'] == PIECEOF(me)) {
          if (abs(from_row-to_row) != 1) {
               game.player[other].pieces--;
               pieces_taken++;
               if (game.board[jump_row-'A'][jump_col-'0'] > 5) {
                    game.player[other].kings--;
                    kings_taken++;
               }
               game.board[jump_row-'A'][jump_col-'0']=EMPTY;
          }
     }
     else {
          take_long_jump();
     }
}

void
tell_turn(void)                   /* tell everybody whose turn it is now   */
{
     if (!onsys(game.turn)) {
          prfmlt(NXTTRN,game.turn);
          if (sameas(game.player[other].userid,game.player[0].userid)) {
               prfmlt(RIPBTURN);
          }
          else {
               prfmlt(RIPRTURN);
          }
          send_to(TOWHOLEGAME,ses->game);
     }
     else {
          prfmlt(NXTTRN,game.turn);
          send_to(TOTHIRD,ses->game);
          if (((othusp->flags&ISGCSU) && client_game[othusn] == ses->game)
           || (!(othusp->flags&ISGCSU) && othses(othusn)->game == ses->game)) {
               prfmlt(YOUTRN);
               send_to(TOOTHER,ses->game);
          }
          else {
               prfmlt(YOUTRNO,game.number);
               injoth();
          }
     }
}

#ifdef GCWINNT
SHORT
#else
int
#endif
check_king(void)                  /* may the king make this step?          */
{
#ifdef GCWINNT
     GBOOL found=0;
#else
     int found=0;
#endif
     int row;
     int col;
     int direction;

     from_row=from_row-'A';
     to_row=to_row-'A';
     from_col=from_col-'0';
     to_col=to_col-'0';
     if (to_row > from_row && to_col > from_col) {
          direction=DOWNRIGHT;
     }
     else if (to_row > from_row && to_col < from_col) {
          direction=DOWNLEFT;
     }
     else if (to_row < from_row && to_col < from_col) {
          direction=UPLEFT;
     }
     else if (to_row < from_row && to_col > from_col) {
          direction=UPRIGHT;
     }
     switch (direction) {
     case DOWNRIGHT:
          for (row=from_row+1,col=from_col+1 ; to_row != row ; row++,col++) {
               if (game.board[row][col] != EMPTY) {
                    if (found) {
                         return(0);
                    }
                    long_row=row;
                    long_col=col;
                    found=1;
               }
          }
          if (game.board[to_row][to_col] != EMPTY) {
               return(0);
          }
          if (found) {
               is_long_jump=1;
          }
          break;
     case DOWNLEFT:
          for (row=from_row+1,col=from_col-1 ; to_row != row ; row++,col--) {
               if (game.board[row][col] != EMPTY) {
                    if (found) {
                         return(0);
                    }
                    found=1;
                    long_row=row;
                    long_col=col;
               }
          }
          if (game.board[to_row][to_col] != EMPTY) {
               return(0);
          }
          if (found) {
               is_long_jump=1;
          }
          break;
     case UPLEFT:
          for (row=from_row-1,col=from_col-1 ; to_row != row ; row--,col--) {
               if (game.board[row][col] != EMPTY) {
                    if (found) {
                         return(0);
                    }
                    found=1;
                    long_row=row;
                    long_col=col;
               }
          }
          if (game.board[to_row][to_col] != EMPTY) {
               return(0);
          }
          if (found) {
               is_long_jump=1;
          }
          break;
     case UPRIGHT:
          for (row=from_row-1,col=from_col+1 ; to_row != row ; row--,col++) {
               if (game.board[row][col] != EMPTY) {
                    if (found) {
                         return(0);
                    }
                    found=1;
                    long_row=row;
                    long_col=col;
               }
          }
          if (game.board[to_row][to_col] != EMPTY) {
               return(0);
          }
          if (found) {
               is_long_jump=1;
          }
          break;
     }
     if (has_moved && is_long_jump == 0) {
          return(0);
     }
     from_row=from_row+'A';
     to_row=to_row+'A';
     from_col=from_col+'0';
     to_col=to_col+'0';
     return(1);
}

void
take_long_jump(void)              /* take the piece the king jumped        */
{
     from_row=from_row-'A';
     to_row=to_row-'A';
     from_col=from_col-'0';
     to_col=to_col-'0';
     if (is_long_jump) {
          game.player[other].pieces--;
          pieces_taken++;
          if (game.board[long_row][long_col] > 9) {
               game.player[other].kings--;
               kings_taken++;
          }
          game.board[long_row][long_col]=EMPTY;
     }
     is_long_jump=0;
     from_row=from_row+'A';
     to_row=to_row+'A';
     from_col=from_col+'0';
     to_col=to_col+'0';
}

void
announce_move(void)               /* tell the others what was played       */
{
     int i;
     char moves[MOVESIZE];
     char word[20];

     memset(moves,0,sizeof(moves));
     stlcpy(word,first_line(stpans(getmsg(MOVTO))),sizeof(word));
     for (i=1 ; i < margc ; i++) {
          if (i == 1) {
               strcat(moves,margv[i]);
          }
          else if (margc-1 == i) {
               stlcat(moves,word,sizeof(moves));
               stlcat(moves,margv[i],sizeof(moves));
               stlcat(moves,".\n",sizeof(moves));
          }
          else {
               stlcat(moves,word,sizeof(moves));
               stlcat(moves,margv[i],sizeof(moves));
          }
     }
     stlcpy(word,first_line(stpans(getmsg(usaptr->sex == 'M' ? MOVHE : MOVSHE))),
            sizeof(word));
     prfmlt(JUSMOV,usaptr->userid);
     pmlt("%s",moves);
     if (pieces_taken) {
          prfmlt(JUSTOK,word,pieces_taken,kings_taken);
     }
     send_to(TOGAME,ses->game);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
any_move(                         /* can this side move at all?            */
int side)
{
     int row;
     int col;

     for (row=0 ; row < BOARDSIZE ; row++) {
          for (col=0 ; col < BOARDSIZE ; col++) {
               if (game.board[row][col] == PIECEOF(side)
                || game.board[row][col] == KINGOF(side)) {
                    if (can_move(row,col,side)) {
                         return(1);
                    }
               }
          }
     }
     return(0);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
can_move(                         /* can the piece on this square move?    */
int row,
int col,
int side)
{
     switch (side) {
     case 0:
          if (can_go(row,col,side,UPLEFT) || can_go(row,col,side,UPRIGHT)) {
               return(1);
          }
          if (game.board[row][col] == BLACKKING) {
               if (can_go(row,col,side,DOWNRIGHT)
                || can_go(row,col,side,DOWNLEFT)) {
                    return(1);
               }
          }
          else {
#ifdef GCWINNT
               if ((can_go(row,col,side,DOWNRIGHT) && must_jump)
                || (can_go(row,col,side,DOWNLEFT) && must_jump)) {
#else
               if (can_go(row,col,side,DOWNRIGHT) && must_jump) {
                    return(1);
               }
               if (can_go(row,col,side,DOWNLEFT) && must_jump) {
#endif
                    return(1);
               }
          }
          break;
     case 1:
          if (can_go(row,col,side,DOWNRIGHT)
           || can_go(row,col,side,DOWNLEFT)) {
               return(1);
          }
          if (game.board[row][col] == REDKING) {
               if (can_go(row,col,side,UPLEFT)
                || can_go(row,col,side,UPRIGHT)) {
                    return(1);
               }
          }
          else {
#ifdef GCWINNT
               if ((can_go(row,col,side,UPLEFT) && must_jump)
                || (can_go(row,col,side,UPRIGHT) && must_jump)) {
#else
               if (can_go(row,col,side,UPLEFT) && must_jump) {
                    return(1);
               }
               if (can_go(row,col,side,UPRIGHT) && must_jump) {
#endif
                    return(1);
               }
          }
          break;
     }
     return(0);
}

#ifdef GCWINNT
SHORT
#else
int
#endif
can_go(                           /* can it move or jump this way?         */
int row,
int col,
int side,
int direction)
{
     must_jump=0;
     switch (direction) {
     case DOWNRIGHT:
          if (row+1 > 7 || col+1 > 7) {
               return(0);
          }
          if (game.board[row+1][col+1] == EMPTY) {
               return(1);
          }
          if (game.board[row+1][col+1] == PIECEOF(side)
           || game.board[row+1][col+1] == KINGOF(side)
           || row+2 > 7 || col+2 > 7) {
               return(0);
          }
          must_jump=1;
          if (game.board[row+2][col+2] == EMPTY) {
               return(1);
          }
          break;
     case DOWNLEFT:
          if (row+1 > 7 || col-1 < 0) {
               return(0);
          }
          if (game.board[row+1][col-1] == EMPTY) {
               return(1);
          }
          if (game.board[row+1][col-1] == PIECEOF(side)
           || game.board[row+1][col-1] == KINGOF(side)
           || row+2 > 7 || col-2 < 0) {
               return(0);
          }
          must_jump=1;
          if (game.board[row+2][col-2] == EMPTY) {
               return(1);
          }
          break;
     case UPLEFT:
          if (row-1 < 0 || col-1 < 0) {
               return(0);
          }
          if (game.board[row-1][col-1] == EMPTY) {
               return(1);
          }
          if (game.board[row-1][col-1] == PIECEOF(side)
           || game.board[row-1][col-1] == KINGOF(side)
           || row-2 < 0 || col-2 < 0) {
               return(0);
          }
          must_jump=1;
          if (game.board[row-2][col-2] == EMPTY) {
               return(1);
          }
          break;
     case UPRIGHT:
          if (row-1 < 0 || col+1 > 7) {
               return(0);
          }
          if (game.board[row-1][col+1] == EMPTY) {
               return(1);
          }
          if (game.board[row-1][col+1] == PIECEOF(side)
           || game.board[row-1][col+1] == KINGOF(side)
           || row-2 < 0 || col+2 > 7) {
               return(0);
          }
          must_jump=1;
          if (game.board[row-2][col+2] == EMPTY) {
               return(1);
          }
          break;
     }
     must_jump=0;
     return(0);
}

int
is_game_over(void)                /* 0 = no, 1 = won, -1 = a draw          */
{
     if (game.player[0].pieces == 0 || game.player[1].pieces == 0) {
          return(1);
     }
     if (!any_move(other) && !any_move(me)) {
          return(-1);
     }
     if (!any_move(other)) {
          return(1);
     }
     return(0);
}

int
longest_jump(                     /* most pieces this side can take        */
int side)
{
     int row;
     int col;
     int longest=0;
     int count;

     load_game(ses->game);
     for (row=0 ; row < BOARDSIZE ; row++) {
          for (col=0 ; col < BOARDSIZE ; col++) {
               if (game.board[row][col] == PIECEOF(side)) {
                    count=piece_jumps(row,col,side);
                    if (count > longest) {
                         longest=count;
                    }
               }
               else if (game.board[row][col] == KINGOF(side)) {
                    count=king_jumps(row,col,side);
                    if (count > longest) {
                         longest=count;
                    }
               }
          }
     }
     return(longest);
}

int
piece_jumps(                      /* most pieces this piece can take       */
int startrow,
int startcol,
int side)
{
     int depth=1;
     int count=0;
     int longest=0;
     int direction;
     int i;
     int row[MAXDEPTH];
     int col[MAXDEPTH];
     int tried[MAXDEPTH][DIRECTIONS];

     row[0]=startrow;
     col[0]=startcol;
     tried[0][0]=0;
     tried[0][1]=0;
     tried[0][2]=0;
     tried[0][3]=0;
again:
     for (direction=0 ; direction < DIRECTIONS ; direction++) {
          if (tried[depth-1][direction] == 0) {
               tried[depth-1][direction]=1;
               if (try_jump(row[depth-1],col[depth-1],side,direction,count)) {
                    row[depth]=landing_row(direction,count);
                    col[depth]=landing_col(direction,count);
                    game.board[row[depth]][col[depth]]=
                         game.board[row[depth-1]][col[depth-1]];
                    game.board[row[depth-1]][col[depth-1]]=EMPTY;
                    outmlt(usrnum);
                    for (i=0 ; i < DIRECTIONS ; i++) {
                         tried[depth][i]=0;
                    }
                    depth++;
                    count++;
                    if (count > longest) {
                         longest=count;
                    }
                    goto again;
               }
          }
     }
     if (depth == 1) {
          return(longest);
     }
     depth--;
     game.board[row[depth-1]][col[depth-1]]=game.board[row[depth]][col[depth]];
     game.board[row[depth]][col[depth]]=EMPTY;
     count--;
     game.board[taken_row[count]][taken_col[count]]=taken_piece[count];
     game.board[row[depth]][col[depth]]=EMPTY;
     goto again;
}

#ifdef GCWINNT
SHORT
#else
int
#endif
try_jump(                         /* take the next piece in this direction */
int row,
int col,
int side,
int direction,
int count)                        /*   pieces taken before                 */
{
#ifdef GCWINNT
     GBOOL found;
#else
     int found;
#endif
     int kingcol;

     if (game.board[row][col] != PIECEOF(side)
      && game.board[row][col] != KINGOF(side)) {
          return(0);
     }
     if (game.board[row][col] == PIECEOF(side)) {
          switch (direction) {
          case DOWNRIGHT:
#ifdef GCWINNT
               if (row+1 > 7 || col+1 > 7
                || game.board[row+1][col+1] == EMPTY
#else
               if (row+1 > 7 || col+1 > 7) {
                    return(0);
               }
               if (game.board[row+1][col+1] == EMPTY
#endif
                || game.board[row+1][col+1] == PIECEOF(side)
#ifdef GCWINNT
                || game.board[row+1][col+1] == KINGOF(side)
                || row+2 > 7 || col+2 > 7
                || game.board[row+2][col+2] != EMPTY) {
#else
                || game.board[row+1][col+1] == KINGOF(side)) {
                    return(0);
               }
               if (row+2 > 7 || col+2 > 7) {
                    return(0);
               }
               if (game.board[row+2][col+2] != EMPTY) {
#endif
                    return(0);
               }
               taken_row[count]=row+1;
               taken_col[count]=col+1;
               taken_piece[count]=game.board[row+1][col+1];
               game.board[row+1][col+1]=EMPTY;
               break;
          case DOWNLEFT:
#ifdef GCWINNT
               if (row+1 > 7 || col-1 < 0
                || game.board[row+1][col-1] == EMPTY
#else
               if (row+1 > 7 || col-1 < 0) {
                    return(0);
               }
               if (game.board[row+1][col-1] == EMPTY
#endif
                || game.board[row+1][col-1] == PIECEOF(side)
#ifdef GCWINNT
                || game.board[row+1][col-1] == KINGOF(side)
                || row+2 > 7 || col-2 < 0
                || game.board[row+2][col-2] != EMPTY) {
#else
                || game.board[row+1][col-1] == KINGOF(side)) {
                    return(0);
               }
               if (row+2 > 7 || col-2 < 0) {
                    return(0);
               }
               if (game.board[row+2][col-2] != EMPTY) {
#endif
                    return(0);
               }
               taken_row[count]=row+1;
               taken_col[count]=col-1;
               taken_piece[count]=game.board[row+1][col-1];
               game.board[row+1][col-1]=EMPTY;
               break;
          case UPLEFT:
#ifdef GCWINNT
               if (row-1 < 0 || col-1 < 0
                || game.board[row-1][col-1] == EMPTY
#else
               if (row-1 < 0 || col-1 < 0) {
                    return(0);
               }
               if (game.board[row-1][col-1] == EMPTY
#endif
                || game.board[row-1][col-1] == PIECEOF(side)
#ifdef GCWINNT
                || game.board[row-1][col-1] == KINGOF(side)
                || row-2 < 0 || col-2 < 0
                || game.board[row-2][col-2] != EMPTY) {
#else
                || game.board[row-1][col-1] == KINGOF(side)) {
                    return(0);
               }
               if (row-2 < 0 || col-2 < 0) {
                    return(0);
               }
               if (game.board[row-2][col-2] != EMPTY) {
#endif
                    return(0);
               }
               taken_row[count]=row-1;
               taken_col[count]=col-1;
               taken_piece[count]=game.board[row-1][col-1];
               game.board[row-1][col-1]=EMPTY;
               break;
          case UPRIGHT:
#ifdef GCWINNT
               if (row-1 < 0 || col+1 > 7
                || game.board[row-1][col+1] == EMPTY
#else
               if (row-1 < 0 || col+1 > 7) {
                    return(0);
               }
               if (game.board[row-1][col+1] == EMPTY
#endif
                || game.board[row-1][col+1] == PIECEOF(side)
#ifdef GCWINNT
                || game.board[row-1][col+1] == KINGOF(side)
                || row-2 < 0 || col+2 > 7
                || game.board[row-2][col+2] != EMPTY) {
#else
                || game.board[row-1][col+1] == KINGOF(side)) {
                    return(0);
               }
               if (row-2 < 0 || col+2 > 7) {
                    return(0);
               }
               if (game.board[row-2][col+2] != EMPTY) {
#endif
                    return(0);
               }
               taken_row[count]=row-1;
               taken_col[count]=col+1;
               taken_piece[count]=game.board[row-1][col+1];
               game.board[row-1][col+1]=EMPTY;
               break;
          }
     }
     else {
          switch (direction) {
          case DOWNRIGHT:
               found=0;
               row++;
               kingcol=col+1;
#ifdef GCWINNT
               while (!found) {
#else
               while (found == 0) {
#endif
                    if (row > 7 || kingcol > 7) {
                         return(0);
                    }
                    if (game.board[row][kingcol] != EMPTY) {
                         found=1;
                         if (game.board[row][kingcol] == PIECEOF(side)
                          || game.board[row][kingcol] == KINGOF(side)
                          || row+1 > 7 || kingcol+1 > 7
                          || game.board[row+1][kingcol+1] != EMPTY) {
                              return(0);
                         }
                    }
                    else {
                         row++;
                         kingcol++;
                    }
               }
               taken_row[count]=row;
               taken_col[count]=kingcol;
               taken_piece[count]=game.board[row][kingcol];
               game.board[row][kingcol]=EMPTY;
               break;
          case DOWNLEFT:
               found=0;
               row++;
               kingcol=col-1;
#ifdef GCWINNT
               while (!found) {
#else
               while (found == 0) {
#endif
                    if (row > 7 || kingcol < 0) {
                         return(0);
                    }
                    if (game.board[row][kingcol] != EMPTY) {
                         found=1;
                         if (game.board[row][kingcol] == PIECEOF(side)
                          || game.board[row][kingcol] == KINGOF(side)
                          || row+1 > 7 || kingcol-1 < 0
                          || game.board[row+1][kingcol-1] != EMPTY) {
                              return(0);
                         }
                    }
                    else {
                         row++;
                         kingcol--;
                    }
               }
               taken_row[count]=row;
               taken_col[count]=kingcol;
               taken_piece[count]=game.board[row][kingcol];
               game.board[row][kingcol]=EMPTY;
               break;
          case UPLEFT:
               found=0;
               row--;
               kingcol=col-1;
#ifdef GCWINNT
               while (!found) {
#else
               while (found == 0) {
#endif
                    if (row < 0 || kingcol < 0) {
                         return(0);
                    }
                    if (game.board[row][kingcol] != EMPTY) {
                         found=1;
                         if (game.board[row][kingcol] == PIECEOF(side)
                          || game.board[row][kingcol] == KINGOF(side)
                          || row-1 < 0 || kingcol-1 < 0
                          || game.board[row-1][kingcol-1] != EMPTY) {
                              return(0);
                         }
                    }
                    else {
                         row--;
                         kingcol--;
                    }
               }
               taken_row[count]=row;
               taken_col[count]=kingcol;
               taken_piece[count]=game.board[row][kingcol];
               game.board[row][kingcol]=EMPTY;
               break;
          case UPRIGHT:
               found=0;
               row--;
               kingcol=col+1;
#ifdef GCWINNT
               while (!found) {
#else
               while (found == 0) {
#endif
                    if (row < 0 || kingcol > 7) {
                         return(0);
                    }
                    if (game.board[row][kingcol] != EMPTY) {
                         found=1;
                         if (game.board[row][kingcol] == PIECEOF(side)
                          || game.board[row][kingcol] == KINGOF(side)
                          || row-1 < 0 || kingcol+1 > 7
                          || game.board[row-1][kingcol+1] != EMPTY) {
                              return(0);
                         }
                    }
                    else {
                         row--;
                         kingcol++;
                    }
               }
               taken_row[count]=row;
               taken_col[count]=kingcol;
               taken_piece[count]=game.board[row][kingcol];
               game.board[row][kingcol]=EMPTY;
               break;
          }
     }
     return(1);
}

int
landing_row(                      /* row behind the piece that was taken   */
int direction,
int count)
{
     switch (direction) {
     case DOWNRIGHT:
     case DOWNLEFT:
          return(taken_row[count]+1);
     case UPLEFT:
     case UPRIGHT:
          return(taken_row[count]-1);
     }
     return(-1);
}

int
landing_col(                      /* column behind it                      */
int direction,
int count)
{
     switch (direction) {
     case DOWNRIGHT:
     case UPRIGHT:
          return(taken_col[count]+1);
     case DOWNLEFT:
     case UPLEFT:
          return(taken_col[count]-1);
     }
     return(-1);
}

void
show_high_scores(void)            /* the HIGH command                      */
{
     prfmlt(HIHSCO);
     dfaSetBlk(score_file);
     if (dfaAcqHI(&score,1)) {
          if (score.games >= MINGAMES) {
               prfmlt(PRNHIH,score.userid,l2as(score.won),
                      l2as(score.games-(score.won+score.draw)),
                      l2as(score.draw),l2as(score.rating));
          }
          while (dfaQueryPR()) {
               dfaGetAbs(&score,dfaAbs(),1);
               if (score.games >= MINGAMES) {
                    prfmlt(PRNHIH,score.userid,l2as(score.won),
                           l2as(score.games-(score.won+score.draw)),
                           l2as(score.draw),l2as(score.rating));
               }
          }
     }
     prfmlt(ENDING);
     prfmlt(ENDING);
     if (dfaAcqEQ(&score,usaptr->userid,0)) {
          prfmlt(YOUSCO,l2as(score.won),
                 l2as(score.games-(score.won+score.draw)),
                 l2as(score.draw),l2as(score.rating));
     }
}

void
store_move_text(void)             /* keep the move and its date            */
{
     int i;
     char text[TEXTSIZE];

     stlcpy(game.last_date,ncdate(today()),DATESIZE);
     /* Original: a long move runs past the end of text. */
     memset(text,0,sizeof(text));
     for (i=1 ; i < margc ; i++) {
          margv[i][0]=toupper(margv[i][0]);
#ifdef GCWINNT
          if (i == 1) {
               strcat(text,margv[i]);
          }
          else {
#else
          if (i != 1) {
#endif
               strcat(text,"-");
#ifdef GCWINNT
               strcat(text,margv[i]);
#endif
          }
#ifndef GCWINNT
          strcat(text,margv[i]);
#endif
     }
     stlcpy(game.last_move,text,TEXTSIZE);
}

void
resign_game(void)                 /* the RESIGN command                    */
{
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmlt(NOTGAM);
     }
     else if (!sameas(game.turn,usaptr->userid)) {
          prfmlt(NOTTRN);
     }
     else if (game.over) {
          prfmlt(GAMOVR);
     }
     else {
          me=side_of(usaptr->userid);
          other=abs(me-1);
          prfmlt(DEFAULT,game.player[other].userid);
          send_to(TOGAME,ses->game);
          prfmsg(YOUDEF);
          add_score(game.player[other].userid,WON);
          add_score(game.player[me].userid,LOST);
          game.over=1;
          save_game(ses->game);
          update_clients(&game);
     }
}

int
king_jumps(                       /* most pieces this king can take        */
int startrow,
int startcol,
int side)
{
     int depth=1;
     int count=0;
     int longest=0;
     int direction;
     int piece;
     int i;
     int row[MAXDEPTH];
     int col[MAXDEPTH];
     int tried[MAXDEPTH][DIRECTIONS+1];/* [4]: direction it came from, +1  */

     row[0]=startrow;
     col[0]=startcol;
     tried[0][0]=tried[0][1]=tried[0][2]=tried[0][3]=0;
again:
     for (direction=0 ; direction < DIRECTIONS ; direction++) {
          if (tried[depth-1][direction] == 0
           && tried[depth-1][DIRECTIONS] != direction+1) {
               tried[depth-1][direction]=1;
               if (try_jump(row[depth-1],col[depth-1],side,direction,count)) {
                    tried[depth][DIRECTIONS]=direction+1;
                    row[depth]=landing_row(direction,count);
                    col[depth]=landing_col(direction,count);
                    game.board[row[depth]][col[depth]]=
                         game.board[row[depth-1]][col[depth-1]];
                    game.board[row[depth-1]][col[depth-1]]=EMPTY;
                    for (i=0 ; i < DIRECTIONS ; i++) {
                         tried[depth][i]=0;
                    }
                    depth++;
                    count++;
                    if (count > longest) {
                         longest=count;
                    }
                    goto again;
               }
          }
     }
     if (depth == 1) {
          return(longest);
     }
     if (tried[depth-1][DIRECTIONS]) {
          if (is_free(row[depth-1],col[depth-1],tried[depth-1][DIRECTIONS]-1)) {
               tried[depth][DIRECTIONS]=tried[depth-1][DIRECTIONS];
               piece=game.board[row[depth-1]][col[depth-1]];
               game.board[row[depth-1]][col[depth-1]]=EMPTY;
               row[depth]=next_row(row[depth-1],tried[depth-1][DIRECTIONS]-1);
               col[depth]=next_col(col[depth-1],tried[depth-1][DIRECTIONS]-1);
               game.board[row[depth]][col[depth]]=piece;
               for (i=0 ; i < DIRECTIONS ; i++) {
                    tried[depth][i]=0;
               }
               tried[depth-1][DIRECTIONS]=0;
               depth++;
               goto again;
          }
          tried[depth-1][DIRECTIONS]=0;
     }
     /* Original: this looks one step too far.  The step to take back is from */
     /* depth-2 to depth-1; row[depth] is left over, or was never set.        */
     if (abs(row[depth]-row[depth-1]) != 1) {
          count--;
          game.board[taken_row[count]][taken_col[count]]=taken_piece[count];
     }
     depth--;
     game.board[row[depth-1]][col[depth-1]]=game.board[row[depth]][col[depth]];
     game.board[row[depth]][col[depth]]=EMPTY;
     goto again;
}

#ifdef GCWINNT
SHORT
#else
int
#endif
is_free(                          /* is the next square empty?             */
int row,
int col,
int direction)
{
     switch (direction) {
     case DOWNRIGHT:
          if (row+1 > 7 || col+1 > 7 || game.board[row+1][col+1] != EMPTY) {
               return(0);
          }
          break;
     case DOWNLEFT:
          if (row+1 > 7 || col-1 < 0 || game.board[row+1][col-1] != EMPTY) {
               return(0);
          }
          break;
     case UPLEFT:
          if (row-1 < 0 || col-1 < 0 || game.board[row-1][col-1] != EMPTY) {
               return(0);
          }
          break;
     case UPRIGHT:
          if (row-1 < 0 || col+1 > 7 || game.board[row-1][col+1] != EMPTY) {
               return(0);
          }
          break;
     }
     return(1);
}

int
next_row(                         /* the row one step on                   */
int row,
int direction)
{
     switch (direction) {
     case DOWNRIGHT:
     case DOWNLEFT:
          return(row+1);
     case UPLEFT:
     case UPRIGHT:
          return(row-1);
     }
     return(-1);
}

int
next_col(                         /* the column one step on                */
int col,
int direction)
{
     switch (direction) {
     case DOWNRIGHT:
     case UPRIGHT:
          return(col+1);
     case DOWNLEFT:
     case UPLEFT:
          return(col-1);
     }
     return(-1);
}

void
offer_draw(void)                  /* the DRAW command                      */
{
     load_game(ses->game);
     if (!is_player(usaptr->userid)) {
          prfmlt(NOTGAM);
     }
     else if (game.over) {
          prfmlt(GAMOVR);
     }
     else {
          me=side_of(usaptr->userid);
          other=abs(me-1);
          game.player[me].draw=1;
          if (onsys(game.player[other].userid)) {
               prfmlt(HEDRAW,usaptr->userid);
               outmlt(othusn);
               clrmlt();
          }
          save_game(ses->game);
          if (game.player[me].draw && game.player[other].draw) {
               prfmlt(DRAW);
               send_to(TOGAME,ses->game);
               prfmlt(DRAWY);
               add_score(game.player[0].userid,DRAWN);
               add_score(game.player[1].userid,DRAWN);
               game.over=1;
               save_game(ses->game);
               prfmlt(ENDING);
          }
          else {
               prfmlt(DRAACC);
          }
     }
}

void
next_game(void)                   /* the next game that waits for the user */
{
#ifdef GCWINNT
     SHORT i;
     SHORT current;
     SHORT last;
#else
     int i;
     int current;
     int last;
#endif

     current=ses->game;
     dfaSetBlk(game_file);
     if (dfaAcqHI(&game,0)) {
          last=game.number;
          for (i=current+1 ; i < last+1 ; i++) {
               if (dfaQueryEQ(&i,0)) {
                    load_game(i);
                    if (is_player(usaptr->userid) && game.over == 0
                     && sameas(game.turn,usaptr->userid)) {
                         enter_game(i);
                         return;
                    }
               }
          }
          for (i=1 ; i < current ; i++) {
               if (dfaQueryEQ(&i,0)) {
                    load_game(i);
                    if (is_player(usaptr->userid) && game.over == 0
                     && sameas(game.turn,usaptr->userid)) {
                         enter_game(i);
                         return;
                    }
               }
          }
     }
     prfmlt(NOWAIT);
}

void
list_open_and_own(void)           /* the list a user sees when he comes in */
{
#ifdef GCWINNT
     GBOOL found=0;
#else
     int found=0;
#endif
     int last;
     int i;

     dfaSetBlk(game_file);
     prfmlt(SHOEM);
     if (dfaAcqHI(&game,0)) {
          last=game.number;
          for (i=0 ; i < last+1 ; i++) {
#ifdef GCWINNT
               if (dfaAcqEQ(&game,&i,0)) {
                    if (game.joined == 0) {
                         found=1;
                         show_game_line();
                    }
                    else if (is_player(usaptr->userid)) {
                         found=1;
                         show_game_line();
                    }
#else
               if (dfaAcqEQ(&game,&i,0)
                && (game.joined == 0 || is_player(usaptr->userid))) {
                    found=1;
                    show_game_line();
#endif
               }
          }
          if (found == 0) {
               prfmlt(NOGAMEM);
          }
     }
     else {
          prfmlt(NOGAMEM);
     }
}

char *
move_text(                        /* the last move in the user's language  */
char *text)
{
     if (sameas("START OF GAME",text)) {
          stlcpy(last_move_text,first_line(stpans(getmsg(GAMSTART))),TEXTSIZE);
     }
     else {
          stlcpy(last_move_text,text,TEXTSIZE);
     }
     return(last_move_text);
}

char *
first_line(                       /* cut a text at the end of its line     */
char *text)
{
     char *end;

     if ((end=strchr(text,'\r')) != NULL) {
          *end='\0';
     }
     if ((end=strchr(text,'\n')) != NULL) {
          *end='\0';
     }
     return(text);
}

#ifdef GCWINNT
#include "license.h"              /* is_activated()                        */
#else
#include "license.h"            /* is_activated()                      */
#endif

char *
rip_number(                       /* a number as two RIP digits (base 36)  */
int value)
{
     int high;
#ifdef GCWINNT
     int low;
#endif

     high=value/36;
#ifdef GCWINNT
     low=value-high*36;
     if (high < 10) {
          rip_digits[0]=high+'0';
     }
     else {
          rip_digits[0]=high-10+'A';
     }
     if (low < 10) {
          rip_digits[1]=low+'0';
     }
     else {
          rip_digits[1]=low-10+'A';
     }
#else
     value=value-high*36;
     rip_digits[0]=(high < 10 ? high+'0' : high-10+'A');
     rip_digits[1]=(value < 10 ? value+'0' : value-10+'A');
#endif
     rip_digits[2]='\0';
     return(rip_digits);
}

void
draw_square(                      /* draw one square of the RIP board      */
int row,
int col,
int piece)
{
     char left[10];
     char top[10];

     strcpy(left,rip_number(col*50+10));
     strcpy(top,rip_number(row*32+8));
     if (piece == EMPTY) {
          if (row == 0 || row == 2 || row == 4 || row == 6) {
               if (col == 1 || col == 3 || col == 5 || col == 7) {
                    prfmlt(RIPPPEC,left,top,"chkblank.icn");
               }
          }
          else {
               if (col == 0 || col == 2 || col == 4 || col == 6) {
                    prfmlt(RIPPPEC,left,top,"chkblank.icn");
               }
          }
     }
     else if (piece == BLACK) {
          prfmlt(RIPPPEC,left,top,"chkblue.icn");
     }
     else if (piece == RED) {
          prfmlt(RIPPPEC,left,top,"chkred.icn");
     }
     else if (piece == BLACKKING) {
          prfmlt(RIPPPEC,left,top,"chkbking.icn");
     }
     else if (piece == REDKING) {
          prfmlt(RIPPPEC,left,top,"chkrking.icn");
     }
}

void
update_rip_boards(void)           /* redraw the squares that changed       */
{
     int i;
     int row;
     int col;

     for (row=0 ; row < BOARDSIZE ; row++) {
          for (col=0 ; col < BOARDSIZE ; col++) {
               if (game.board[row][col] != old_board[row][col]) {
                    draw_square(row,col,game.board[row][col]);
               }
          }
     }
     prfmlt(RIPLDAT,game.last_date);
     prfmlt(RIPLMOVE,move_text(game.last_move));
     for (i=0 ; i < nterms ; i++) {
          if (is_in_game(i,ses->game) && othses(i)->rip) {
               outmlt(i);
          }
     }
}

void
checkers_cleanup(void)            /* midnight: delete finished, old games  */
{
     dfaSetBlk(game_file);
     if (dfaQueryLO(0)) {
          do {
               dfaGetAbs(&game,dfaAbs(),0);
               if (game.over == 1) {
                    dfaDelete();
               }
          } while (dfaQueryNX());
     }
     delete_old_games();
}
