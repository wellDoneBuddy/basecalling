/*
 * @kangkang,≤È’“field
 */
#ifndef _FIELD_H_
#define _FIELD_H_

#include <vector>
#include <utility>
#include "image.h"

/*
 * multithread
 */
class field{
public:
       field(){            
       }
       ~field(){}
public:
       std::vector< std::vector< std::pair<int, int> > > getField2(image& , std::vector< std::vector< std::pair<int, int> > > &);
       double winSum(std::vector< std::vector<pre> > &, int , int , int , int , int , int);       
private:
       const static short int rg = 25;//////////////////////////////////////
       const static short int ns = 2;///////////////////////////////////////
       const static short int rd = 120;/////////////////////////////////////
       const static short int r = 6;/////////////////////////////////////// 
};
#endif 
