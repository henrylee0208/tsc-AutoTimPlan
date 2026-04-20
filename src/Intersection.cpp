#include "Intersection.hpp"

// Intersection::Intersection(std:: string name): intr_name(name){

// }

Intersection::Intersection(){

    nlohmann::json network;

    // try {
    // Example of loading a large JSON file
    std::ifstream file_net(PATH_NETWORK);
    file_net >> network; // Read and parse JSON from the file
    // } catch (const std::exception& e) {
    //     std::cerr << "Error loading JSON data: " << e.what() << std::endl;
    //     exit(1);
    // }
    
    intr = network[0];


    if (intr.empty()){
        writeLog("Load network.json failed",LogMSG::ERR);
        exit(1);
        // std::cerr<<"network.json is empty"<<std::endl;
    }
    this->intr_name =  intr["intr_name"];

    for (const auto& lg : intr["lanegroup"]){
        std::string dir = lg["dir"];
        std::string lg_id = lg["lg_id"];
        int lane_count = static_cast<int>(lg["lane"].size()); 

        // build lanegroup
        laneGroups.push_back(std::make_unique<LaneGroup>(lane_count, dir, lg_id));

        //setting lane
        int ln_index=0;
        for (const auto& ln : lg["lane"]){
            laneGroups.back()->setLane(ln_index,ln["laneid"], ln["saturateflowrate"],stringToTurnType(ln["turntype"]));
            ln_index++;
        }
        
    }
    

}

Intersection::~Intersection() {

}

void Intersection::addLaneGroup(std::unique_ptr<LaneGroup> lg) {
    this->laneGroups.push_back(std::move(lg));  // �ಾ LaneGroup ���Ҧ��v
}

std::vector<std::shared_ptr<LaneGroup>> Intersection:: getLaneGroups(){
    return this->laneGroups;
}

void Intersection::printIntersectionInfo() const {

    std::cout << "Intersection : " << intr_name << std::endl;
    for (size_t i = 0; i < laneGroups.size(); ++i) {
        laneGroups[i]->printLaneGroupInfo();  // ���L�C�� LaneGroup ���H��
    }
}
