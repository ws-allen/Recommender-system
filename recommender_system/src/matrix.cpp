
#include "matrix.h"
// #include "jiang_enc_cipher.h"
#include <seal/seal.h>
#include <fstream>
#include <vector>
#include <iostream>
#include <iomanip>
#include <omp.h>
#include <cmath>
#include <numeric>
#include <seal/util/numth.h>

// using namespace seal;
using namespace seal::util;
using namespace std;

void eye_matrix_generator(std::size_t n, std::size_t m, Matrix<double> &A)
{
    A.resize(n, m);
    for (size_t i = 0; i < m; i++)
    {
        for (size_t j = 0; j < n; j++)
        {
            A.set(j, i, 0);
            if (i == j)
            {
                A.set(j, i, 1);
            }
        }
    }
}

void random_matrix_generator(std::size_t n, std::size_t m, Matrix<double> &A)
{
    A.resize(n, m);
    for (size_t i = 0; i < m; i++)
    {
        for (size_t j = 0; j < n; j++)
        {
            A.set(j, i, pow(-1, i + j) * rand() / (10 * (pow(2, 35))));
            if (i == j)
            {
                A.set(j, i, 10);
            }
        }
    }
    A.print();
    cout << "wssssss" << endl;

    // // 将矩阵存储到文件
    // std::ofstream outFile("matrix_128.txt");
    // for (size_t i = 0; i < m; i++) {
    //     for (size_t j = 0; j < n; j++) {
    //         outFile << A.get(j, i) << (j < n - 1 ? " " : "");
    //     }
    //     outFile << std::endl;
    // }

    // outFile.close();
    // cout<<"打印矩阵A:"<<endl;
    // A.print();
}

void random_tae_matrix_generator(std::size_t n, std::size_t m, Matrix<double> &A)
{
    A.resize(n, m);
    for (size_t i = 0; i < m; i++)
    {
        for (size_t j = 0; j < n; j++)
        {
            A.set(j, i, (pow(-1, i + j) * (0.01 + (0.1 - 0.01) * static_cast<double>(rand()) / 20) / RAND_MAX));
            if (i == j)
            {
                A.set(j, i, 0.9);
            }
        }
    }
}
void random_block_matrix_generator(std::size_t n, std::size_t m, Matrix<double> &A)
{
    A.resize(n, m);
    for (size_t i = 0; i < m; i++)
    {
        for (size_t j = 0; j < n; j++)
        {
            A.set(j, i, (pow(-1, i + j) * (0.01 + (0.1 - 0.01) * static_cast<double>(rand()) / 400) / RAND_MAX));
            if (i == j)
            {
                A.set(j, i, 0.00001);
            }
        }
    }
    A.print();
    cout << "wssssss" << endl;

    // 将矩阵存储到文件
    std::ofstream outFile("matrix_256.txt");
    for (size_t i = 0; i < m; i++)
    {
        for (size_t j = 0; j < n; j++)
        {
            outFile << A.get(j, i) << (j < n - 1 ? " " : "");
        }
        outFile << std::endl;
    }

    outFile.close();
    cout << "打印矩阵A:" << endl;
    A.print();
}

void random_block_matrix_generator_512(std::size_t n, std::size_t m, Matrix<double> &A)
{
    A.resize(n, m);
    for (size_t i = 0; i < m; i++)
    {
        for (size_t j = 0; j < n; j++)
        {
            A.set(j, i, (pow(-1, i + j) * (0.01 + (0.1 - 0.01) * static_cast<double>(rand()) / 300) / RAND_MAX));
            if (i == j)
            {
                A.set(j, i, 0.00001);
            }
        }
    }
    A.print();
    cout << "wssssss" << endl;

    // 将矩阵存储到文件
    std::ofstream outFile("matrix_512.txt");
    for (size_t i = 0; i < m; i++)
    {
        for (size_t j = 0; j < n; j++)
        {
            outFile << A.get(j, i) << (j < n - 1 ? " " : "");
        }
        outFile << std::endl;
    }

    outFile.close();
    cout << "打印矩阵A:" << endl;
    A.print();
}
void random_pack_matrix_generator_new_encoding(std::size_t n, std::size_t m, Matrix<double> &A)
{
    A.resize(n, m);
    // size_t p=1;

    for (size_t i = 0; i < m; i++)
    {
        for (size_t j = 0; j < n; j++)
        {
            // int random_value = rand() % 10 + 1;
            // A.set(i, j, random_value);
            // A.set(i, j, p);
            // p++;
            // A.set(j, i, pow(-1, i+j)*rand()/(pow(2, 35)));
            A.set(j, i, (pow(-1, i + j) * (0.01 + (0.1 - 0.01) * static_cast<double>(rand()) / 10) / RAND_MAX));
            // d=4,8,16, 2,0.99
            // d=32 64, 5,0.99
            // d=,128, 为10,0.999
            // 加减10^-n，n取为数量级
            if (i == j)
            {
                A.set(j, i, 0.999);
            }
        }
    }
}
void random_pack_triangle_matrix_generator(std::size_t n, std::size_t m, Matrix<double> &A)
{
    A.resize(n, m);

    for (size_t i = 0; i < m; i++)
    {
        for (size_t j = 0; j < n; j++)
        {
            // int random_value = rand() % 10 + 1;
            // A.set(i, j, random_value);
            if (j < i)
            {
                // int random_value = rand() % 10 + 1;
                double random_value = 1.0 + static_cast<double>(rand()) / (RAND_MAX / (10.0 - 1.0));
                // 创建一个 stringstream 对象
                std::stringstream ss;
                // 设置小数点后保留3位
                ss << std::fixed << std::setprecision(3) << random_value;

                // 将格式化后的字符串转换回 double
                double formatted_value = std::stod(ss.str());
                A.set(i, j, formatted_value);
            }
        }
    }
}

void random_pack_matrix_generator(std::size_t n, std::size_t m, Matrix<double> &A)
{
    A.resize(n, m);
    // size_t p=1;

    for (size_t i = 0; i < m; i++)
    {
        for (size_t j = 0; j < n; j++)
        {
            // int random_value = rand() % 10 + 1;
            // A.set(i, j, random_value);
            // A.set(i, j, p);
            // p++;
            A.set(j, i, pow(-1, i + j) * rand() / (pow(2, 35)));
            if (i == j)
            {
                A.set(j, i, 0.8);
            }
        }
    }
    // A.print();
    // cout<<"pack_example"<<endl;
}

void store_matrix(std::size_t n, std::size_t m, Matrix<double> &A)
{
    std::ofstream outFile("matrix_result_512.txt");
    // 设置输出格式为小数形式，并设置精度
    outFile << std::fixed << std::setprecision(12); // 可以根据需要调整精度
    for (size_t i = 0; i < m; i++)
    {
        for (size_t j = 0; j < n; j++)
        {
            outFile << A.get(j, i) << (j < n - 1 ? " " : "");
        }
        outFile << std::endl;
    }

    outFile.close();
    cout << "打印矩阵A:" << endl;
}

void store_vector(std::vector<double> &vec)
{
    // 定义文件路径和文件名
    std::string filePath = "../files_output/F.txt"; // 修改为你的目标路径

    // 打开文件
    std::ofstream outFile(filePath);

    // 检查文件是否成功打开
    if (!outFile.is_open())
    {
        std::cerr << "Error: Unable to open file " << filePath << std::endl;
        return;
    }

    // 将向量内容写入文件，用空格分隔每个值
    for (size_t i = 0; i < vec.size(); ++i)
    {
        outFile << vec[i];
        if (i < vec.size() - 1)
        {
            outFile << " "; // 在每个值之间添加空格
        }
    }

    // 关闭文件
    outFile.close();
    // std::cout << "Vector saved to file: " << filePath << std::endl;
}
void store_vector_triangle(std::vector<double> &vec)
{
    // 定义文件路径和文件名
    std::string filePath = "./triangle_input_16384.txt"; // 修改为你的目标路径

    // 打开文件
    std::ofstream outFile(filePath);

    // 检查文件是否成功打开
    if (!outFile.is_open())
    {
        std::cerr << "Error: Unable to open file " << filePath << std::endl;
        return;
    }

    // 将向量内容写入文件，用空格分隔每个值
    for (size_t i = 0; i < vec.size(); ++i)
    {
        outFile << vec[i];
        if (i < vec.size() - 1)
        {
            outFile << " "; // 在每个值之间添加空格
        }
    }

    // 关闭文件
    outFile.close();
    // std::cout << "Vector saved to file: " << filePath << std::endl;
}

void store_vector_new_encoding(std::vector<double> &vec)
{
    // 定义文件路径和文件名
    std::string filePath = "./tae_exp/encoding_input(128,128)"; // 修改为你的目标路径

    // 打开文件
    std::ofstream outFile(filePath);

    // 检查文件是否成功打开
    if (!outFile.is_open())
    {
        std::cerr << "Error: Unable to open file " << filePath << std::endl;
        return;
    }

    // 将向量内容写入文件，用空格分隔每个值
    for (size_t i = 0; i < vec.size(); ++i)
    {
        outFile << vec[i];
        if (i < vec.size() - 1)
        {
            outFile << " "; // 在每个值之间添加空格
        }
    }

    // 关闭文件
    outFile.close();
    // std::cout << "Vector saved to file: " << filePath << std::endl;
}

// 读取文件
std::vector<double> read_data_from_file(const std::string &file_path)
{
    std::ifstream file(file_path);
    if (!file.is_open())
    {
        std::cerr << "无法打开文件: " << file_path << std::endl;
        throw std::runtime_error("无法打开文件");
    }

    std::vector<double> data;
    double value;

    // 逐个读取文件中的数值
    while (file >> value)
    {
        data.push_back(value);
    }

    file.close();
    return data;
}

void store_vector_new_encoding_over(std::vector<double> &vec)
{
    // 定义文件路径和文件名
    std::string filePath = "../build/dia_triangle/result_tae_(4,4).txt"; // 修改为你的目标路径

    // 打开文件
    std::ofstream outFile(filePath);

    // 检查文件是否成功打开
    if (!outFile.is_open())
    {
        std::cerr << "Error: Unable to open file " << filePath << std::endl;
        return;
    }
    // 设置输出格式：固定小数点格式，并保留足够的小数位数
    outFile << std::fixed << std::setprecision(10); // 保留 10 位小数
    // 将向量内容写入文件，用空格分隔每个值
    for (size_t i = 0; i < vec.size(); ++i)
    {
        outFile << vec[i];
        if (i < vec.size() - 1)
        {
            outFile << " "; // 在每个值之间添加空格
        }
    }

    // 关闭文件
    outFile.close();
    // std::cout << "Vector saved to file: " << filePath << std::endl;
}

// pack

// 解密函数
void decrypt_and_print(seal::Ciphertext &cipher,
                       seal::Decryptor &decryptor,
                       seal::CKKSEncoder &encoder)
{
    // 创建明文对象用于存储解密结果
    seal::Plaintext plain_over;

    // 解密密文
    decryptor.decrypt(cipher, plain_over);

    // 解码明文为向量
    std::vector<double> result;
    encoder.decode(plain_over, result);
    // store_vector(result);

    // 打印解密后的向量前16位
    std::cout << "解密后: 向量前16位" << std::endl;
    for (size_t i = 0; (i < result.size() && i < 16) ; ++i)
    {
        if (i % 16 == 0 && i != 0)
        {
            cout << endl;
        }
        std::cout << std::fixed << std::setprecision(10) << result[i] << " ";
    }
    cout << endl;
}
void decrypt_and_print_after(seal::Ciphertext &cipher,
                       seal::Decryptor &decryptor,
                       seal::CKKSEncoder &encoder)
{
    // 创建明文对象用于存储解密结果
    seal::Plaintext plain_over;

    // 解密密文
    decryptor.decrypt(cipher, plain_over);

    // 解码明文为向量
    std::vector<double> result;
    encoder.decode(plain_over, result);
    // store_vector(result);

    // 打印解密后的向量前16位
    std::cout << "解密后: 向量后16位" << std::endl;
    for (size_t i = 26896;   i < 26912; ++i)
    // for (size_t i = 15072;   i < 15088; ++i)
    
    {
        if (i % 16 == 0 && i != 0)
        {
            cout << endl;
        }
        std::cout << std::fixed << std::setprecision(10) << result[i] << " ";
    }
    // cout<<"++"<<endl;
    // std::cout << std::fixed << std::setprecision(10) << result[15072] << " ";
    cout << endl;
}
void decrypt_and_print_after_943(seal::Ciphertext &cipher,
                       seal::Decryptor &decryptor,
                       seal::CKKSEncoder &encoder)
{
    // 创建明文对象用于存储解密结果
    seal::Plaintext plain_over;

    // 解密密文
    decryptor.decrypt(cipher, plain_over);

    // 解码明文为向量
    std::vector<double> result;
    encoder.decode(plain_over, result);
    // store_vector(result);

    // 打印解密后的向量前16位
    std::cout << "解密后: 向量后16位" << std::endl;
    // for (size_t i = 26896;   i < 26912; ++i)
    for (size_t i = 15072;   i < 15088; ++i)
    
    {
        if (i % 16 == 0 && i != 0)
        {
            cout << endl;
        }
        std::cout << std::fixed << std::setprecision(10) << result[i] << " ";
    }
    // cout<<"++"<<endl;
    // std::cout << std::fixed << std::setprecision(10) << result[15072] << " ";
    cout << endl;
}

