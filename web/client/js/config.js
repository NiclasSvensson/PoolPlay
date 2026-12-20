// Static configuration shared across the app.

export const API_URL = "http://localhost:3000/run";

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
