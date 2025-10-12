'''
SPDX-License-Identifier: Apache-2.0
Copyright 2025 Synaptics Incorporated
Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at
    http://www.apache.org/licenses/LICENSE-2.0
Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
'''

import json
import subprocess
from pathlib import Path
import sys
import shutil
import webbrowser
import glob

# === Locate compile_commands.json ===
project_root = Path(__file__).resolve().parents[2]  # ../../
search_pattern = project_root / "build" / "sr110_cm55_fw" / "**" / "compile_commands.json"
found_json_files = list(glob.glob(str(search_pattern), recursive=True))

if not found_json_files:
    print("Error: compile_commands.json not found.")
    sys.exit(1)

compile_commands_path = Path(found_json_files[0]).resolve()
base_dir = compile_commands_path.parent  # Folder where JSON lives
print(f"Using compile_commands.json from: {compile_commands_path}")

# === Output paths (in same dir as JSON) ===
cppcheck_output_path = base_dir / "cppcheck_report.txt"
cppcheck_xml_output = base_dir / "cppcheck_results.xml"
cppcheck_html_dir = base_dir / "cppcheck_html_report"

# === Clean/Create the output files/folder ===
for path in [cppcheck_output_path, cppcheck_xml_output]:
    if path.exists():
        print(f"Removing old file: {path}")
        path.unlink()
    path.touch()  # Create empty file

if cppcheck_html_dir.exists():
    print(f"Removing old HTML report directory: {cppcheck_html_dir}")
    shutil.rmtree(cppcheck_html_dir)
cppcheck_html_dir.mkdir(parents=True, exist_ok=True)

# === Load JSON safely ===
with open(compile_commands_path, "r") as f:
    try:
        compile_commands = json.load(f)
    except json.JSONDecodeError as e:
        print(f"Error parsing compile_commands.json: {e}")
        sys.exit(1)

# === Extract .c and .cpp files
source_files = sorted(set(
    entry["file"] for entry in compile_commands if entry["file"].endswith((".c", ".cpp"))
))

# Optional: Save file list for debug
file_list_debug = base_dir / "cppcheck_sources.txt"
with open(file_list_debug, "w") as f:
    for src in source_files:
        f.write(f"{src}\n")

print(f"Running Cppcheck on {len(source_files)} files...")

# === Run Cppcheck
cppcheck_cmd = [
    "cppcheck",
    "--enable=all",
    "--inconclusive",
    "--suppress=missingIncludeSystem",
    "--suppress=missingInclude",
    "--suppress=unknownMacro",
    "--check-level=exhaustive",
    "--xml",
    "--xml-version=2"
] + source_files

with open(cppcheck_output_path, "w") as txt_out, open(cppcheck_xml_output, "w") as xml_out:
    subprocess.run(cppcheck_cmd, stdout=txt_out, stderr=xml_out, text=True)

print(f"Cppcheck completed.")
print(f"Text report: {cppcheck_output_path}")
print(f"XML report: {cppcheck_xml_output}")

# === Generate HTML report
cppcheck_htmlreport_path = "tools/scripts/html_gen.py"  # Adjust if needed

html_cmd = [
    "python",
    cppcheck_htmlreport_path,
    f"--file={cppcheck_xml_output}",
    f"--report-dir={str(cppcheck_html_dir)}",
    f"--source-dir={str(project_root)}"
]

print("Generating HTML report...")
subprocess.run(html_cmd, check=True)

html_index = cppcheck_html_dir / "index.html"
print(f"HTML report generated at: {html_index}")

# === Open in browser
if html_index.exists():
    webbrowser.open(html_index.as_uri())
    print("HTML report opened in browser.")
else:
    print("Error: HTML report was not generated.")
