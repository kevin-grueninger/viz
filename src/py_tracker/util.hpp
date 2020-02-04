#pragma once
#include <utility>

namespace tracker_util{

struct Face
{
    double l,r,t,b;
    Face(double left,double  right, double top, double bottom)
    : l(left), r(right), t(top), b(bottom)
    {}

    std::pair<double, double> center(){
        return std::make_pair<double, double>(l - r, t - b);
    }

    double left(){return l;}
    double right(){return r;}
    double top(){return t;}
    double bottom(){return b;}
};

}
