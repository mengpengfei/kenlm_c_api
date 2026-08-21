// dmgkenlm_capi.cpp
#include "dmgkenlm_capi.h"
#include "dmgkenlm.h"   // 你的 C++ 类
#include <new>
#include <cstring>
#include <exception>

// 实现
KenLMHandle create_kenlm(const char* model_path,int lazy, const char* DICT_PATH, const char* HMM_PATH, const char* USER_DICT_PATH, const char* IDF_PATH, const char* STOP_WORD_PATH) {
    try {
        dmgkenlm* obj = new dmgkenlm(std::string(model_path),lazy==1?true:false,
            std::string(DICT_PATH),std::string(HMM_PATH),
            std::string(USER_DICT_PATH),std::string(IDF_PATH),std::string(STOP_WORD_PATH));
        return static_cast<void*>(obj);
    } catch (...) {
        return nullptr;  // 加载失败
    }
}

float score_sentence(KenLMHandle handle, const char* sentence) {
    if (!handle || !sentence) return 0.0f;
    dmgkenlm* obj = static_cast<dmgkenlm*>(handle);
    try {
        std::string input(sentence);
        return obj->getCharSequenceScore(input);
    } catch (...) {
        return 0.0f;  // 异常返回 0
    }
}

// const char* move_verbs_to_front(KenLMHandle handle, const char* sentence) {
//     dmgkenlm* obj = static_cast<dmgkenlm*>(handle);
//     std::string input(sentence);
//     return obj->moveVerbsToFront(input).c_str();
// }

char* move_verbs_to_front(KenLMHandle handle, const char* sentence) {
    if (!handle || !sentence) return nullptr;
    dmgkenlm* obj = static_cast<dmgkenlm*>(handle);
    try {
        std::string result = obj->moveVerbsToFront(std::string(sentence));
        char* ret = (char*)malloc(result.size() + 1);
        if (!ret) return nullptr;
        strcpy(ret, result.c_str());
        return ret;
    } catch (...) {
        return nullptr;
    }
}

// 必须提供释放函数
void free_string(char* str) {
    if (str) free(str);
}

void destroy_kenlm(KenLMHandle handle) {
    if (handle) {
        delete static_cast<dmgkenlm*>(handle);
    }
}