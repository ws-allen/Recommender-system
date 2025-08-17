#include<iostream>
#include "../src/jiang_enc_cipher.h"
#include "../src/matrix.h"
#include "../include/source/bootstrapping/Bootstrapper.h"
#include <cstdlib>
#include <omp.h>
#include <chrono>

using namespace std;
using namespace seal;
double peak_GB()
{
    std::ifstream f("/proc/self/status");
    std::string line;
    while (std::getline(f, line))
        if (line.rfind("VmHWM:", 0) == 0) {
            long v; std::istringstream(line.substr(6)) >> v; // kB
            return v / 1024.0 / 1024.0;                      // → GB
        }
    return 0.0;
}
void e_step(
    // std::vector<seal::Ciphertext>& vector_LTL0,
    Bootstrapper& bootstrapper,
    std::vector <seal::Plaintext>& LTL_tmp_vectors_LTL,
    seal::Ciphertext& cipher_F,size_t i,seal::Ciphertext& cipher_L_vectors,
    seal::Ciphertext& cipher_Psi_vectors,
    seal::Ciphertext& cipher_EE_F,
    std::vector<std::vector<double>>& Y_shape,
    // std::vector<std::vector<double>>& Y_row_vectors,
    std::vector <seal::Ciphertext>& cipher_Y_row_vectors,
    std::vector<std::vector<double>>& LTL_tmp_vectors,
    std::vector<std::vector<double>>& pattern_MmV_vector,
    std::vector<double>& result_I,
    std::vector<std::vector<double>>& alpha_E,
    SEALContext context,CKKSEncoder &encoder, Encryptor &encryptor, 
    double scale, Evaluator &evaluator, 
    RelinKeys &relin_keys, GaloisKeys &gal_keys, 
    Decryptor &decryptor
);
void m_step(
    // std::vector<seal::Ciphertext>& vector_FTF0,
    Bootstrapper& bootstrapper,
    std::vector <seal::Plaintext> plain_Y_col_shape,
    std::vector <seal::Plaintext>& LTL_tmp_vectors_FTF,
    std::vector <seal::Plaintext>& LTL_tmp_vectors_Psi,
    size_t i,seal::Ciphertext& cipher_L_vectors,
    seal::Ciphertext& cipher_Psi_vectors,
    seal::Ciphertext& cipher_EE_F,
    seal::Ciphertext cipher_F,
    std::vector<std::vector<double>>& Y_shape,
    // std::vector<std::vector<double>>& Y_col_vectors,
    std::vector <seal::Ciphertext>& cipher_Y_col_vectors,
    std::vector<std::vector<double>>& Y_col_shape_vectors,
    std::vector<std::vector<double>>& LTL_tmp_vectors,
    std::vector<std::vector<double>>& pattern_MmV_vector,
    std::vector<double>& result_I,
    std::vector<std::vector<double>>& alpha_M,
    SEALContext context,CKKSEncoder &encoder, Encryptor &encryptor, 
    double scale, Evaluator &evaluator, 
    RelinKeys &relin_keys, GaloisKeys &gal_keys, 
    Decryptor &decryptor
);
void test_bootstrapper(
    SEALContext &context,
    CKKSEncoder &encoder,
    Encryptor &encryptor,
    Evaluator &evaluator,
    Decryptor &decryptor,
    RelinKeys &relin_keys,
    GaloisKeys &gal_keys,
    Bootstrapper &bootstrapper,
    double scale
) {
    // 定义明文向量
    double c = 71101;
    std::vector<double> test_vec(32768, c);
    seal::Plaintext plain_test;
    encoder.encode(test_vec, scale, plain_test);

    // 加密得到密文
    seal::Ciphertext cipher_test;
    encryptor.encrypt(plain_test, cipher_test);
    drop_levels(context, cipher_test, 14, evaluator);

    // 进行一次乘法操作
    seal::Ciphertext tmp;
    tmp = cipher_test;
    decrypt_and_print(tmp,decryptor,encoder);

    
    ct_mul_plain(context,tmp, 1/c,encoder, evaluator);


    // 打印乘法后密文的chain_index
    std::cout << "乘法后chain_index: " << context.get_context_data(tmp.parms_id())->chain_index() << std::endl;

    // 将密文降到最低层级
    while (context.get_context_data(tmp.parms_id())->chain_index() > 0) {
        evaluator.mod_switch_to_next_inplace(tmp);
    }
    std::cout << "降级后chain_index: " << context.get_context_data(tmp.parms_id())->chain_index() << std::endl;
    
    
    auto start_time_F = chrono::high_resolution_clock::now();
    // 进行bs操作
    seal::Ciphertext cipher_test_bs;
    // cout<<"tmp.scale:"<<tmp.scale()<<endl;
    bootstrapper.bootstrap_3(cipher_test_bs, tmp);
    std::cout << "bs后chain_index: " << context.get_context_data(cipher_test_bs.parms_id())->chain_index() << std::endl;
    auto end_time_F = chrono::high_resolution_clock::now();
    auto time_diff_F = chrono::duration_cast<chrono::microseconds>(end_time_F - start_time_F);
    cout << "bs时间: " << time_diff_F.count() / 1e6 << " s" << endl;
    // cout<<"bs.scale:"<<cipher_test_bs.scale()<<endl;
    // 解密并打印结果

    ct_mul_plain(context,cipher_test_bs, c,encoder, evaluator);
    decrypt_and_print(cipher_test_bs,decryptor,encoder);

    // evaluator.multiply_inplace(cipher_test_bs, cipher_test);
    // evaluator.relinearize_inplace(cipher_test_bs, relin_keys);
    // evaluator.rescale_to_next_inplace(cipher_test_bs);
    // std::cout << "bs后乘法chain_index: " << context.get_context_data(cipher_test_bs.parms_id())->chain_index() << std::endl;
    // // 解密并打印结果
    // decrypt_and_print(cipher_test_bs, decryptor, encoder);
}
void test_goldschmidt_inverse(
    SEALContext &context,
    CKKSEncoder &encoder,
    Encryptor &encryptor,
    Evaluator &evaluator,
    Decryptor &decryptor,
    GaloisKeys &galois_keys,
    RelinKeys &relin_keys,
    double scale)
{
    cout<<"开始测试Goldschmidt逆运算"<<endl;
    // 构造明文向量（如全2）
    std::vector<double> vec(32768, 1.0);
    Plaintext plain;
    encoder.encode(vec, scale, plain);

    // 加密
    Ciphertext cipher_D;
    encryptor.encrypt(plain, cipher_D);
    drop_levels(context, cipher_D, 14, evaluator);

    // 迭代次数和初始值
    size_t iterations = 4;
    double initial_value = 0.5;

    // 调用goldschmidt_inverse
    cout<<scale<<endl;
    cout<<cipher_D.scale()<<endl;
    seal::Ciphertext cipher_inv = goldschmidt_inverse(
        context, cipher_D, scale, encoder, encryptor, evaluator, decryptor, galois_keys, relin_keys, iterations, initial_value);

    decrypt_and_print(cipher_inv,decryptor,encoder);
}
void test_time( SEALContext &context,
                CKKSEncoder &encoder,
                double scale,
                Encryptor &encryptor,
                Evaluator &evaluator,
                const RelinKeys &relin_keys,
                const GaloisKeys &gal_keys)
{
    // test rot mul cmul
    std::vector<double> vec16(32768, 1);
    seal::Plaintext plain_F1;
    seal::Ciphertext cipher_F1;
    encoder.encode(vec16,scale,plain_F1);
    encryptor.encrypt(plain_F1,cipher_F1);
    std::vector<double> vec(32768, 1);
    seal::Plaintext plain_F2;
    seal::Ciphertext cipher_F2;
    encoder.encode(vec,scale,plain_F2);
    encryptor.encrypt(plain_F2,cipher_F2);
    drop_levels(context, cipher_F1, 14, evaluator);
    drop_levels(context, cipher_F2, 14, evaluator);

    auto start_time_rot = chrono::high_resolution_clock::now();
    evaluator.rotate_vector_inplace(cipher_F1,1,gal_keys);
    auto end_time_rot = chrono::high_resolution_clock::now();
    auto time_diff_rot = chrono::duration_cast<chrono::microseconds>(end_time_rot - start_time_rot);
    cout << "rot耗时: " << time_diff_rot.count() / 1e6 << " s" << endl; 

    auto start_time_mul = chrono::high_resolution_clock::now();
    evaluator.multiply_inplace(cipher_F1,cipher_F2);
    evaluator.relinearize_inplace(cipher_F1, relin_keys);
    evaluator.rescale_to_next_inplace(cipher_F1);
    auto end_time_mul = chrono::high_resolution_clock::now();
    auto time_diff_mul = chrono::duration_cast<chrono::microseconds>(end_time_mul - start_time_mul);
    cout << "mul耗时: " << time_diff_mul.count() / 1e6 << " s" << endl; 

    auto start_time_cmul = chrono::high_resolution_clock::now();
    seal::Plaintext plain_tmp;
    encoder.encode(vec, cipher_F2.scale(), plain_tmp);
    evaluator.mod_switch_to_inplace(plain_tmp, cipher_F2.parms_id());
    evaluator.multiply_plain_inplace(cipher_F2, plain_tmp);
    evaluator.rescale_to_next_inplace(cipher_F2);
    auto end_time_cmul = chrono::high_resolution_clock::now();
    auto time_diff_cmul = chrono::duration_cast<chrono::microseconds>(end_time_cmul - start_time_cmul);
    cout << "cmul耗时: " << time_diff_cmul.count() / 1e6 << " s" << endl; 
}
int main()
{
    omp_set_nested(1);
    auto start_time1 = chrono::high_resolution_clock::now();
    srand(123);

    //生成密钥
    auto start_time_key = chrono::high_resolution_clock::now();
    long loge = 10;
    long boundary_K = 25;
    long deg = 59;
    long scale_factor = 2;
    long inverse_deg = 1;

    long logN = 16;
    long logn = 15;
    int logp = 45;
    int logq = 51;
    int log_special_prime = 58;
    int secret_key_hamming_weight = 192;
    int remaining_level = 17;
    int boot_level = 14;
    int total_level = remaining_level + boot_level;

    vector<int> coeff_bit_vec;
    coeff_bit_vec.push_back(logq);
    for (int i = 0; i < remaining_level; i++) {
        coeff_bit_vec.push_back(logp);
    }
    for (int i = 0; i < boot_level; i++) {
        coeff_bit_vec.push_back(logq);
    }
    coeff_bit_vec.push_back(log_special_prime);
    EncryptionParameters parms(scheme_type::ckks);
    size_t poly_modulus_degree = (size_t)(1 << logN);
    parms.set_poly_modulus_degree(poly_modulus_degree);
    parms.set_coeff_modulus(CoeffModulus::Create(poly_modulus_degree, coeff_bit_vec));
    parms.set_secret_key_hamming_weight(secret_key_hamming_weight);
    double scale = pow(2.0, logp);


    // size_t poly_modulus_degree = 65536;
    // EncryptionParameters parms(scheme_type::ckks);
    // parms.set_poly_modulus_degree(poly_modulus_degree);
    
    // parms.set_coeff_modulus(CoeffModulus::Create(poly_modulus_degree, {50, 45, 45, 45, 45, 45, 45, 45, 45, 45,45, 45, 45, 45, 45, 45, 45, 60}));//16层
    // double scale = pow(2.0, 45);


    SEALContext context(parms);
    // print_parameters(context);

    KeyGenerator keygen(context);
    auto secret_key = keygen.secret_key();
    PublicKey public_key;
    keygen.create_public_key(public_key);
    RelinKeys relin_keys;
    keygen.create_relin_keys(relin_keys);

    Encryptor encryptor(context, public_key);
    CKKSEncoder encoder(context);
    Evaluator evaluator(context,encoder);
    Decryptor decryptor(context, secret_key);

    
    // size_t slot_count = encoder.slot_count();
    // cout << "Number of slots: " << slot_count << endl;

    GaloisKeys galois_keys;
    keygen.create_galois_keys(galois_keys);

    // // 获取密钥大小（以字节为单位）
    // size_t relin_keys_size = relin_keys.save_size();
    // size_t galois_keys_size = gal_keys.save_size();

    // // 转换为 GB
    // double relin_keys_size_gb = static_cast<double>(relin_keys_size) / (1024 * 1024 * 1024);
    // double galois_keys_size_gb = static_cast<double>(galois_keys_size) / (1024 * 1024 * 1024);

    // // 打印密钥大小（以 GB 为单位）
    // std::cout << std::fixed << std::setprecision(6); // 设置小数点后保留 6 位
    // std::cout << "RelinKeys size: " << relin_keys_size_gb << " GB" << std::endl;
    // std::cout << "GaloisKeys size: " << galois_keys_size_gb << " GB" << std::endl;
    auto end_time_key = chrono::high_resolution_clock::now();
    auto time_diff_key = chrono::duration_cast<chrono::microseconds>(end_time_key - start_time_key);
    cout << "密钥生成完成 时间: " << time_diff_key.count() / 1e6 << " s" << endl;


    // size_t slot_count = encoder.slot_count();
    // cout <<"slot count = "<<slot_count<<endl;

    auto start_time_bs = chrono::high_resolution_clock::now();
    GaloisKeys gal_keys;
    Bootstrapper bootstrapper(
        loge,
        logn,
        logN - 1,
        total_level,
        scale,
        boundary_K,
        deg,
        scale_factor,
        inverse_deg,
        context,
        keygen,
        encoder,
        encryptor,
        decryptor,
        evaluator,
        relin_keys,
        gal_keys);

    bootstrapper.prepare_mod_polynomial();
    vector<int> gal_steps_vector;
    gal_steps_vector.push_back(0);
    for (int i = 0; i < logN - 1; i++) {
        gal_steps_vector.push_back((1 << i));
    }
    bootstrapper.addLeftRotKeys_Linear_to_vector_3(gal_steps_vector);
    
    keygen.create_galois_keys(gal_steps_vector, gal_keys);
    bootstrapper.slot_vec.push_back(logn);
    bootstrapper.generate_LT_coefficient_3();

    auto end_time_bs = chrono::high_resolution_clock::now();
    auto time_diff_bs = chrono::duration_cast<chrono::microseconds>(end_time_bs - start_time_bs);
    cout << "bs准备时间: " << time_diff_bs.count() / 1e6 << " s" << endl;
    
    // test_bootstrapper(context, encoder, encryptor, evaluator, decryptor, relin_keys, gal_keys, bootstrapper, scale);
    // test_goldschmidt_inverse(context, encoder, encryptor, evaluator, decryptor, galois_keys, relin_keys, scale);
    // test_time(context, encoder,scale, encryptor, evaluator, relin_keys, galois_keys);
    
    
    auto start_time_file = chrono::high_resolution_clock::now();
    // 读取输入文件
    std::vector<double> F_vectors;
    std::vector<double> alpha_E_all,alpha_M_all;
    std::vector<double> L_vectors;
    std::vector<double> Psi_vectors;
    std::vector<std::vector<double>> Y_shape;
    std::vector<std::vector<double>> Y_row_vectors;
    std::vector<std::vector<double>> Y_col_vectors;
    std::vector<std::vector<double>> Y_col_shape_vectors;
    std::vector<std::vector<double>> alpha_E,alpha_M;
    try {
        // 文件的相对路径
        std::string file_path_f = "../files/F_vectors.txt";
        std::string file_path_l = "../files/L_vectors.txt";
        std::string file_path_psi = "../files/Psi_vectors.txt";
        std::string file_paht_alpha_E = "../files/alpha_E.txt";
        std::string file_paht_alpha_M = "../files/alpha_M.txt";
        
        // 调用函数读取数据
        F_vectors = read_data_from_file(file_path_f);
        L_vectors = read_data_from_file(file_path_l);
        Psi_vectors = read_data_from_file(file_path_psi);
        alpha_E_all = read_data_from_file(file_paht_alpha_E);
        alpha_M_all = read_data_from_file(file_paht_alpha_M);
        
        
        
        alpha_E = expand_and_split(alpha_E_all, 3, 943);
        alpha_M = expand_and_split(alpha_M_all, 3, 1682);
        
        
        std::vector<double> data_row = read_data_from_file("../files/Y_row_vectors.txt");
        std::vector<double> data_col = read_data_from_file("../files/Y_col_vectors.txt");
        std::vector<double> data_col_shape = read_data_from_file("../files/Y_col_shape_vectors.txt");
        std::vector<double> data_Y = read_data_from_file("../files/Y_shape.txt");
        // 定义向量组的参数
        const int num_vectors_row = 943 ; // 总向量数量
        const int num_vectors_col = 1682;
        const int vector_length = 32768; // 每个向量的长度
        const int row = 943;

        // 转换为向量组
        
        convert_to_vector_groups(data_row, num_vectors_row, vector_length, Y_row_vectors);
        convert_to_2d_array(data_col, num_vectors_col, vector_length, Y_col_vectors);
        convert_to_2d_array(data_col_shape, num_vectors_col, vector_length, Y_col_shape_vectors);
        convert_to_2d_array(data_Y,row,num_vectors_col,Y_shape);
    } catch (const std::exception& e) {
        std::cerr << "发生错误: " << e.what() << std::endl;
    }
    std::cout << std::fixed << std::setprecision(10); // 设置输出精度为10位小数
    // cout<<F_vectors.size()<<endl;
    // cout<<L_vectors.size()<<endl;
    // 打印一些值以验证
    

    // for(size_t i = 0; i < 32; i++) {
    //     cout<<Y_col_shape_vectors[0][i]<<" "<<endl;
    // }
        
    size_t target_parms_id_Y_col = 3;
    std::vector <seal::Plaintext> plain_Y_col_shape(1682);
    #pragma omp parallel for num_threads(64)
    for(size_t i=0;i<1682;i++){

        seal::Plaintext tmp;
        double p=0.0;
        for(size_t j=0;j<943;j++){
            if(Y_shape[j][i]>0){
                p++;
            }
        }
        // if(i==0)
        // {
        //     cout<<"p:"<<p<<endl;
        // }
        if (p>0){
            p=1.0/p;
        }
        for(size_t j=0;j<15088;j+=16)
        {
            Y_col_shape_vectors[i][j] *= p;
        }
        // if(i==0)
        // {
        //     for(size_t j=0;j<32;j++)
        //     {
        //         cout<<Y_col_shape_vectors[i][j]<<" ";
        //     }
        // }
        encoder.encode(Y_col_shape_vectors[i],scale,tmp);
        while (context.get_context_data(tmp.parms_id()) -> chain_index() > target_parms_id_Y_col){
            evaluator.mod_switch_to_next_inplace(tmp);
        }
        plain_Y_col_shape[i] = tmp;
    }

    size_t target_parms_id_LTL = 2;
    size_t target_parms_id_FTF = 2;
    size_t target_parms_id_Psi = 7;
    std::vector <seal::Plaintext> LTL_tmp_vectors_LTL(1682);
    std::vector <seal::Plaintext> LTL_tmp_vectors_Psi(1682);
    std::vector <seal::Plaintext> LTL_tmp_vectors_FTF(943);
    std::vector<std::vector<double>> LTL_tmp_vectors(1682);
    #pragma omp parallel for num_threads(64)
    for(size_t i=0;i<1682;i++){
        LTL_tmp_vectors[i]=(generate_vectors(i));
        seal::Plaintext plain_LTL_tmp_vector_0;
        encoder.encode(LTL_tmp_vectors[i], scale, plain_LTL_tmp_vector_0);
        while (context.get_context_data(plain_LTL_tmp_vector_0.parms_id()) -> chain_index() > target_parms_id_Psi){
            evaluator.mod_switch_to_next_inplace(plain_LTL_tmp_vector_0);
        }
        LTL_tmp_vectors_Psi[i] = plain_LTL_tmp_vector_0;
        while (context.get_context_data(plain_LTL_tmp_vector_0.parms_id()) -> chain_index() > target_parms_id_LTL){
            evaluator.mod_switch_to_next_inplace(plain_LTL_tmp_vector_0);
        }
        LTL_tmp_vectors_LTL[i] = plain_LTL_tmp_vector_0;
        if (i<943)
        {
            seal::Plaintext plain_FTF_tmp_vector_0;
            encoder.encode(LTL_tmp_vectors[i], scale, plain_FTF_tmp_vector_0);
            while (context.get_context_data(plain_FTF_tmp_vector_0.parms_id()) -> chain_index() > target_parms_id_FTF){
                evaluator.mod_switch_to_next_inplace(plain_FTF_tmp_vector_0);
            }
            LTL_tmp_vectors_FTF[i] = plain_FTF_tmp_vector_0;
        }
        
    }

    //生成单位矩阵I，用于矩阵求逆
    size_t n=4,m=4;
    size_t repeat_times = 2048; // 重复次数
    std::vector<double> result_I;
    for (size_t i = 0; i < repeat_times; ++i) {
        Matrix<double> I(n, m);
        eye_matrix_generator(n,m,I);
        // 将矩阵 A 的每一行按顺序拼接到 result_vector 中
        for (size_t row = 0; row < n; ++row) {
            for (size_t col = 0; col < m; ++col) {
                result_I.push_back(I(row,col));
            }
        }
    }

    // 定义静态二维数组，大小为 11 x 32768
    std::vector<std::vector<double>> pattern_MmV_vector;
    pattern_MmV_vector.push_back(generate_pattern_vector(32768, 4, 0));//0
    pattern_MmV_vector.push_back(generate_pattern_vector(32768, 4, 1));//1
    pattern_MmV_vector.push_back(generate_pattern_vector(32768, 4, 2));//2
    pattern_MmV_vector.push_back(generate_pattern_vector(32768, 4, 3));//3
    pattern_MmV_vector.push_back(generate_pattern_vector(32768, 16, 0));//4
    pattern_MmV_vector.push_back(generate_pattern_vector(32768, 16, 1));//5
    pattern_MmV_vector.push_back(generate_pattern_vector(32768, 16, 2));//6
    pattern_MmV_vector.push_back(generate_pattern_vector(32768, 16, 3));//7
    pattern_MmV_vector.push_back(generate_pattern_vector(32768, 16, 4));//8
    pattern_MmV_vector.push_back(generate_pattern_vector(32768, 16, 8));//9
    pattern_MmV_vector.push_back(generate_pattern_vector(32768, 16, 12));//10
    pattern_MmV_vector.push_back(generate_pattern_vector(32768, 32768, 0));//11

    
    // test  matrix_matmul_vector
    // cout<<"test  matrix_matmul_vector"<<endl;
    // std::string file_path = "../files_test/inv_EStep_result.txt";
    // std::vector<double> vec16;
    // vec16 = read_data_from_file(file_path);
    // std::string file_path1 = "../files_test/YL_sum.txt";
    // std::vector<double> vec4;
    // vec4 = read_data_from_file(file_path1);
    // seal::Plaintext pl1,pl2;
    // encoder.encode(vec16,scale,pl1);
    // encoder.encode(vec4,scale,pl2);
    // seal::Ciphertext c_vec16,c_vec4;
    // encryptor.encrypt(pl1,c_vec16);
    // encryptor.encrypt(pl2,c_vec4);
    // cout<<"cipherF:"<<context.get_context_data(c_vec16.parms_id())->chain_index()<<endl;
    // cout<<"cipherF:"<<context.get_context_data(c_vec4.parms_id())->chain_index()<<endl;
    // seal::Ciphertext cipher_F_result = matrix_matmul_vector(c_vec16,c_vec4,pattern_MmV_vector,context, encoder, encryptor, scale, evaluator, decryptor,gal_keys,relin_keys);
    // decrypt_and_print(cipher_F_result,decryptor,encoder);
    // cout<<"cipherF:"<<context.get_context_data(cipher_F_result.parms_id())->chain_index()<<endl;
    

    auto end_time_file = chrono::high_resolution_clock::now();
    auto time_diff_file = chrono::duration_cast<chrono::microseconds>(end_time_file - start_time_file);
    cout << "明文处理完成 时间: " << time_diff_file.count() / 1e6 << " s" << endl;
    


    
    auto start_time0 = chrono::high_resolution_clock::now();
    //加密
    seal::Plaintext plain_L,plain_F,plain_Psi;
    
    encoder.encode(L_vectors,scale,plain_L);
    encoder.encode(F_vectors,scale,plain_F);
    encoder.encode(Psi_vectors,scale,plain_Psi);
 
    seal::Ciphertext cipher_L,cipher_F,cipher_Psi;
    encryptor.encrypt(plain_L,cipher_L);
    encryptor.encrypt(plain_F,cipher_F);
    encryptor.encrypt(plain_Psi,cipher_Psi);
 
    // int num_threads = omp_get_num_procs(); // 获取系统的核心数
    // cout<<"线程"<<num_threads<<endl;
    //128

    size_t target_parms_id_row=13;
    std::vector<seal::Ciphertext> cipher_Y_row_vectors(943);
    #pragma omp parallel for num_threads(64) 
    for (size_t i = 0; i <943; i++) {
        seal::Plaintext plain_Y_row_tmp;
        seal::Ciphertext cipher_Y_row_tmp;
        encoder.encode(Y_row_vectors[i],scale,plain_Y_row_tmp);
        encryptor.encrypt(plain_Y_row_tmp,cipher_Y_row_tmp);
        
        cipher_Y_row_tmp = copy_4(cipher_Y_row_tmp, evaluator, gal_keys);
        while (context.get_context_data(cipher_Y_row_tmp.parms_id()) -> chain_index() > target_parms_id_row){
            evaluator.mod_switch_to_next_inplace(cipher_Y_row_tmp);
        }
        cipher_Y_row_vectors[i]=cipher_Y_row_tmp;

    }

    // 定义Y_col_vectors
    size_t target_parms_id_col=6;
    std::vector <seal::Ciphertext> cipher_Y_col_vectors(1682);
    #pragma omp parallel for num_threads(64) 
    for (size_t i = 0; i < 1682; i++) {
        seal::Plaintext plain_Y_col_tmp;
        seal::Ciphertext cipher_Y_col_tmp;
        encoder.encode(Y_col_vectors[i],scale,plain_Y_col_tmp);
        encryptor.encrypt(plain_Y_col_tmp,cipher_Y_col_tmp);
        cipher_Y_col_tmp = copy_4(cipher_Y_col_tmp, evaluator, gal_keys);
        
        while (context.get_context_data(cipher_Y_col_tmp.parms_id()) -> chain_index() > target_parms_id_col){
            evaluator.mod_switch_to_next_inplace(cipher_Y_col_tmp);
        }
        cipher_Y_col_vectors[i]=cipher_Y_col_tmp;
    }

    auto end_time0 = chrono::high_resolution_clock::now();
    auto time_diff0 = chrono::duration_cast<chrono::microseconds>(end_time0 - start_time0);
    cout << "密文处理完成 时间: " << time_diff0.count() / 1e6 << " s" << endl;
    

    
    // test YL
    // cout<<"test YL"<<endl;
    // std::string file_path = "../files_test/L1.txt";
    // std::vector<double> vec16;
    // vec16 = read_data_from_file(file_path);
    // seal::Plaintext pl1,pl2;
    // encoder.encode(vec16,scale,pl1);
    // seal::Ciphertext c_vec16,c_vec4;
    // encryptor.encrypt(pl1,c_vec16);
    // seal::Ciphertext cipher_YL_sum = computed_Estep_YL(context,cipher_Y_row_vectors,c_vec16,LTL_tmp_vectors,scale,encoder,evaluator,decryptor,gal_keys,relin_keys);
    // decrypt_and_print(cipher_YL_sum,decryptor,encoder);
    // decrypt_and_print_after_943(cipher_YL_sum,decryptor,encoder);
    // cout<<"cipher_YL_sum:"<<context.get_context_data(cipher_YL_sum.parms_id())->chain_index()<<endl;

    // test  YF
    // std::string file_path = "../files_test/F_vectors.txt";
    // std::vector<double> vec16;
    // vec16 = read_data_from_file(file_path);
    // seal::Plaintext plain_F1;
    // seal::Ciphertext cipher_F1;
    // encoder.encode(vec16,scale,plain_F1);
    // encryptor.encrypt(plain_F1,cipher_F1);
    // auto start_time_YF = chrono::high_resolution_clock::now();
    // seal::Ciphertext cipher_YF_sum = computed_Mstep_YF(context,cipher_Y_col_vectors,cipher_F1,LTL_tmp_vectors,scale,encoder,evaluator,decryptor,gal_keys,relin_keys);
    // auto end_time_YF = chrono::high_resolution_clock::now();
    // auto time_diff_YF = chrono::duration_cast<chrono::microseconds>(end_time_YF - start_time_YF);
    // cout << "computed_Estep_YF耗时: " << time_diff_YF.count() / 1e6 << " s" << endl; 
    // cout<<"cipher_YF_sum:"<<context.get_context_data(cipher_YF_sum.parms_id())->chain_index()<<endl;
    // decrypt_and_print(cipher_YF_sum,decryptor,encoder);
    // decrypt_and_print_after(cipher_YF_sum,decryptor,encoder);
    
    // test Psi
    // std::string file_path2 = "../files_test/F_vectors.txt";
    // std::vector<double> vec;
    // vec = read_data_from_file(file_path2);
    // seal::Plaintext plain_F1;
    // seal::Ciphertext cipher_F1;
    // encoder.encode(vec,scale,plain_F1);
    // encryptor.encrypt(plain_F1,cipher_F1);
    // std::string file_path = "../files_test/L_vectors.txt";
    // std::vector<double>vec16;
    // vec16 = read_data_from_file(file_path);
    // seal::Plaintext pl1,pl2;
    // encoder.encode(vec16,scale,pl1);
    // seal::Ciphertext c_vec16;
    // encryptor.encrypt(pl1,c_vec16);
    // drop_levels(context, cipher_F1, boot_level+1, evaluator);
    // drop_levels(context, c_vec16, boot_level+1, evaluator);
    // // 更新Psi
    // cout<<"scale:"<<scale<<endl;
    // auto start_time_Psi = chrono::high_resolution_clock::now();
    // cipher_Psi = updata_Psi(plain_Y_col_shape,LTL_tmp_vectors_Psi,context,c_vec16,cipher_F1,cipher_Y_col_vectors,Y_shape,Y_col_shape_vectors,LTL_tmp_vectors,pattern_MmV_vector,scale,encoder,encryptor,evaluator,decryptor,galois_keys,relin_keys);
    // auto end_time_Psi = chrono::high_resolution_clock::now();
    // auto time_diff_Psi = chrono::duration_cast<chrono::microseconds>(end_time_Psi - start_time_Psi);
    // cout << "computed_Mstep_Psi耗时: " << time_diff_Psi.count() / 1e6 << " s" << endl; 
    // cout<<"cipher_Psi_vectors:"<<context.get_context_data(cipher_Psi.parms_id())->chain_index()<<endl;
    // decrypt_and_print(cipher_Psi,decryptor,encoder);
    // decrypt_and_print_after(cipher_Psi,decryptor,encoder);



    drop_levels(context, cipher_F, boot_level, evaluator);
    drop_levels(context, cipher_L, boot_level+1, evaluator);
    drop_levels(context, cipher_Psi, boot_level+1, evaluator);
    seal::Ciphertext cipher_EE_F;
    for (size_t i=0;i<3;i++){
        e_step(bootstrapper,LTL_tmp_vectors_LTL,cipher_F,i,cipher_L,cipher_Psi,cipher_EE_F,Y_shape,cipher_Y_row_vectors,LTL_tmp_vectors,pattern_MmV_vector,result_I,alpha_E,context,encoder, encryptor, scale, evaluator, relin_keys, galois_keys, decryptor);
        cout<<i<<"次循环E:"<<endl;
        decrypt_and_print(cipher_F,decryptor,encoder);
        decrypt_and_print_after_943(cipher_F,decryptor,encoder);
        decrypt_and_print(cipher_EE_F,decryptor,encoder);
        decrypt_and_print_after_943(cipher_EE_F,decryptor,encoder);
        // if(i==2){
        //     std::string filePath_F = "../files_output/F_bs.txt";
        //     store_output(cipher_F,decryptor,encoder,filePath_F);
        // }
        m_step(bootstrapper,plain_Y_col_shape,LTL_tmp_vectors_FTF,LTL_tmp_vectors_Psi,i,cipher_L,cipher_Psi,cipher_EE_F,cipher_F,Y_shape,cipher_Y_col_vectors,Y_col_shape_vectors,LTL_tmp_vectors,pattern_MmV_vector,result_I,alpha_M,context,encoder, encryptor, scale, evaluator, relin_keys, galois_keys, decryptor);
        cout<<i<<"次循环M:"<<endl;
        decrypt_and_print(cipher_L,decryptor,encoder);
        decrypt_and_print_after(cipher_L,decryptor,encoder);
        decrypt_and_print(cipher_Psi,decryptor,encoder);
        decrypt_and_print_after(cipher_Psi,decryptor,encoder);
        // if(i==2){
        //     std::string filePath_L = "../files_output/L_bs.txt";
        //     std::string filePath_Psi = "../files_output/Psi_bs.txt";
        //     store_output(cipher_L,decryptor,encoder,filePath_L);
        //     store_output(cipher_Psi,decryptor,encoder,filePath_Psi);
        // }
    }
 
    //test add sum all
    // vector<double> all(943*16,1);
    // seal::Plaintext plain_F1;
    // encoder.encode(all,scale,plain_F1);
    // seal::Ciphertext F;
    // encryptor.encrypt(plain_F1,F);
    // F = add_sum_all(context,F,encoder,evaluator,gal_keys);
    // decrypt_and_print(F,decryptor,encoder);

    //test inv
    // std::string file_path = "../files_test/LTL_result_vector.txt";
    // std::vector<double> vec16;
    // vec16 = read_data_from_file(file_path);
    // seal::Plaintext plain_F1;
    // seal::Ciphertext LTL_result_vector;
    // encoder.encode(vec16,scale,plain_F1);
    // encryptor.encrypt(plain_F1,LTL_result_vector);
    // seal::Ciphertext inv_result = matrix_inverse(LTL_result_vector,result_I,alpha_E,0,false,context,4,4,4, encoder, encryptor, scale, evaluator, relin_keys, gal_keys, decryptor);
    // decrypt_and_print(inv_result,decryptor,encoder);
    // decrypt_and_print_after(inv_result,decryptor,encoder);

    auto end_time1 = chrono::high_resolution_clock::now();
    auto time_diff1 = chrono::duration_cast<chrono::microseconds>(end_time1 - start_time1);
    cout << "计算时间: " << time_diff1.count() / 1e6 << " s" << endl; 
    std::cout << "Peak memory: "
          << std::fixed << std::setprecision(3)
          << peak_GB() << " GB\n";  
    cout<<"\nTotal memory allocated from the current memory pool:"
    <<(MemoryManager::GetPool().alloc_byte_count()>>30)<<"GB"<<endl;     
}

