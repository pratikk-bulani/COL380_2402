#include "students.hpp"
#include <boost/uuid/detail/sha1.hpp>

std::string calculateSHA1(char *buf_data, long long int buf_size) {
    /*
    Documentation string:
    1) Returns SHA1 of the passed buf_data
    */
    boost::uuids::detail::sha1 sha1;
    sha1.process_bytes(buf_data, buf_size);

    unsigned hash[5] = {0};
    sha1.get_digest(hash);

    char hex_hash[41] = {0};
    for (int i = 0; i < 5; i++)
    {
        std::sprintf(hex_hash + (i << 3), "%08x", hash[i]);
    }
    return std::string(hex_hash);
}

int main(int argc, char* argv[]) {
    // Initialize the MPI processes and fetch the identity of each process
    MPI_Init(&argc, &argv);

    // Reading the command line parameters
    int total_files = std::stoi(argv[1]); std::string input_path = argv[3], output_path = argv[2];

    // Call the function readFile
    std::vector<std::string> sha1s_hex_digest = readFiles(input_path, total_files);

    // Share the calculated SHA1 with the root
    int root_node = 0;
    char *sha1 = shareSHAs(sha1s_hex_digest, root_node);

    // Root node saves all the fetched SHA1s from the other processes to the output file
    int process_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &process_rank);
    if(process_rank == root_node) {
        std::ofstream out_file; out_file.open(output_path);
        out_file << sha1;
        out_file.close();
        free(sha1);
    }

    // Finalize all the MPI processes
    MPI_Finalize();

    return 0;
}