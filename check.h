/*
 * @kangkang,≤È’“check 
 */
#ifndef _CHECK_H_
#define _CHECK_H_

#include "image.h"

class check{
public:
       check(){
               r = 6;//////////////////////////////// 
               step = 250;/////////////////////////// 
               rg = 25;//////////////////////////////
               sr = 4;///////////////////////////////
       }
       ~check(){} 
public:
       std::vector< std::vector< std::pair<int, int> > > getCheck(image &);
       std::vector< std::vector< std::pair<int, int> > > getV(image &);
       double stdf(std::vector<double> &);
private:
        int step;
        int r;
        int rg;
        int sr;
};

#endif
