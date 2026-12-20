// Entry point: wires the UI modules together and talks to the backend.
import { state, resetButtonState, currentGame } from './state.js';
import { fetchAvailableGames, fetchGameInfo, runSimulation } from './api.js';
import { API_URL } from './config.js';
import { applyTheme } from './theme.js';
import { populateGameSelect, populateStrategySelect, selectedGameIndex, readConfig, onGameChange } from './configForm.js';
import { renderGrid, updateGrid } from './coupon.js';
import { computeDistribution, drawDistribution } from './distribution.js';
import { renderHistogram } from './histogram.js';
import { downloadTips } from './exportTips.js';
import { initCardHeights } from './layout.js';

const statsCard = document.getElementById('statsCard');
const submitBtn = document.getElementById('btn');
const saveBtn = document.getElementById('save');
const output = document.getElementById('output');

function showError(message, err) {
    console.error(err);
    output.textContent = message;
    output.classList.add('error');
}

function clearError() {
    output.textContent = '';
    output.classList.remove('error');
}

// Load odds/percentages for the selected game and rebuild the coupon
async function loadSelectedGame() {
    state.gameSelected = selectedGameIndex();
    applyTheme(currentGame()?.[0]);

    let info;
    try {
        info = await fetchGameInfo(currentGame(), state.buttonState);
    } catch (err) {
        showError('Could not load the selected game from the server.', err);
        return;
    }
    clearError();
    const { games, odds, percentages } = info;

    state.rows = games.length;
    resetButtonState();
    renderGrid();
    updateGrid(games, odds, percentages);
}

async function submit() {
    const cfg = readConfig();
    state.gameSelected = selectedGameIndex();

    statsCard.classList.add('loading');
    submitBtn.disabled = true;
    submitBtn.textContent = 'Running…';

    try {
        state.result = await runSimulation(cfg, state.buttonState);
        clearError();
    } catch (err) {
        showError('The simulation failed. Check that the server is running.', err);
        return;
    } finally {
        statsCard.classList.remove('loading');
        submitBtn.disabled = false;
        submitBtn.textContent = 'Submit';
    }

    state.signDistribution = computeDistribution(state.result, state.rows, state.cols);
    drawDistribution(state.signDistribution);
    renderHistogram(state.result.map(r => r[1]), 15);
}

async function init() {
    initCardHeights();
    populateStrategySelect();
    renderGrid();

    try {
        state.gamesMatrix = await fetchAvailableGames(state.buttonState);
    } catch (err) {
        showError(`Could not reach the server at ${API_URL}. Is it running?`, err);
        return;
    }
    populateGameSelect(state.gamesMatrix);
    await loadSelectedGame();
}

onGameChange(loadSelectedGame);
submitBtn.addEventListener('click', submit);
saveBtn.addEventListener('click', () => downloadTips(currentGame(), state.result));

init();
