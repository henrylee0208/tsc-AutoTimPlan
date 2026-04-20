#pragma once

#include <string>

#include "param.hpp"
#include "DataType.hpp"
//defines lane structures
struct Lane {
    Lane(std::string ln = "999", double sfr = 1800.0, TurnType tType=TurnType::LTR) : laneNumber(ln), saturationFlowRate(sfr), turnType(tType) {}
    
    std::string laneNumber="";   //lane number from 0  inside to outside
    double saturationFlowRate=1600.0;  // saturation flow rate
    TurnType turnType = TurnType::N;
};
