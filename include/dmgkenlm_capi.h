// dmgkenlm_capi.h
#ifndef DMGKENLM_CAPI_H
#define DMGKENLM_CAPI_H
#include <cstdint>

#ifdef __cplusplus
extern "C" {
#endif

    // 不透明句柄（隐藏 C++ 细节）
    typedef void* KenLMHandle;

    // 创建模型句柄（返回 NULL 表示失败）lazy 1-lazy,2-POPULATE_OR_LAZY
    KenLMHandle create_kenlm(const char* model_path,int lazy, const char* DICT_PATH, const char* HMM_PATH, const char* USER_DICT_PATH, const char* IDF_PATH, const char* STOP_WORD_PATH);

    // 计算句子的 log10 概率（输入为 UTF-8 字符串，输出概率值）
    float score_sentence(KenLMHandle handle, const char* sentence);

    char* move_verbs_to_front(KenLMHandle handle, const char* sentence);
    void free_string(char* str);
    // 释放句柄
    void destroy_kenlm(KenLMHandle handle);

#ifdef __cplusplus
}
#endif
#endif