void e_step(
    // std::vector<seal::Ciphertext>& vector_LTL0,
    Bootstrapper& bootstrapper,
    std::vector <seal::Plaintext>& LTL_tmp_vectors_LTL,
    seal::Ciphertext& cipher_F,size_t i,seal::Ciphertext& cipher_L_vectors,
    seal::Ciphertext& cipher_Psi_vectors,
    seal::Ciphertext& cipher_EE_F,
    std::vector<std::vector<double>>& Y_shape,
    std::vector <seal::Ciphertext>& cipher_Y_row_vectors,
    std::vector<std::vector<double>>& LTL_tmp_vectors,
    std::vector<std::vector<double>>& pattern_MmV_vector,
    std::vector<double>& result_I,
    std::vector<std::vector<double>>& alpha_E,
    SEALContext context,CKKSEncoder &encoder, Encryptor &encryptor, 
    double scale, Evaluator &evaluator, 
    RelinKeys &relin_keys, GaloisKeys &gal_keys, 
    Decryptor &decryptor
){
    cout<<"E步骤开始:"<<endl;
    // while (context.get_context_data(cipher_Psi_vectors.parms_id())->chain_index() > 9) {
    //     evaluator.mod_switch_to_next_inplace(cipher_Psi_vectors);
    // }
    
    cipher_Psi_vectors=copy(context,cipher_Psi_vectors,evaluator,gal_keys);
    // decrypt_and_print(cipher_Psi_vectors,decryptor,encoder);
    // decrypt_and_print_after(cipher_Psi_vectors,decryptor,encoder);
    double initial_value;
    double c_LTL;
    if(i==0){
        initial_value = 1;
        c_LTL = 87;
    }
    else if(i==1){
        c_LTL = 294;
        initial_value = 0.1;
    }
    else if(i==2){
        c_LTL = 1106;
        initial_value = 1;
    }
    auto start_time_psi = chrono::high_resolution_clock::now();
    cipher_Psi_vectors=goldschmidt_inverse(context,cipher_Psi_vectors,scale,encoder,encryptor,evaluator,decryptor,gal_keys,relin_keys,2,initial_value);
    auto end_time_psi = chrono::high_resolution_clock::now();
    auto time_diff_psi = chrono::duration_cast<chrono::microseconds>(end_time_psi - start_time_psi);
    cout << "1/psi耗时: " << time_diff_psi.count() / 1e6 << " s" << endl; 
    // decrypt_and_print(cipher_Psi_vectors,decryptor,encoder);
    // decrypt_and_print_after(cipher_Psi_vectors,decryptor,encoder);
    
    
    vector<Ciphertext> cipher_vectors_LTL;    // 存储L/Psi
    seal::Ciphertext tmp,cipher_L_1_vectors;
    match_levels(context,cipher_L_vectors,cipher_Psi_vectors,evaluator);
    evaluator.multiply(cipher_L_vectors,cipher_Psi_vectors,cipher_L_1_vectors);
    evaluator.relinearize_inplace(cipher_L_1_vectors,relin_keys);
    evaluator.rescale_to_next_inplace(cipher_L_1_vectors);
    cout<<"EStep:cipher_L_1_vectors:"<<context.get_context_data(cipher_L_1_vectors.parms_id())->chain_index()<<endl;
    // decrypt_and_print(cipher_L_1_vectors,decryptor,encoder);
    // decrypt_and_print_after(cipher_L_1_vectors,decryptor,encoder);
    match_levels(context,cipher_L_vectors,cipher_L_1_vectors,evaluator);
    tmp = vector_mul_vector(context,cipher_L_vectors,cipher_L_1_vectors,scale,encoder,pattern_MmV_vector,evaluator,decryptor,gal_keys,relin_keys);
    cout<<"EStep:cipher_外积:"<<context.get_context_data(tmp.parms_id())->chain_index()<<endl;

    // decrypt_and_print(tmp,decryptor,encoder);
    // decrypt_and_print_after(tmp,decryptor,encoder);
    seal::Ciphertext LTL_result_vector;
    seal::Ciphertext cipher_YL_sum;
    auto start_time_parallel = chrono::high_resolution_clock::now();
    #pragma omp parallel sections num_threads(2)
    {
        #pragma omp section
        { 
            cout<<"LTL_result_vector计算开始:"<<endl;
            auto start_time_LTL = chrono::high_resolution_clock::now();
            LTL_result_vector = computed_Estep_LTL(LTL_tmp_vectors_LTL,tmp,Y_shape,LTL_tmp_vectors,context,encoder, encryptor, scale, evaluator, relin_keys, gal_keys, decryptor);
            auto end_time_LTL = chrono::high_resolution_clock::now();
            auto time_diff_LTL = chrono::duration_cast<chrono::microseconds>(end_time_LTL - start_time_LTL);
            cout << "computed_Estep_LTL耗时: " << time_diff_LTL.count() / 1e6 << " s" << endl; 
            cout<<"LTL_result_vector:"<<context.get_context_data(LTL_result_vector.parms_id())->chain_index()<<endl;
            // decrypt_and_print(LTL_result_vector,decryptor,encoder);
        }  
        #pragma omp section
        { 
            cout<<"cipher_YL_sum计算开始:"<<endl;
            auto start_time_YL = chrono::high_resolution_clock::now();
            cipher_YL_sum = computed_Estep_YL(context,cipher_Y_row_vectors,cipher_L_1_vectors,LTL_tmp_vectors,scale,encoder,evaluator,decryptor,gal_keys,relin_keys);
            auto end_time_YL = chrono::high_resolution_clock::now();
            auto time_diff_YL = chrono::duration_cast<chrono::microseconds>(end_time_YL - start_time_YL);
            cout << "computed_Estep_YL耗时: " << time_diff_YL.count() / 1e6 << " s" << endl; 
            cout<<"cipher_YL_sum:"<<context.get_context_data(cipher_YL_sum.parms_id())->chain_index()<<endl;
            // decrypt_and_print(cipher_YL_sum,decryptor,encoder);
            // decrypt_and_print_after_943(cipher_YL_sum,decryptor,encoder);
        }    // 内部仍用 32 线程
    }
    auto end_time_parallel = chrono::high_resolution_clock::now();
    auto time_diff_parallel = chrono::duration_cast<chrono::microseconds>(end_time_parallel - start_time_parallel);
    cout << "并行计算耗时: " << time_diff_parallel.count() / 1e6 << " s" << endl;

    ct_mul_plain(context,LTL_result_vector, 1/c_LTL,encoder, evaluator);
    auto start_time_L = chrono::high_resolution_clock::now();
    while (context.get_context_data(LTL_result_vector.parms_id())->chain_index() > 0) {
        evaluator.mod_switch_to_next_inplace(LTL_result_vector);
    }
    seal::Ciphertext ct_after_LTL;
    bootstrapper.bootstrap_3(ct_after_LTL, LTL_result_vector);
    LTL_result_vector = ct_after_LTL;
    auto end_time_L = chrono::high_resolution_clock::now();
    auto time_diff_L = chrono::duration_cast<chrono::microseconds>(end_time_L - start_time_L);
    cout << "bs_LTL时间: " << time_diff_L.count() / 1e6 << " s" << endl;
    ct_mul_plain(context,LTL_result_vector, c_LTL,encoder, evaluator);
    cout<<"LTL_result_vector:"<<context.get_context_data(LTL_result_vector.parms_id())->chain_index()<<endl;



    

    // decrypt_and_print(LTL_result_vector,decryptor,encoder);
    
    seal::Ciphertext inv_result = matrix_inverse(LTL_result_vector,result_I,alpha_E,i,false,context,4,4,4, encoder, encryptor, scale, evaluator, relin_keys, gal_keys, decryptor);
    cout<<"inv_result:"<<context.get_context_data(inv_result.parms_id())->chain_index()<<endl;
    auto start_time_inv = chrono::high_resolution_clock::now();
    while (context.get_context_data(inv_result.parms_id())->chain_index() != 0) {
        evaluator.mod_switch_to_next_inplace(inv_result);
    }
    seal::Ciphertext ct_after_inv;
    bootstrapper.bootstrap_3(ct_after_inv, inv_result);
    inv_result = ct_after_inv;
    auto end_time_inv = chrono::high_resolution_clock::now();
    auto time_diff_inv = chrono::duration_cast<chrono::microseconds>(end_time_inv - start_time_inv);
    cout << "bs_inv时间: " << time_diff_inv.count() / 1e6 << " s" << endl;
    // decrypt_and_print(inv_result,decryptor,encoder);
    // decrypt_and_print_after_943(inv_result,decryptor,encoder);
    
    cipher_F = matrix_matmul_vector(inv_result,cipher_YL_sum,pattern_MmV_vector,context, encoder, encryptor, scale, evaluator, decryptor,gal_keys,relin_keys);
    cout<<"cipherF:"<<context.get_context_data(cipher_F.parms_id())->chain_index()<<endl;
    // cout<<"第"<<i<<"次循环的F"<<endl;
    // double c_F=5.4;
    // ct_mul_plain(context,cipher_F, 1/c_F,encoder, evaluator);
    // auto start_time_F = chrono::high_resolution_clock::now();
    // while (context.get_context_data(cipher_F.parms_id())->chain_index() != 0) {
    //     evaluator.mod_switch_to_next_inplace(cipher_F);
    // }
    // seal::Ciphertext ct_after_F;
    // bootstrapper.bootstrap_3(ct_after_F, cipher_F);
    // cipher_F = ct_after_F;
    // auto end_time_F = chrono::high_resolution_clock::now();
    // auto time_diff_F = chrono::duration_cast<chrono::microseconds>(end_time_F - start_time_F);
    // cout << "bs_F时间: " << time_diff_F.count() / 1e6 << " s" << endl;
    // ct_mul_plain(context,cipher_F, c_F,encoder, evaluator);
    // cout<<"cipherF:"<<context.get_context_data(cipher_F.parms_id())->chain_index()<<endl;
    // decrypt_and_print(cipher_F,decryptor,encoder);
    // decrypt_and_print_after_943(cipher_F,decryptor,encoder);
    

    cipher_EE_F = vector_mul_vector(context,cipher_F,cipher_F,scale,encoder,pattern_MmV_vector,evaluator,decryptor,gal_keys,relin_keys);
    match_levels(context,cipher_EE_F,inv_result,evaluator);
    evaluator.add_inplace(cipher_EE_F,inv_result);
    cout<<"cipher_EE_F:"<<context.get_context_data(cipher_EE_F.parms_id())->chain_index()<<endl;
    
    // double c_EE_F = 30;
    // ct_mul_plain(context,cipher_EE_F, 1/c_EE_F,encoder, evaluator);
    // auto start_time_EE_F = chrono::high_resolution_clock::now();
    // while (context.get_context_data(cipher_EE_F.parms_id())->chain_index() != 0) {
    //     evaluator.mod_switch_to_next_inplace(cipher_EE_F);
    // }
    // seal::Ciphertext ct_after;
    // bootstrapper.bootstrap_3(ct_after, cipher_EE_F);
    // cipher_EE_F = ct_after;
    // cout<<"cipher_EE_F:"<<context.get_context_data(cipher_EE_F.parms_id())->chain_index()<<endl;
    // auto end_time_EE_F = chrono::high_resolution_clock::now();
    // auto time_diff_EE_F = chrono::duration_cast<chrono::microseconds>(end_time_EE_F - start_time_EE_F);
    // ct_mul_plain(context,cipher_EE_F, c_EE_F,encoder, evaluator);
    // cout << "bs_EE_F时间: " << time_diff_EE_F.count() / 1e6 << " s" << endl;

}
void m_step(
    // std::vector<seal::Ciphertext>& vector_FTF0,
    Bootstrapper& bootstrapper,
    std::vector <seal::Plaintext> plain_Y_col_shape,
    std::vector <seal::Plaintext>& LTL_tmp_vectors_FTF,
    std::vector <seal::Plaintext>& LTL_tmp_vectors_Psi,
    size_t i,seal::Ciphertext& cipher_L_vectors,
    seal::Ciphertext& cipher_Psi_vectors,
    seal::Ciphertext& cipher_EE_F,
    seal::Ciphertext cipher_F,
    std::vector<std::vector<double>>& Y_shape,
    std::vector <seal::Ciphertext>& cipher_Y_col_vectors,
    std::vector<std::vector<double>>& Y_col_shape_vectors,
    std::vector<std::vector<double>>& LTL_tmp_vectors,
    std::vector<std::vector<double>>& pattern_MmV_vector,
    std::vector<double>& result_I,
    std::vector<std::vector<double>>& alpha_M,
    SEALContext context,CKKSEncoder &encoder, Encryptor &encryptor, 
    double scale, Evaluator &evaluator, 
    RelinKeys &relin_keys, GaloisKeys &gal_keys, 
    Decryptor &decryptor
){
    cout<<"M步骤开始"<<endl;
    // cout<<"cipher_Y_col_vectors_scale():"<<cipher_Y_col_vectors[0].scale()<<endl;
    double c_FTF;
    if(i==0){
        c_FTF = 784;
    }
    else if(i==1){
        c_FTF = 1510;
    }
    else if(i==2){
        c_FTF = 1456;
    }
    // std::string file_path = "../files_test/F_vectors.txt";
    // std::vector<double> vec16;
    // vec16 = read_data_from_file(file_path);
    // seal::Plaintext plain_F;
    // encoder.encode(vec16,scale,plain_F);
    // encryptor.encrypt(plain_F,cipher_F);
    // drop_levels(context, cipher_F, 14 , evaluator);
    seal::Ciphertext FTF_result_vector;
    seal::Ciphertext cipher_YF_sum;
  
    auto start_time_parallel = chrono::high_resolution_clock::now();
    #pragma omp parallel sections num_threads(2)
    {
        #pragma omp section
        { 
            auto start_time_FTF = chrono::high_resolution_clock::now();
            FTF_result_vector = computed_Mstep_FTF(LTL_tmp_vectors_FTF,cipher_EE_F,Y_shape,LTL_tmp_vectors,context,encoder, encryptor, scale, evaluator, relin_keys, gal_keys, decryptor);
            auto end_time_FTF = chrono::high_resolution_clock::now();
            auto time_diff_FTF = chrono::duration_cast<chrono::microseconds>(end_time_FTF - start_time_FTF);
            cout << "computed_Mstep_FTF耗时: " << time_diff_FTF.count() / 1e6 << " s" << endl; 
            cout<<"FTF_result_vector:"<<context.get_context_data(FTF_result_vector.parms_id())->chain_index()<<endl;
          

        }   
        #pragma omp section
        {     
            auto start_time_YF = chrono::high_resolution_clock::now();
            cipher_YF_sum = computed_Mstep_YF(context,cipher_Y_col_vectors,cipher_F,LTL_tmp_vectors,scale,encoder,evaluator,decryptor,gal_keys,relin_keys);
            auto end_time_YF = chrono::high_resolution_clock::now();
            auto time_diff_YF = chrono::duration_cast<chrono::microseconds>(end_time_YF - start_time_YF);
            // cout<<"F_vector:"<<context.get_context_data(cipher_F.parms_id())->chain_index()<<endl;
            // cout<<"col_vector:"<<context.get_context_data(cipher_Y_col_vectors[0].parms_id())->chain_index()<<endl;
            cout << "computed_Estep_YF耗时: " << time_diff_YF.count() / 1e6 << " s" << endl; 
            cout<<"cipher_YF_sum:"<<context.get_context_data(cipher_YF_sum.parms_id())->chain_index()<<endl;
            // decrypt_and_print(cipher_YF_sum,decryptor,encoder);
            // decrypt_and_print_after(cipher_YF_sum,decryptor,encoder);}    // 内部仍用 32 线程
        }
    }
    auto end_time_parallel = chrono::high_resolution_clock::now();
    auto time_diff_parallel = chrono::duration_cast<chrono::microseconds>(end_time_parallel - start_time_parallel);
    cout << "并行计算耗时: " << time_diff_parallel.count() / 1e6 << " s" << endl;

    ct_mul_plain(context,FTF_result_vector, 1/c_FTF,encoder, evaluator);
    auto start_time_F = chrono::high_resolution_clock::now();
    while (context.get_context_data(FTF_result_vector.parms_id())->chain_index() > 0) {
        evaluator.mod_switch_to_next_inplace(FTF_result_vector);
    }
    seal::Ciphertext ct_after_FTF;
    bootstrapper.bootstrap_3(ct_after_FTF, FTF_result_vector);
    FTF_result_vector = ct_after_FTF;
    auto end_time_F = chrono::high_resolution_clock::now();
    auto time_diff_F= chrono::duration_cast<chrono::microseconds>(end_time_F - start_time_F);
    cout << "bs_FTF时间: " << time_diff_F.count() / 1e6 << " s" << endl;
    ct_mul_plain(context,FTF_result_vector, c_FTF,encoder, evaluator);
    cout<<"FTF_result_vector:"<<context.get_context_data(FTF_result_vector.parms_id())->chain_index()<<endl;
    // decrypt_and_print(FTF_result_vector,decryptor,encoder);
    // decrypt_and_print_after(FTF_result_vector,decryptor,encoder);

 

    seal::Ciphertext inv_result_0 = matrix_inverse(FTF_result_vector,result_I,alpha_M,i,true,context,4,4,4, encoder, encryptor, scale, evaluator, relin_keys, gal_keys, decryptor);
    cout<<"inv_result:"<<context.get_context_data(inv_result_0.parms_id())->chain_index()<<endl;
    
    
    // double c_inv=500;
    // ct_mul_plain(context,inv_result_0, 1/c_inv,encoder, evaluator);
    // // inv_result_0 = re_encryptor(inv_result_0,context, encoder, encryptor, scale, evaluator, relin_keys, gal_keys, decryptor);
    // auto start_time_inv = chrono::high_resolution_clock::now();
    // while (context.get_context_data(inv_result_0.parms_id())->chain_index() != 0) {
    //     evaluator.mod_switch_to_next_inplace(inv_result_0);
    // }
    // seal::Ciphertext ct_after_inv;
    // bootstrapper.bootstrap_3(ct_after_inv, inv_result_0);
    // inv_result_0 = ct_after_inv;
    // cout<<"inv_result_0:"<<context.get_context_data(inv_result_0.parms_id())->chain_index()<<endl;
    // auto end_time_inv = chrono::high_resolution_clock::now();
    // auto time_diff_inv = chrono::duration_cast<chrono::microseconds>(end_time_inv - start_time_inv);
    // cout << "bs_inv时间: " << time_diff_inv.count() / 1e6 << " s" << endl;
    // ct_mul_plain(context,inv_result_0, c_inv,encoder, evaluator);
    // decrypt_and_print(inv_result_0,decryptor,encoder);
    // decrypt_and_print_after(inv_result_0,decryptor,encoder);
   

    
    cipher_L_vectors = matrix_matmul_vector(inv_result_0,cipher_YF_sum,pattern_MmV_vector,context, encoder, encryptor, scale, evaluator, decryptor,gal_keys,relin_keys);
    cout<<"cipher_L_vectors:"<<context.get_context_data(cipher_L_vectors.parms_id())->chain_index()<<endl;
    // decrypt_and_print(cipher_L_vectors,decryptor,encoder);
    // decrypt_and_print_after(cipher_L_vectors,decryptor,encoder);
    

    double c_L=7.2;
    ct_mul_plain(context,cipher_L_vectors, 1/c_L,encoder, evaluator);
    // cipher_L_vectors = re_encryptor(cipher_L_vectors,context, encoder, encryptor, scale, evaluator, relin_keys, gal_keys, decryptor);
    auto start_time_L = chrono::high_resolution_clock::now();
    while (context.get_context_data(cipher_L_vectors.parms_id())->chain_index() > 0) {
        evaluator.mod_switch_to_next_inplace(cipher_L_vectors);
    }
    seal::Ciphertext ct_after_L;
    bootstrapper.bootstrap_3(ct_after_L, cipher_L_vectors);
    cipher_L_vectors = ct_after_L;
    auto end_time_L = chrono::high_resolution_clock::now();
    auto time_diff_L = chrono::duration_cast<chrono::microseconds>(end_time_L - start_time_L);
    cout << "bs_L时间: " << time_diff_L.count() / 1e6 << " s" << endl;
    ct_mul_plain(context,cipher_L_vectors, c_L,encoder, evaluator);
    cout<<"cipher_L_vectors:"<<context.get_context_data(cipher_L_vectors.parms_id())->chain_index()<<endl;
    
    // 更新Psi
    auto start_time_Psi = chrono::high_resolution_clock::now();
    cout<<"cipher_EE_F:"<<context.get_context_data(cipher_EE_F.parms_id())->chain_index()<<endl;
    // decrypt_and_print(cipher_F,decryptor,encoder);
    // decrypt_and_print_after_943(cipher_F,decryptor,encoder);
    cout<<"col_vector:"<<context.get_context_data(cipher_Y_col_vectors[0].parms_id())->chain_index()<<endl;
    cipher_Psi_vectors = updata_Psi(plain_Y_col_shape,LTL_tmp_vectors_Psi,context,cipher_L_vectors,cipher_EE_F,cipher_Y_col_vectors,Y_shape,Y_col_shape_vectors,LTL_tmp_vectors,pattern_MmV_vector,scale,encoder,encryptor,evaluator,decryptor,gal_keys,relin_keys);
    cout<<"col_vector:"<<context.get_context_data(cipher_Y_col_vectors[0].parms_id())->chain_index()<<endl;
    auto end_time_Psi = chrono::high_resolution_clock::now();
    auto time_diff_Psi = chrono::duration_cast<chrono::microseconds>(end_time_Psi - start_time_Psi);
    cout << "computed_Mstep_Psi耗时: " << time_diff_Psi.count() / 1e6 << " s" << endl; 
    cout<<"cipher_Psi_vectors:"<<context.get_context_data(cipher_Psi_vectors.parms_id())->chain_index()<<endl;
    // decrypt_and_print(cipher_Psi_vectors,decryptor,encoder);
    // decrypt_and_print_after(cipher_Psi_vectors,decryptor,encoder);
    // cipher_Psi_vectors = re_encryptor(cipher_Psi_vectors,context, encoder, encryptor, scale, evaluator, relin_keys, gal_keys, decryptor);
    
    double c_Psi=18;
    if(i<2){
        ct_mul_plain(context,cipher_Psi_vectors, 1/c_Psi,encoder, evaluator);
        auto start_time_P = chrono::high_resolution_clock::now();
        while (context.get_context_data(cipher_Psi_vectors.parms_id())->chain_index() > 0) {
            evaluator.mod_switch_to_next_inplace(cipher_Psi_vectors);
        }
        seal::Ciphertext ct_after_Psi;
        bootstrapper.bootstrap_3(ct_after_Psi, cipher_Psi_vectors);
        cipher_Psi_vectors = ct_after_Psi;
        cout<<"cipher_Psi_vectors:"<<context.get_context_data(cipher_Psi_vectors.parms_id())->chain_index()<<endl;
        auto end_time_P = chrono::high_resolution_clock::now();
        auto time_diff_P = chrono::duration_cast<chrono::microseconds>(end_time_P - start_time_P);
        cout << "bs_Psi时间: " << time_diff_P.count() / 1e6 << " s" << endl;
        ct_mul_plain(context,cipher_Psi_vectors, c_Psi,encoder, evaluator);
    }
}

