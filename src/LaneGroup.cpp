#include "LaneGroup.hpp"



LaneGroup::LaneGroup(int nlane, std::string dname, std::string lgn){
    lanes = new Lane[nlane];

    numLanes = nlane;
    ApproachName = dname;
    lgName = lgn;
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

        //set lgturntype
        std::vector<TurnType> turnTypeLetter=getTurnTypeLetters(turnType);
        for (auto& letter : turnTypeLetter){
           if(!isTurnTypeExists(lgturntype,letter)){
                lgturntype.push_back(letter);
           }
        }
        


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

    std::cout<<"LaneGroup :"<<lgName<< " Direction :"<<ApproachName<< std::endl;
    std::cout<<"Total saturateflowrate is : "<<saturateflowrate<<" veh/hr"<<std::endl;
    for (int i = 0; i < numLanes; ++i) {
        std::cout<<"laneNumber: "<<lanes[i].laneNumber<<" info: " 
        <<"saturationFlowRate:"<<lanes[i].saturationFlowRate<<" veh/hr"
        <<" turnType : "<<turnTypeToString(lanes[i].turnType)<<std::endl;
    }
}

double LaneGroup::getsaturationflowrate(){
    return saturateflowrate;
}
std::string LaneGroup::getlgName(){
    return this->lgName;
}

std::string LaneGroup::getdApproachName(){
    return this->ApproachName;
}

std::vector<TurnType> LaneGroup::getlgturntype(){
    return this-> lgturntype;
}

bool LaneGroup::isTurnTypeExists(const std::vector<TurnType>& turnTypes, TurnType newTurnType) {
    // �ϥ� for �j���ˬd�O�_���ۦP�� TurnType
    for (const auto& type : turnTypes) {
        if (type == newTurnType) {
            return true;  // �p�G���ۦP���A��^ true
        }
    }
    return false;  // �S�����A��^ false
}