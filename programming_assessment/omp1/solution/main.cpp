#include "students.hpp"
using namespace std;

void readFile(const char* filename, long long int total_vectors, long long int vector_dimension, std::vector<std::vector<double>> &input_vectors)
{
    // open the file:
    std::ifstream file(filename, std::ios::binary);

    for(int i = 0; i < total_vectors; i++) {
        input_vectors.push_back(std::vector<double>());
        for(int j = 0; j < vector_dimension; j++) {
            char buf[sizeof(double)];
            file.read(buf, sizeof(double));
            input_vectors[i].push_back(*((double*)buf));
        }
    }
    file.close();
}

void validate(int vector_index, std::vector<double> &normalized_vector) {
    int threadId = omp_get_thread_num();
    // #pragma omp critical
    // std::cout << threadId << std::endl;
}

void outputFile(const char* filename, long long int total_vectors, long long int vector_dimension, std::vector<std::vector<double>> &result)
{
    std::ofstream file(filename, std::ios::binary);
    for(long long int i = 0; i < total_vectors; i++) {
        for(long long int j = 0; j < vector_dimension; j++) {
            file.write((char*)&result[i][j], sizeof(double));
        }
    }
    file.close();
}

int main(int argc, char* argv[]) {
    // Read the command line arguments
    std::string input_path = argv[1], output_path = argv[2];
    long long int total_vectors = std::stoll(argv[3]), vector_dimension = std::stoll(argv[4]);
    int no_threads = std::stoi(argv[5]);

    // Read input file
    std::vector<std::vector<double>> input_vectors;
    readFile(input_path.c_str(), total_vectors, vector_dimension, input_vectors);
    
    // Normalize all the vectors
    std::vector<std::vector<double>> result = vectorNormalize(no_threads, input_vectors);

    // Output the normalized vectors
    outputFile(output_path.c_str(), total_vectors, vector_dimension, result);

    return 0;
}