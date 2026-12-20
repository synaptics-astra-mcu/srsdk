# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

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