import numpy as np, os, json, hashlib

def test_case(input_path, output_path, input_file, output_file, no_processes, total_files, user_name):
    os.system(f"rm -rf {input_path}") # Delete the input directory if exists
    os.system(f"rm -rf {output_path}") # Delete the output directory if exists
    os.system(f"mkdir -p {input_path}") # Make the input directory
    os.system(f"mkdir -p {output_path}") # Make the output directory

    total_file_size = 10 * 1024 * 1024 # 10MB (should be a multiple of 8)
    for i in range(total_files):
        np_data = np.random.uniform(size = (total_file_size // 8)) # 100MB of random float64 data in the range [0.0, 1.0)
        np_data.tofile(f"{input_path}/{input_file + str(i) + '.bin'}") # generates the binary input file
        os.chmod(f"{input_path}/{input_file + str(i) + '.bin'}", 0o444) # input file should be read-only for everyone

    if(user_name == ""): # check if student is running this script or TA
        execute_user = "" # Students should be running as guest user
    else:
        execute_user = f"runuser -u {user_name} --" # TAs should run the student's code as non-root user

    os.system(f"make clean") # Delete the previous binary file
    os.system(f"make") # We will provide the makefile to the students. So run the command as original user.
    os.system(f"{execute_user} mpirun -np {no_processes} ./main {total_files} {output_path}/{output_file} {input_path}/{input_file}") # Execute student's code. Need to execute this command with non-root user.

    # Fetch the student's solution
    with open(f"{output_path}/{output_file}", "r") as fp:
        result_student = fp.read()
    
    # Calculate the SHA1
    result_actual = []
    for i in range(total_files):
        with open(f"{input_path}/{input_file + str(i) + '.bin'}", "rb") as fp:
            result_actual.append(hashlib.sha1(fp.read()).hexdigest())
    result_actual = "".join(result_actual)

    return result_actual == result_student

if __name__ == "__main__":
    with open("./config.json") as fp:
        dict_configs = json.load(fp)
    result = test_case(input_path=dict_configs['input_path'], output_path=dict_configs['output_path'], input_file=dict_configs['input_file'],
              output_file=dict_configs['output_file'], no_processes=dict_configs['#processes'], total_files=dict_configs['total_files'], user_name=dict_configs['user_name'])
    if(result):
        print("Passed")
    else:
        print("Failed")