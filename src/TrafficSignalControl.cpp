#include "TrafficSignalControl.hpp"

// TrafficSignalControl::TrafficSignalControl(nlohmann::json sig,nlohmann::json seg,nlohmann::json phase,std::tm tm_day)
// :sigset(sig),segmentation(seg),phaseorder(phase),date(tm_day){
//     daygroup = tm_day.tm_wday;
//     if (daygroup ==0) daygroup = 7;


//     createTimingPlan();

// }

TrafficSignalControl::TrafficSignalControl(std::tm tm_day): date(tm_day){
    daygroup = tm_day.tm_wday;
    if (daygroup ==0) daygroup = SUNDAYINDEX;

    //read sigset.json file
    std::ifstream file_sigset(PATH_SIGSET);
        if (!file_sigset.is_open()) {
            writeLog("Could not open sigset.json file",LogMSG::ERR);
            exit(1);
            // throw std::runtime_error("Could not open sigset.json file");
        }
        file_sigset >> sigset;

    //read segmentation.json file
    std::ifstream file_seg(PATH_SEGMENTATION);
        if (!file_seg.is_open()) {
            writeLog("Could not open segmentation.json file",LogMSG::ERR);
            exit(1);
            // throw std::runtime_error("Could not open segmentation.json file");
        }
        file_seg >> segmentation; 
    

    //read phaseorder.json file
    std::ifstream file_phase(PATH_PHASEORDER);
        if (!file_phase.is_open()) {
            writeLog("Could not open phaseorder.json file",LogMSG::ERR);
            exit(1);
            // throw std::runtime_error("Could not open phaseorder.json file");
        }
        file_phase >> phaseorder; 


    createTimingPlan();

}


TrafficSignalControl::~TrafficSignalControl(){

}


void TrafficSignalControl::processTrafficData(const std::vector<TrafficData>& dataVec){
    if (this->weightedvehbytimebylg.empty()){
        this->weightedvehbytimebylg = dataVec;
    }
    else {
        double newWeight = weightedveh * DATADISCOUNT;
        for (auto& result : weightedvehbytimebylg){
            for (const auto& data : dataVec){
                if(data.Approach == result.Approach && data.Dir == result.Dir){
                    result.BigCar = (result.BigCar*weightedveh+data.BigCar*newWeight)/(weightedveh+newWeight);
                    result.Car = (result.Car*weightedveh+data.Car*newWeight)/(weightedveh+newWeight);
                    result.Motor = (result.Motor*weightedveh+data.Motor*newWeight)/(weightedveh+newWeight);
                    result.total_PCU = (result.total_PCU*weightedveh+data.total_PCU*newWeight)/(weightedveh+newWeight);
                break;
            }

            }
            


        }
    }
}

void TrafficSignalControl::createTimingPlan(){
    timingplan.clear();
    // setting planid
    int planid = SIGSETID_BEG; // setting planid
    for (auto& data : segmentation) {
        if (data["daygroup"]==daygroup){
            TimmingPlan plan;
            plan.daygroup=daygroup;
            plan.seq_index = data["seq_index"];
            plan.sigsetid = data["sigsetid"];
            plan.sig = getsigsetbysigid(plan.sigsetid);
            plan.phaseorderid=getphaseorderbysigset(plan.sigsetid);
            plan.phorder = getphaseorderbyphid(plan.phaseorderid);

            if(planid>SIGSETID_END) {
                plan.planid =SIGSETID_END;
                std::cerr<<"num of plan is more than the range of planid"<<std::endl;
                }
            else{
                plan.planid = std::to_string(planid);
                ++planid;
            }
            
            
            std::string begTime = data["beg_time"];
            plan.DataStartTime = parseTime(begTime);

            std::string endTime = data["end_time"];
            plan.DataEndTime = parseTime(endTime);

            plan.num_phase = (int)plan.phorder["phase"].size();

            plan.cycle  = plan.sig["cycle"];
            plan.offset = plan.sig["offset"];
            plan.min_G  = plan.sig["min_G"];
            plan.max_G  = plan.sig["max_G"];

            // std::cout<<plan.seq_index<<"-"<<plan.phaseorderid<<" ";
            // std::cout<<plan.DataStartTime.tm_hour<<":"<<plan.DataStartTime.tm_min;
            // std::cout<<"num_phase : "<<plan.num_phase<<std::endl;

            // for (auto& data : plan.sig["phase"]){
            //     plan.green.push_back(data["G"]);
            //     plan.yellow.push_back(data["Y"]);
            //     plan.allred.push_back(data["AR"]);
            //     plan.pedflash.push_back(data["Pedflash"]);
            //     plan.pedgreen.push_back(data["PedRed"]);
            // }

            plan.is_pedtimeincluded = PEDTIME_INCLUDED;

            timingplan.push_back(plan);

        }
    }
}

