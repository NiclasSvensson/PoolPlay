#ifndef WEBFETCHER
#define WEBFETCHER

#include <iostream>
#include <string>
#include <boost/program_options.hpp>
#include <boost/beast.hpp>
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <nlohmann/json.hpp>

#include "constants.hpp"
#include "matrix.hpp"

using namespace std;
namespace beast = boost::beast;
namespace http = beast::http;
namespace net = boost::asio;
namespace ssl = net::ssl;  
using tcp = net::ip::tcp;

class WebFetcher {
    private:
        double pot;
        int gameNum;
        nlohmann::json dataObject;
        string extractJsonObject(const std::string& text, size_t startPos);
        nlohmann::json extractComponentRegistry(const std::string& html);
        void getGames(vector<string> &games, nlohmann::json &jsonGames);
        pair<string, string> getEventTypeStatisticId(vector<string> &etsi, vector<string> &games, int drawNumber);
    public:
        double getPot();
        WebFetcher(int gameName);
        void parseJSON(Matrix& peoplePercents, Matrix& bettingOdds, vector<string> &games, int drawNumber);
        void getAvailableGames(vector<string>& availableGames);
};

#endif