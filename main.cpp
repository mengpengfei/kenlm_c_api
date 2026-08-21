#include "dmgkenlm.h"
#include <iostream>

int main() {

    // 全局分词器（只初始化一次）
    const std::string& DICT_PATH = "/data/code/kenlm_c_cpi/cppjieba/dict/jieba.dict.utf8";
    const std::string& HMM_PATH = "/data/code/kenlm_c_cpi/cppjieba/dict/hmm_model.utf8";
    const std::string& USER_DICT_PATH = "/data/code/kenlm_c_cpi/cppjieba/dict/user.dict.utf8";
    const std::string& IDF_PATH = "/data/code/kenlm_c_cpi/cppjieba/dict/idf.utf8";
    const std::string& STOP_WORD_PATH = "/data/code/kenlm_c_cpi/cppjieba/dict/stop_words.utf8";

    const std::string model_path = "/data/code/pycorrector/zh_giga.no_cna_cmn.prune01244.klm";
    dmgkenlm model(model_path,true,DICT_PATH,HMM_PATH,USER_DICT_PATH,IDF_PATH,STOP_WORD_PATH);
    std::string input = "清衣物洗";
    std::string input1 = "清洗衣物";
    // float score = model.getCharSequenceScore(input);asd
    // std::vector<std::string> chars;
    // chars.push_back(input1);
    // chars.push_back("好外");
    // chars.push_back("外套");
    // chars.push_back(input);
    float score=model.getCharSequenceScore(input);
    std::cout << "Sentence log10 probability: " << score << std::endl;

    float score1=model.getCharSequenceScore(input1);
    std::cout << "Sentence log10 probability: " << score1 << std::endl;

    // std::string res=model.moveVerbsToFront(input);
    // std::cout << "Sentence log10 probability: " << res << std::endl;
    return 0;
}