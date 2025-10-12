@echo off
 echo "Build for FPGA + DEBUG"
 set mypath=%cd%
 CD %~dp0\..
 cbuild.exe .\tflite_micro.Debug+sabre_fw_fpga_ethos_u.cprj --packs %*
 CD %mypath%