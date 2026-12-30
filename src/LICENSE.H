/***************************************************************************
 *                                                                         *
 *   LICENSE.H                                                             *
 *                                                                         *
 *   The activation check of Tournament Checkers, a part of CHECKERS.C.    *
 *   It stands in a file of its own so that it can be left out of a        *
 *   published copy.  Do not publish or commit it.                         *
 *                                                                         *
 ***************************************************************************/

#ifdef GCWINNT
long license_steps[3]={1997792L,2394813L,9288717L};
long license_factor=73L;
#else
long license_steps[3]={9327313L,1910910L,7172903L};
long license_factor=19L;
#endif

#ifdef GCWINNT
SHORT
#else
int
#endif
is_activated(void)                /* does the code fit this BBS?           */
{
#ifdef GCWINNT
     int   i=0;
#else
     int i=0;
#endif
     unsigned long number;
     unsigned long factor;

     number=atol(bturno);
     factor=number*license_factor%100000007UL%9+1;
     number/=2;
     do {
          i++;
          number+=license_steps[i%3];
     } while (number < 101111112UL);
#ifdef GCWINNT
     return(number*factor == atol(activation));
#else
     if (number*factor == atol(activation)) {
          return(1);
     }
     return(0);
#endif
}
