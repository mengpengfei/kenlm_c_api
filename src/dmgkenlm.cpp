#include "dmgkenlm.h"
#include "lm/config.hh"
#include <iostream>


// 辅助函数：创建并返回一个配置了懒加载的 Config 对象
static lm::ngram::Config make_lazy_config(bool lazy) {
    lm::ngram::Config config;
    // 启用懒加载（mmap，按需加载）
    config.load_method = util::LAZY;
    if (!lazy) {
        config.load_method = util::POPULATE_OR_LAZY;
    }
    // 可根据需要设置其他参数，例如：
    // config.arpa_complain = lm::ngram::Config::WARN;
    // config.messages = &std::cerr;
    return config;
}
// 构造函数：接收模型路径，使用懒加载配置
dmgkenlm::dmgkenlm(const std::string& model_path,bool lazy, const std::string& DICT_PATH,const std::string& HMM_PATH,const std::string& USER_DICT_PATH,const std::string& IDF_PATH,const std::string& STOP_WORD_PATH)
    : model(model_path.c_str(), make_lazy_config(lazy)),DICT_PATH(DICT_PATH),HMM_PATH(HMM_PATH),USER_DICT_PATH(USER_DICT_PATH),IDF_PATH(IDF_PATH),STOP_WORD_PATH(STOP_WORD_PATH),
jieba(DICT_PATH, HMM_PATH, USER_DICT_PATH, IDF_PATH, STOP_WORD_PATH)
{
    // 构造函数体为空（所有初始化已在初始化列表中完成）
}

float dmgkenlm::getSentenceScore(const std::vector<std::string>& words) const {
    const auto& vocab = model.GetVocabulary();
    lm::ngram::State state(model.BeginSentenceState()), out_state{};
    float score = 0.0f;
    for (const auto& word : words) {
        lm::WordIndex id = vocab.Index(word);
        float word_score = model.Score(state, id, out_state);
        score += word_score;
        state = out_state;
    }
    // 添加 </s>
    float end_score = model.Score(state, vocab.EndSentence(), out_state);
    score += end_score;
    return score;
}


std::vector<std::string> dmgkenlm::segment(const std::string& text) const{
    std::vector<std::string> words;
    jieba.Cut(text, words, true);  // true 表示使用 HMM
    return words;
}

std::string dmgkenlm::moveVerbsToFront(const std::string& sentence) {
    // 词性标注：Tag 会内部自动分词，不需要先调用 Cut
    std::vector<std::pair<std::string, std::string>> tagged;
    jieba.Tag(sentence, tagged);   // 第一个参数是句子字符串

    // 分离动词和其余词
    std::vector<std::string> verbs, others;
    for (const auto& p : tagged) {
        // cppjieba 动词标签通常以 'v' 开头，如 v、vn、vd 等
        if (!p.second.empty() && p.second[0] == 'v') {
            verbs.push_back(p.first);
        } else {
            others.push_back(p.first);
        }
    }

    // 重新组合（动词前置）
    std::vector<std::string> result;
    result.insert(result.end(), verbs.begin(), verbs.end());
    result.insert(result.end(), others.begin(), others.end());

    // 用空格连接成字符串
    std::string out;
    for (size_t i = 0; i < result.size(); ++i) {
        if (i > 0) out += "";
        out += result[i];
    }
    return out;
}

float dmgkenlm::getCharSequenceScore(const std::string& input) const {
    auto chars = split_utf8_to_chars(input);
    // auto chars = segment(input);
    return getSentenceScore(chars);
}

std::vector<std::string> dmgkenlm::split_utf8_to_chars(const std::string& str) {
    std::vector<std::string> chars;
    for (size_t i = 0; i < str.size();) {
        unsigned char c = str[i];
        size_t len = 0;
        if ((c & 0x80) == 0)          len = 1;
        else if ((c & 0xE0) == 0xC0)  len = 2;
        else if ((c & 0xF0) == 0xE0)  len = 3;
        else if ((c & 0xF8) == 0xF0)  len = 4;
        else { ++i; continue; }
        chars.push_back(str.substr(i, len));
        i += len;
    }
    return chars;
}