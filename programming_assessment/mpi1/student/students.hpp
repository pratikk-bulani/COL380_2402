#include <bits/stdc++.h>
#include <mpi.h>

std::vector<std::string> readFiles(std::string input_path, int total_files);
char* shareSHAs(std::vector<std::string> sha1s_hex_digest, int root_node);
std::string calculateSHA1(char *buf_data, long long int buf_size);