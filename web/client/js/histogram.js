// "Expected pay": payout histogram with summary stats.
import { histogram } from './histogramBins.js';
import { formatNum, countUp } from './utils.js';

export function renderHistogram(values, binTarget = 15) {
    const el = document.getElementById('histogram');
    el.innerHTML = '';

    const clean = values.filter(Number.isFinite);
    if (clean.length === 0) {
        el.innerHTML = '<div class="hist-empty">Run a simulation to see payouts</div>';
        return;
    }

    const { bins, start, end, offset } = histogram(clean, binTarget);
    const maxCount = Math.max(...bins.map(b => b.count));
    const sorted = [...clean].sort((a, b) => a - b);
    const mean = clean.reduce((s, v) => s + v, 0) / clean.length;
    const mid = Math.floor(sorted.length / 2);
    const median = sorted.length % 2 ? sorted[mid] : (sorted[mid - 1] + sorted[mid]) / 2;

    const header = document.createElement('div');
    header.className = 'hist-header';
    header.innerHTML = `
        <div class="reveal">
            <div class="hist-kicker">Average payout</div>
            <div class="hist-big" data-count="${mean}"></div>
        </div>
        <div class="hist-chips">
            <span class="hist-chip reveal" style="animation-delay:80ms">Median <b data-count="${median}"></b></span>
            <span class="hist-chip reveal" style="animation-delay:140ms">Max <b data-count="${sorted[sorted.length - 1]}"></b></span>
            <span class="hist-chip reveal" style="animation-delay:200ms">Rows <b data-count="${clean.length}" data-int></b></span>
        </div>`;
    el.appendChild(header);

    header.querySelectorAll('[data-count]').forEach(n => {
        const fmt = n.hasAttribute('data-int') ? v => String(Math.round(v)) : formatNum;
        countUp(n, parseFloat(n.dataset.count), fmt);
    });

    const plot = document.createElement('div');
    plot.className = 'hist-plot';

    const tooltip = document.createElement('div');
    tooltip.className = 'hist-tooltip';

    bins.forEach((b, i) => {
        const col = document.createElement('div');
        col.className = 'hist-col';

        const bar = document.createElement('div');
        bar.className = 'hist-bar';
        bar.style.height = (maxCount ? b.count / maxCount * 100 : 0) + '%';
        bar.style.animationDelay = (150 + i * 30) + 'ms';
        col.appendChild(bar);

        col.addEventListener('mouseenter', () => {
            const pct = (b.count / clean.length * 100).toFixed(1);
            tooltip.innerHTML = `<b>${b.count}</b> rows · ${pct}%<span>${formatNum(b.from)} – ${formatNum(b.to)}</span>`;
            tooltip.style.left = ((i + 0.5) / bins.length * 100) + '%';
            tooltip.classList.add('visible');
        });
        col.addEventListener('mouseleave', () => tooltip.classList.remove('visible'));

        plot.appendChild(col);
    });

    plot.appendChild(tooltip);
    el.appendChild(plot);

    const xAxis = document.createElement('div');
    xAxis.className = 'hist-xaxis';
    const breakMark = offset
        ? `<svg class="hist-axis-break" viewBox="0 0 14 10" aria-hidden="true"><path d="M1 5 L4 1 L7 9 L10 1 L13 5"/></svg>`
        : '';
    xAxis.innerHTML = `<span class="hist-xaxis-start">${breakMark}${formatNum(start)}</span><span>${formatNum(end)}</span>`;
    el.appendChild(xAxis);

    if (offset) {
        plot.classList.add('hist-plot-offset');
        const note = document.createElement('div');
        note.className = 'hist-offset-note';
        note.textContent = `Axis starts at ${formatNum(start)}, not 0`;
        el.appendChild(note);
    }
}
