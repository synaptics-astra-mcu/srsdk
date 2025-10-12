@echo off
setlocal enabledelayedexpansion

set RED=[31m
set CYN=[36m
set GRN=[32m
set YEL=[33m
set ENDC=[0m

SET MODEL_ROOT_DIR=%~dp0..\..\tests\components_tests\services\synai\apps\models\

REM arg 1 - model numer in MODEL_ROOT_DIR folder
if "%~1"=="" (
  echo Model number from the following folder is required:
  echo %MODEL_ROOT_DIR%
  exit /b 1
)

REM Add leading zeros
set "number=%~1"
set "paddedNumber=00%number%"
set "paddedNumber=!paddedNumber:~-3!"

SET MODEL_DIR=%MODEL_ROOT_DIR%model%paddedNumber%
SET OUTPUT_DIR=%~dp0..\..\tests\components_tests\services\synai\apps\inference_demo
if not exist %OUTPUT_DIR% (
	SET OUTPUT_DIR=%~dp0
)

ECHO MODEL_DIR: %MODEL_DIR%
ECHO OUTPUT_DIR: %OUTPUT_DIR%


REM search for xxx_synai.tflite model
pushd %MODEL_DIR%
for %%F in ("*_synai.tflite") do (
    REM Copy the first matching file
    copy /Y "%%F" "model.bin"
    echo %CYN%Found existing xxx_synai.tflite model, using as model.bin.%ENDC%
    python "%~dp0infer_code_gen.py" -t %MODEL_DIR%\%%F -o %OUTPUT_DIR% -s model
    echo %date% %time% - Generated from %MODEL_DIR%\%%F >> %OUTPUT_DIR%\infer_code_gen_log.txt
    python "%~dp0gen_in_out_cpp.py" -i %MODEL_DIR%\input*.bin -e %MODEL_DIR%\output*.bin -n model -o %OUTPUT_DIR%
    goto :EndLoop
)

echo %YEL%No "xxx_synai.tflite" model found in folder %MODEL_DIR%.
echo Running the SYNAI compiler now...%ENDC%
for %%F in ("*.tflite") do (
    REM Copy the first matching file
    python "%~dp0infer_code_gen.py" -t %MODEL_DIR%\%%F -o %OUTPUT_DIR% -s synai model
    echo %MODEL_DIR%\%%F >> %OUTPUT_DIR%\infer_code_gen_log.txt
    python "%~dp0gen_in_out_cpp.py" -i %MODEL_DIR%\input*.bin -e %MODEL_DIR%\output*.bin -n model -o %OUTPUT_DIR%
    goto :EndLoop
)

:EndLoop

popd

pushd %~dp0
popd
REM pause

