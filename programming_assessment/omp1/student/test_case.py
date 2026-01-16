import numpy as np, os, json

def test_case(input_path, output_path, input_file, output_file, no_threads, total_vectors, vector_dimension, user_name):
    os.system(f"rm -rf {input_path}") # Delete the input directory if exists
    os.system(f"rm -rf {output_path}") # Delete the output directory if exists
    os.system(f"mkdir -p {input_path}") # Make the input directory
    os.system(f"mkdir -p {output_path}") # Make the output directory

    np_data = np.random.uniform(size = (total_vectors, vector_dimension)) # random float64 data in the range [0.0, 1.0)
    np_data.flatten().tofile(f"{input_path}/{input_file}") # generates the binary input file
    os.chmod(f"{input_path}/{input_file}", 0o444) # input file should be read-only for everyone

    if(user_name == ""): # check if student is running this script or TA
        execute_user = "" # Students should be running as guest user
    else:
        execute_user = f"runuser -u {user_name} --" # TAs should run the student's code as non-root user

    os.system(f"make clean") # Delete the previous binary file
    os.system(f"make") # We will provide the makefile to the students. So run the command as original user.
    os.system(f"{execute_user} ./main {input_path}/{input_file} {output_path}/{output_file} {total_vectors} {vector_dimension} {no_threads}") # Execute student's code. Need to execute this command with non-root user.
    
    # Fetch the student's solution
    result_student = np.fromfile(f"{output_path}/{output_file}").reshape(total_vectors, vector_dimension)
    result_actual = np_data / np.linalg.norm(np_data, axis = 1).reshape(-1, 1)
    
    return np.allclose(result_actual, result_student, atol=1e-14)

if __name__ == "__main__":
    with open("./config.json") as fp:
        dict_configs = json.load(fp)
    result = test_case(input_path=dict_configs['input_path'], output_path=dict_configs['output_path'], input_file=dict_configs['input_file'],
              output_file=dict_configs['output_file'], no_threads=dict_configs['#threads'], user_name=dict_configs['user_name'],
              total_vectors=dict_configs['total_vectors'], vector_dimension=dict_configs['vector_dimension'])
    if(result):
        print("Passed")
    else:
        print("Failed")