// 解密函数
void decrypt_and_print_new_encoding(seal::Ciphertext &cipher,
                                    seal::Decryptor &decryptor,
                                    seal::CKKSEncoder &encoder,
                                    size_t d)
{
    size_t step = encoder.slot_count() / d / d;
    // 创建明文对象用于存储解密结果
    seal::Plaintext plain_over;

    // 解密密文
    decryptor.decrypt(cipher, plain_over);

    // 解码明文为向量
    std::vector<double> result;
    encoder.decode(plain_over, result);

    // store_vector_new_encoding_over(result);

    // 打印解密后的向量前16位
    std::cout << "解密后: 每块第1位:" << std::endl;
    for (size_t i = 0; i < result.size(); ++i)
    {
        if (i % step == 0)
        {
            std::cout << result[i] << " ";
        }
    }
    cout << endl;
}
void decrypt_and_print_new_encoding_over(seal::Ciphertext &cipher,
                                         seal::Decryptor &decryptor,
                                         seal::CKKSEncoder &encoder,
                                         std::vector<double> result_I,
                                         size_t d)
{
    size_t step = encoder.slot_count() / d / d;
    // 创建明文对象用于存储解密结果
    seal::Plaintext plain_over;

    // 解密密文
    decryptor.decrypt(cipher, plain_over);

    // 解码明文为向量
    std::vector<double> result;
    encoder.decode(plain_over, result);
    for (size_t i = 0; i < result_I.size(); ++i)
    {
        result[i] = result_I[i] + result[i];
    }
    // store_vector_new_encoding_over(result);

    // 打印解密后的向量前16位
    std::cout << "解密后: 每块第1位:" << std::endl;
    for (size_t i = 0; i < result.size(); ++i)
    {
        if (i % step == 0)
        {
            std::cout << result[i] << " ";
        }
    }
    cout << endl;
}

seal::Ciphertext rotate_as_16(seal::Ciphertext &cipher_matrix, int d, double scale,
                              seal::CKKSEncoder &encoder,
                              seal::Evaluator &evaluator,
                              seal::Decryptor &decryptor,
                              seal::GaloisKeys &galois_keys,
                              seal::RelinKeys &relin_keys)
{
    seal::Ciphertext cipher_tmp, cipher_tmp1, cipher_tmp_left, cipher_tmp_right, rotate_result;
    seal::Plaintext plain_tmp, plain_tmp1;
    vector<double> vec_tmp(16, 0);
    size_t step = encoder.slot_count() / 16;
    // cout<<"step"<<step<<endl;
    if (d == 0)
    {
        vector<double> rotate_all(32768, 1);
        seal::Plaintext plain_tmp;
        encoder.encode(rotate_all, cipher_matrix.scale(), plain_tmp);
        evaluator.mod_switch_to_inplace(plain_tmp, cipher_matrix.parms_id());
        evaluator.multiply_plain(cipher_matrix, plain_tmp, rotate_result);
        evaluator.relinearize_inplace(rotate_result, relin_keys);
        evaluator.rescale_to_next_inplace(rotate_result);

        // rotate_result=cipher_matrix;
        // evaluator.mod_switch_to_next_inplace(rotate_result);

        return rotate_result;
    }
    else
    {

        if (d < 0)
        {
            d = d + 16;
        }
        for (int i = 0; i < d; i++)
        {
            vec_tmp[i] = 1;
        }
        vector<double> result;
        // 重复 1024 次
        for (size_t s = 0; s < step; s++)
        {
            result.insert(result.end(), vec_tmp.begin(), vec_tmp.end());
        }
        // 将结果保存回 vec_tmp
        vec_tmp = result;
        // for (int s = 0; s < 32; s++) {
        //     cout<<vec_tmp[s]<<" ";
        // }

        encoder.encode(vec_tmp, cipher_matrix.scale(), plain_tmp);
        evaluator.mod_switch_to_inplace(plain_tmp, cipher_matrix.parms_id());
        evaluator.multiply_plain(cipher_matrix, plain_tmp, cipher_tmp);
        evaluator.rotate_vector(cipher_tmp, d - 16, galois_keys, cipher_tmp_left);
        // decrypt_and_print(cipher_tmp_left, decryptor, encoder);
        // 右旋开始
        vector<double> vec_tmp1(16, 0);
        for (int i = 0; i < 16 - d; i++)
        {
            vec_tmp1[i] = 1;
        }
        vector<double> result1;
        // 重复 1024 次
        for (size_t s = 0; s < step; s++)
        {
            result1.insert(result1.end(), vec_tmp1.begin(), vec_tmp1.end());
        }
        // 将结果保存回 vec_tmp
        vec_tmp1 = result1;

        evaluator.rotate_vector(cipher_matrix, d, galois_keys, cipher_tmp1);
        encoder.encode(vec_tmp1, cipher_matrix.scale(), plain_tmp1);
        evaluator.mod_switch_to_inplace(plain_tmp1, cipher_matrix.parms_id());
        evaluator.multiply_plain(cipher_tmp1, plain_tmp1, cipher_tmp_right);
        evaluator.add(cipher_tmp_left, cipher_tmp_right, rotate_result);
        evaluator.relinearize_inplace(rotate_result, relin_keys);
        evaluator.rescale_to_next_inplace(rotate_result);
        // cipher_matrix=rotate_result;

        return rotate_result;
    }
    return cipher_matrix;
}

seal::Ciphertext pack_change_cipher_to_matrix_A(
    seal::SEALContext context,
    seal::Ciphertext &cipher_matrix,
    double scale,
    seal::CKKSEncoder &encoder,
    seal::Evaluator &evaluator,
    seal::Decryptor &decryptor,
    seal::GaloisKeys &galois_keys,
    seal::RelinKeys &relin_keys)
{
    size_t d = 4;
    Matrix<double> u_sigma;
    u_sigma.generate_u_sigma(d, d);
    seal::Ciphertext cipher_tmp, cipher_tmp_1;             // save intermediate variables.
    vector<seal::Ciphertext> cipher_rotate, cipher_result; // save rotate result vector
    seal::Plaintext plain_tmp;
    vector<double> vec_tmp;
    seal::Ciphertext destination;

    // step1. determining the dimensions
    int rotate_size = 2 * d - 1;
    int rotate_outside_size = ceil(sqrt(rotate_size));
    int rotate_inside_size = ceil(double(rotate_size) / double(rotate_outside_size));
    // cout<<rotate_inside_size<<rotate_outside_size<<endl;

    // step2. pre-rotate ciphertext

    for (int i = 0; i < rotate_inside_size; i++)
    {

        cipher_tmp = rotate_as_16(cipher_matrix, -d + d * d + i + 1, scale, encoder, evaluator, decryptor, galois_keys, relin_keys);
        // cout<<-d+d*d+i+1<<endl;
        // decrypt_and_print(cipher_tmp, decryptor, encoder);
        cipher_rotate.push_back(cipher_tmp);
    }

    // step3. starting step function
    for (int i = 0; i < rotate_outside_size; i++)
    {
        vector<seal::Ciphertext> cipher_vector;
        for (int j = 0; j < rotate_inside_size; j++)
        {
            vec_tmp = u_sigma.diag_vector(i * rotate_inside_size + j - d + 1, d * d);
            // for(size_t s=0;s<vec_tmp.size();s++)
            // {
            //     cout<<vec_tmp[s]<<" ";
            // }
            // cout<<endl;
            // cout<<"vec_tmp.size:"<<vec_tmp.size()<<endl;
            if (std::all_of(vec_tmp.begin(), vec_tmp.end(), [](double num)
                            { return num == 0; }) == 1)
            {
                continue;
            }
            else
            {
                std::rotate(vec_tmp.rbegin(), vec_tmp.rbegin() + i * rotate_inside_size, vec_tmp.rend());
                // for(size_t s=0;s<vec_tmp.size();s++)
                // {
                //     cout<<vec_tmp[s]<<" ";
                // }
                // cout<<endl;
                vector<double> result;

                // 重复 1024 次
                for (int s = 0; s < 2048; s++)
                {
                    result.insert(result.end(), vec_tmp.begin(), vec_tmp.end());
                }
                // 将结果保存回 vec_tmp
                vec_tmp = result;
                encoder.encode(vec_tmp, cipher_rotate[0].scale(), plain_tmp);
                evaluator.mod_switch_to_inplace(plain_tmp, cipher_rotate[0].parms_id());
                evaluator.multiply_plain(cipher_rotate[j], plain_tmp, cipher_tmp);

                cipher_vector.push_back(cipher_tmp);
            }
        }
        evaluator.add_many(cipher_vector, cipher_tmp);
        // cout<<"i:"<<i<<endl;
        // cout<<"cipher1:"<<context.get_context_data(cipher_tmp.parms_id())->chain_index()<<endl;
        evaluator.relinearize_inplace(cipher_tmp, relin_keys);
        evaluator.rescale_to_next_inplace(cipher_tmp);
        // cout<<"cipher1:"<<context.get_context_data(cipher_tmp.parms_id())->chain_index()<<endl;
        // evaluator.rotate_vector_inplace(cipher_tmp, i * rotate_inside_size, galois_keys);
        cipher_tmp_1 = rotate_as_16(cipher_tmp, i * rotate_inside_size, scale, encoder, evaluator, decryptor, galois_keys, relin_keys);
        // decrypt_and_print(cipher_tmp, decryptor, encoder);
        // cout<<"cipher1:"<<context.get_context_data(cipher_tmp_1.parms_id())->chain_index()<<endl;
        // cipher_tmp_1.scale()=pow(2.0,45);
        // cout<<"scale:"<<cipher_tmp_1.scale()<<endl;
        cipher_result.push_back(cipher_tmp_1);
    }
    evaluator.add_many(cipher_result, destination);

    return destination;
}

