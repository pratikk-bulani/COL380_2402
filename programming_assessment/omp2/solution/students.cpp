#include "students.hpp"

double* vectorSum(int n, std::vector<std::vector<double>> &input_vectors) {
    /*
    Documentation string:
    1) input_vectors is of size v
    2) input_vectors[i] is of size d for all i
    3) The vector addition result should be stored inside result pointer
    4) The number of threads to be used to achieve this task is given by the parameter: n
    */
    double *result = NULL;
    result = (double*) calloc(input_vectors[0].size(), sizeof(double));
    omp_set_num_threads(n);
    #pragma omp parallel for reduction(+:result[:VECTOR_DIMENSION])
    for(int i = 0; i < input_vectors.size(); i++) {
        for(int j = 0; j < input_vectors[i].size(); j++) {
            result[j] += input_vectors[i][j];
        }
        validate(i);
    }
    return result;
}