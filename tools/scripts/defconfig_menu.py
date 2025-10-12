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

import os
import subprocess
 
def generate_defconfigs():
    script_dir = os.path.dirname(os.path.abspath(__file__))  # tools/scripts/
    project_root = os.path.abspath(os.path.join(script_dir, "../../"))        # root dir
    defconf_dir = os.path.join(project_root, "examples" , "configs")
    kconfig_path = os.path.join(project_root, "kconfig")
    defconfig_py = os.path.join(script_dir, "kconfig/defconfig.py")
 
    defconfigs = []
    try:
        if os.path.exists(defconf_dir):
            defconfigs = [f for f in os.listdir(defconf_dir)
                          if f.endswith("_defconfig") and os.path.isfile(os.path.join(defconf_dir, f))]
            print("DEFCONFIGS:\n")
 
            for idx, config in enumerate(defconfigs, start=1):
                config_name = config.replace("_defconfig", "")
                print(f"{idx}. {config_name}")
            if defconfigs:
                selected_index = int(input("\nSelect a defconfig by number: "))
                if 1 <= selected_index <= len(defconfigs):
                    selected_config = defconfigs[selected_index-1]
                    defconfig_path = os.path.join(defconf_dir, selected_config)
 
                    cmd = [
                        "python",
                        defconfig_py,
                        "--kconfig", kconfig_path,
                        defconfig_path
                    ]
 
                    env = os.environ.copy()
                    env["srctree"] = project_root  # set srctree to root
 
                    subprocess.run(cmd, check=True, env=env, cwd=project_root)
                else:
                    print("Invalid selection.")
            else:
                print("No defconfig files found.")
        else:
            print("configs directory not found.")
    except Exception as e:
        print(f"Error: {e}")
 
if __name__ == "__main__":
    generate_defconfigs()