seal::Ciphertext pack_change_cipher_to_matrix_A_new_encoding(
    seal::SEALContext context,
    seal::Ciphertext &cipher_matrix,
    double scale,
    seal::CKKSEncoder &encoder,
    seal::Evaluator &evaluator,
    seal::Decryptor &decryptor,
    seal::GaloisKeys &galois_keys,
    seal::RelinKeys &relin_keys,
    size_t d)
{
    Matrix<double> u_sigma;
    u_sigma.generate_u_sigma(d, d);
    size_t step = encoder.slot_count() / d / d;
    // cout<<"stepA"<<step<<endl;
    seal::Ciphertext cipher_tmp;                           // save intermediate variables.
    vector<seal::Ciphertext> cipher_rotate, cipher_result; // save rotate result vector
    seal::Plaintext plain_tmp;
    vector<double> vec_tmp;
    seal::Ciphertext destination;

    // step1. determining the dimensions
    int rotate_size = (2 * d - 1);
    int rotate_outside_size = ceil(sqrt(rotate_size));
    int rotate_inside_size = ceil(double(rotate_size) / double(rotate_outside_size));
    // cout<<rotate_inside_size<<rotate_outside_size<<endl;

    // step2. pre-rotate ciphertext

    for (int i = 0; i < rotate_inside_size; i++)
    {

        evaluator.rotate_vector(cipher_matrix, (-d + d * d + i + 1) * step, galois_keys, cipher_tmp);
        // cout<<-d+d*d+i+1<<endl;
        // decrypt_and_print_new_encoding(cipher_tmp, decryptor, encoder);
        cipher_rotate.push_back(cipher_tmp);
    }

    // step3. starting step function
    for (int i = 0; i < rotate_outside_size; i++)
    {
        vector<seal::Ciphertext> cipher_vector;
        for (int j = 0; j < rotate_inside_size; j++)
        {
            vec_tmp = u_sigma.diag_vector(i * rotate_inside_size + j - d + 1, d * d);
            // for(size_t s=0;s<vec_tmp.size();s++)
            // {
            //     cout<<vec_tmp[s]<<" ";
            // }
            // cout<<endl;
            // cout<<"vec_tmp.size:"<<vec_tmp.size()<<endl;
            if (std::all_of(vec_tmp.begin(), vec_tmp.end(), [](double num)
                            { return num == 0; }) == 1)
            {
                continue;
            }
            else
            {
                std::rotate(vec_tmp.rbegin(), vec_tmp.rbegin() + i * rotate_inside_size, vec_tmp.rend());
                // for(size_t s=0;s<vec_tmp.size();s++)
                // {
                //     cout<<vec_tmp[s]<<" ";
                // }
                // cout<<endl;
                vector<double> result;
                for (size_t s = 0; s < vec_tmp.size(); s++)
                {
                    for (size_t t = 0; t < step; t++)
                    {
                        result.push_back(vec_tmp[s]);
                    }
                }
                // 将结果保存回 vec_tmp
                vec_tmp = result;
                encoder.encode(vec_tmp, cipher_rotate[0].scale(), plain_tmp);
                evaluator.mod_switch_to_inplace(plain_tmp, cipher_rotate[0].parms_id());
                evaluator.multiply_plain(cipher_rotate[j], plain_tmp, cipher_tmp);

                cipher_vector.push_back(cipher_tmp);
            }
        }
        evaluator.add_many(cipher_vector, cipher_tmp);
        // cout<<"i:"<<i<<endl;
        // cout<<"cipher1:"<<context.get_context_data(cipher_tmp.parms_id())->chain_index()<<endl;
        evaluator.relinearize_inplace(cipher_tmp, relin_keys);
        evaluator.rescale_to_next_inplace(cipher_tmp);
        // cout<<"cipher1:"<<context.get_context_data(cipher_tmp.parms_id())->chain_index()<<endl;
        // evaluator.rotate_vector_inplace(cipher_tmp, i * rotate_inside_size, galois_keys);
        evaluator.rotate_vector_inplace(cipher_tmp, (i * rotate_inside_size) * step, galois_keys);
        // decrypt_and_print(cipher_tmp, decryptor, encoder);
        // cout<<"cipher1:"<<context.get_context_data(cipher_tmp_1.parms_id())->chain_index()<<endl;
        // cipher_tmp_1.scale()=pow(2.0,45);
        // cout<<"scale:"<<cipher_tmp_1.scale()<<endl;
        cipher_result.push_back(cipher_tmp);
    }
    evaluator.add_many(cipher_result, destination);

    return destination;
}
seal::Ciphertext pack_change_cipher_to_matrix_B(
    seal::SEALContext context,
    seal::Ciphertext &cipher_matrix,
    double scale,
    seal::CKKSEncoder &encoder,
    seal::Evaluator &evaluator,
    seal::Decryptor &decryptor,
    seal::GaloisKeys &galois_keys,
    seal::RelinKeys &relin_keys)
{
    // cout<<"start change cipher to matrix B"<<endl;
    // generate u_tau matrix
    size_t d = 4;
    Matrix<double> u_tau;
    u_tau.generate_u_tau(d, d);
    seal::Ciphertext cipher_tmp, cipher_tmp_1;             // save intermediate variables
    vector<seal::Ciphertext> cipher_rotate, cipher_result; // save rotate result vector
    seal::Plaintext plain_tmp;
    vector<double> vec_tmp;
    seal::Ciphertext destination;

    // start change matrixB
    // step1. determining the dimensions
    int rotate_size = d;
    int rotate_outside_size = ceil(sqrt(rotate_size));
    int rotate_inside_size = ceil(double(rotate_size) / double(rotate_outside_size));
    // step2. pre-rotate ciphertext
    for (int i = 0; i < rotate_inside_size; i++)
    {
        cipher_tmp = rotate_as_16(cipher_matrix, i * d, scale, encoder, evaluator, decryptor, galois_keys, relin_keys);
        // decrypt_and_print(cipher_tmp, decryptor, encoder);
        // cipher_tmp.scale()=pow(2.0,45);
        cipher_rotate.push_back(cipher_tmp);
    }

    // step3. starting step function
    for (int i = 0; i < rotate_outside_size; i++)
    {
        vector<seal::Ciphertext> cipher_vector;
        for (int j = 0; j < rotate_inside_size; j++)
        {
            if (size_t(i * rotate_inside_size + j) >= d)
            {
                continue;
            }
            vec_tmp = u_tau.diag_vector((i * rotate_inside_size + j) * d, d * d);

            // for(size_t k=0;k<vec_tmp.size();k++){
            //     cout<<vec_tmp[k]<<" ";
            // }
            // cout<<endl;
            if (std::all_of(vec_tmp.begin(), vec_tmp.end(), [](double num)
                            { return num == 0; }) == 1)
            {
                continue;
            }
            else
            {
                std::rotate(vec_tmp.rbegin(), vec_tmp.rbegin() + i * rotate_inside_size * d, vec_tmp.rend());
                vector<double> result;
                // 重复 1024 次
                for (int s = 0; s < 2048; s++)
                {
                    result.insert(result.end(), vec_tmp.begin(), vec_tmp.end());
                }
                // 将结果保存回 vec_tmp
                vec_tmp = result;
                encoder.encode(vec_tmp, cipher_rotate[0].scale(), plain_tmp);
                evaluator.mod_switch_to_inplace(plain_tmp, cipher_rotate[0].parms_id());
                evaluator.multiply_plain(cipher_rotate[j], plain_tmp, cipher_tmp);

                cipher_vector.push_back(cipher_tmp);
            }
        }
        evaluator.add_many(cipher_vector, cipher_tmp);
        // cout<<"cipher1:"<<context.get_context_data(cipher_tmp.parms_id())->chain_index()<<endl;
        evaluator.relinearize_inplace(cipher_tmp, relin_keys);
        evaluator.rescale_to_next_inplace(cipher_tmp);
        // cout<<"cipher1:"<<context.get_context_data(cipher_tmp.parms_id())->chain_index()<<endl;
        // evaluator.rotate_vector_inplace(cipher_tmp, i * rotate_inside_size*d, galois_keys);

        cipher_tmp_1 = rotate_as_16(cipher_tmp, i * rotate_inside_size * d, scale, encoder, evaluator, decryptor, galois_keys, relin_keys);
        // decrypt_and_print(cipher_tmp_1, decryptor, encoder);
        // cout<<"cipher1:"<<context.get_context_data(cipher_tmp_1.parms_id())->chain_index()<<endl;
        // cipher_tmp_1.scale()=pow(2.0,45);
        // cout<<"scale:"<<cipher_tmp_1.scale()<<endl;
        cipher_result.push_back(cipher_tmp_1);
    }
    evaluator.add_many(cipher_result, destination);
    // cipher_matrix=destination;

    return destination;
}
seal::Ciphertext pack_change_cipher_to_matrix_B_new_encoding(
    seal::SEALContext context,
    seal::Ciphertext &cipher_matrix,
    double scale,
    seal::CKKSEncoder &encoder,
    seal::Evaluator &evaluator,
    seal::Decryptor &decryptor,
    seal::GaloisKeys &galois_keys,
    seal::RelinKeys &relin_keys,
    size_t d)
{
    Matrix<double> u_tau;
    size_t step = encoder.slot_count() / d / d;
    u_tau.generate_u_tau(d, d);
    seal::Ciphertext cipher_tmp;                           // save intermediate variables
    vector<seal::Ciphertext> cipher_rotate, cipher_result; // save rotate result vector
    seal::Plaintext plain_tmp;
    vector<double> vec_tmp;
    seal::Ciphertext destination;

    // start change matrixB
    // step1. determining the dimensions
    int rotate_size = d;
    int rotate_outside_size = ceil(sqrt(rotate_size));
    int rotate_inside_size = ceil(double(rotate_size) / double(rotate_outside_size));
    // step2. pre-rotate ciphertext
    for (int i = 0; i < rotate_inside_size; i++)
    {
        evaluator.rotate_vector(cipher_matrix, i * d * step, galois_keys, cipher_tmp);
        // decrypt_and_print(cipher_tmp, decryptor, encoder);
        // cipher_tmp.scale()=pow(2.0,45);
        cipher_rotate.push_back(cipher_tmp);
    }

    // step3. starting step function
    for (int i = 0; i < rotate_outside_size; i++)
    {
        vector<seal::Ciphertext> cipher_vector;
        for (int j = 0; j < rotate_inside_size; j++)
        {
            if (size_t(i * rotate_inside_size + j) >= d)
            {
                continue;
            }
            vec_tmp = u_tau.diag_vector((i * rotate_inside_size + j) * d, d * d);

            // for(size_t k=0;k<vec_tmp.size();k++){
            //     cout<<vec_tmp[k]<<" ";
            // }
            // cout<<endl;
            if (std::all_of(vec_tmp.begin(), vec_tmp.end(), [](double num)
                            { return num == 0; }) == 1)
            {
                continue;
            }
            else
            {
                std::rotate(vec_tmp.rbegin(), vec_tmp.rbegin() + i * rotate_inside_size * d, vec_tmp.rend());
                vector<double> result;
                for (size_t s = 0; s < vec_tmp.size(); s++)
                {
                    for (size_t t = 0; t < step; t++)
                    {
                        result.push_back(vec_tmp[s]);
                    }
                }
                // 将结果保存回 vec_tmp
                vec_tmp = result;
                encoder.encode(vec_tmp, cipher_rotate[0].scale(), plain_tmp);
                evaluator.mod_switch_to_inplace(plain_tmp, cipher_rotate[0].parms_id());
                evaluator.multiply_plain(cipher_rotate[j], plain_tmp, cipher_tmp);

                cipher_vector.push_back(cipher_tmp);
            }
        }
        evaluator.add_many(cipher_vector, cipher_tmp);
        // cout<<"cipher1:"<<context.get_context_data(cipher_tmp.parms_id())->chain_index()<<endl;
        evaluator.relinearize_inplace(cipher_tmp, relin_keys);
        evaluator.rescale_to_next_inplace(cipher_tmp);
        // cout<<"cipher1:"<<context.get_context_data(cipher_tmp.parms_id())->chain_index()<<endl;
        // evaluator.rotate_vector_inplace(cipher_tmp, i * rotate_inside_size*d, galois_keys);

        evaluator.rotate_vector_inplace(cipher_tmp, i * rotate_inside_size * d * step, galois_keys);
        // decrypt_and_print(cipher_tmp_1, decryptor, encoder);
        // cout<<"cipher1:"<<context.get_context_data(cipher_tmp_1.parms_id())->chain_index()<<endl;
        // cipher_tmp_1.scale()=pow(2.0,45);
        // cout<<"scale:"<<cipher_tmp_1.scale()<<endl;
        cipher_result.push_back(cipher_tmp);
    }
    evaluator.add_many(cipher_result, destination);
    // cipher_matrix=destination;

    return destination;
}
seal::Ciphertext rotate_ctA(seal::Ciphertext &cipher_matrix, int i, double scale,
                            seal::CKKSEncoder &encoder,
                            seal::Evaluator &evaluator,
                            seal::Decryptor &decryptor,
                            seal::GaloisKeys &galois_keys,
                            seal::RelinKeys &relin_keys)
{
    seal::Ciphertext rotate_result;
    vector<double> vec_tmp(16, 0);
    if (i == 0)
    {
        vector<double> rotate_all(32768, 1);
        seal::Plaintext plain_tmp;
        encoder.encode(rotate_all, cipher_matrix.scale(), plain_tmp);
        evaluator.mod_switch_to_inplace(plain_tmp, cipher_matrix.parms_id());
        evaluator.multiply_plain(cipher_matrix, plain_tmp, rotate_result);
        evaluator.relinearize_inplace(rotate_result, relin_keys);
        evaluator.rescale_to_next_inplace(rotate_result);

        // rotate_result=cipher_matrix;
        // evaluator.mod_switch_to_next_inplace(rotate_result);

        return rotate_result;
    }
    else
    {
        size_t d = 4;
        seal::Plaintext right_plain, left_plain;
        seal::Ciphertext right_cipher, right_cipher_tmp, left_cipher, left_cipher_tmp;
        vector<double> rotate_right(d * d), rotate_left(d * d);
        int w = d - i;
        for (size_t j = 0; j < d; j++)
        {
            size_t k = 0;
            while (k < d)
            {
                if (k >= d - w)
                {
                    rotate_right[j * d + k] = 1;
                }
                else
                {
                    rotate_left[j * d + k] = 1;
                }
                k++;
            }
        }
        // for(int k=0;k<16;k++)
        // {
        //     cout<<rotate_right[k]<<" ";
        // }
        // cout<<endl;
        vector<double> result;
        // 重复 1024 次
        for (int s = 0; s < 2048; s++)
        {
            result.insert(result.end(), rotate_left.begin(), rotate_left.end());
        }
        rotate_left = result;
        encoder.encode(rotate_left, cipher_matrix.scale(), left_plain);
        evaluator.mod_switch_to_inplace(left_plain, cipher_matrix.parms_id());
        evaluator.multiply_plain(cipher_matrix, left_plain, left_cipher_tmp);
        evaluator.rotate_vector(left_cipher_tmp, i - 4, galois_keys, left_cipher);
        // decrypt_and_print(left_cipher, decryptor, encoder);

        vector<double> result1;
        // 重复 1024 次
        for (int s = 0; s < 2048; s++)
        {
            result1.insert(result1.end(), rotate_right.begin(), rotate_right.end());
        }
        rotate_right = result1;
        encoder.encode(rotate_right, cipher_matrix.scale(), right_plain);
        evaluator.mod_switch_to_inplace(right_plain, cipher_matrix.parms_id());
        evaluator.multiply_plain(cipher_matrix, right_plain, right_cipher_tmp);
        evaluator.rotate_vector(right_cipher_tmp, i, galois_keys, right_cipher);
        // decrypt_and_print(right_cipher, decryptor, encoder);
        evaluator.add(left_cipher, right_cipher, rotate_result);
        evaluator.relinearize_inplace(rotate_result, relin_keys);
        evaluator.rescale_to_next_inplace(rotate_result);
        return rotate_result;
    }
}
seal::Ciphertext pack_encrypted_matrix_mul(
    seal::SEALContext context,
    seal::Ciphertext &cipher_A,
    seal::Ciphertext &cipher_B,
    double scale,
    seal::CKKSEncoder &encoder,
    seal::Evaluator &evaluator,
    seal::Decryptor &decryptor,
    seal::GaloisKeys &galois_keys,
    seal::RelinKeys &relin_keys)
{
    size_t d = 4;
    vector<seal::Ciphertext> cipher_vector;
    seal::Ciphertext cipher_tmpA, cipher_tmpB, cipher_tmp, encrypted_AB; // save intermediate variables
    seal::Plaintext plain_tmp;
    vector<double> vec_tmp;
    for (size_t i = 0; i < d; i++)
    {
        cipher_tmpA = rotate_ctA(cipher_A, i, scale, encoder, evaluator, decryptor, galois_keys, relin_keys);
        cipher_tmpB = rotate_as_16(cipher_B, d * i, scale, encoder, evaluator, decryptor, galois_keys, relin_keys);
        evaluator.mod_switch_to_inplace(cipher_tmpB, cipher_tmpA.parms_id());
        evaluator.multiply(cipher_tmpA, cipher_tmpB, cipher_tmp);
        cipher_vector.push_back(cipher_tmp);
    }
    evaluator.add_many(cipher_vector, encrypted_AB);
    evaluator.relinearize_inplace(encrypted_AB, relin_keys);
    evaluator.rescale_to_next_inplace(encrypted_AB);

    return encrypted_AB;
}

