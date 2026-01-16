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
    /* FILL ME */
    return result;
}