void TrafficSignalControl::calc_timing_plan(){
   
   // calc timing plan by each timingplan
   for (auto& tplan : timingplan){
        set_Ped_Y_ARtime(tplan);
        calc_greenratio(tplan);
    }
}

void TrafficSignalControl::set_Ped_Y_ARtime(TimmingPlan& timeplan){
    timeplan.yellow.clear();
    timeplan.allred.clear();
    timeplan.pedflash.clear();
    timeplan.pedred.clear();

    for(int i=0; i<timeplan.num_phase;i++){
        std::string phid = std::to_string(i+1);

        bool unfind = true;
        for(auto& phase_item : timeplan.sig["phase"]){
            if(phase_item["phid"]==phid){
                timeplan.yellow.push_back(phase_item["Y"]);
                timeplan.allred.push_back(phase_item["AR"]);
                timeplan.pedflash.push_back(phase_item["PedFlash"]);
                timeplan.pedred.push_back(phase_item["PedRed"]);
                unfind = false;
                break;
            }
        }
        if(unfind) {
            std::string s_log = "Can't find sigid:"+ timeplan.sig["sigsetid"].get<std::string>() + " Phase :" + phid +" signal data";
            writeLog(s_log,LogMSG::ERR);
            // std::cerr<<"Can't find sigid:"<<timeplan.sig["sigsetid"]<<" Phase :"<<phid<<" signal data"<<std::endl;
        }
    }
}

