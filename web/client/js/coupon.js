// The "Cupon" card: grid of 1/X/2 buttons per game.
import { COL_VALUES } from './config.js';
import { state } from './state.js';

const gridContainer = document.getElementById('button-grid');

const MAX_ACTIVE_PER_ROW = 2;

// Build the grid with placeholder labels/odds; fill it with updateGrid()
export function renderGrid() {
    gridContainer.innerHTML = "";
    state.buttonElements = [];
    state.gameLabels = [];

    for (let r = 0; r < state.rows; r++) {
        const gameLabel = document.createElement('div');
        gameLabel.className = 'game-label';
        gameLabel.dataset.row = r;
        gameLabel.textContent = `Game ${r + 1}`;
        gridContainer.appendChild(gameLabel);
        state.gameLabels.push(gameLabel);

        state.buttonElements[r] = [];
        for (let c = 0; c < state.cols; c++) {
            const btn = createButton(r, c);
            gridContainer.appendChild(btn);
            state.buttonElements[r][c] = btn;
        }
    }
}

function createButton(r, c) {
    const btn = document.createElement('button');
    btn.className = 'grid-btn';
    btn.dataset.row = r;
    btn.dataset.col = c;

    const label = document.createElement('span');
    label.className = 'label';
    label.textContent = COL_VALUES[c];

    const oddsText = document.createElement('span');
    oddsText.className = 'odds';
    oddsText.textContent = '-';

    const percentText = document.createElement('span');
    percentText.className = 'percent';
    percentText.textContent = '-%';

    btn.append(label, oddsText, percentText);
    btn.addEventListener('click', () => toggleButton(r, c));
    return btn;
}

// At most two active signs per row
function toggleButton(r, c) {
    const btn = state.buttonElements[r][c];
    const activeCount = state.buttonElements[r].filter(b => b.classList.contains('active')).length;

    if (btn.classList.contains('active')) {
        btn.classList.remove('active');
        state.buttonState[r][c] = false;
    } else if (activeCount < MAX_ACTIVE_PER_ROW) {
        btn.classList.add('active');
        state.buttonState[r][c] = true;
    }
}

export function updateGrid(games, odds, percentages) {
    for (let r = 0; r < state.rows; r++) {
        if (state.gameLabels[r]) state.gameLabels[r].textContent = games?.[r] || `Game ${r + 1}`;

        for (let c = 0; c < state.cols; c++) {
            const btn = state.buttonElements[r][c];
            if (!btn) continue;

            const oddsSpan = btn.querySelector('.odds');
            const percentSpan = btn.querySelector('.percent');

            if (oddsSpan) oddsSpan.textContent = odds?.[r]?.[c] ?? '-';
            if (percentSpan) percentSpan.textContent = (percentages?.[r]?.[c] ?? '-') + '%';
        }
    }
}
