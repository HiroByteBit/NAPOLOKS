const express = require("express");
const cors = require("cors");
const fs = require("fs");
const { exec } = require("child_process");
const path = require("path");

const app = express();
const PORT = 5000;

// ===== PATHS (UPDATE IF NEEDED) =====
const PYP_DIR = "C:\\Users\\hirob\\Downloads\\ide\\ide\\pyp";
const INPUT_FILE = path.join(PYP_DIR, "input.pyp");
const MIPS_FILE = path.join(PYP_DIR, "MIPS64.s");
const PYP_EXE = path.join(PYP_DIR, "parser.exe"); // ✅ updated executable
// =====================================

app.use(cors());
app.use(express.json());

// 🔹 Run Py++ Parser
app.post("/run-pypp", (req, res) => {
  const { code } = req.body;

  if (!code) {
    return res.status(400).json({ error: "No code provided" });
  }

  // 1️⃣ Save input.pyp
  fs.writeFileSync(INPUT_FILE, code, "utf8");

  // 2️⃣ Execute pyp.exe
  const command = `"${PYP_EXE}" "${INPUT_FILE}"`;
  console.log("Executing:", command);

  exec(command, { cwd: PYP_DIR }, (error, stdout, stderr) => {
    let mipsOutput = null;

    // 3️⃣ Read MIPS64.s if it exists
    if (fs.existsSync(MIPS_FILE)) {
      mipsOutput = fs.readFileSync(MIPS_FILE, "utf8");
    }

    res.json({
      success: !error,
      stdout,
      stderr,
      mips: mipsOutput,
      error: error ? error.message : null,
    });
  });
});

// 🔹 Health check
app.get("/", (_, res) => {
  res.send("Py++ Server is running 🚀");
});

app.listen(PORT, () => {
  console.log(`✅ Server running at http://localhost:${PORT}`);
});
