#include "webfetcher.hpp"

WebFetcher::WebFetcher(int gameName) : gameNum(gameName) {
    try {
        net::io_context ioc;
        ssl::context ctx{ssl::context::sslv23_client};
        ctx.set_default_verify_paths();
        tcp::resolver resolver(ioc);
        ssl::stream<beast::tcp_stream> stream(ioc, ctx);
        if (!SSL_set_tlsext_host_name(stream.native_handle(), "spela.svenskaspel.se")) {
            throw beast::system_error(
                beast::error_code(static_cast<int>(::ERR_get_error()), net::error::get_ssl_category()),
                "Failed to set SNI Hostname");
        }
        auto const results = resolver.resolve("spela.svenskaspel.se", "443");
        beast::get_lowest_layer(stream).connect(results);
        stream.handshake(ssl::stream_base::client);

        string game = "/" + GAME_NAMES[gameName];
        char gameArray[game.size() + 1];
        strcpy(gameArray, game.c_str());

        http::request<http::string_body> req{http::verb::get, gameArray, 11};
        req.set(http::field::host, "spela.svenskaspel.se");
        req.set(http::field::user_agent, BOOST_BEAST_VERSION_STRING);
        http::write(stream, req);
        beast::flat_buffer buffer;
        http::response<http::dynamic_body> res;
        http::read(stream, buffer, res);
        std::string html = beast::buffers_to_string(res.body().data());
        dataObject = extractComponentRegistry(html);
        //cout << html << endl;
        //std::cout << dataObject.dump(2) << std::endl;
    }  catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

string WebFetcher::extractJsonObject(const std::string& text, size_t startPos) {
    size_t braceStart = text.find('{', startPos);
    if (braceStart == std::string::npos) return {};

    int depth = 0;
    for (size_t i = braceStart; i < text.size(); ++i) {
        if (text[i] == '{') depth++;
        else if (text[i] == '}') depth--;

        if (depth == 0) {
            return text.substr(braceStart, i - braceStart + 1);
        }
    }
    return {};
}

nlohmann::json WebFetcher::extractComponentRegistry(const std::string& html) {
    const std::string key = "_svs.tipsen.data.preloadedState";

    size_t pos = html.find(key);
    if (pos == std::string::npos) {
        throw std::runtime_error("componentRegistry not found in HTML");
    }

    // Move to first '=' after the key
    pos = html.find('=', pos);
    if (pos == std::string::npos)
        throw std::runtime_error("Malformed componentRegistry assignment");

    // Extract JSON using brace matching
    std::string jsonText = extractJsonObject(html, pos);
    if (jsonText.empty())
        throw std::runtime_error("Failed to extract JSON object");

    // Parse JSON
    try {
        return nlohmann::json::parse(jsonText);
    } catch (const std::exception& e) {
        std::cerr << "JSON parse error: " << e.what() << "\n";
        throw;
    }
}

void WebFetcher::getGames(vector<string> &games, nlohmann::json &jsonGames){
    for (auto& [key, value] : jsonGames.at("drawEvents").items()) {
        games.push_back(string(value.at("eventDescription")));
    }
}

pair<string, string> WebFetcher::getEventTypeStatisticId(vector<string> &etsi, vector<string> &games, int drawNumber) {
    // For topptipset
    int productId, retDrawNumber;
    vector<int> ids;
    
    bool omgFound = false;
    //std::cerr<< dataObject.at("Draws").dump(2) << std::endl;
    for (auto& [key, value] : dataObject.at("Draws").at("entities").items()) {
        //std::cout << value.dump(2) << std::endl;
        //std::cerr << "here1" << std::endl;
        if (drawNumber == -1) {
            getGames(games, value);
            productId = value.at("productId");
            retDrawNumber = value.at("drawNumber");
            pot = stod(string(value.at("currentNetSale")));
            omgFound = true;
            break;
        }
        if (value.at("drawNumber") == drawNumber) {
            for (auto& [k, v] : value.at("drawEvents").items()) {
                ids.push_back(v.at("matchId"));
            }
            getGames(games, value);
            //cout << value.at("productId").dump(2) << endl;
            productId = value.at("productId");
            retDrawNumber = value.at("drawNumber");
            pot = stod(string(value.at("currentNetSale")));
            omgFound = true;
            break;
        }
    }
    if (!omgFound) {
        cout << "No 'omg' with number " << drawNumber << "." << endl;
        throw;
    }
    
    // Get Ids
    int i = 0;
    for (auto& [key, value] : dataObject.at("BetEvents").items()) {
        if (drawNumber != -1) {
            for (int i = 0; i < ids.size(); ++i) {
                if (value.at("matchId") == ids[i] && value.at("eventNumber") == i + 1) {
                    etsi[i] = value.at("eventTypeStatisticId");
                    //cout << etsi[i] << endl;
                }
            }
        } else {
            etsi[(int)value.at("eventNumber") - 1] = (value.at("eventTypeStatisticId"));
        }
    }
    return pair<string, string>(to_string(productId), to_string(retDrawNumber));
}

void WebFetcher::parseJSON(Matrix& peoplePercents, Matrix& bettingOdds, vector<string> &games, int drawNumber) {
    vector<string> etsi(drawNumber == -1 ? 13 : 8);
    pair<string, string> keys = getEventTypeStatisticId(etsi, games, drawNumber);
    vector<string> percents, odds;
    for (auto e : etsi) {
        //std::cout << dataObject.at("EventTypeStatistic").at(e).at("distributions").dump(2) << std::endl;
        for (auto& [key, p] : dataObject.at("EventTypeStatistic").at(e).at("distributions").at(keys.first).at(keys.second).at("current").at("value").items()) {
            try {
                percents.push_back(p);
            } catch(const std::exception& e) {
                percents.push_back("33");
            }
        }
    }
    for (auto e : etsi) {
        for (auto& [key, p] : dataObject.at("EventTypeStatistic").at(e).at("odds").at("current").at("value").items()) {
            try {
                odds.push_back(p);
            } catch(const std::exception& e) {
                odds.push_back("2.0");
            }
        }
    }
    peoplePercents.load(etsi.size(), 3, percents, INTEGER);
    bettingOdds.load(etsi.size(), 3, odds, DECIMAL_POINT);
}

double WebFetcher::getPot(){
    return pot;
}

void WebFetcher::getAvailableGames(vector<string>& availableGames) {
    if (gameNum < 2) {
        if (!dataObject.at("Draws").at("entities").empty()) {
            availableGames.push_back(GAME_NAMES[gameNum]);
        }
    } else {
        for (auto& [key, value] : dataObject.at("Draws").at("entities").items()) {
            string dn = to_string(value.at("drawNumber"));
            availableGames.push_back(GAME_NAMES[gameNum] + ",omg=" + dn);
        }
    }
}