seal::Ciphertext rotate_ctA_new_encoding(seal::Ciphertext &cipher_matrix, int i, double scale,
                                         seal::CKKSEncoder &encoder,
                                         seal::Evaluator &evaluator,
                                         seal::Decryptor &decryptor,
                                         seal::GaloisKeys &galois_keys,
                                         seal::RelinKeys &relin_keys,
                                         size_t d)
{
    seal::Ciphertext rotate_result;
    size_t step = encoder.slot_count() / d / d;
    // vector<double> vec_tmp(16,0);
    if (i == 0)
    {
        vector<double> rotate_all(16384, 1);
        seal::Plaintext plain_tmp;
        encoder.encode(rotate_all, cipher_matrix.scale(), plain_tmp);
        evaluator.mod_switch_to_inplace(plain_tmp, cipher_matrix.parms_id());
        evaluator.multiply_plain(cipher_matrix, plain_tmp, rotate_result);
        evaluator.relinearize_inplace(rotate_result, relin_keys);
        evaluator.rescale_to_next_inplace(rotate_result);

        // rotate_result=cipher_matrix;
        // evaluator.mod_switch_to_next_inplace(rotate_result);

        return rotate_result;
    }
    else
    {
        seal::Plaintext right_plain, left_plain;
        seal::Ciphertext right_cipher, right_cipher_tmp, left_cipher, left_cipher_tmp;
        vector<double> rotate_right(d * d), rotate_left(d * d);
        int w = d - i;
        for (size_t j = 0; j < d; j++)
        {
            size_t k = 0;
            while (k < d)
            {
                if (k >= d - w)
                {
                    rotate_right[j * d + k] = 1;
                }
                else
                {
                    rotate_left[j * d + k] = 1;
                }
                k++;
            }
        }
        // for(size_t k=0;k<rotate_right.size();k++)
        // {
        //     cout<<rotate_right[k]<<" ";
        // }
        // cout<<endl;
        // cout<<"left"<<endl;
        // for(size_t k=0;k<rotate_left.size();k++)
        // {
        //     cout<<rotate_left[k]<<" ";
        // }
        // cout<<endl;

        vector<double> result;
        for (size_t s = 0; s < rotate_left.size(); s++)
        {
            for (size_t t = 0; t < step; t++)
            {
                result.push_back(rotate_left[s]);
            }
        }

        // 将结果保存回
        rotate_left = result;

        encoder.encode(rotate_left, cipher_matrix.scale(), left_plain);
        evaluator.mod_switch_to_inplace(left_plain, cipher_matrix.parms_id());
        evaluator.multiply_plain(cipher_matrix, left_plain, left_cipher_tmp);
        evaluator.rotate_vector(left_cipher_tmp, (i - d) * step, galois_keys, left_cipher);
        // decrypt_and_print(left_cipher, decryptor, encoder);

        vector<double> result1;
        for (size_t s = 0; s < rotate_right.size(); s++)
        {
            for (size_t t = 0; t < step; t++)
            {
                result1.push_back(rotate_right[s]);
            }
        }
        // 将结果保存回
        rotate_right = result1;
        encoder.encode(rotate_right, cipher_matrix.scale(), right_plain);
        evaluator.mod_switch_to_inplace(right_plain, cipher_matrix.parms_id());
        evaluator.multiply_plain(cipher_matrix, right_plain, right_cipher_tmp);
        evaluator.rotate_vector(right_cipher_tmp, step * i, galois_keys, right_cipher);
        // decrypt_and_print(right_cipher, decryptor, encoder);
        evaluator.add(left_cipher, right_cipher, rotate_result);
        evaluator.relinearize_inplace(rotate_result, relin_keys);
        evaluator.rescale_to_next_inplace(rotate_result);
        return rotate_result;
    }
}
seal::Ciphertext pack_encrypted_matrix_mul_new_encoding(
    seal::SEALContext context,
    seal::Ciphertext &cipher_A,
    seal::Ciphertext &cipher_B,
    double scale,
    seal::CKKSEncoder &encoder,
    seal::Evaluator &evaluator,
    seal::Decryptor &decryptor,
    seal::GaloisKeys &galois_keys,
    seal::RelinKeys &relin_keys,
    size_t d)
{
    size_t step = encoder.slot_count() / d / d;
    vector<seal::Ciphertext> cipher_vector;
    seal::Ciphertext cipher_tmpA, cipher_tmpB, cipher_tmp, encrypted_AB; // save intermediate variables
    seal::Plaintext plain_tmp;
    vector<double> vec_tmp;
    for (size_t i = 0; i < d; i++)
    {
        cipher_tmpA = rotate_ctA_new_encoding(cipher_A, i, scale, encoder, evaluator, decryptor, galois_keys, relin_keys, d);
        // decrypt_and_print_new_encoding(cipher_tmpA, decryptor, encoder,d);
        evaluator.rotate_vector(cipher_B, i * d * step, galois_keys, cipher_tmpB);
        evaluator.mod_switch_to_inplace(cipher_tmpB, cipher_tmpA.parms_id());
        evaluator.multiply(cipher_tmpA, cipher_tmpB, cipher_tmp);
        cipher_vector.push_back(cipher_tmp);
    }
    evaluator.add_many(cipher_vector, encrypted_AB);
    evaluator.relinearize_inplace(encrypted_AB, relin_keys);
    evaluator.rescale_to_next_inplace(encrypted_AB);

    return encrypted_AB;
}

// // 函数
void match_levels(seal::SEALContext context, seal::Ciphertext &cipher1,
                  seal::Ciphertext &cipher2, seal::Evaluator &evaluator)
{
    // // 获取两个密文的parms_id
    // seal::parms_id_type parmid=
    size_t parms_id1 = context.get_context_data(cipher1.parms_id())->chain_index();
    size_t parms_id2 = context.get_context_data(cipher2.parms_id())->chain_index();

    if (parms_id1 > parms_id2)
    {
        seal::parms_id_type last = cipher2.parms_id();
        cipher1.scale() = cipher2.scale();
        evaluator.mod_switch_to_inplace(cipher1, last);
    }
    else if (parms_id1 < parms_id2)
    {
        seal::parms_id_type last = cipher1.parms_id();
        cipher2.scale() = cipher1.scale();
        evaluator.mod_switch_to_inplace(cipher2, last);
    }
    else
    {
        cipher1.scale() = cipher2.scale();
    }
        
}
/* 拆分向量并单个元素复制16次 */
std::vector<std::vector<double>> expand_and_split(const std::vector<double> &src, int n, int m)
{
    // 创建结果向量组
    std::vector<std::vector<double>> dst(n, std::vector<double>(32768));

    // 填充结果向量组
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            double val = src[i * m + j];
            for (int k = 0; k < 16; ++k)
            {
                dst[i][j * 16 + k] = val;
            }
        }
    }

    return dst;
}

// 将数据转换为向量组
void convert_to_vector_groups(const std::vector<double> &data, int num_vectors, int vector_length, std::vector<std::vector<double>> &vector_groups)
{
    vector_groups.resize(num_vectors);

    for (int i = 0; i < num_vectors; ++i)
    {
        vector_groups[i].resize(vector_length);
        for (int j = 0; j < vector_length; ++j)
        {
            vector_groups[i][j] = data[i * vector_length + j];
        }
    }
}

// 将数据转换为二维数组
void convert_to_2d_array(const std::vector<double> &data, int rows, int cols, std::vector<std::vector<double>> &array)
{
    array.resize(rows);
    for (int i = 0; i < rows; ++i)
    {
        array[i].resize(cols);
        for (int j = 0; j < cols; ++j)
        {
            array[i][j] = data[i * cols + j];
        }
    }
}

