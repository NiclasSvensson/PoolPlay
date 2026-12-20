// Splitting values into histogram bins with "nice" round bin widths.

function niceStep(range, bins) {
    const rough = range / bins;
    const power = Math.pow(10, Math.floor(Math.log10(rough)));
    const fraction = rough / power;

    let niceFraction;
    if (fraction <= 1) niceFraction = 1;
    else if (fraction <= 2) niceFraction = 2;
    else if (fraction <= 5) niceFraction = 5;
    else niceFraction = 10;

    return niceFraction * power;
}

// Next smaller "nice" step (…, 10 → 5 → 2 → 1 → 0.5 → …)
function smallerNiceStep(step) {
    const power = Math.pow(10, Math.floor(Math.log10(step) + 1e-9));
    const fraction = Math.round(step / power);
    if (fraction >= 10) return 5 * power;
    if (fraction >= 5) return 2 * power;
    if (fraction >= 2) return 1 * power;
    return 0.5 * power;
}

export function histogram(values, bins = 10, minBins = 8) {
    const min = Math.min(...values);
    const max = Math.max(...values);
    const range = max - min;

    // All values identical: one bin around the value
    if (range === 0) {
        const step = Math.pow(10, Math.floor(Math.log10(Math.abs(max) || 1)));
        const start = Math.floor(min / step) * step;
        return {
            bins: [{ from: start, to: start + step, count: values.length }],
            start, end: start + step, offset: start > 0 || start + step < 0
        };
    }

    // Bins cover only [min, max] (aligned to the step), not necessarily 0.
    // Shrink the step until the range is split into at least `minBins` bins.
    const countFor = s => {
        const st = Math.floor(min / s) * s;
        return { st, n: Math.max(1, Math.ceil((max - st) / s)) };
    };
    let step = niceStep(range, bins);
    let { st: start, n: binCount } = countFor(step);
    while (binCount < minBins) {
        step = smallerNiceStep(step);
        ({ st: start, n: binCount } = countFor(step));
    }
    const end = start + binCount * step;

    const result = [];
    for (let i = 0; i < binCount; i++) {
        result.push({ from: start + i * step, to: start + (i + 1) * step, count: 0 });
    }

    for (const val of values) {
        const i = Math.min(binCount - 1, Math.floor((val - start) / step));
        if (i >= 0) result[i].count++;
    }

    // true when the axis does not include 0
    const offset = start > 0 || end < 0;
    return { bins: result, start, end, offset };
}
