
#include "DataType.hpp"

std::string turnTypeToString(TurnType turnType) {
    switch (turnType) {
        case TurnType::L:
            return "L";
        case TurnType::T:
            return "T";
        case TurnType::R:
            return "R";
        case TurnType::LT:
            return "LT";
        case TurnType::TR:
            return "TR";
        case TurnType::LR:
            return "LR";
        case TurnType::LTR:
            return "LTR";
        default:
            return "ERROR TURN TYPE";
    }
}

std::string turnTypeToString(std::vector<TurnType> turnType) {
    
    std::string s_out="";
    for (auto& turn : turnType){
        switch (turn) {
            case TurnType::L:
                s_out=s_out+ "L";
                break;
            case TurnType::T:
                s_out=s_out+ "T";
                break;
            case TurnType::R:
                s_out=s_out+ "R";
                break;
            case TurnType::LT:
                s_out=s_out+ "LT";
                break;
            case TurnType::TR:
                s_out=s_out+ "TR";
                break;
            case TurnType::LR:
                s_out=s_out+ "LR";
                break;
            case TurnType::LTR:
                s_out=s_out+ "LTR";
                break;
            default:
                s_out=s_out+ "N";
                break;
        }
    }
    return s_out;
   
}

// �o�Ө�ƱN TurnType �ഫ���������r�����X
std::vector<TurnType> getTurnTypeLetters(TurnType type) {

    std::vector<TurnType> sturntype;
    switch (type) {
        case TurnType::L: sturntype.push_back(TurnType::L);
        case TurnType::T: sturntype.push_back(TurnType::T);
        case TurnType::R: sturntype.push_back(TurnType::R);
        case TurnType::LT: 
            sturntype.push_back(TurnType::L);
            sturntype.push_back(TurnType::T);
        case TurnType::TR: 
            sturntype.push_back(TurnType::T);
            sturntype.push_back(TurnType::R);
        case TurnType::LR: 
            sturntype.push_back(TurnType::L);
            sturntype.push_back(TurnType::R);

        case TurnType::LTR:
            sturntype.push_back(TurnType::L);
            sturntype.push_back(TurnType::T);
            sturntype.push_back(TurnType::R);

        default:
            break;
    }

    return sturntype;

}

TurnType stringToTurnType(std::string s) {
    if (s == "L") return TurnType::L;
    else if (s == "S") return TurnType::T;
    else if (s == "T") return TurnType::T;
    else if (s == "R") return TurnType::R;
    else if (s == "LT") return TurnType::LT;
    else if (s == "TL") return TurnType::LT;
    else if (s == "LR") return TurnType::LR;
    else if (s == "RL") return TurnType::LR;
    else if (s == "TR") return TurnType::TR;
    else if (s == "RT") return TurnType::TR;
    else if (s == "LTR") return TurnType::LTR;
    else if (s == "LRT") return TurnType::LTR;
    else if (s == "TRL") return TurnType::LTR;
    else if (s == "TLR") return TurnType::LTR;
    else if (s == "RTL") return TurnType::LTR;
    else if (s == "RLT") return TurnType::LTR;
    else return TurnType::N;
}

bool isTurnTypeExists(std::vector<TurnType> v_turn, TurnType turn){

    for (auto const& t : v_turn){

        if(t ==turn){
            return true;
        }
    }
    return false;
}

std::string dateToString(const std::tm& time) {
    char buffer[CHARBUFFERSIZE];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", &time);
    return std::string(buffer);
}

// Helper function to parse a time string into std::tm format (time without date).
std::tm parseTime(const std::string& timeStr) {
    std::tm time = {};
    std::istringstream ss(timeStr);
    ss >> std::get_time(&time, "%H:%M");
    if (ss.fail()) {
        std::cerr << "Failed to parse time: " << timeStr << std::endl;
    }
    return time;
}


std::string currentDateTime() {
    std::time_t now = std::time(nullptr);
    char buf[CHARBUFFERSIZE];

    std::tm localTime;
    localtime_s(&localTime, &now);  // �ϥ� localtime_s ���N localtime

    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &localTime);  // �ǤJ���a�ɶ�������

    return std::string(buf);
}



void writeLog(const std::string& message,LogMSG ltype) {
    std::string logname = PATH_LOGFILE;
    std::ofstream logfile(logname, std::ios_base::app); // �H�l�[�Ҧ����}���
    if (logfile.is_open()) {
        logfile << "[" << currentDateTime() << "] ";
        
        if(ltype == LogMSG::INFO) {logfile<<"[INFO] ";}
        else if(ltype == LogMSG::ERR) {logfile<<"[ERROR] ";}
        else if(ltype == LogMSG::WARNING) {logfile<<"[WARNING] ";}
        else;

        logfile<< message << std::endl;
        logfile.close();
    } else {
        std::cerr << "Unable to open log file." << std::endl;
    }
}

std::string timeToString_hhmm(const std::tm& timeStruct) {
    std::ostringstream oss;
 
    // Add the hour and minute to the string stream
    if (timeStruct.tm_hour < 10) {
        oss << '0'; // Add leading zero for hours less than 10
    }
    oss << timeStruct.tm_hour << ":";
 
    if (timeStruct.tm_min < 10) {
        oss << '0'; // Add leading zero for minutes less than 10
    }
    oss << timeStruct.tm_min;
 
    return oss.str();
}