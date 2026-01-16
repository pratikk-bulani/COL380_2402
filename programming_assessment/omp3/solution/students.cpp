#include "students.hpp"

std::vector<std::vector<double>> matrixMultiplication(int n, std::vector<std::vector<double>> &input_vectors) {
    /*
    Documentation string:
    1) input_vectors is of size v
    2) input_vectors[i] is of size d
    3) The resultant matrix should be kept in the result 2D vector
    4) The number of threads to be used to achieve this task is given by the parameter: n
    */
    std::vector<std::vector<double>> result(input_vectors.size(), std::vector<double>(input_vectors.size(), 0.0));
    omp_set_num_threads(n);
    #pragma omp parallel
    {
        #pragma omp single
        {
            for(int i = 0; i < input_vectors.size(); i++) {
                for(int j = i; j < input_vectors.size(); j++) {
                    #pragma omp task firstprivate(i, j)
                    {
                        double dot_product = 0.0;
                        for(int k = 0; k < input_vectors[0].size(); k++) {
                            dot_product += input_vectors[i][k] * input_vectors[j][k];
                        }
                        result[i][j] = dot_product;
                        result[j][i] = dot_product;
                        validate(i, j, dot_product);
                    }
                }
            }
        }
    }
    return result;
}