# LSB_Image_steganography
Steganography: 
1) Science of concealing secret information within seemingly ordinary files or messages to avoid detection.
2) Primarily used to enhance communication security and privacy.
3) Supports an additional layer of protection through data encryption.
4) Unlike cryptography, it does not alter the visible structure of the original data.
5) Security can be further strengthened using a secret key, though its use is optional.
6) Demonstrates techniques for securely embedding and extracting hidden information from digital media.

# Command to clone the repository
Commands:
1) Create a directory locally with project name.
2) Get inside the directory and open terminal.
3) Copy the git-clone URL from Code section on github web site.
4) Type in this command into command prompt : git clone <git-clone URL>
5) Your local repository is ready to use now.

# Command to run the project
Compile Command:
1) Go to the project root directory where MakeFile and README.md is present.
2) Open terminal and type in this command : make
3) This will compile your project.

Run Commands:
1) Go to the project root directory where MakeFile and README.md is present.
2) Open terminal and type in this command for encoding(for windows) : .\bin\LSB_Image_steganography.exe -encode -ism <input secret message file name> -icm <input cover medium file name>
3) Open terminal and type in this command for decoding(for windows) : .\bin\LSB_Image_steganography.exe -decode -iso <input stego object file name> -osm <output secret message file name>
4) Open terminal and type in this command for encoding(for linux) : ./bin/LSB_Image_steganography -encode -ism <input secret message file name> -icm <input cover medium file name>
5) Open terminal and type in this command for decoding(for linux) : ./bin/LSB_Image_steganography -decode -iso <input stego object file name> -osm <output secret message file name>
6) Please note that all the command line arguments are necessory to pass other wise you will get run time failure.
7) Also the input file names you provide must be present in respective sub-directory of data directory.
8) This will run your project and generate the outputs in the out directory.

Post run clean command:
1) Go to the project root directory where MakeFile and README.md is present.
2) Open terminal and type in this command : make clean
3) This will clean the log and other intermediate files generated during the project-run from your project directory.
