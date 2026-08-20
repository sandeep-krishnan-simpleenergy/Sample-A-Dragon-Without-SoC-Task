import subprocess
from pathlib import Path
import shutil
import time

# Automatically get the project directory (where the script is located)
project_directory = Path(__file__).resolve().parent

# Extract the project name (folder name)
project_name = project_directory.name

# Define source and destination paths

debug_folder = project_directory / "debug"

crc32_folder = project_directory / "NEW_crc32gen" / "crc32gen_fwsignatures"

output_folder = crc32_folder / "Output"

bms_combined_folder = project_directory / "BMSCombined"

bms_combined_output_folder = bms_combined_folder / "Output"

# New output folder in the project directory

final_output_folder = project_directory / "Output"

bms_input_folder = bms_combined_folder / "BMS_Input"  # BMS Input folder

# Ensure necessary folders exist
crc32_folder.mkdir(parents=True, exist_ok=True)
final_output_folder.mkdir(parents=True, exist_ok=True)
bms_input_folder.mkdir(parents=True, exist_ok=True)  # Ensure BMS Input folder exists

# Set .bin filename dynamically based on project folder name
bin_filename = f"{project_name}.bin"
bin_file = debug_folder / bin_filename

# Step 1: Copy and rename the .bin file
if bin_file.exists():
    renamed_file_path = crc32_folder / "BMSF.bin"
    shutil.copy2(bin_file, renamed_file_path)
    print(f"Copied and renamed to '{renamed_file_path}'")
else:
    print(f"Error: '{bin_filename}' not found in debug folder.")
    exit(1)

# Step 2: Run first batch file
bat_file_1 = crc32_folder / "generate_crc_BMSF.bat"
if bat_file_1.exists():
    print(f"Running: {bat_file_1}")
    subprocess.run([str(bat_file_1)], shell=True, cwd=crc32_folder)

    #if result.returncode != 0:
      #  print(f"Error: '{bat_file_1}' failed. Exit code: {result.returncode}")
       # exit(1)
else:
    print("Error: 'generate_crc_BMSF.bat' not found.")
    exit(1)

# Step 3: Wait for the processed BMSF.bin to appear
output_bin_file = output_folder / "BMSF.bin"
timeout = 10  # Maximum wait time in seconds
elapsed_time = 0

while not output_bin_file.exists():
    if elapsed_time >= timeout:
        print("Error: Processed 'BMSF.bin' not found in Output folder after waiting.")
        exit(1)
    time.sleep(1)  # Wait 1 second
    elapsed_time += 1

# Step 4: Copy BMSP.bin to **both** Output folder and BMS_Input folder
final_bin_path_bms_input = bms_input_folder / "BMSF.bin"

#shutil.copy2(output_bin_file, final_bin_path_output)
#print(f"Copied 'BMSP.bin' to '{final_bin_path_output}'")

shutil.copy2(output_bin_file, final_bin_path_bms_input)
print(f"Copied 'BMSP.bin' to '{final_bin_path_bms_input}'")

# Step 5: Run second batch file (generate_crc_BMS.bat)
bat_file_2 = bms_combined_folder / "generate_crc_BMS.bat"
if bat_file_2.exists():
    print(f"Running: {bat_file_2}")
    subprocess.run([str(bat_file_2)], shell=True, cwd=bms_combined_folder)

    #if result.returncode != 0:
       # print(f"Error: '{bat_file_2}' failed. Exit code: {result.returncode}")
       # exit(1)
else:
    print("Error: 'generate_crc_BMS.bat' not found.")
    exit(1)

# Step 6: Copy BMSPCOMB_01.hex from BMSCombined/Output/ to project Output folder
hex_file = bms_combined_output_folder / "BMSFCOMB_01.hex"


readme_path = project_directory / "readme.txt"
if readme_path.exists():
    with readme_path.open() as f:
        lines = f.readlines()

    # Extracting required names
    bin_name = next((line.split(",")[1].strip() for line in lines if "BIN_file_version" in line), "default_bin_name")
    hex_name = next((line.split(",")[1].strip() for line in lines if "COMBINED_file_version" in line), "default_hex_name")

else:
    print("Error: 'readme.txt' not found. Using default names.")
    bin_name = "default_bin_name"
    hex_name = "default_hex_name"
#final_bin_path_output = final_output_folder / "bin_name"

# Step 5: Copy and Rename Files
final_bin_path_output = final_output_folder / f"{bin_name}.bin"
final_hex_path_output1 = final_output_folder / f"{hex_name}.hex"

shutil.copy2(output_bin_file, final_bin_path_output)
print(f"Copied and renamed to '{final_bin_path_output}'")

shutil.copy2(hex_file, final_hex_path_output1)
print(f"Copied and renamed to '{final_hex_path_output1}'")


