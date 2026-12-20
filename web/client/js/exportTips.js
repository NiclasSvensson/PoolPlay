// Download the generated rows as tips.txt
export function downloadTips(game, result) {
    const [name, type, omg] = game;
    let header = name;
    if (type == 2) {
        if (omg < 2000) header += ",Europa";
        header += ",Omg=" + omg + ",Insats=1";
    }

    const textContent = [header, ...result.map(row => row[0])].join('\n');
    const blob = new Blob([textContent], { type: 'text/plain' });
    const url = URL.createObjectURL(blob);

    const a = document.createElement('a');
    a.href = url;
    a.download = 'tips.txt';
    document.body.appendChild(a);
    a.click();

    document.body.removeChild(a);
    URL.revokeObjectURL(url);
}
