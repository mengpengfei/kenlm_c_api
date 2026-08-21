#ifndef UNTITLED_DMGKENLM_H
#define UNTITLED_DMGKENLM_H

#include <string>
#include <vector>
#include "lm/model.hh"
#include "cppjieba/Jieba.hpp"

// 导出宏：在 Linux 下可忽略，但为了统一
#if defined(_WIN32) && defined(dmgkenlm_EXPORTS)
    #define DLL_PUBLIC __declspec(dllexport)
#elif defined(_WIN32)
    #define DLL_PUBLIC __declspec(dllimport)
#else
    #define DLL_PUBLIC __attribute__((visibility("default")))  // 可选，用于 gcc
#endif

class DLL_PUBLIC dmgkenlm {
public:
    explicit dmgkenlm(const std::string& model_path,bool lazy, const std::string& DICT_PATH,const std::string& HMM_PATH,const std::string& USER_DICT_PATH,const std::string& IDF_PATH,const std::string& STOP_WORD_PATH);
    ~dmgkenlm() = default;

    float getSentenceScore(const std::vector<std::string>& words) const;
    float getCharSequenceScore(const std::string& input) const;
    std::string moveVerbsToFront(const std::string& sentence);

private:
    static std::vector<std::string> split_utf8_to_chars(const std::string& str);
    std::vector<std::string> segment(const std::string& text) const;
    lm::ngram::Model model;
    const std::string& DICT_PATH;
    const std::string& HMM_PATH;
    const std::string& USER_DICT_PATH;
    const std::string& IDF_PATH;
    const std::string& STOP_WORD_PATH;
    cppjieba::Jieba jieba;
};

#endif //UNTITLED_DMGKENLM_H