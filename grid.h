/*
 * @kangkang,Íø¸ñÄâºÏ
 */
#ifndef _GRID_H_
#define _GRID_H_


#include <vector>
#include <opencv2/core/core.hpp>
#include <opencv2/opencv.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>

#include "image.h"
#include "global.hpp"

#include <vector>
#include <utility>
#include <map>
#include <cmath>

#ifndef PI
#define PI 3.1415926535898
#endif

class grid{
public:
       grid(){
              step = 2; /////////////////////////////////////////                   
       }
       ~grid(){}  
public:
       std::vector< std::vector< std::vector< std::pair<float, float> > > > fit(image &, std::vector< std::vector< std::pair<int, int> > > &, std::vector< std::pair<float, float> > &, std::vector< std::vector< std::vector< bool > > > &, std::vector<double> &); 
       void modifyGrid(std::vector< std::vector< std::pair<float, float> > >  &, std::map< std::pair<float, float>, bool > &, std::vector< std::vector< bool > > &, std::vector<double> &);
private:

        float step;    
        const static unsigned short dnb = 122;//////////////////////////////////                           
};

#endif
