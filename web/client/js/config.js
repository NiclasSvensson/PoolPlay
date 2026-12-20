// Static configuration shared across the app.

// The Node server (web/server) serves this page and its API on the same port,
// so "/run" is enough. Live Server (port 5500) serves only the page, so there
// the API is reached on port 3000 of the same host (works from a phone too).
const LIVE_SERVER_PORT = "5500";
const API_PORT = "3000";
export const API_URL = location.port === LIVE_SERVER_PORT
    ? `${location.protocol}//${location.hostname}:${API_PORT}/run`
    : "/run";

// Column signs on the coupon
export const COL_VALUES = ['1', 'X', '2'];

// Strategy names, in the order the backend expects (-m <index>)
export const STRATEGIES = ["Lowest Probability", "Highest Probability", "Leinad Strategy", "Highest EV"];
export const RISK_STRATEGY_INDEX = 2; // "Leinad Strategy" takes a -r risk value

// Game name -> backend game type (-g <type>)
export const GAME_TYPES = {
    stryktipset: 0,
    europatipset: 1,
    topptipset: 2,
    powerplay: 3
};

// Games with their own colour theme (see :root[data-theme] in css/base.css)
export const THEMED_GAMES = ["stryktipset", "europatipset", "topptipset"];
