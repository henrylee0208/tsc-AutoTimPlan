#pragma once
#include <string>
#include <iostream>
#include "param.hpp"
#include "DataType.hpp"
#include "Lane.hpp"

// define lane structure
class LaneGroup {
    public:
        LaneGroup(int numLanes=1, std::string dirName="D0",std::string lgName="None"); // constructor
        ~LaneGroup(); // destructor

        // double getSaturationFlowRate(int laneNumber) const;
        void setLane(int index,std::string lanenumber,double saturateflowrate, TurnType turnType); // index,laneNumber,saturateflowrate,TurnType
        void printLaneGroupInfo() const;
        void setSaturationFlowRate();

    private:
        Lane* lanes;  
        int numLanes;
        double saturateflowrate;
        std::string lgName;
        std::string dirName;
        

    
};