// 生成32768的向量组，每间隔16个位置取1，其余为0
std::vector<double> generate_vectors(size_t i)
{
    std::vector<double> result_vector(32768, 0.0);
    // 计算需要设置为1的索引位置
    for (size_t j = i * 16; j < i * 16 + 16; j++)
    {
        result_vector[j] = 1.0;
    }
    return result_vector;
}

// 生成一个特定模式的向量。
// 参数:
// - length: 向量的总长度。
// - block_size: 每个块的大小（每块中有多少个元素）。
// - offset: 每块中值为1的元素的位置（从0开始计数）。

// 返回:
// - 一个长度为 `length` 的向量，其中每 `block_size` 个元素的第 `offset` 个位置是1，其余是0。
std::vector<double> generate_pattern_vector(size_t length, size_t block_size, size_t offset)
{
    // 创建一个长度为 `length` 的零向量
    std::vector<double> result_vector(32768, 0.0);

    // 计算需要设置为1的索引位置
    for (size_t i = offset; i < length; i += block_size)
    {
        result_vector[i] = 1.0;
    }

    return result_vector;
}

// - 一个长度为 `length` 的向量，其中每 `block_size` 个元素的第 `offset` 和`offset+1`个位置是1，其余是0。
std::vector<double> generate_pattern_vector1(size_t length, size_t block_size, size_t offset)
{
    // 创建一个长度为 `length` 的零向量
    std::vector<double> result_vector(32768, 0.0);

    // 计算需要设置为1的索引位置
    for (size_t i = offset; i < length; i += block_size)
    {
        result_vector[i] = 1.0;
        result_vector[i+1] = 1.0;
    }

    return result_vector;
}

// 打印向量的前 n 个位置
void print_vector(std::vector<double> &vector, size_t n)
{
    for (size_t i = 0; i < n; i++)
    {
        printf("%.10f ", vector[i]);
    }
    cout << endl;
}

// 解密重加密
seal::Ciphertext re_encryptor(seal::Ciphertext &cipher, seal::SEALContext context,
                              seal::CKKSEncoder &encoder, seal::Encryptor &encryptor, double scale, seal::Evaluator &evaluator,
                              seal::RelinKeys &relin_keys, seal::GaloisKeys &gal_keys, seal::Decryptor &decryptor)
{
    seal::Plaintext plain_over, plain_begin;
    decryptor.decrypt(cipher, plain_over);
    std::vector<double> result;
    encoder.decode(plain_over, result);
    encoder.encode(result, scale, plain_begin);
    seal::Ciphertext re_cipher;
    encryptor.encrypt(plain_begin, re_cipher);
    drop_levels(context, re_cipher, 14, evaluator);
    return re_cipher;
}

// 调用方式：  cipher1=goldschmidt_inverse(context,cipher,scale,encoder,encryptor,evaluator,decryptor,gal_keys,relin_keys,4,1);
// 消耗4层levels,4次迭代
// 近似求1/x
seal::Ciphertext goldschmidt_inverse(
    seal::SEALContext& context,
    seal::Ciphertext &cipher_D, double scale,
    seal::CKKSEncoder &encoder,
    seal::Encryptor &encryptor,
    seal::Evaluator &evaluator,
    seal::Decryptor &decryptor,
    seal::GaloisKeys &galois_keys,
    seal::RelinKeys &relin_keys,
    size_t iterations, double initial_value)
{
    std::vector<double> N(32768, 1);
    std::vector<double> F(32768, initial_value);
    seal::Plaintext plain_N, plain_F, plain_0, plain_1;
    encoder.encode(N, scale, plain_N);
    encoder.encode(F, scale, plain_F);
    seal::Ciphertext cipher_F, cipher_N;
    encryptor.encrypt(plain_N, cipher_N);
    encryptor.encrypt(plain_F, cipher_F);
    drop_levels(context, cipher_F, 14, evaluator);
    drop_levels(context, cipher_N, 14, evaluator);
    for (size_t i = 0; i < iterations; i++)
    {
        // cout<<"start"<<endl;
        // cout<<cipher_N.scale()<<endl;
        // cout<<cipher_D.scale()<<endl;
        // cout<<cipher_F.scale()<<endl;
        match_levels(context, cipher_N, cipher_F, evaluator);
        evaluator.multiply_inplace(cipher_N, cipher_F);
        evaluator.relinearize_inplace(cipher_N, relin_keys);
        evaluator.rescale_to_next_inplace(cipher_N);
        // cout<<"N"<<endl;
        // cout<<cipher_N.scale()<<endl;
        // cout<<cipher_D.scale()<<endl;
        // cout<<cipher_F.scale()<<endl;
        // decrypt_and_print(cipher_N,decryptor,encoder);

        match_levels(context, cipher_F, cipher_D, evaluator);
        evaluator.multiply_inplace(cipher_D, cipher_F);
        evaluator.relinearize_inplace(cipher_D, relin_keys);
        evaluator.rescale_to_next_inplace(cipher_D);
        // cout<<"D"<<endl;
        // cout<<cipher_N.scale()<<endl;
        // cout<<cipher_D.scale()<<endl;
        // cout<<cipher_F.scale()<<endl;
        // decrypt_and_print(cipher_D,decryptor,encoder);

        evaluator.negate(cipher_D, cipher_F); // 取反
        encoder.encode(2, cipher_F.scale(), plain_1);
        evaluator.mod_switch_to_inplace(plain_1, cipher_F.parms_id());
        evaluator.add_plain_inplace(cipher_F, plain_1);
        // cout<<"F"<<endl;
        // cout<<cipher_N.scale()<<endl;
        // cout<<cipher_D.scale()<<endl;
        // cout<<cipher_F.scale()<<endl;
        // decrypt_and_print(cipher_F,decryptor,encoder);
    }
    return cipher_N;
}

//生成一条length的向量，从offset开始的block_size个位置为1
std::vector<double> generate_pattern_vector_add(size_t length, size_t block_size, size_t offset)
{
    // 创建一个长度为 `length` 的零向量
    std::vector<double> result_vector(32768, 0.0);

    // 计算需要设置为1的索引位置
    for (size_t i = offset; i < (block_size+offset); i ++)
    {
        result_vector[i] = 1.0;
    }

    return result_vector;
}
//所有位置相加
seal::Ciphertext add_sum_all(seal::SEALContext& context,
                      seal::Ciphertext &vector,
                      seal::CKKSEncoder &encoder, 
                      seal::Evaluator &evaluator,
                      seal::GaloisKeys &galois_keys)
{
    seal::Ciphertext tmp;
    for (size_t i = 0 ;i<28 ;i=i+2)
    {
        evaluator.rotate_vector(vector,pow(2,13-(i/2)),galois_keys,tmp);
        evaluator.add_inplace(vector,tmp);
}
    return vector;
}
//前2048个16位置相加
seal::Ciphertext add_sum_1682(seal::SEALContext& context,
                      seal::Ciphertext &vector,
                      seal::CKKSEncoder &encoder, 
                      seal::Evaluator &evaluator,
                      seal::GaloisKeys &galois_keys)
{
    seal::Ciphertext tmp;
    for (size_t i = 0 ;i<22 ;i=i+2)
    {
        evaluator.rotate_vector(vector,pow(2,14-(i/2)),galois_keys,tmp);
        evaluator.add_inplace(vector,tmp);
    }
    return vector;
}

//前1024个16位置相加
seal::Ciphertext add_sum_943(seal::SEALContext& context,
                      seal::Ciphertext &vector,
                      seal::CKKSEncoder &encoder, 
                      seal::Evaluator &evaluator,
                      seal::GaloisKeys &galois_keys)
{
    seal::Ciphertext tmp;
    for (size_t i = 0 ;i<20 ;i=i+2)
    {
        evaluator.rotate_vector(vector,pow(2,13-(i/2)),galois_keys,tmp);
        evaluator.add_inplace(vector,tmp);
    }
    return vector;
}

