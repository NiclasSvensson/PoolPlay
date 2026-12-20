// Communication with the backend (server/server.js), plus parsing its output.
import { API_URL, GAME_TYPES } from './config.js';

async function runProgram(flags, matrix) {
    const response = await fetch(API_URL, {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ flags, matrix })
    });
    const data = await response.json();
    if (!response.ok) throw new Error(data.error || `Request failed (${response.status})`);
    return data.output;
}

// "-o <omg>" only for games that have a round number
function omgFlags(omg) {
    return [omg == 0 ? "" : "-o", omg == 0 ? "" : omg];
}

// List of available games as [name, type, omg]
export async function fetchAvailableGames(matrix) {
    const output = await runProgram(["-a"], matrix);
    return output
        .trim()
        .split('\n')
        .map(line => {
            const [name, omgPart] = line.split(',');
            const type = GAME_TYPES[name] ?? -1;

            let omg = 0;
            if (omgPart && omgPart.startsWith('omg=')) {
                omg = parseInt(omgPart.split('=')[1], 10);
            }
            return [name, type, omg];
        });
}

// Game names, percentages and odds for one game
export async function fetchGameInfo(game, matrix) {
    const [, type, omg] = game;
    const output = await runProgram(["-w", "-i", "-g", type, ...omgFlags(omg)], matrix);

    const lines = output
        .split("\n")
        .map(l => l.trim())
        .filter(l => l.length > 0);

    const parseRow = line => line.trim().split(/\s+/).map(Number);

    const games = lines.filter(l => l.includes("-"));
    const n = games.length;
    const percentages = lines.slice(n, n * 2).map(parseRow);
    const odds = lines.slice(n * 2, n * 3).map(parseRow);

    return { games, percentages, odds };
}

// Run a simulation; returns [rowText, payout] per generated row
export async function runSimulation(cfg, matrix) {
    const [, type, omg] = cfg.game;
    const hasRisk = cfg.risk !== null;
    const flags = ["-w",
                   "-M",
                   "-b", cfg.budget,
                   "-g", type,
                   ...omgFlags(omg),
                   "-m", cfg.strategy,
                   hasRisk ? "-r" : "",
                   hasRisk ? cfg.risk : "",
                   "-f", cfg.floor,
                   "-c", cfg.ceil
                  ];

    const output = await runProgram(flags, matrix);
    return output.trim().split('\n').map(line => {
        const [text, num] = line.split(/\s+/);
        return [text, parseFloat(num)];
    });
}
