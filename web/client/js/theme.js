// Colour theme per game type (see :root[data-theme] in css/base.css)
import { THEMED_GAMES } from './config.js';

export function applyTheme(gameName) {
    if (THEMED_GAMES.includes(gameName)) {
        document.documentElement.dataset.theme = gameName;
    } else {
        delete document.documentElement.dataset.theme; // default purple/pink
    }
}
