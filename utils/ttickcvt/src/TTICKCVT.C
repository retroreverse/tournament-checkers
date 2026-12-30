/***************************************************************************
 *                                                                         *
 *   TTICKCVT.C                                                            *
 *                                                                         *
 *   Tournament Checkers (Tessier Technologies)                            *
 *   Custom data file conversion utility: TTICHKGM.DAT -> TTICHEKG.DAT     *
 *                                                                         *
 ***************************************************************************/

#include "gcomm.h"
#include "excphand.h"
#include "majorbbs.h"
#include "dfcapi.h"

#define IDSTG     "TTICKCVT"
#define SRCRECSIZ 450
#define DSTDAT    ((struct game *)dstbb->data)

_NOSCNS_

struct player {
     SHORT pieces;
     SHORT kings;
     SHORT draw;
     CHAR userid[UIDSIZ];
};

struct game {
     struct player player[2];
     SHORT number;
     SHORT joined;
     SHORT over;
     SHORT board[8][8];
     CHAR turn[UIDSIZ];
     CHAR last_date[11];
     CHAR last_move[30];
};

INT
main(INT argc,CHAR *argv[])
{
     INT i,cvtflg,srcflg=0,dstflg=0;
     GBOOL fnd;
     ULONG totrec,currec;

TRY
     if (dfcCustInit(argc,argv,IDSTG) != 0) {
          catastro(dfcLastErr());
     }
     dfcOpenFiles(SRCRECSIZ,sizeof(struct game));
     totrec=dfaCountRec();
     if (!dfcChkDskSpc(totrec*SRCRECSIZ) || dfcSupFlags(&srcflg,&dstflg) != 0) {
          catastro(dfcLastErr());
     }
     for (fnd=dfaStepLO(NULL),currec=0L ; fnd ; fnd=dfaStepNX(NULL)) {
          dfcDspRecs(++currec,totrec);
          memset(dstbb->data,0,sizeof(struct game));
          takeInit(srcbb->data,dfaLastLen(),srcflg,dstflg);
          cvtflg=takeShort(&DSTDAT->number,1);
          cvtflg&=takeShort(&DSTDAT->joined,1);
          for (i=0 ; i < 2 ; i++) {
               cvtflg&=takeChar(DSTDAT->player[i].userid,UIDSIZ);
               cvtflg&=takeShort(&DSTDAT->player[i].pieces,1);
               cvtflg&=takeShort(&DSTDAT->player[i].kings,1);
               cvtflg&=takeShort(&DSTDAT->player[i].draw,1);
               cvtflg&=takeChar(NULL,39);
          }
          cvtflg&=takeChar(DSTDAT->turn,UIDSIZ);
          cvtflg&=takeChar(DSTDAT->last_date,11);
          cvtflg&=takeChar(DSTDAT->last_move,30);
          cvtflg&=takeShort(DSTDAT->board,64);
          cvtflg&=takeShort(&DSTDAT->over,1);
          cvtflg&=takeChar(NULL,95);
          if (cvtflg&1) {
               dfaSetBlk(dstbb);
               dfaInsert(dstbb->data);
          }
          dfaSetBlk(srcbb);
     }
     dfaClose(srcbb);
     dfaClose(dstbb);
     dfcClrRecs();
     clsvid();
EXCEPT
     return(0);
}
