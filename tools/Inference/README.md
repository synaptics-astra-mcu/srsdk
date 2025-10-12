**README for infer_code_gen.py**

This is a wrapper script that automates running multiple code and model generation scripts needed for the build. It simplifies the process of creating optimized vela model, generating model code,
input and output data, and micro mutable op resolver code.

**Pre requisites**

Install python version 3.7 (mandatory)

Create vistual environment "my_venv" (or any other name of your choice). For example:

    Windows: python -m venv my_venv
	Linux: python -m venv ~/my_venv

Activate the venv you created:
    
    Windows:  my_venv\Scripts\activate.bat
    Linux:  source my_venv/bin/activate

Install below compilers in that virtual environment
1. Vela

**Install Vela Compiler**

The script requires the user to install python packages
To install those, follow below steps

Download the Vela repository by:

    git clone https://review.mlplatform.org/ml/ethos-u/ethos-u-vela.git

Make sure to checkout 3.7.0 tag

    git checkout 3.7.0

Run the following from the vela repository root folder:

    pip install .

Test vela version:

    vela --version
	
Result should be "3.7.0"	


**Install other packages required**

(Note: the next command must be within the activated virtual environment)
Run the next command from sabre folder : <sabre fw repo>\tools\Inference

    pip install -r requirements.txt

Now the vela virtual environment is ready and you can run the inference script.

**Running script**\
The following arguments are available while executing the script:

    -t, --tflite_path: Path to the TFLite model file. This argument is required.
    -o, --output_dir: Directory to output the generated files. Defaults to the current directory.
    -n, --namespace: Namespace / file names to use for generated code.Defaults to "model".
    -s, --script: If only a specific script need to be run choose it with below criteris (optional)
                'model'     : Model to cpp file convertion and resolver structure generation
                'inout'     : Generate input and output expected values
    -i, --input: This option allows you to specify one or more .npy or .bin input files for expected output generation. 
                 The use of this option is optional.
                 Usage: After -i or --input, list your input files separated by spaces. You can include both .npy and .bin files in the list.
                 Behavior:
                    If a file is provided and exists: The script uses this file as input for generating the expected output.
                    If a file is provided but does not exist: The script generates a random number and uses it as the input for that particular instance.
    -c, --compiler : Specify the target compiler for generating the optimized model code. The available choices are 'vela' and 'none'.
                     The use of this option is optional. If not provided then the vela compiler is used by default.
    -tl, --tflite_loc: Location in which tflite should be placed, default=SRAM
                1 : SRAM
                2 : FLASH
	-p, --optimize {Size,Performance}
				Set the optimisation strategy.
				Performance is the default value.

To use the script, call it with the required tflite_path
argument, and optionally specify output_dir and namespace. The script
will then generate the following files in the specified output_dir:

- Compile the model and create optimized vela model
- C++ code for the model
- Micro mutable op resolver code
- Input and expected output data

To run the script, use the following command:

    python infer_code_gen.py -t <path_to_tflite_model> [-o <output_directory>] [-n <namespace>] [-s <scripts>] [-i <input_files>] [-c <compiler>] \
                            [-tl <tflite_location>] [-p <optimization_strategy>]

**Compile with Vela**

Few usage examples:

    # Compile the model with vela, generate model.cc and generate input and expected output, keep output in same folder
    python infer_code_gen.py -t .\hello_world.tflite

    # Compile the model with vela, generate model.cc and generate random input and expected output, keep output in the provided folder
    python infer_code_gen.py -t .\hello_world.tflite -o ..\..\platform\sr100\cm55_fw\common\applications\sample_applications\inference\inference_basic_sample_app\ethosu\ -n model -c vela

    # Compile the model with vela, generate model.cc, donot generate input and expected output
    python infer_code_gen.py -t .\hello_world.tflite -o ..\..\platform\sr100\cm55_fw\common\applications\sample_applications\inference\inference_basic_sample_app\ethosu\ -n model -s model -c vela

    # Compile the model with vela, generate model.cc, instead of random number, use input1.bin and input2.bin as inputs and generate expected based on that inputs
    python infer_code_gen.py -t .\hello_world.tflite -o ..\..\platform\sr100\cm55_fw\common\applications\sample_applications\inference\inference_basic_sample_app\ethosu\ -n model -i input1.bin input2.bin -c vela

    # Compile the model with vela with optimization for size, generate model.cc and generate random input and expected output, keep output in the provided folder
	python infer_code_gen.py -t .\hello_world.tflite -o ..\..\platform\sr100\cm55_fw\common\applications\sample_applications\inference\inference_basic_sample_app\ethosu\ -p Size -c vela

**Without compilation**

    # Generate model.cc for the model and generate input and expected output, keep output in same folder. If the model is vela compiled one, then it will run on CPU
    python infer_code_gen.py -t .\hello_world.tflite -c none

**_NOTE:_** By passing -o ..\\..\platform\sr100\cm55_fw\common\applications\sample_applications\inference\inference_basic_sample_app\ path, the infernece script will overwrite the files with new content.

Once these files are generated, Sabre FW is ready to be build with the new model.