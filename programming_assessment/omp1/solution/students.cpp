#include "students.hpp"

std::vector<std::vector<double>> vectorNormalize(int n, std::vector<std::vector<double>> &input_vectors) {
    /*
    Documentation string:
    1) input_vectors is of size v
    2) input_vectors[i] is of size d for all i
    3) Each vector should be normalized and kept inside the result in the same order
    4) The number of threads to be used to achieve this task is given by the parameter: n
    */
    std::vector<std::vector<double>> result(input_vectors.size(), std::vector<double>(input_vectors[0].size(), 0.0));
    omp_set_num_threads(n);
    #pragma omp parallel for schedule(static)
    for(long long int i = 0; i < input_vectors.size(); i++) {
        double vector_norm = 0.0;
        for(long long int j = 0; j < input_vectors[i].size(); j++) {
            vector_norm += input_vectors[i][j] * input_vectors[i][j];
        }
        vector_norm = sqrt(vector_norm);
        for(long long int j = 0; j < input_vectors[i].size(); j++) {
            result[i][j] = input_vectors[i][j] / vector_norm;
        }
        validate(i, result[i]);
    }
    return result;
}