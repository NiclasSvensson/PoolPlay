// Mutable application state shared between modules.

export const state = {
    rows: 13,
    cols: 3,

    // buttonState[row][col]: whether a coupon button is active
    buttonState: [],

    // DOM references for the coupon grid
    gameLabels: [],
    buttonElements: [], // buttonElements[row][col]

    // [name, type, omg] per available game
    gamesMatrix: [],
    gameSelected: 0,

    // Simulation output: [rowText, payout] per row
    result: [],
    // signDistribution[row][col]: percentage of rows with that sign
    signDistribution: []
};

export function resetButtonState() {
    state.buttonState = Array.from({ length: state.rows }, () => Array(state.cols).fill(false));
}

export function currentGame() {
    return state.gamesMatrix[state.gameSelected];
}

resetButtonState();
