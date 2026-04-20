#pragma once
#include <string>
#include <iostream>
#include <vector>
#include "param.hpp"
#include "DataType.hpp"
#include "Lane.hpp"

// define lane structure
class LaneGroup {
    public:
        LaneGroup(int nlane, std::string dname, std::string lgn); // constructor
        ~LaneGroup(); // destructor

        // double getSaturationFlowRate(int laneNumber) const;
        void setLane(int index,std::string lanenumber,double saturateflowrate, TurnType turnType); // index,laneNumber,saturateflowrate,TurnType
        void printLaneGroupInfo() const;
        void setSaturationFlowRate();

        std::string getlgName();
        std::string getdApproachName();
        std::vector<TurnType> getlgturntype();
        double getsaturationflowrate();
        bool isTurnTypeExists(const std::vector<TurnType>& turnTypes, TurnType newTurnType);


    private:
        Lane* lanes;  
        int numLanes=1;
        double saturateflowrate=0.0;
        std::string lgName="None";
        std::string ApproachName="D0";
        std::vector<TurnType> lgturntype;
        

    
};
