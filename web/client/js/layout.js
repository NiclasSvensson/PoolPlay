// --------------------
// Smooth card heights
// --------------------
// Each card's natural height comes from its .card-inner. We set the card's
// height explicitly (side-by-side: all cards get the tallest one's height),
// and the CSS transition animates every change.
export function initCardHeights() {
    const page = document.querySelector('.page');
    const cards = [...document.querySelectorAll('.container')];

    function naturalHeight(card) {
        const cs = getComputedStyle(card);
        const inner = card.querySelector('.card-inner');
        return inner.offsetHeight
            + parseFloat(cs.paddingTop) + parseFloat(cs.paddingBottom)
            + parseFloat(cs.borderTopWidth) + parseFloat(cs.borderBottomWidth);
    }

    function update() {
        const heights = cards.map(naturalHeight);
        const sideBySide = getComputedStyle(page).flexDirection === 'row';
        const tallest = Math.max(...heights);
        cards.forEach((card, i) => {
            card.style.height = (sideBySide ? tallest : heights[i]) + 'px';
        });
    }

    const setAnimated = on => cards.forEach(card => card.classList.toggle('animate-height', on));

    // Re-measure when a card's content changes size, and when the page itself
    // resizes: switching between side-by-side and stacked doesn't change the
    // (fixed-width) card contents, so watching only those would miss it.
    const observer = new ResizeObserver(update);
    cards.forEach(card => observer.observe(card.querySelector('.card-inner')));
    observer.observe(page);

    // While the window is being resized, snap to the correct heights instead
    // of animating behind the drag; re-enable the animation once it settles.
    let resizeTimer = null;
    window.addEventListener('resize', () => {
        setAnimated(false);
        update();
        clearTimeout(resizeTimer);
        resizeTimer = setTimeout(() => setAnimated(true), 200);
    });

    update();

    // Turn on the transition only after the first layout, so the page
    // doesn't animate in from zero on load.
    requestAnimationFrame(() => requestAnimationFrame(() => setAnimated(true)));
}
