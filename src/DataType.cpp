
#include "DataType.hpp"

const char* turnTypeToString(TurnType turnType) {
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

TurnType stringToTurnType(std::string s) {
    // 將字串排序，確保 "TLR" 等價於 "LTR"
    if (s == "L") return TurnType::L;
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