void TrafficSignalControl::calc_greenratio(TimmingPlan& timeplan){

    //clear green vector
    timeplan.green.clear();

    // std::cout<<timeplan.DataStartTime.tm_hour<<":"<<timeplan.DataStartTime.tm_min<<std::endl;
    // std::cout<< timeplan.phorder["phase"].dump(4)<<std::endl;

    // get clv from searching all phase's lanegroup
    std::vector<std::pair<int,double>> maxclvbyphase;

    for (const auto& phase_item : timeplan.phorder["phase"].items()){

        std::string ph_name = phase_item.key();
        // std::cout << "Phase " << ph_name << " LaneGroups: ";

        double maxclv = -1;
        for (const auto& laneGroup : phase_item.value()["LaneGroup"]) {
            
            for(auto & trfdata :weightedvehbytimebylg){
                if (trfdata.lgname ==laneGroup && timeplan.DataStartTime.tm_hour == trfdata.DataStartTime.tm_hour && timeplan.DataStartTime.tm_min == trfdata.DataStartTime.tm_min){
                    
                    double clv = trfdata.total_PCU/trfdata.sfr;
                    if(maxclv<clv) maxclv = clv;
                }
            }
        }
        if(maxclv >=0) maxclvbyphase.push_back(std::make_pair(std::stoi(ph_name),maxclv));


    }

    //calc green ratio
    std::vector<std::pair<int,double>> greenratio;
    double sum_maxclv=0;

    //get sum of maxclv
    for (auto& data : maxclvbyphase){
        sum_maxclv+=data.second;
    }
    //calc greenratio
    for (auto& data : maxclvbyphase){

        double ratio=0;
        
        if (sum_maxclv>0) ratio = data.second/sum_maxclv;
        greenratio.push_back(std::make_pair(data.first, ratio));
    }

    //get total green
    double total_green = (double)timeplan.sig["cycle"]; //set cycletime as initial
    for (const auto& sig_phase : timeplan.sig["phase"]){
        // skip G is fixed 
        if(sig_phase["G"]>0) total_green = total_green - (int)sig_phase["G"];
        total_green = total_green - (int)sig_phase["Y"] - (int)sig_phase["AR"];
    }
    
    //calc greentime
    std::vector<int> tmp_g;
    std::vector<bool> fixed_g;
    for (const auto& sig_phase : timeplan.sig["phase"]){
        
        std::string s_sigid = sig_phase["phid"];
        int sigid=std::stoi(s_sigid);

        //push ["G"] if it fixed in sigset
        if(sig_phase["G"]>0){
            tmp_g.push_back(sig_phase["G"]);
            fixed_g.push_back(true);
        }
        else{
            auto it = std::find_if(greenratio.begin(), greenratio.end(), 
                           [sigid](const std::pair<int, double>& p) {
                               return p.first == sigid;
                           });
            if (it != greenratio.end()) {
                //found green ratio
                tmp_g.push_back((int)std::round(it->second*total_green));
            } 
            else {
                std::cerr << "No matching greenratio in std::vector<std::pair<int,double>> green ratio" << std::endl;
            }
        fixed_g.push_back(false);
        }
    }

    //check min g and max g
    double res=0; // get res value
    for (int i=0;i<timeplan.num_phase;i++){
        if(fixed_g[i]==false && tmp_g[i]>timeplan.sig["max_G"]){
            tmp_g[i] = timeplan.sig["max_G"];
            fixed_g[i] = true;
            res = res +((int)timeplan.sig["max_G"]-tmp_g[i]);
        }
        else if(fixed_g[i]==false && tmp_g[i]<timeplan.sig["min_G"]){
            tmp_g[i] = int(timeplan.sig["min_G"]);
            fixed_g[i] = true;
            res = res +(int(timeplan.sig["min_G"])-tmp_g[i]);
        }
    }

    //set res to the phase which is not fixed and will not over the limit
    for (int i=0;i<timeplan.num_phase;i++){
        if(res>0 && fixed_g[i]==false && tmp_g[i]+res <timeplan.sig["max_G"]){
            tmp_g[i] = tmp_g[i]+(int)res;
            res = 0;
            break;
        }
        else if(res<0 && fixed_g[i]==false && tmp_g[i]-res >timeplan.sig["min_G"]){
            tmp_g[i] = tmp_g[i]-(int)res;
            res=0;
            break;
        }
        else;
    } 
    if (res!=0) std::cerr<<"Value Error when setting green time, might not equal to cycle"<<std::endl;
    
    //check sum of tmp_g is equal to total_green
    int total_time=0;
    for (auto& g : tmp_g){
        total_time+=g;
    }
    // check res value 
    int res_total = (int)total_green-total_time;
    for (int i=0;i<timeplan.num_phase;i++){
        if(res_total > 0 && fixed_g[i]==false && tmp_g[i]-res >timeplan.sig["min_G"]){
            tmp_g[i] = tmp_g[i]-(int)res;
            res_total=0;
            break;
        }
        else if(res_total<0 && fixed_g[i]==false && tmp_g[i]+res >timeplan.sig["Max_G"]){
            tmp_g[i] = tmp_g[i]+(int)res;
            res_total=0;
            break;
        }
        else;
    }
    if (res_total!=0) std::cerr<<"Value Error when setting green time, might not equal to cycle"<<std::endl;
    

    //set greentime
    for (int i=0;i<timeplan.num_phase;i++){
        if(PEDTIME_INCLUDED) timeplan.green.push_back(tmp_g[i]);
        else timeplan.green.push_back(tmp_g[i]-timeplan.pedflash[i]-timeplan.pedred[i]);
    }

    // for (auto& value :maxclvbyphase){
    //     std::cout << value.first<<"-"<<value.second<<std::endl;
    // }


    //find max PCU in all phase
    // for(auto& ph : timeplan.phorder["phase"]){
    //     std::cout<<ph.key()<<" ";
    // }
    // std::cout<<std::endl;

    
}

void TrafficSignalControl::printTimingPlan() const{
    std::cout<<"-------------------------"<<std::endl;
    for (auto& tplan : timingplan){
        std::cout<<tplan.DataStartTime.tm_hour<<":"<<tplan.DataStartTime.tm_min<<std::endl;
        for(int i=0;i<tplan.num_phase;i++){
            std::cout<<"Phase "<<i+1<<" : ";
            std::cout<<tplan.green[i]<<" "<<tplan.pedflash[i]<<" "<<tplan.pedred[i]<<" "<<tplan.yellow[i]<<" "<<tplan.allred[i];
            std::cout<<std::endl;
        }
        std::cout<<"-------------------------"<<std::endl;
    }
}

