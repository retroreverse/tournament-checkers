#ifdef GCWINNT
/***************************************************************************
 *                                                                         *
 *   CHKAGENT.C                                                            *
 *                                                                         *
 *   Tournament Checkers 3.20 for Worldgroup 3 (NT), by Tessier            *
 *   Technologies: the agent that serves the Windows client program.       *
 *                                                                         *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   CHKAGENT.C                                                            *
 *                                                                         *
 *   Tournament Checkers 3.20 for Worldgroup 3 (DOS), by Tessier           *
 *   Technologies: the agent that serves the Windows client program.       *
 *                                                                         *
 ***************************************************************************/
#endif

#include "gcomm.h"
#include "majorbbs.h"
#include "gcsp.h"
#include "gcspsrv.h"
#include "ttichek.h"
#include "checkers.h"

#define APPID     "TTICHEK"       /* the client program's app-id           */
#define PRIORITY  3               /* priority of the dynapaks sent to it   */
#define MAXTALK   200             /* longest message from it               */
#define TALKSIZE  1000            /* longest message to it                 */
#define VBSTRING  (UIDSIZ-1)      /* a user-id without its terminator      */
#define VBDATE    8               /* a date without its terminator         */
#define VBBOOL(x) ((x) ? -1 : 0)  /* TRUE and FALSE of Visual Basic        */
#define ISCLIENT(usn) (usroff(usn)->flags&ISGCSU)
#define FDAEND    {CVTFLD_END,0,0,NULL}

struct vbplayer {                 /* struct player for the client          */
     char userid[VBSTRING];
#ifdef GCWINNT
     SHORT pieces;
     SHORT kings;
     SHORT draw;
#else
     int pieces;
     int kings;
     int draw;
#endif
};

struct vbgame {                   /* struct game for the client            */
#ifdef GCWINNT
     SHORT number;
     SHORT joined;
     SHORT over;
#else
     int number;
     int joined;
     int over;
#endif
     struct vbplayer player[2];
     char turn[VBSTRING];
     char last_date[VBDATE];
     char last_move[TEXTSIZE-1];
#ifdef GCWINNT
     SHORT board[BOARDSIZE][BOARDSIZE];
#else
     int board[BOARDSIZE][BOARDSIZE];
#endif
};

struct vbscore {                  /* struct score for the client           */
     char userid[VBSTRING];
     long rating;
     long games;
     long won;
     long draw;
};

void agent_read(int direction,struct saunam *dpknam);
void agent_write(struct saunam *dpknam,USHORT length,void *value);
void agent_done(void);
void agent_abort(void);
#ifdef GCWINNT
void client_join(SHORT number);
#else
void client_join(int number);
#endif
void client_gone(void);
#ifdef GCWINNT
SHORT read_game(SHORT number);
#else
int read_game(int number);
#endif
void client_game_info(char *name);
void convert_game(struct game *record);
void client_exit(void);
#ifdef GCWINNT
void client_enter(SHORT number);
#else
void client_enter(int number);
#endif
void client_start(void);
void client_talk(char *value);
void client_users(void);
void client_scores(void);
void client_next(void);
void client_list(char *name);
#ifdef GCWINNT
void client_resign(SHORT number);
#else
void client_resign(int number);
#endif
void client_move(char *value);
#ifdef GCWINNT
void client_draw(SHORT number);
#else
void client_draw(int number);
#endif
void announce_turn(void);

struct agent checkers_agent = {   /* client/server agent                   */
     APPID,
     agent_read,
     agent_write,
     agent_done,
     agent_abort
};

struct flddef player_fda[] = {    /* fields of struct vbplayer             */
     {CVTFLD_CHAR,VBSTRING,0,NULL},
#ifdef GCWINNT
     {CVTFLD_SHORT,3,offsetof(struct vbplayer,pieces),NULL},
#else
     {CVTFLD_SHORT,3,VBSTRING,NULL},
#endif
     FDAEND
};