// 把一个每16个位置中第一个位置有值的密文，复制为16个位置全有值
seal::Ciphertext copy(seal::SEALContext& context,
                      seal::Ciphertext &vector, seal::Evaluator &evaluator,
                      seal::GaloisKeys &galois_keys)
{
    seal::Ciphertext vector_tmp;
    evaluator.rotate_vector(vector, -1, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    evaluator.rotate_vector(vector, -2, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    evaluator.rotate_vector(vector, -4, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    evaluator.rotate_vector(vector, -8, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    return vector;
}

// 把一个每16个位置中第一个位置有值的密文，复制为前4个位置全有值
seal::Ciphertext copy_4(
    seal::Ciphertext &vector, seal::Evaluator &evaluator,
    seal::GaloisKeys &galois_keys)
{
    seal::Ciphertext vector_tmp;
    evaluator.rotate_vector(vector, -1, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    evaluator.rotate_vector(vector, -2, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    return vector;
}

// 把前4个位置有值的密文，复制为16个位置有值
seal::Ciphertext copy_16(
    seal::Ciphertext &vector, seal::Evaluator &evaluator,
    seal::GaloisKeys &galois_keys)
{
    seal::Ciphertext vector_tmp, vector_tmp1, vector_tmp2;
    evaluator.rotate_vector(vector, -4, galois_keys, vector_tmp);
    evaluator.rotate_vector(vector, -8, galois_keys, vector_tmp1);
    evaluator.rotate_vector(vector, -12, galois_keys, vector_tmp2);

    evaluator.add_inplace(vector, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp1);
    evaluator.add_inplace(vector, vector_tmp2);
    return vector;
}

// 把前16个位置有值的密文，复制为1024*16个位置有值
seal::Ciphertext copy_1024(seal::SEALContext& context,
                      seal::Ciphertext &vector, seal::Evaluator &evaluator,
                      seal::GaloisKeys &galois_keys)
{
    seal::Ciphertext vector_tmp;
    evaluator.rotate_vector(vector, -16, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    evaluator.rotate_vector(vector, -32, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    evaluator.rotate_vector(vector, -64, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    evaluator.rotate_vector(vector, -128, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    evaluator.rotate_vector(vector, -256, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    evaluator.rotate_vector(vector, -512, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    evaluator.rotate_vector(vector, -1024, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    evaluator.rotate_vector(vector, -2048, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    evaluator.rotate_vector(vector, -4096, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    evaluator.rotate_vector(vector, -8192, galois_keys, vector_tmp);
    evaluator.add_inplace(vector, vector_tmp);
    return vector;
}

// 消耗2levels
seal::Ciphertext vector_mul_vector(seal::SEALContext& context,
                                   seal::Ciphertext vector1, seal::Ciphertext vector2,
                                   double scale,
                                   seal::CKKSEncoder &encoder,
                                   std::vector<std::vector<double>>& pattern_MmV_vector,
                                   seal::Evaluator &evaluator,
                                   seal::Decryptor &decryptor,
                                   seal::GaloisKeys &galois_keys,
                                   seal::RelinKeys &relin_keys)
{
    seal::Ciphertext tmp_1, tmp_1_right, tmp_1_right_4;
    seal::Ciphertext tmp_2, tmp_2_right, tmp_2_right_4;
    seal::Ciphertext result_tmp_1, result_tmp_2, result_all;
    vector<seal::Ciphertext> result;
    seal::Plaintext plain_MmV_vector_4, plain_MmV_vector_5;

    encoder.encode(pattern_MmV_vector[4], vector1.scale(), plain_MmV_vector_4);
    evaluator.mod_switch_to_inplace(plain_MmV_vector_4, vector1.parms_id());
    evaluator.multiply_plain(vector1, plain_MmV_vector_4, tmp_1);
    evaluator.rescale_to_next_inplace(tmp_1);
    evaluator.rotate_vector(tmp_1, -1, galois_keys, tmp_1_right);
    evaluator.add_inplace(tmp_1_right, tmp_1);
    evaluator.rotate_vector(tmp_1_right, -2, galois_keys, tmp_1_right_4);
    evaluator.add_inplace(tmp_1_right_4, tmp_1_right);
    match_levels(context, tmp_1_right_4, vector2, evaluator);
    evaluator.multiply(tmp_1_right_4, vector2, result_tmp_1);
    evaluator.relinearize_inplace(result_tmp_1, relin_keys);
    evaluator.rescale_to_next_inplace(result_tmp_1);
    // // cout<<"result1"<<endl;
    // // decrypt_and_print(result_tmp_1,decryptor,encoder);
    result.push_back(result_tmp_1);
    // cout<<result_tmp_1.size()<<endl;
    // cout<<"cipher:"<<context.get_context_data(result_tmp_1.parms_id())->chain_index()<<endl;

    encoder.encode(pattern_MmV_vector[5], vector1.scale(), plain_MmV_vector_5);
    evaluator.mod_switch_to_inplace(plain_MmV_vector_5, vector1.parms_id());
    evaluator.multiply_plain(vector1, plain_MmV_vector_5, tmp_2);
    evaluator.rescale_to_next_inplace(tmp_2);
    // decrypt_and_print(tmp_2,decryptor,encoder);
    evaluator.rotate_vector(tmp_2, 1, galois_keys, tmp_2_right);
    evaluator.add_inplace(tmp_2_right, tmp_2);
    // // decrypt_and_print(tmp_1_right,decryptor,encoder);
    evaluator.rotate_vector(tmp_2_right, -2, galois_keys, tmp_2_right_4);
    evaluator.add_inplace(tmp_2_right_4, tmp_2_right);
    match_levels(context, tmp_2_right_4, vector2, evaluator);
    evaluator.multiply_inplace(tmp_2_right_4, vector2);
    evaluator.relinearize_inplace(tmp_2_right_4, relin_keys);
    evaluator.rescale_to_next_inplace(tmp_2_right_4);
    evaluator.rotate_vector(tmp_2_right_4, (-4), galois_keys, result_tmp_2);
    result.push_back(result_tmp_2);

    encoder.encode(pattern_MmV_vector[6], vector1.scale(), plain_MmV_vector_5);
    evaluator.mod_switch_to_inplace(plain_MmV_vector_5, vector1.parms_id());
    evaluator.multiply_plain(vector1, plain_MmV_vector_5, tmp_2);
    evaluator.rescale_to_next_inplace(tmp_2);
    // decrypt_and_print(tmp_2,decryptor,encoder);
    evaluator.rotate_vector(tmp_2, -1, galois_keys, tmp_2_right);
    evaluator.add_inplace(tmp_2_right, tmp_2);
    // // decrypt_and_print(tmp_1_right,decryptor,encoder);
    evaluator.rotate_vector(tmp_2_right, 2, galois_keys, tmp_2_right_4);
    evaluator.add_inplace(tmp_2_right_4, tmp_2_right);
    match_levels(context, tmp_2_right_4, vector2, evaluator);
    evaluator.multiply_inplace(tmp_2_right_4, vector2);
    evaluator.relinearize_inplace(tmp_2_right_4, relin_keys);
    evaluator.rescale_to_next_inplace(tmp_2_right_4);
    evaluator.rotate_vector(tmp_2_right_4, (-8), galois_keys, result_tmp_2);
    result.push_back(result_tmp_2);

    encoder.encode(pattern_MmV_vector[7], vector1.scale(), plain_MmV_vector_5);
    evaluator.mod_switch_to_inplace(plain_MmV_vector_5, vector1.parms_id());
    evaluator.multiply_plain(vector1, plain_MmV_vector_5, tmp_2);
    evaluator.rescale_to_next_inplace(tmp_2);
    // decrypt_and_print(tmp_2,decryptor,encoder);
    evaluator.rotate_vector(tmp_2, 1, galois_keys, tmp_2_right);
    evaluator.add_inplace(tmp_2_right, tmp_2);
    // // decrypt_and_print(tmp_1_right,decryptor,encoder);
    evaluator.rotate_vector(tmp_2_right, 2, galois_keys, tmp_2_right_4);
    evaluator.add_inplace(tmp_2_right_4, tmp_2_right);
    match_levels(context, tmp_2_right_4, vector2, evaluator);
    evaluator.multiply_inplace(tmp_2_right_4, vector2);
    evaluator.relinearize_inplace(tmp_2_right_4, relin_keys);
    evaluator.rescale_to_next_inplace(tmp_2_right_4);
    evaluator.rotate_vector(tmp_2_right_4, (-12), galois_keys, result_tmp_2);
    result.push_back(result_tmp_2);
    evaluator.add_many(result, result_all);
    return result_all;
}

seal::Ciphertext computed_Estep_LTL(
    // std::vector<seal::Ciphertext>& vector_LTL0,
    std::vector <seal::Plaintext>& LTL_tmp_vectors_LTL,
    seal::Ciphertext &vector1,
    std::vector<std::vector<double>>& Y_shape,
    std::vector<std::vector<double>>& LTL_tmp_vectors,
    seal::SEALContext context, seal::CKKSEncoder &encoder, seal::Encryptor &encryptor,
    double scale, seal::Evaluator &evaluator,
    seal::RelinKeys &relin_keys, seal::GaloisKeys &gal_keys,
    seal::Decryptor &decryptor)
{

    std::vector<seal::Ciphertext> vector_LTL0(1682); 
    while(context.get_context_data(vector1.parms_id())->chain_index() > 2) {
        evaluator.mod_switch_to_next_inplace(vector1);
    }
    cout<<"LTL_parm_id:"<<context.get_context_data(vector1.parms_id())->chain_index()<<endl;
    #pragma omp parallel for num_threads(64) 
    // schedule(dynamic)
    for (size_t i = 0; i < 1682; i++)
    {
        // seal::Plaintext plain_LTL_tmp_vector_0;
        seal::Ciphertext cipher_LTL_tmp_vector_0;
        // encoder.encode(LTL_tmp_vectors[i], vector1.scale(), plain_LTL_tmp_vector_0);
        // evaluator.mod_switch_to_inplace(plain_LTL_tmp_vector_0, vector1.parms_id());
        // evaluator.multiply_plain(vector1, plain_LTL_tmp_vector_0, cipher_LTL_tmp_vector_0);
        
        evaluator.multiply_plain(vector1, LTL_tmp_vectors_LTL[i],cipher_LTL_tmp_vector_0);
        evaluator.rescale_to_next_inplace(cipher_LTL_tmp_vector_0);
        evaluator.rotate_vector_inplace(cipher_LTL_tmp_vector_0, i * 16, gal_keys);
        vector_LTL0[i] = cipher_LTL_tmp_vector_0;
    }
    // decrypt_and_print(vector_LTL0[0],decryptor,encoder);
    // decrypt_and_print(vector_LTL1[0],decryptor,encoder);
    // cout<<"_______________"<<endl;
    // cout<<"cipher:"<<context.get_context_data(vector_LTL0[0].parms_id())->chain_index()<<endl;
    // cout<<"cipher:"<<context.get_context_data(vector_LTL1[0].parms_id())->chain_index()<<endl;
    // // 获取行数与列
    const size_t rows = Y_shape.size();
    const size_t cols = Y_shape[0].size();
    // cout<<rows<<" "<<cols<<endl;
    seal::Ciphertext LTL_result_vector_sum;
    std::vector<seal::Ciphertext> LTL_result_vector;
    for (size_t i = 0; i < rows; i++)
    {
        std::vector<seal::Ciphertext> accumulated_vector;
        seal::Ciphertext accumulated_vector_sum;
        for (size_t j = 0; j < cols; j++)
        {
            if (Y_shape[i][j] > 0)
            {       
                accumulated_vector.push_back(vector_LTL0[j]);  
            }
        }
        evaluator.add_many(accumulated_vector, accumulated_vector_sum);
        // decrypt_and_print(accumulated_vector_sum,decryptor,encoder);
        evaluator.rotate_vector_inplace(accumulated_vector_sum, -(i * 16), gal_keys);
        LTL_result_vector.push_back(accumulated_vector_sum);
    }
    vector_LTL0.clear();
    evaluator.add_many(LTL_result_vector, LTL_result_vector_sum);
    LTL_result_vector.clear();
    return LTL_result_vector_sum;
}


//1 level
seal::Ciphertext computed_Mstep_FTF(
    // std::vector<seal::Ciphertext>& vector_FTF0,
    std::vector <seal::Plaintext>& LTL_tmp_vectors_FTF,
    seal::Ciphertext vector1,
    std::vector<std::vector<double>> Y_shape,
    std::vector<std::vector<double>>& FTF_tmp_vectors,
    seal::SEALContext& context, seal::CKKSEncoder &encoder, seal::Encryptor &encryptor,
    double scale, seal::Evaluator &evaluator,
    seal::RelinKeys &relin_keys, seal::GaloisKeys &gal_keys,
    seal::Decryptor &decryptor)
{
    std::vector<seal::Ciphertext> vector_FTF0(943);
    while (context.get_context_data(vector1.parms_id())->chain_index() > 2) {
        evaluator.mod_switch_to_next_inplace(vector1);
    }
    cout<<"FTF_parm_id:"<<context.get_context_data(vector1.parms_id())->chain_index()<<endl;
    #pragma omp parallel for num_threads(64) 
    for (size_t i = 0; i < 943; i++)
    {
        seal::Ciphertext cipher_FTF_tmp_vector_0;
        evaluator.multiply_plain(vector1, LTL_tmp_vectors_FTF[i],cipher_FTF_tmp_vector_0);
        evaluator.rescale_to_next_inplace(cipher_FTF_tmp_vector_0);
        evaluator.rotate_vector_inplace(cipher_FTF_tmp_vector_0, i * 16, gal_keys);
        vector_FTF0[i] = cipher_FTF_tmp_vector_0;  
    }

    const size_t rows = Y_shape.size();
    const size_t cols = Y_shape[0].size();
    seal::Ciphertext FTF_result_vector_sum;
    std::vector<seal::Ciphertext> FTF_result_vector;
    for(size_t j=0;j<cols;j++){
        std::vector<seal::Ciphertext> accumulated_vector;
        seal::Ciphertext accumulated_vector_sum;
        size_t p=0;
        for (size_t i = 0; i < rows; i++)
        {
            if (Y_shape[i][j] > 0)
            {
                p=1;
                accumulated_vector.push_back(vector_FTF0[i]); 
            }
        }
        if(p==0){
            continue;
        }
        evaluator.add_many(accumulated_vector, accumulated_vector_sum);
        evaluator.rotate_vector_inplace(accumulated_vector_sum, -(j * 16), gal_keys);
        FTF_result_vector.push_back(accumulated_vector_sum);
    }

    evaluator.add_many(FTF_result_vector,FTF_result_vector_sum);
    vector_FTF0.clear();  // 清空 vector_FTF0
    FTF_result_vector.clear();  // 清空 FTF_result_vector
    return FTF_result_vector_sum;
}
// 消耗12levels
seal::Ciphertext matrix_inverse(seal::Ciphertext &cipher_A,
                                std::vector<double> result_I,
                                std::vector<std::vector<double>> alpha_E,
                                size_t i, bool is_Mstep,
                                seal::SEALContext& context, size_t n, size_t m, size_t p,
                                seal::CKKSEncoder &encoder, seal::Encryptor &encryptor,
                                double scale, seal::Evaluator &evaluator,
                                seal::RelinKeys &relin_keys, seal::GaloisKeys &gal_keys,
                                seal::Decryptor &decryptor)
{
    // cout<<"matrix_inverse:"<<endl;
    seal::Plaintext plain_scale_I, plain_I, plain_alpha;
    std::vector<double> scaled_result_I(result_I.size());
    if (is_Mstep)
    { // M步骤的I需要/500
        std::fill(scaled_result_I.begin(), scaled_result_I.end(), 0.0);
    }
    else
    {
        scaled_result_I = result_I;
    }
    encoder.encode(scaled_result_I, cipher_A.scale(), plain_scale_I);
    evaluator.mod_switch_to_inplace(plain_scale_I, cipher_A.parms_id());
    evaluator.add_plain_inplace(cipher_A, plain_scale_I);

    encoder.encode(alpha_E[i], cipher_A.scale(), plain_alpha);
    evaluator.mod_switch_to_inplace(plain_alpha, cipher_A.parms_id());
    evaluator.multiply_plain_inplace(cipher_A, plain_alpha);
    evaluator.rescale_to_next_inplace(cipher_A);
    evaluator.negate_inplace(cipher_A);
    encoder.encode(result_I, cipher_A.scale(), plain_I);
    evaluator.mod_switch_to_inplace(plain_I, cipher_A.parms_id());
    evaluator.add_plain_inplace(cipher_A, plain_I);
    // cout << "T=I-alpha*A:" << context.get_context_data(cipher_A.parms_id())->chain_index() << endl;
    // decrypt_and_print(cipher_A, decryptor, encoder);
    // 进入近似求逆

    seal::Ciphertext cipher_B;
    cipher_B = cipher_A;
    seal::Ciphertext cipher_A_change = pack_change_cipher_to_matrix_A(
        context, cipher_A, scale, encoder, evaluator, decryptor, gal_keys, relin_keys);
    // cout << "A_change:" << context.get_context_data(cipher_A_change.parms_id())->chain_index() << endl;
    seal::Ciphertext cipher_B_change = pack_change_cipher_to_matrix_B(
        context, cipher_B, scale, encoder, evaluator, decryptor, gal_keys, relin_keys);
    // cout<< "B_change:" << context.get_context_data(cipher_B_change.parms_id())->chain_index() << endl;
        // A0*B0
    seal::Ciphertext cipher_AB = pack_encrypted_matrix_mul(
        context, cipher_A_change, cipher_B_change, scale, encoder, evaluator, decryptor, gal_keys, relin_keys);
    // cout<<"A^2"<<endl;
    //(A+A^2)
    match_levels(context, cipher_A, cipher_AB, evaluator);
    seal::Ciphertext cipher_A_3;
    evaluator.add(cipher_A, cipher_AB, cipher_A_3);
    // cout<<"A+A^2"<<endl;
    // cout << "A+A^2:" << context.get_context_data(cipher_A_3.parms_id())->chain_index() << endl;
    // decrypt_and_print(cipher_A_3, decryptor, encoder);
    seal::Ciphertext cipher_AB_change = pack_change_cipher_to_matrix_A(
        context, cipher_AB, scale, encoder, evaluator, decryptor, gal_keys, relin_keys);
    seal::Ciphertext cipher_A_3_change = pack_change_cipher_to_matrix_B(
        context, cipher_A_3, scale, encoder, evaluator, decryptor, gal_keys, relin_keys);
    // A^2(A+A^2)
    seal::Ciphertext cipher_A_4 = pack_encrypted_matrix_mul(
        context, cipher_AB_change, cipher_A_3_change, scale, encoder, evaluator, decryptor, gal_keys, relin_keys);
    // cout<<"A^3+A^4"<<endl;
    match_levels(context, cipher_A_3, cipher_A_4, evaluator);
    seal::Ciphertext cipher_result;
    evaluator.add(cipher_A_3, cipher_A_4, cipher_result);
    // cout<<"add I"<<endl;
    seal::Plaintext Plain_I_over, Plain_alpha_multiply;
    encoder.encode(result_I, cipher_result.scale(), Plain_I_over);
    evaluator.mod_switch_to_inplace(Plain_I_over, cipher_result.parms_id());
    evaluator.add_plain_inplace(cipher_result, Plain_I_over);

    encoder.encode(alpha_E[i], cipher_result.scale(), Plain_alpha_multiply);
    evaluator.mod_switch_to_inplace(Plain_alpha_multiply, cipher_result.parms_id());
    evaluator.multiply_plain_inplace(cipher_result, Plain_alpha_multiply);
    evaluator.rescale_to_next_inplace(cipher_result);
    // cout << "cipher_inv_result:" << context.get_context_data(cipher_result.parms_id())->chain_index() << endl;
    // decrypt_and_print(cipher_result, decryptor, encoder);

    return cipher_result;

}

// levels
seal::Ciphertext computed_Estep_YL(
    // int n;
    seal::SEALContext& context,
    std::vector<seal::Ciphertext>& cipher_Y_row_vectors,
    seal::Ciphertext& cipher_L_1_vectors,
    std::vector<std::vector<double>> LTL_tmp_vectors,
    double scale,
    seal::CKKSEncoder &encoder,
    seal::Evaluator &evaluator,
    seal::Decryptor &decryptor,
    seal::GaloisKeys &galois_keys,
    seal::RelinKeys &relin_keys)
{
    // cout << "YL" << endl;
    seal::Ciphertext cipher_result;
    std::vector<seal::Ciphertext> cipher_YL_sum(943);
    #pragma omp parallel for num_threads(64) 
    for (int i = 0; i < 943; i++)
    {
        // cout<<"YL"<<i;
        seal::Ciphertext tmp;
        match_levels(context, cipher_Y_row_vectors[i], cipher_L_1_vectors, evaluator);

        evaluator.multiply(cipher_Y_row_vectors[i], cipher_L_1_vectors,tmp);
        evaluator.relinearize_inplace(tmp, relin_keys);
        evaluator.rescale_to_next_inplace(tmp);
        
        seal::Ciphertext cipher_YL_sum_tmp = add_sum_1682(context,tmp,encoder,evaluator,galois_keys);
        seal::Plaintext plain_LTL;
        encoder.encode(LTL_tmp_vectors[0],cipher_YL_sum_tmp.scale(),plain_LTL);
        evaluator.mod_switch_to_inplace(plain_LTL,cipher_YL_sum_tmp.parms_id());
        evaluator.multiply_plain_inplace(cipher_YL_sum_tmp,plain_LTL);
        evaluator.rescale_to_next_inplace(cipher_YL_sum_tmp);
        
        evaluator.rotate_vector_inplace(cipher_YL_sum_tmp, -(i * 16), galois_keys);
        cipher_YL_sum[i]=cipher_YL_sum_tmp;
    }
    evaluator.add_many(cipher_YL_sum, cipher_result);
    cipher_YL_sum.clear();
    cipher_YL_sum.shrink_to_fit();
    return cipher_result;
}

//  levels
seal::Ciphertext computed_Mstep_YF(
    // int n;
    seal::SEALContext& context,
    std::vector<seal::Ciphertext>& cipher_Y_col_vectors,
    seal::Ciphertext cipher_F,
    std::vector<std::vector<double>> FTF_tmp_vectors,
    double scale,
    seal::CKKSEncoder &encoder,
    seal::Evaluator &evaluator,
    seal::Decryptor &decryptor,
    seal::GaloisKeys &galois_keys,
    seal::RelinKeys &relin_keys)
{
    // cout<<"YF"<<endl;
    match_levels(context,cipher_F, cipher_Y_col_vectors[0] , evaluator);
    std::vector<seal::Ciphertext> cipher_YF_sum(1682);
    seal::Ciphertext cipher_result;
    #pragma omp parallel for num_threads(64) 
    for(int i=0;i<1682;i++)
    {
        seal::Ciphertext tmp;
        // cout<<"YF"<<i;
        
        evaluator.multiply(cipher_F,cipher_Y_col_vectors[i],tmp);
        evaluator.relinearize_inplace(tmp, relin_keys);
        evaluator.rescale_to_next_inplace(tmp);    
        
        seal::Ciphertext cipher_YF_sum_tmp = add_sum_943(context,tmp,encoder,evaluator,galois_keys);
        seal::Plaintext plain_FTF;
        encoder.encode(FTF_tmp_vectors[0],cipher_YF_sum_tmp.scale(),plain_FTF);
        evaluator.mod_switch_to_inplace(plain_FTF,cipher_YF_sum_tmp.parms_id());
        evaluator.multiply_plain_inplace(cipher_YF_sum_tmp,plain_FTF);
        evaluator.rescale_to_next_inplace(cipher_YF_sum_tmp);
        
        evaluator.rotate_vector_inplace(cipher_YF_sum_tmp, -(i * 16), galois_keys);
        cipher_YF_sum[i] = cipher_YF_sum_tmp;   
    }
    evaluator.add_many(cipher_YF_sum, cipher_result);
    return cipher_result;
}

// 4✖4 矩阵 matmul 4✖1向量  pack的形式  3levels
seal::Ciphertext matrix_matmul_vector(seal::Ciphertext inv_result,
                                      seal::Ciphertext cipher_YL_sum,
                                      std::vector<std::vector<double>>& pattern_MmV_vector,
                                      seal::SEALContext& context, seal::CKKSEncoder &encoder,
                                      seal::Encryptor &encryptor,
                                      double scale, seal::Evaluator &evaluator,
                                      seal::Decryptor &decryptor, seal::GaloisKeys &galois_keys,
                                      seal::RelinKeys &relin_keys)
{
    cipher_YL_sum = copy_16(cipher_YL_sum, evaluator, galois_keys);
    match_levels(context, inv_result,cipher_YL_sum, evaluator);
    evaluator.multiply_inplace(inv_result, cipher_YL_sum);
    evaluator.relinearize_inplace(inv_result, relin_keys);
    evaluator.rescale_to_next_inplace(inv_result);

    seal::Ciphertext tmp1,tmp2,tmp3;
    evaluator.rotate_vector(inv_result, 1, galois_keys, tmp1);
    evaluator.rotate_vector(inv_result, 2, galois_keys, tmp2);
    evaluator.rotate_vector(inv_result, 3, galois_keys, tmp3);
    evaluator.add_inplace(inv_result, tmp1);
    evaluator.add_inplace(inv_result, tmp2);
    evaluator.add_inplace(inv_result, tmp3);
    
    seal::Ciphertext result_0, result_1, result_2, result_3;
    seal::Plaintext plain_MmV_vector;
    encoder.encode(pattern_MmV_vector[4], inv_result.scale(), plain_MmV_vector);
    evaluator.mod_switch_to_inplace(plain_MmV_vector, inv_result.parms_id());
    evaluator.multiply_plain(inv_result, plain_MmV_vector, result_0);
    evaluator.rescale_to_next_inplace(result_0);

    encoder.encode(pattern_MmV_vector[8], inv_result.scale(), plain_MmV_vector);
    evaluator.mod_switch_to_inplace(plain_MmV_vector, inv_result.parms_id());
    evaluator.multiply_plain(inv_result, plain_MmV_vector, result_1);
    evaluator.rescale_to_next_inplace(result_1);
    evaluator.rotate_vector_inplace(result_1, 3, galois_keys);
    evaluator.add_inplace(result_0, result_1);

    encoder.encode(pattern_MmV_vector[9], inv_result.scale(), plain_MmV_vector);
    evaluator.mod_switch_to_inplace(plain_MmV_vector, inv_result.parms_id());
    evaluator.multiply_plain(inv_result, plain_MmV_vector, result_2);
    evaluator.rescale_to_next_inplace(result_2);
    evaluator.rotate_vector_inplace(result_2, 6, galois_keys);
    evaluator.add_inplace(result_0, result_2);

    encoder.encode(pattern_MmV_vector[10], inv_result.scale(), plain_MmV_vector);
    evaluator.mod_switch_to_inplace(plain_MmV_vector, inv_result.parms_id());
    evaluator.multiply_plain(inv_result, plain_MmV_vector, result_3);
    evaluator.rescale_to_next_inplace(result_3);
    evaluator.rotate_vector_inplace(result_3, 9, galois_keys);
    evaluator.add_inplace(result_0, result_3);

    return result_0;
}

//6 levels
seal::Ciphertext updata_Psi(
    std::vector <seal::Plaintext>& plain_Y_col_shape,
    std::vector <seal::Plaintext>& LTL_tmp_vectors_Psi,
    seal::SEALContext& context,
    seal::Ciphertext cipher_L_vectors,
    seal::Ciphertext& cipher_EE_F,
    std::vector<seal::Ciphertext> cipher_Y_col_vectors,
    std::vector<std::vector<double>>& Y_shape,
    std::vector<std::vector<double>>& Y_col_shape_vectors,
    std::vector<std::vector<double>>& LTL_tmp_vectors,
    std::vector<std::vector<double>>& pattern_MmV_vectors,
    double scale,
    seal::CKKSEncoder &encoder,
    seal::Encryptor &encryptor,
    seal::Evaluator &evaluator,
    seal::Decryptor &decryptor,
    seal::GaloisKeys &galois_keys,
    seal::RelinKeys &relin_keys)
{
    std::vector<seal::Ciphertext> Psi_vector(1682);
    seal::Ciphertext psi_vector;
    while (context.get_context_data(cipher_L_vectors.parms_id())->chain_index() > 7) {
        evaluator.mod_switch_to_next_inplace(cipher_L_vectors);
    }
    while (context.get_context_data(cipher_EE_F.parms_id())->chain_index() > 7) {
        evaluator.mod_switch_to_next_inplace(cipher_EE_F);
    }
    cout<<"cipher_L_vectors_parm_id:"<<context.get_context_data(cipher_L_vectors.parms_id())->chain_index()<<endl;
    #pragma omp parallel for num_threads(64) 
    for(int i=0;i<1682;i++)
    {

        seal::Ciphertext tmp;
        evaluator.multiply_plain(cipher_L_vectors,LTL_tmp_vectors_Psi[i],tmp);
        evaluator.rescale_to_next_inplace(tmp);
        evaluator.rotate_vector_inplace(tmp,(i*16),galois_keys);

        seal::Ciphertext tmp_copy=copy_1024(context,tmp,evaluator,galois_keys);
        match_levels(context,tmp_copy,cipher_EE_F,evaluator);
        seal::Ciphertext tmp_fl;
        tmp_fl = matrix_matmul_vector(cipher_EE_F,tmp_copy,pattern_MmV_vectors,context, encoder, encryptor, scale, evaluator, decryptor,galois_keys,relin_keys);
        // decrypt_and_print(tmp_fl, decryptor, encoder);
        
        match_levels(context,tmp_fl,tmp_copy,evaluator);
        
        evaluator.multiply_inplace(tmp_fl,tmp_copy);
        evaluator.relinearize_inplace(tmp_fl, relin_keys);
        evaluator.rescale_to_next_inplace(tmp_fl);
        // decrypt_and_print(tmp_fl,decryptor,encoder);

        seal::Ciphertext tmp_0,tmp_1,tmp_2,tmp_3;
        evaluator.rotate_vector(tmp_fl, 1, galois_keys,tmp_0);
        evaluator.rotate_vector(tmp_fl, 2, galois_keys,tmp_1);
        evaluator.rotate_vector(tmp_fl, 3, galois_keys,tmp_2);
        evaluator.add_inplace(tmp_fl, tmp_0);
        evaluator.add_inplace(tmp_fl, tmp_1);
        evaluator.add_inplace(tmp_fl, tmp_2);
        


        
        evaluator.negate_inplace(tmp_fl);

        evaluator.multiply(cipher_Y_col_vectors[i],cipher_Y_col_vectors[i],tmp);
        evaluator.relinearize_inplace(tmp, relin_keys);
        evaluator.rescale_to_next_inplace(tmp);
        match_levels(context,tmp_fl,tmp,evaluator);
        evaluator.add_inplace(tmp_fl,tmp);
        // if(i==0)
        // {
        //     decrypt_and_print(tmp_fl,decryptor,encoder);
        // }
        
       
        evaluator.multiply_plain_inplace(tmp_fl, plain_Y_col_shape[i]);
        evaluator.rescale_to_next_inplace(tmp_fl);
        // if(i==0)
        // {
        //     decrypt_and_print(tmp_fl,decryptor,encoder);
        // }
        
        seal::Ciphertext psi = add_sum_all(context,tmp_fl,encoder,evaluator,galois_keys);
        seal::Plaintext plain_MmV_vector11;
        encoder.encode(pattern_MmV_vectors[11],psi.scale(),plain_MmV_vector11);
        evaluator.mod_switch_to_inplace(plain_MmV_vector11,psi.parms_id());
        evaluator.multiply_plain_inplace(psi,plain_MmV_vector11);
        evaluator.rescale_to_next_inplace(psi);

        // decrypt_and_print(psi,decryptor,encoder);

        // size_t p=0;
        // for(size_t j =0 ;j<943;j++)
        // {
        //     if(Y_shape[j][i]>0)
        //     {
        //         p++;
        //     }
        // }
        // // cout<<p<<endl;
        // seal::Plaintext plain_p;
        
        // encoder.encode(1.0/p,psi.scale(),plain_p);
        // evaluator.mod_switch_to_inplace(plain_p,psi.parms_id());
        // evaluator.multiply_plain_inplace(psi,plain_p);
        // evaluator.rescale_to_next_inplace(psi);

        // decrypt_and_print_after(psi,decryptor,encoder);
        evaluator.rotate_vector_inplace(psi,-(i*16),galois_keys);
        
        Psi_vector[i] = psi;
    }
    evaluator.add_many(Psi_vector,psi_vector);
  
    return psi_vector;
}

// //8 levels
// seal::Ciphertext updata_Psi(
//     std::vector <seal::Plaintext>& plain_Y_col_shape,
//     std::vector <seal::Plaintext>& LTL_tmp_vectors_Psi,
//     seal::SEALContext& context,
//     seal::Ciphertext cipher_L_vectors,
//     seal::Ciphertext& cipher_EE_F,
//     std::vector<seal::Ciphertext> cipher_Y_col_vectors,
//     std::vector<std::vector<double>>& Y_shape,
//     std::vector<std::vector<double>>& Y_col_shape_vectors,
//     std::vector<std::vector<double>>& LTL_tmp_vectors,
//     std::vector<std::vector<double>>& pattern_MmV_vectors,
//     double scale,
//     seal::CKKSEncoder &encoder,
//     seal::Encryptor &encryptor,
//     seal::Evaluator &evaluator,
//     seal::Decryptor &decryptor,
//     seal::GaloisKeys &galois_keys,
//     seal::RelinKeys &relin_keys)
// {
//     std::vector<seal::Ciphertext> Psi_vector(1682);
//     seal::Ciphertext psi_vector;
//     while (context.get_context_data(cipher_L_vectors.parms_id())->chain_index() > 8) {
//         evaluator.mod_switch_to_next_inplace(cipher_L_vectors);
//     }
//     while (context.get_context_data(cipher_EE_F.parms_id())->chain_index() > 8) {
//         evaluator.mod_switch_to_next_inplace(cipher_EE_F);
//     }
//     cout<<"cipher_L_vectors_parm_id:"<<context.get_context_data(cipher_L_vectors.parms_id())->chain_index()<<endl;
//     #pragma omp parallel for num_threads(64) 
//     for(int i=0;i<1682;i++)
//     {

//         seal::Ciphertext tmp;
//         evaluator.multiply_plain(cipher_L_vectors,LTL_tmp_vectors_Psi[i],tmp);
//         evaluator.rescale_to_next_inplace(tmp);
//         evaluator.rotate_vector_inplace(tmp,(i*16),galois_keys);

//         seal::Ciphertext tmp_copy=copy_1024(context,tmp,evaluator,galois_keys);
//         match_levels(context,tmp_copy,cipher_EE_F,evaluator);
//         seal::Ciphertext tmp_fl;
//         tmp_fl = matrix_matmul_vector(cipher_EE_F,tmp_copy,pattern_MmV_vectors,context, encoder, encryptor, scale, evaluator, decryptor,galois_keys,relin_keys);
//         // decrypt_and_print(tmp_fl, decryptor, encoder);
        
//         match_levels(context,tmp_fl,tmp_copy,evaluator);
        
//         evaluator.multiply_inplace(tmp_fl,tmp_copy);
//         evaluator.relinearize_inplace(tmp_fl, relin_keys);
//         evaluator.rescale_to_next_inplace(tmp_fl);
//         // decrypt_and_print(tmp_fl,decryptor,encoder);

//         seal::Ciphertext tmp_0,tmp_1,tmp_2,tmp_3;
//         evaluator.rotate_vector(tmp_fl, 1, galois_keys,tmp_0);
//         evaluator.rotate_vector(tmp_fl, 2, galois_keys,tmp_1);
//         evaluator.rotate_vector(tmp_fl, 3, galois_keys,tmp_2);
//         evaluator.add_inplace(tmp_fl, tmp_0);
//         evaluator.add_inplace(tmp_fl, tmp_1);
//         evaluator.add_inplace(tmp_fl, tmp_2);
        


        
//         evaluator.negate_inplace(tmp_fl);

//         evaluator.multiply(cipher_Y_col_vectors[i],cipher_Y_col_vectors[i],tmp);
//         evaluator.relinearize_inplace(tmp, relin_keys);
//         evaluator.rescale_to_next_inplace(tmp);
//         match_levels(context,tmp_fl,tmp,evaluator);
//         evaluator.add_inplace(tmp_fl,tmp);
       
//         evaluator.multiply_plain_inplace(tmp_fl, plain_Y_col_shape[i]);
//         evaluator.rescale_to_next_inplace(tmp_fl);

        
//         seal::Ciphertext psi = add_sum_all(context,tmp_fl,encoder,evaluator,galois_keys);
//         seal::Plaintext plain_MmV_vector11;
//         encoder.encode(pattern_MmV_vectors[11],psi.scale(),plain_MmV_vector11);
//         evaluator.mod_switch_to_inplace(plain_MmV_vector11,psi.parms_id());
//         evaluator.multiply_plain_inplace(psi,plain_MmV_vector11);
//         evaluator.rescale_to_next_inplace(psi);

//         // decrypt_and_print(psi,decryptor,encoder);

//         size_t p=0;
//         for(size_t j =0 ;j<943;j++)
//         {
//             if(Y_shape[j][i]>0)
//             {
//                 p++;
//             }
//         }
//         // cout<<p<<endl;
//         seal::Plaintext plain_p;
        
//         encoder.encode(1.0/p,psi.scale(),plain_p);
//         evaluator.mod_switch_to_inplace(plain_p,psi.parms_id());
//         evaluator.multiply_plain_inplace(psi,plain_p);
//         evaluator.rescale_to_next_inplace(psi);
//         // decrypt_and_print_after(psi,decryptor,encoder);
//         evaluator.rotate_vector_inplace(psi,-(i*16),galois_keys);
        
//         Psi_vector[i] = psi;
//     }
//     evaluator.add_many(Psi_vector,psi_vector);
  
//     return psi_vector;
// }

void store_output(seal::Ciphertext &cipher,
                    seal::Decryptor &decryptor,
                    seal::CKKSEncoder &encoder,
                    std::string filePath){
    // 创建明文对象用于存储解密结果
    seal::Plaintext plain_over;
    // 解密密文
    decryptor.decrypt(cipher, plain_over);  
    // 解码明文为向量
    std::vector<double> result;
    encoder.decode(plain_over, result);
    // store_vector(result);     
    

    // 打开文件
    std::ofstream outFile(filePath);

    // 检查文件是否成功打开
    if (!outFile.is_open())
    {
        std::cerr << "Error: Unable to open file " << filePath << std::endl;
        return;
    }

    // 将向量内容写入文件，用空格分隔每个值
    for (size_t i = 0; i < result.size(); ++i)
    {
        outFile << result[i];
        if (i < result.size() - 1)
        {
            outFile << " "; // 在每个值之间添加空格
        }
    }

    // 关闭文件
    outFile.close();      
}

// 源文件里实现
void drop_levels(const seal::SEALContext& context,
                 seal::Ciphertext& ct,
                 std::size_t boot_level,
                 seal::Evaluator& evaluator)
{
    if (boot_level == 0) return;

    // // 确认不会把 ct 降到 0 级以下
    // auto max_drop = context.get_context_data(ct.parms_id())->chain_index();
    // if (boot_level > max_drop) {
    //     throw std::invalid_argument("boot_level exceeds available levels");
    // }

    for (std::size_t j = 0; j < boot_level; ++j) {
        evaluator.mod_switch_to_next_inplace(ct);
    }
}

void ct_mul_plain(seal::SEALContext& context,
                    seal::Ciphertext& ct,
                    double c,
                    seal::CKKSEncoder& encoder,
                    seal::Evaluator& evaluator)
{
    // 创建明文对象
    seal::Plaintext plain_c;
    // 编码常数 c
    encoder.encode(c, ct.scale(), plain_c);
    // 将明文转换为密文
    evaluator.mod_switch_to_inplace(plain_c, ct.parms_id());
    // 执行乘法操作
    evaluator.multiply_plain_inplace(ct, plain_c);
    // 重新缩放
    evaluator.rescale_to_next_inplace(ct);
}



