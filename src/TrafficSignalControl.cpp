#include "TrafficSignalControl.hpp"

TrafficSignalControl::TrafficSignalControl(nlohmann::json sig,nlohmann::json seg,nlohmann::json phase)
:sigset(sig),segmentation(seg),phaseorder(phase){
    
}
TrafficSignalControl::~TrafficSignalControl(){

}

nlohmann::json TrafficSignalControl:: getsigsetData() const{
    return this->sigset;
}
nlohmann::json TrafficSignalControl:: getphaseordeerData() const{
    return this->phaseorder;
}
nlohmann::json TrafficSignalControl:: getsegmentationData() const{
    return this->segmentation;
}


// TrafficSignalControl::std::optional<json> findBySigset(const std::string& sigsetNum) const {
//     for (const auto& item : sigset) {
//         if (item.at("sigset") == sigsetNum) {
//             return item; // Return the matching JSON object
//         }
//     }
//     return std::nullopt; // Correctly return std::nullopt if not found
// }