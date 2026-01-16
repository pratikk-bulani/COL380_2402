#include "students.hpp"

std::vector<std::string> readFiles(std::string input_path, int total_files) {
    /*
    Documentation string:
    1) Each process reads equal number of files. Assume each process reads 'x' number of files, then process 0 should read the first 'x' files, process 1 the next 'x' files, and so on.
    2) Calculate the SHA1 using the provided function for each read file.
    3) The input_path is the following: './input_path/input'. The file name along with path is: './input_path/input{x}.bin' where {x} = 0, 1, 2, ..., 10, 11, ... Please create proper input file path before reading the file.
    4) The process accumulates all the calculated SHA1 values in the result (Do not change the order of the files).
    */
    std::vector<std::string> result;
    /* FILL ME */
    return result;
}

char* shareSHAs(std::vector<std::string> sha1s_hex_digest, int root_node) {
    /*
    Documentation string:
    1) Each calculated SHA1 string for a file is of 40 characters size.
    2) Use appropriate MPI collective operation so that all the SHA1s are present at the root node. Use the passed root_node parameter to get the root number.
    3) Root node collects all the SHA1s and returns them in a buffer. The remaining processes may or may not return empty pointer depending on the choice of collective operation.
    4) Root node can append all the SHA1s in the order of processes i.e. all the 'x' SHA1s of process 0 followed by all the 'x' SHA1s of process 1 and so on. Do not use any delimiter to separate these SHA1s. And strictly follow the ordering of SHA1s.
    */
    char *recv_buffer;
	/* FILL ME */
    return recv_buffer;
}
