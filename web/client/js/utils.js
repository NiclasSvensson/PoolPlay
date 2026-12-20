// Small formatting and animation helpers.

export function formatNum(v) {
    const a = Math.abs(v);
    if (a >= 1e6) return +(v / 1e6).toFixed(1) + 'M';
    if (a >= 1e3) return +(v / 1e3).toFixed(1) + 'k';
    return String(+v.toFixed(2));
}

// Animate an element's text from 0 up to `target`
export function countUp(el, target, format = formatNum, duration = 900, delay = 0) {
    el.textContent = format(0);
    const startTime = performance.now() + delay;
    function tick(now) {
        const t = Math.min(1, Math.max(0, (now - startTime) / duration));
        const eased = 1 - Math.pow(1 - t, 3); // ease-out cubic
        el.textContent = format(target * eased);
        if (t < 1) requestAnimationFrame(tick);
    }
    requestAnimationFrame(tick);
}
