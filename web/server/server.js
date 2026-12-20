const express = require("express");
const cors = require("cors");
const { spawn } = require("child_process");
const path = require("path");

const app = express();
app.use(cors());
app.use(express.json()); // parse JSON body

// Serve the frontend (client/) at http://localhost:3000
app.use(express.static(path.join(__dirname, "../client")));

// The C++ program is built into <repo>/build/app (see README). Override with
// the POOLPLAY_APP environment variable if it lives somewhere else.
const programPath = process.env.POOLPLAY_APP
    || path.resolve(__dirname, "../../build/app");
// Run the program in its own folder (build/), so its relative input path
// (../input/input.txt) resolves to <repo>/input. It writes output.txt and
// stats.md to <repo>/output, outside web/client, so Live Server does not see
// them change and reload the page.
const programDir = path.dirname(programPath);

function printMatrix(matrix) {
  console.table(matrix);
}

app.post("/run", (req, res) => {
    const { flags, matrix } = req.body;
    console.log(flags);
    //printMatrix(matrix);
    
    // Spawn the process with flags
    const process = spawn(programPath, flags, { cwd: programDir });
    process.stdin.on("error", () => {}); // reported via the "error" handler below
    process.stdin.write(JSON.stringify(matrix));

    process.on("error", (err) => {
        console.error("Could not start", programPath, err.message);
        if (!res.headersSent) {
            res.status(500).json({ error: `Could not start ${programPath}: ${err.message}. Has the C++ app been built?` });
        }
    });

    let output = "";
    let errorOutput = "";

    process.stdout.on("data", (data) => {
        output += data.toString();
        console.log("STDOUT:", data.toString());
    });

    process.stderr.on("data", (data) => {
        errorOutput += data.toString();
        console.error("STDERR:", data.toString());
    });

    process.on("close", (code) => {
        console.log(`Process exited with code ${code}`);
        if (res.headersSent) return;
        if (errorOutput) return res.status(500).json({ error: errorOutput });
        res.json({ output });
    });
});

const PORT = process.env.PORT || 3000;
app.listen(PORT, () => console.log(`Server running on http://localhost:${PORT}`));