struct flddef game_fda[] = {      /* fields of struct vbgame               */
     {CVTFLD_SHORT,3,0,NULL},
#ifdef GCWINNT
     {CVTFLD_STRUCT,2,offsetof(struct vbgame,player),player_fda},
     {CVTFLD_CHAR,2*VBSTRING+VBDATE,offsetof(struct vbgame,turn),NULL},
     {CVTFLD_SHORT,BOARDSIZE*BOARDSIZE,offsetof(struct vbgame,board),NULL},
#else
     {CVTFLD_STRUCT,2,6,player_fda},
     {CVTFLD_CHAR,2*VBSTRING+VBDATE,76,NULL},
     {CVTFLD_SHORT,BOARDSIZE*BOARDSIZE,142,NULL},
#endif
     FDAEND
};

struct flddef score_fda[] = {     /* fields of struct vbscore              */
     {CVTFLD_CHAR,VBSTRING,0,NULL},
#ifdef GCWINNT
     {CVTFLD_LONG,4,offsetof(struct vbscore,rating),NULL},
#else
     {CVTFLD_LONG,4,VBSTRING,NULL},
#endif
     FDAEND
};

struct flddef scores_fda[] = {    /* an array of them                      */
     {CVTFLD_STRUCT,0,0,score_fda},
     FDAEND
};

#ifdef GCWINNT
SHORT *client_game;               /* game of each client program           */
#else
int *client_game;                 /* game of each client program           */
#endif
struct vbgame client_record;      /* the game as the client wants it       */
struct vbscore client_high[HIGHROWS+1];/* high scores, the user's own last */

void
init_agent(void)                  /* start the agent up                    */
{
     register_agent(&checkers_agent);
     hook_disconnect(client_gone);
     hook_announce(announce_turn);
#ifdef GCWINNT
     client_game=(SHORT *)alczer(nterms*sizeof(SHORT));
#else
     client_game=(int *)alczer(nterms*sizeof(int));
#endif
     register_dpkfda(APPID,"sau:draw",rtextFDA);
}

void
agent_read(                       /* the client reads a dynapak            */
int direction,                    /*   0 = this one, 1 = the next one      */
struct saunam *dpknam)
{
     char *name;

