const express = require("express");
const fs = require("fs");
const { exec } = require("child_process");
const cors = require("cors");

const app = express();
app.use(cors());
app.use(express.json());

app.post("/compile", (req, res) => {
  const code = req.body.code;

  // Step 1: Write the code to test.c
  fs.writeFile("test.c", code, (err) => {
    if (err) {
      return res.status(500).json({ error: "Failed to write test.c" });
    }

    // Step 2: Compile the custom mini C compiler
    const compileCompilerCmd = `g++ -std=c++17 -Wall -Wextra -o mini_c_compiler.exe main.cpp lexer.cpp parser.cpp semantic.cpp interpreter.cpp`;

    exec(compileCompilerCmd, (err, stdout, stderr) => {
      if (err) {
        return res.status(500).json({
          error: `Compiler build failed:\n${stderr || stdout}`,
        });
      }

      // Step 3: Run mini_c_compiler.exe on test.c using Windows command shell
      const runCompilerCmd = `cmd.exe /c mini_c_compiler.exe test.c`;

      exec(runCompilerCmd, (err, stdout, stderr) => {
        if (err) {
          return res.json({
            error: `Execution failed:\n${stderr || stdout}`,
          });
        }

        // Step 4: Send output back to frontend
        res.json({ output: stdout });
      });
    });
  });
});

const PORT = 5000;
app.listen(PORT, () => {
  console.log(`✅ Server running on http://localhost:${PORT}`);
});
