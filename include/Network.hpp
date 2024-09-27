#include "nlohmann/json.hpp"

class Network{
    public:
        Network();
        ~Network();
        
        nlohmann::json getTrafficSignalData() const;

    private:
        nlohmann::json net;
};