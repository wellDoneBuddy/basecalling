/*
 * @kangkang,假设图像为线性畸变
 */
#include "grid.h"

using namespace std;
using namespace cv;
using namespace GT;

void grid::modifyGrid(vector< vector< pair<float, float> > >  &gd, map< pair<float, float>, bool > &peak, vector< vector< bool > > &flag, vector<double> &mr){
long counter = 0; 
int i = 0;       
	for(vector< vector< pair<float, float> > >::iterator it = gd.begin(); it != gd.end(); it++, i++){  
        int j = 0;      
	    for(vector< pair<float, float> >::iterator itt = (*it).begin(); itt != (*it).end(); itt++, j++){ 
             int x = round((*itt).first);
             int y = round((*itt).second);                                     
             if(peak.find(make_pair(x, y)) != peak.end()){counter ++; flag[i][j] = true;}         
         }                       	
     }	           
     
    //cout<<"MRL:"<<(counter * 1.0 / peak.size())<<endl;	    
}

vector< vector< vector< pair<float, float> > > > grid::fit(image &im, vector< vector< pair<int, int> > > &ckp, vector< pair<float, float> > &peak, vector< vector< vector< bool > > > &outflag, vector<double> &mr){
	 vector< vector< vector< pair<float, float> > > > resPosition;
         int tcn = 0;
         map< pair<float, float>, bool > fpeak;
         for(vector< pair<float, float> >::iterator itp = peak.begin(); itp != peak.end(); itp++){
                     int x = round((*itp).first);
                     int y = round((*itp).second); 
                     fpeak[make_pair(x, y)] = true;                    
         }
         for(vector< vector< pair<int, int> > >::iterator it = ckp.begin(); it != ckp.end(); it++, tcn++){
 
         //cout<<"Field "<<tcn<<endl; 
      
      vector< vector< pair<float, float> > > pr;  

/*
        vector<Point2f> corners(4);
    	corners[0] = Point2f(0, 0);  
    	corners[1] = Point2f(0, dnb * step - step);  
    	corners[2] = Point2f(dnb * step - step, 0);  
    	corners[3] = Point2f(dnb * step - step, dnb * step - step);  
    	vector<Point2f> corners_trans(4); 
        Mat transform; 
    	corners_trans[0] = Point2f((*it)[0].first,(*it)[0].second);  
    	corners_trans[1] = Point2f((*it)[1].first,(*it)[1].second);  
    	corners_trans[2] = Point2f((*it)[2].first,(*it)[2].second);  
    	corners_trans[3] = Point2f((*it)[3].first,(*it)[3].second );	
        transform = getPerspectiveTransform(corners,corners_trans);        
        double p1 = transform.at<double>(0,0);
        double p2 = transform.at<double>(0,1);
        double p3 = transform.at<double>(0,2);
        double p4 = transform.at<double>(1,0);
        double p5 = transform.at<double>(1,1);
        double p6 = transform.at<double>(1,2);
      
      for(int l1 = 0; l1 < dnb; l1++){
              vector< pair<float, float> > ptt;
              for(int l2 = 0; l2 < dnb; l2++){                    
                    float x0 = l1 * step;
                    float y0 = l2 * step;                                        
                    float x = p1 * x0 + p2 * y0 + p3;
                    float y = p4 * x0 + p5 * y0 + p6;
                    ptt.push_back(make_pair(x, y));                      
              }        
              pr.push_back(ptt);
      }  
     */   

      //边缘采用grid抽样，得到平行四边形的四个参数，然后对每个图画出固定grid 
      //细致画网格：通过找出所有check点，求解网格 
      for(int l1 = 0; l1 < dnb; l1++){
              vector< pair<float, float> > ptt;
              float xb = (*it)[0].first + ((*it)[2].first - (*it)[0].first) * 1.0 / (dnb - 1) * l1;
              float yb = (*it)[0].second + ((*it)[2].second - (*it)[0].second) * 1.0 / (dnb - 1) * l1;
              float xe = (*it)[1].first + ((*it)[3].first - (*it)[1].first) * 1.0 / (dnb - 1) * l1;
              float ye = (*it)[1].second + ((*it)[3].second - (*it)[1].second) * 1.0 / (dnb - 1) * l1;
              for(int l2 = 0; l2 < dnb; l2++){                    
                    float x = xb + (xe - xb) * 1.0 / (dnb - 1) * l2;
                    float y = yb + (ye - yb) * 1.0 / (dnb - 1) * l2;
                    ptt.push_back(make_pair(x, y));                                                       
              }        
              pr.push_back(ptt);
      }       
          
    vector< vector< bool > > flag(pr.size(), vector< bool >(pr[0].size(), false));
    modifyGrid(pr, fpeak, flag, mr);    

    outflag.push_back(flag);
    resPosition.push_back(pr);
}
	return resPosition;
}

