@echo off
 echo "Build for FPGA + Release"
 set mypath=%cd%
 CD %~dp0\..
  cbuild.exe .\tflite_micro.Release+sabre_fw_fpga_ethos_u.cprj --packs %*
 CD %mypath%