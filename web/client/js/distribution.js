// "Sign Distribution": how often each sign appears per game in the result.
import { state } from './state.js';
import { countUp } from './utils.js';

const table = document.getElementById("distributionTable");

// Percentage of result rows with sign 1/X/2 for each game
export function computeDistribution(result, rows, cols) {
    const dist = Array.from({ length: rows }, () => Array(cols).fill(0));
    const signIndex = { "1": 0, "X": 1, "2": 2 };

    for (const [text] of result) {
        let row = 0;
        for (const ch of text) {
            if (ch === "E" || ch === ",") continue;
            if (ch in signIndex) dist[row][signIndex[ch]]++;
            row++;
        }
    }

    return dist.map(row => row.map(count => count / result.length * 100));
}

export function drawDistribution(distribution) {
    table.innerHTML = "";
    let index = 0;

    distribution.forEach((row, r) => {
        const gameLabel = document.createElement("div");
        gameLabel.className = "game-label";
        gameLabel.textContent = state.gameLabels[r]?.textContent || `Game ${r + 1}`;
        table.appendChild(gameLabel);

        row.forEach(value => {
            const cell = document.createElement("div");
            cell.className = "cell";

            const fill = document.createElement("div");
            fill.className = "fill";
            fill.style.height = "0%";

            const label = document.createElement("div");
            label.className = "label";

            cell.append(fill, label);
            table.appendChild(cell);

            // build-up: pop the tile in, then grow the fill and count the label
            const delay = 300 + index * 18;
            cell.classList.add("reveal");
            cell.style.animationDelay = delay + "ms";
            fill.style.transitionDelay = delay + "ms";
            requestAnimationFrame(() => requestAnimationFrame(() => {
                fill.style.height = value + "%";
            }));
            countUp(label, value, v => v.toFixed(1) + "%", 700, delay);
            index++;
        });
    });
}
