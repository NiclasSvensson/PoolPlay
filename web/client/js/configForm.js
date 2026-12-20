// The "Configure" card: game select, strategy select and input fields.
import { STRATEGIES, RISK_STRATEGY_INDEX } from './config.js';
import { state } from './state.js';

const selectGame = document.getElementById("gameSelect");
const selectStrategy = document.getElementById("strategySelect");
const dynamicFields = document.getElementById("dynamicFields");
const inputBudget = document.getElementById("budget");
const inputFloor = document.getElementById("floor");
const inputCeil = document.getElementById("ceil");

export function populateGameSelect(gamesMatrix) {
    gamesMatrix.forEach(([name, , omg]) => {
        const option = document.createElement("option");
        option.value = omg;
        option.textContent = omg !== 0 ? `${name} ${omg}` : name;
        selectGame.appendChild(option);
    });
}

export function populateStrategySelect() {
    STRATEGIES.forEach(strategy => {
        const option = document.createElement("option");
        option.value = strategy;
        option.textContent = strategy;
        selectStrategy.appendChild(option);
    });
    renderStrategyFields();
}

export function selectedGameIndex() {
    return selectGame.selectedIndex;
}

// Show the risk field only for "Leinad Strategy"
function renderStrategyFields() {
    const needsRisk = selectStrategy.selectedIndex === RISK_STRATEGY_INDEX;
    const existing = document.getElementById("risk");
    if (needsRisk && existing) return; // keep what the user typed

    dynamicFields.innerHTML = "";
    if (needsRisk) {
        const input = document.createElement("input");
        input.type = "number";
        input.id = "risk";
        input.placeholder = "Risk";
        input.value = 0;
        input.min = -1;
        input.max = 1;
        input.step = 0.01;
        const label = document.createElement("label");
        label.htmlFor = "risk";
        label.textContent = "Risk";
        dynamicFields.append(label, input);
    }
}

// Read the configuration straight from the fields, so the request always
// matches exactly what is shown on screen.
export function readConfig() {
    const strategy = selectStrategy.selectedIndex;
    const riskInput = document.getElementById("risk");
    return {
        game: state.gamesMatrix[selectGame.selectedIndex],
        strategy,
        risk: strategy === RISK_STRATEGY_INDEX && riskInput ? riskInput.value : null,
        budget: inputBudget.value,
        floor: inputFloor.value,
        ceil: inputCeil.value
    };
}

export function onGameChange(handler) {
    selectGame.addEventListener("change", handler);
}

selectStrategy.addEventListener("change", renderStrategyFields);
