#include "LaneGroup.hpp"



LaneGroup::LaneGroup(int numLanes, std::string dirname, std::string lgname) :
 numLanes(numLanes),lgName(lgname),dirName(dirname) {
    lanes = new Lane[numLanes];
}

LaneGroup::~LaneGroup() {
    delete[] lanes;
}


void LaneGroup::setLane(int index, std::string laneNumber, double saturationFlowRate, TurnType turnType) {
    if (index >= 0 && index < numLanes) {
        lanes[index].laneNumber = laneNumber;
        lanes[index].saturationFlowRate = saturationFlowRate;
        lanes[index].turnType = turnType;
        setSaturationFlowRate();
    }
    else{
        std::cerr << "LaneGroup::setLane index out of range"<<std::endl;
    }
}

void LaneGroup::setSaturationFlowRate(){
    double sfr = 0;
    for (int i = 0; i < numLanes; ++i) {
        sfr+=lanes[i].saturationFlowRate;
    }
    this->saturateflowrate = sfr;
}
void LaneGroup::printLaneGroupInfo() const {

    std::cout<<"LaneGroup :"<<lgName<< " Direction :"<<dirName<< std::endl;
    std::cout<<"Total saturateflowrate is : "<<saturateflowrate<<" veh/hr"<<std::endl;
    for (int i = 0; i < numLanes; ++i) {
        std::cout<<"laneNumber: "<<lanes[i].laneNumber<<" info: " 
        <<"saturationFlowRate:"<<lanes[i].saturationFlowRate<<" veh/hr"
        <<" turnType : "<<turnTypeToString(lanes[i].turnType)<<std::endl;
    }
}