     setmbk(messages);
#ifdef GCWINNT
     if (!is_activated() || !stdmchk(CSKEY)) {
          rejectreq();
          return;
     }
     name=cnvs2d(dpknam);
     if (direction == 0 && sameto("sa:gaminf",name)) {
          client_game_info(name);
          return;
     }
     if (direction == 0 && sameas("sau:exitme",name)) {
          client_exit();
          return;
     }
     if (direction == 0 && sameas("sau:start",name)) {
          client_start();
          return;
     }
     if (direction == 0 && sameas("sa:usrsca",name)) {
          client_users();
          return;
     }
     if (direction == 0 && sameas("sau:hihsco",name)) {
          client_scores();
          return;
     }
     if (direction == 0 && sameas("sau:next",name)) {
          client_next();
          return;
     }
     if (direction == 1 && sameto("sa:lstgam",name)) {
          memcpy(namtmp,dpknam,sizeof(struct saunam));
          client_list(name);
          return;
#else
     if (is_activated() && stdmchk(CSKEY)) {
          name=cnvs2d(dpknam);
          if (direction == 0 && sameto("sa:gaminf",name)) {
               client_game_info(name);
               return;
          }
          if (direction == 0 && sameas("sau:exitme",name)) {
               client_exit();
               return;
          }
          if (direction == 0 && sameas("sau:start",name)) {
               client_start();
               return;
          }
          if (direction == 0 && sameas("sa:usrsca",name)) {
               client_users();
               return;
          }
          if (direction == 0 && sameas("sau:hihsco",name)) {
               client_scores();
               return;
          }
          if (direction == 0 && sameas("sau:next",name)) {
               client_next();
               return;
          }
          if (direction == 1 && sameto("sa:lstgam",name)) {
               memcpy(namtmp,dpknam,sizeof(struct saunam));
               client_list(name);
               return;
          }
#endif
     }
     rejectreq();
}

void
agent_write(                      /* the client writes a dynapak           */
struct saunam *dpknam,
USHORT length,
void *value)
{
     char *name;

     setmbk(messages);
#ifdef GCWINNT
     if (!is_activated() || !stdmchk(CSKEY)) {
          rejectreq();
          return;
     }
     name=cnvs2d(dpknam);
     if (length > 0 && sameas(name,"sau:enter")) {
          client_enter(atoi(value));
          return;
     }
     if (length > 0 && sameas(name,"sau:joinme")) {
          client_join(atoi(value));
          return;
     }
     if (length > 0 && sameas(name,"sau:tlkout")) {
          client_talk(value);
          return;
     }
     if (length > 0 && sameas(name,"sau:resign")) {
          client_resign(atoi(value));
          return;
     }
     if (length > 0 && sameas(name,"sau:moveme")) {
          client_move(value);
          return;
     }
     if (length > 0 && sameas(name,"sau:draw")) {
          client_draw(atoi(value));
          return;
#else
     if (is_activated() && stdmchk(CSKEY)) {
          name=cnvs2d(dpknam);
          if (length > 0 && sameas(name,"sau:enter")) {
               client_enter(atoi(value));
               return;
          }
          if (length > 0 && sameas(name,"sau:joinme")) {
               client_join(atoi(value));
               return;
          }
          if (length > 0 && sameas(name,"sau:tlkout")) {
               client_talk(value);
               return;
          }
          if (length > 0 && sameas(name,"sau:resign")) {
               client_resign(atoi(value));
               return;
          }
          if (length > 0 && sameas(name,"sau:moveme")) {
               client_move(value);
               return;
          }
          if (length > 0 && sameas(name,"sau:draw")) {
               client_draw(atoi(value));
               return;
          }
#endif
     }
     rejectreq();
}

void
client_join(                      /* "sau:joinme": be the second player    */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     if (!read_game(number)) {
          rejectreq();
     }
     else if (is_player(usaptr->userid)) {
          prfmsg(INGAME);
          r2wprf(0);
     }
     else if (game.joined) {
          prfmsg(CNTJOI);
          r2wprf(0);
     }
     else if (game.over) {
          prfmsg(GAMOVR);
          r2wprf(0);
     }
     else {
          stlcpy(game.player[1].userid,usaptr->userid,UIDSIZ);
          game.joined=1;
          if (game.turn[0] == NOBODYCH) {
               stlcpy(game.turn,usaptr->userid,UIDSIZ);
          }
          save_game(number);
          prfmlt(HEJOIN,usaptr->userid);
          send_to(TOGAME,number);
          update_clients(&game);
          rsp2write(1,0,NULL,NULL);
     }
}

void
agent_done(void)                  /* nothing to do                         */
{
}

void
agent_abort(void)                 /* nothing to do                         */
{
}

void
client_gone(void)                 /* the user is in no game any more       */
{
#ifdef GCWINNT
     memset(&client_game[usrnum],0,sizeof(SHORT));
#else
     memset(&client_game[usrnum],0,sizeof(int));
#endif
}

#ifdef GCWINNT
SHORT
#else
int
#endif
read_game(                        /* read a game into the record           */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     dfaSetBlk(game_file);
     return(dfaAcqEQ(&game,&number,0));
}

void
client_game_info(                 /* "sa:gaminf 5": the state of a game    */
char *name)
{
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif

     strcpy(input,name);
     parsin();
     if (margc != 2) {
          rejectreq();
          return;
     }
     number=atoi(margv[1]);
     if (!read_game(number)) {
          rejectreq();
          return;
     }
     convert_game(&game);
     rsp2read(NULL,sizeof(struct vbgame),&client_record,game_fda);
}

void
convert_game(                     /* fill client_record                    */
struct game *record)
{
     int i;

     memset(&client_record,0,sizeof(struct vbgame));
     client_record.number=record->number;
     client_record.joined=VBBOOL(record->joined);
     client_record.over=VBBOOL(record->over);
     for (i=0 ; i < 2 ; i++) {
          c2bcpy(client_record.player[i].userid,record->player[i].userid,
                 VBSTRING);
          client_record.player[i].pieces=record->player[i].pieces;
          client_record.player[i].kings=record->player[i].kings;
          client_record.player[i].draw=VBBOOL(record->player[i].draw);
     }
     c2bcpy(client_record.turn,record->turn,VBSTRING);
     c2bcpy(client_record.last_date,record->last_date,VBDATE);
     c2bcpy(client_record.last_move,record->last_move,TEXTSIZE-1);
     memcpy(client_record.board,record->board,sizeof(record->board));
}

void
client_exit(void)                 /* "sau:exitme": the program ends        */
{
     if (client_game[usrnum]) {
          prfmlt(EXTUSR,usaptr->userid);
          send_to(TOGAME,client_game[usrnum]);
     }
     client_gone();
     rsp2read(NULL,0,NULL,NULL);
}

void
client_enter(                     /* "sau:enter": turn to another game     */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     if (client_game[usrnum] == number || !read_game(number)) {
          rejectreq();
     }
     else {
          if (client_game[usrnum]) {
               prfmlt(UCHANG,usaptr->userid,number);
               send_to(TOGAME,client_game[usrnum]);
          }
          client_game[usrnum]=number;
          prfmlt(CCHANG,usaptr->userid);
          send_to(TOGAME,client_game[usrnum]);
          rsp2write(1,0,NULL,NULL);
     }
}

void
client_start(void)                /* "sau:start": start a new game         */
{
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif

     number=free_number();
     new_game(number);
     prfmlt(JUSSTA,usaptr->userid,number);
     send_to(TOGAME,number);
     convert_game(&game);
     rsp2read(NULL,sizeof(struct vbgame),&client_record,game_fda);
}

void
update_clients(                   /* send a changed game to the clients    */
struct game *record)
{
     int i;

     convert_game(record);
     cnvd2s(spr("sa=%s;:gamupd",APPID),namtmp);
     for (i=0 ; i < nterms ; i++) {
          if (ISCLIENT(i) && client_game[i] == record->number) {
               senddpk(i,APPID,PRIORITY,namtmp,sizeof(struct vbgame),
                       &client_record,game_fda);
          }
     }
}

void
client_talk(                      /* "sau:tlkout": game TAB message        */
char *value)
{
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif
     char *text;

#ifdef GCWINNT
     if (itemcnt(value) != 2) {
          rejectreq();
          return;
#else
     if (itemcnt(value) == 2) {
          number=atoi(itemidx(value,0));
          if (read_game(number)) {
               if (strlen(text=itemidx(value,1)) <= MAXTALK) {
                    strcpy(input,text);
                    parsin();
                    send_to(TOGAMETALK,number);
                    rsp2write(1,0,NULL,NULL);
                    return;
               }
          }
#endif
     }
#ifdef GCWINNT
     number=atoi(itemidx(value,0));
     if (!read_game(number)) {
          rejectreq();
          return;
     }
     if (strlen(text=itemidx(value,1)) <= MAXTALK) {
          strcpy(input,text);
          parsin();
          send_to(TOGAMETALK,number);
          rsp2write(1,0,NULL,NULL);
     }
     else {
          rejectreq();
     }
#else
     rejectreq();
#endif
}

#ifdef GCWINNT
SHORT
#else
int
#endif
send_clients(                     /* send_to() for the client programs     */
int who,
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     int i;
#ifdef GCWINNT
     GBOOL heard=0;
     GBOOL wanted;
#else
     int heard=0;
     int wanted;
#endif
     char text[TALKSIZE];

     stp4cs(prfbuf);
     stlcpy(text,prfbuf,sizeof(text));
     cnvd2s(spr("sa=%s;:tlking",APPID),namtmp);
     for (i=0 ; i < nterms ; i++) {
          if (ISCLIENT(i)) {
               wanted=0;
               switch (who) {
               case TOGAME:
               case TOGAMETALK:
                    if (number == 0) {
                         continue;
                    }
                    if (client_game[i] == number && usrnum != i) {
                         wanted=1;
                    }
                    break;
               case TOWHOLEGAME:
                    if (number == 0) {
                         continue;
                    }
                    if (client_game[i] == number) {
                         wanted=1;
                    }
                    break;
               case TOALL:
                    if (client_game[i] && usrnum != i) {
                         wanted=1;
                    }
                    break;
               case TOTHIRD:
                    if (client_game[i] && othusn != i) {
                         wanted=1;
                    }
                    break;
               case TOOTHER:
                    if (client_game[i] && othusn == i) {
                         wanted=1;
                    }
                    break;
               }
               if (wanted) {
                    heard=1;
                    if (qroom(i,PRIORITY)) {
                         senddpk(i,APPID,PRIORITY,namtmp,strlen(text)-1,text,
                                 rtextFDA);
                    }
               }
          }
     }
     return(heard);
}

void
client_users(void)                /* "sa:usrsca": the users and their games*/
{
     int i;
#ifdef GCWINNT
     GBOOL found=0;
#else
     int found=0;
#endif

     rsptmp[0]='\0';
     for (i=0 ; i < nterms ; i++) {
          if (ISCLIENT(i)) {
               if (client_game[i]) {
                    if (found) {
                         strcat(rsptmp,"\t");
                    }
                    found=1;
                    strcat(rsptmp,spr("%s\t%d",uacoff(i)->userid,
                                      client_game[i]));
               }
          }
          else if (usroff(i)->state == checkers_state && othses(i)->game) {
               if (found) {
                    strcat(rsptmp,"\t");
               }
               found=1;
               strcat(rsptmp,spr("%s\t%d",uacoff(i)->userid,othses(i)->game));
          }
     }
     rsp2read(NULL,-1,rsptmp,rtextFDA);
}

void
client_scores(void)               /* "sau:hihsco": the high scores         */
{
     int i=0;

     dfaSetBlk(score_file);
     memset(client_high,0,sizeof(client_high));
     if (dfaQueryHI(1)) {
          do {
               dfaGetAbs(&score,dfaAbs(),1);
               c2bcpy(client_high[i].userid,score.userid,VBSTRING);
               client_high[i].won=score.won;
               client_high[i].games=score.games;
               client_high[i].draw=score.draw;
               client_high[i].rating=score.rating;
               i++;
          } while (i != HIGHROWS && dfaQueryPR());
     }
     if (dfaAcqEQ(&score,usaptr->userid,0)) {
          c2bcpy(client_high[HIGHROWS].userid,score.userid,VBSTRING);
          client_high[HIGHROWS].won=score.won;
          client_high[HIGHROWS].games=score.games;
          client_high[HIGHROWS].draw=score.draw;
          client_high[HIGHROWS].rating=score.rating;
     }
     rsp2read(NULL,sizeof(client_high),client_high,scores_fda);
}

void
client_next(void)                 /* "sau:next": the next game that waits  */
{
#ifdef GCWINNT
     SHORT current;
     SHORT i;
     SHORT last;
#else
     int current;
     int i;
     int last;
#endif

     current=client_game[usrnum];
     dfaSetBlk(game_file);
     if (dfaQueryHI(0)) {
          dfaGetAbs(&game,dfaAbs(),0);
          last=game.number;
          for (i=current+1 ; i < last+1 ; i++) {
               if (dfaQueryEQ(&i,0)) {
                    load_game(i);
                    if (is_player(usaptr->userid) && game.over == 0
                     && sameas(game.turn,usaptr->userid)) {
                         convert_game(&game);
                         rsp2read(NULL,sizeof(struct vbgame),&client_record,
                                  game_fda);
                         return;
                    }
               }
          }
          for (i=1 ; i < current ; i++) {
               if (dfaQueryEQ(&i,0)) {
                    load_game(i);
                    if (is_player(usaptr->userid) && game.over == 0
                     && sameas(game.turn,usaptr->userid)) {
                         convert_game(&game);
                         rsp2read(NULL,sizeof(struct vbgame),&client_record,
                                  game_fda);
                         return;
                    }
               }
          }
     }
#ifdef GCWINNT
     if (client_game[usrnum]) {
          if (dfaAcqEQ(&game,&client_game[usrnum],0)) {
#else
     if (client_game[usrnum] && dfaAcqEQ(&game,&client_game[usrnum],0)) {
          convert_game(&game);
          rsp2read(NULL,sizeof(struct vbgame),&client_record,game_fda);
     }
     else {
          rejectreq();
     }
}

void
client_list(                      /* "sa:lstgam 5": the game after this one*/
char *name)
{
     int number;

     strcpy(input,name);
     parsin();
     if (margc == 2) {
          number=atoi(margv[1]);
          dfaSetBlk(game_file);
          if (dfaAcqGT(&game,&number,0)) {
#endif
               convert_game(&game);
#ifdef GCWINNT
               rsp2read(NULL,sizeof(struct vbgame),&client_record,game_fda);
#else
               sprintf(namtmp->suffix,"lstgam %05d",client_record.number);
               rsp2read(namtmp,sizeof(struct vbgame),&client_record,game_fda);
#endif
               return;
          }
     }
     rejectreq();
}

void
#ifdef GCWINNT
client_list(                      /* "sa:lstgam 5": the game after this one*/
char *name)
{
     SHORT number;

     strcpy(input,name);
     parsin();
     if (margc != 2) {
          rejectreq();
          return;
     }
     number=atoi(margv[1]);
     dfaSetBlk(game_file);
     if (dfaAcqGT(&game,&number,0)) {
          convert_game(&game);
          sprintf(namtmp->suffix,"lstgam %05d",client_record.number);
          rsp2read(namtmp,sizeof(struct vbgame),&client_record,game_fda);
          return;
     }
     rejectreq();
}

void
#endif
client_resign(                    /* "sau:resign": the user gives up       */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     if (!read_game(number)) {
          rejectreq();
     }
     else if (!is_player(usaptr->userid)) {
          prfmsg(NOTGAM);
          r2wprf(0);
     }
     else if (!sameas(game.turn,usaptr->userid)) {
          prfmsg(NOTTRN);
          r2wprf(0);
     }
     else if (game.over) {
          prfmsg(GAMOVR);
          r2wprf(0);
     }
     else {
          me=side_of(usaptr->userid);
          other=abs(me-1);
          prfmlt(DEFAULT,game.player[other].userid);
          send_to(TOGAME,number);
          add_score(game.player[other].userid,WON);
          add_score(game.player[me].userid,LOST);
          game.over=1;
          save_game(number);
          update_clients(&game);
          prfmsg(YOUDEF);
          r2wprf(1);
     }
}

void
client_move(                      /* "sau:moveme": game TAB squares        */
char *value)
{
#ifdef GCWINNT
     SHORT number;
#else
     int number;
#endif
     char *squares;

     if (itemcnt(value) != 2) {
          rejectreq();
          return;
     }
     number=atoi(itemidx(value,0));
#ifdef GCWINNT
     if (!read_game(number) || strlen(squares=itemidx(value,1)) > MOVESIZE) {
#else
     if (!read_game(number)) {
          rejectreq();
          return;
     }
     if (strlen(squares=itemidx(value,1)) > MOVESIZE) {
#endif
          rejectreq();
          return;
     }
     sprintf(input,"M %s",squares);
     parsin();
     if (margc < 3) {
          rejectreq();
          return;
     }
     ses->game=number;
     if (make_move()) {
          rsp2write(1,0,NULL,NULL);
     }
     else {
          r2wprf(0);
     }
}

void
client_draw(                      /* "sau:draw": the user wants a draw     */
#ifdef GCWINNT
SHORT number)
#else
int number)
#endif
{
     if (!read_game(number)) {
          rejectreq();
     }
     else if (!is_player(usaptr->userid)) {
          prfmsg(NOTGAM);
          r2wprf(0);
     }
     else if (game.over) {
          prfmsg(GAMOVR);
          r2wprf(0);
     }
     else {
          me=side_of(usaptr->userid);
          other=abs(me-1);
          game.player[me].draw=1;
          if (onsys(game.player[other].userid)) {
               prfmlt(HEDRAW,usaptr->userid);
               send_to(TOOTHER,number);
          }
          save_game(number);
          if (game.player[me].draw && game.player[other].draw) {
               prfmlt(DRAW);
               send_to(TOGAME,number);
               prfmsg(DRAWY);
               add_score(game.player[0].userid,DRAWN);
               add_score(game.player[1].userid,DRAWN);
               game.over=1;
               save_game(number);
               update_clients(&game);
          }
          else {
               prfmsg(DRAACC);
          }
          r2wprf(1);
     }
}

void
announce_turn(void)               /* tell a client at logon: your turn     */
{
#ifdef GCWINNT
     if (!is_activated() || !stdchk("")) {
          addanno("");
          return;
     }
     dfaSetBlk(game_file);
     setmbk(messages);
     if (dfaQueryEQ(usaptr->userid,2)) {
          addannom(getmsg(ANNOMSG),APPID,"YOURTURN");
          return;
#else
     if (is_activated() && stdchk("")) {
          dfaSetBlk(game_file);
          setmbk(messages);
          if (dfaQueryEQ(usaptr->userid,2)) {
               addannom(getmsg(ANNOMSG),APPID,"YOURTURN");
               return;
          }
#endif
     }
     addanno("");
}