void TrafficSignalControl::outputTimingPlantoCSV() const{

    std::string s_date = std::to_string(date.tm_year+1900)+"-"+std::to_string(date.tm_mon+1)+"-"+std::to_string(date.tm_mday);
    std::string filepath = PATH_OUTPUTFOLDER+s_date+PATH_OUTPUT_TIMINGPLAN_CSV;
    std::ofstream outFile(filepath);

    //fist line 
    outFile <<"Daygroup,seq_index,planid,phaseorderid,StartTime,EndTime,";
    for (int i = 0; i <5;i++){
        outFile <<"Phase_"<<i+1<<"_G,"<<"Phase_"<<i+1<<"_PedFlash,"<<"Phase_"<<i+1<<"_PedRed,"<<"Phase_"<<i+1<<"_Y,"<<"Phase_"<<i+1<<"_R,";
    }
    outFile <<std::endl;

    //data
    for(auto& tplan : timingplan){
        outFile<<tplan.daygroup<<","<<tplan.seq_index<<","<<tplan.planid<<","<<tplan.phaseorderid<<",";
        outFile<<tplan.DataStartTime.tm_hour<<":"<<tplan.DataStartTime.tm_min<<",";
        outFile<<tplan.DataEndTime.tm_hour<<":"<<tplan.DataEndTime.tm_min<<",";
        for (int i=0;i<tplan.num_phase;i++){
            outFile<<tplan.green[i]<<","<<tplan.pedflash[i]<<","<<tplan.pedred[i]<<",";
            outFile<<tplan.yellow[i]<<","<<tplan.allred[i]<<",";
        }
        outFile<<std::endl;
    }
    
    
}

void TrafficSignalControl::outputTimingPlantoJSON(std::string intr_name)const{
    std::string s_date = std::to_string(date.tm_year+1900)+"-"+std::to_string(date.tm_mon+1)+"-"+std::to_string(date.tm_mday);
    std::string filepath = PATH_OUTPUTFOLDER+s_date+PATH_OUTPUT_TIMINGPLAN_JSON;
    std::ofstream outFile(filepath);



    // create a json format
    nlohmann::json output_timingPlan;

    for(auto& tplan : timingplan){
        

        //write phase info into json
        nlohmann::json phases=nlohmann::json::array();
        for (int i=0;i< tplan.num_phase;i++){
            nlohmann::json ph;
            ph={
                {"phid",i+1 },
                {"G",tplan.green[i]},
                {"PedFlash",tplan.pedflash[i]},
                {"PedRed",tplan.pedred[i]},
                {"Y",tplan.yellow[i]},
                {"AR",tplan.allred[i]},
            };
            phases.push_back(ph);
        }

        //write time into string


        //put all info into entry
        nlohmann::json entry ={
            {"IntrName",intr_name},
            {"Daygroup",tplan.daygroup},
            {"Seq_index",tplan.seq_index},
            {"Planid",std::stoi(tplan.planid)},
            {"PhaseorderID",tplan.phaseorderid},
            {"StartTime",timeToString_hhmm(tplan.DataStartTime)},
            {"EndTime",timeToString_hhmm(tplan.DataEndTime)},
            {"Phase",phases},
        };

        output_timingPlan.push_back(entry);
    }    

    outFile<<output_timingPlan.dump(4);

    outFile.close();


}

std::string TrafficSignalControl::getphaseorderbysigset(std::string sigid){

    std::string phid="";

    for (const auto& data : sigset){
        if(data["sigsetid"]==sigid){
            phid  = data["phaseorderid"];
            return phid;
        }
    }

    std::cerr <<"sigset:"<<sigid<< "has no phase order matched"<<std::endl;
    return phid;

}

nlohmann::json TrafficSignalControl::getphaseorderbyphid(std::string phid){
    nlohmann::json ph;
    for (const auto& data : phaseorder){
        if(data["id"]==phid){
            ph = data;
            return ph;
        }
    }

    return ph;
}

nlohmann::json TrafficSignalControl::getsigsetbysigid(std::string sigid){
    nlohmann::json sig;
    for (const auto& data : sigset){
        if(data["sigsetid"]==sigid){
            sig = data;
            return sig;
        }
    }

    return sig;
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

const std::vector<TrafficData>& TrafficSignalControl::getweightedvehbytimebylg() const{
    return this->weightedvehbytimebylg;
}

std::vector<TimmingPlan>& TrafficSignalControl::gettimingplan(){
    return this->timingplan;
}

const std::tm& TrafficSignalControl::getfiledate(){
    return date;
}



// TrafficSignalControl::std::optional<json> findBySigset(const std::string& sigsetNum) const {
//     for (const auto& item : sigset) {
//         if (item.at("sigset") == sigsetNum) {
//             return item; // Return the matching JSON object
//         }
//     }
//     return std::nullopt; // Correctly return std::nullopt if not found
// }