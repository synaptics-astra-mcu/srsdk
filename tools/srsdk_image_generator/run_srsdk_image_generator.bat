echo off
srsdk_image_generator.exe  -B0  -sdk_secured -spk ".\B0_Input_examples\spk_rc3_0_secure_otpk_0605.bin" -apbl ".\B0_Input_examples\sr100_b0_bootloader_ver_0x012F_ASIC.axf" -m55_image ".\B0_Input_examples\cm55_fw_example.axf" -m4_image ".\B0_Input_examples\cm4_fw_example.axf" -npu_c_image ".\B0_Input_examples\npu_c_example.bin"  -model ".\B0_Input_examples\model_a_example.bin"


PAUSE