/***************************************************************************
 *   Copyright (C) 2026 by User                                             *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   51 Franklin St, Fifth Floor, Boston, MA 02110-1301, USA.              *
 ***************************************************************************/

#include "fcitx/fcitx.h"
#include "pyconfig.h"
#include "pyParser.h"
#include <ctype.h>

#include "py.h"

// T9数字键盘映射
static const char* t9_key_map[] = {
    "",     // 0
    "",     // 1
    "ABC",  // 2
    "DEF",  // 3
    "GHI",  // 4
    "JKL",  // 5
    "MNO",  // 6
    "PQRS", // 7
    "TUV",  // 8
    "WXYZ"  // 9
};

// 常用拼音列表，用于T9模式
static const char* common_pinyin[] = {
    "a", "ai", "an", "ang", "ao",
    "ba", "bai", "ban", "bang", "bao", "bei", "ben", "beng", "bi", "bian", "biao", "bie", "bin", "bing", "bo", "bu",
    "ca", "cai", "can", "cang", "cao", "ce", "cen", "ceng", "cha", "chai", "chan", "chang", "chao", "che", "chen", "cheng", "chi", "chong", "chou", "chu", "chuan", "chuang", "chui", "chun", "chuo", "ci", "cong", "cou", "cu", "cuan", "cui", "cun", "cuo",
    "da", "dai", "dan", "dang", "dao", "de", "deng", "di", "dian", "diao", "die", "ding", "diu", "dong", "dou", "du", "duan", "dui", "dun", "duo",
    "e", "ei", "en", "eng", "er",
    "fa", "fan", "fang", "fei", "fen", "feng", "fo", "fou", "fu",
    "ga", "gai", "gan", "gang", "gao", "ge", "gei", "gen", "geng", "gong", "gou", "gu", "gua", "guai", "guan", "guang", "gui", "gun", "guo",
    "ha", "hai", "han", "hang", "hao", "he", "hei", "hen", "heng", "hong", "hou", "hu", "hua", "huai", "huan", "huang", "hui", "hun", "huo",
    "ji", "jia", "jian", "jiang", "jiao", "jie", "jin", "jing", "jiong", "jiu", "ju", "juan", "jue", "jun",
    "ka", "kai", "kan", "kang", "kao", "ke", "ken", "keng", "kong", "kou", "ku", "kua", "kuai", "kuan", "kuang", "kui", "kun", "kuo",
    "la", "lai", "lan", "lang", "lao", "le", "lei", "leng", "li", "lia", "lian", "liang", "liao", "lie", "lin", "ling", "liu", "long", "lou", "lu", "lv", "luan", "lue", "lun", "luo",
    "ma", "mai", "man", "mang", "mao", "me", "mei", "men", "meng", "mi", "mian", "miao", "mie", "min", "ming", "miu", "mo", "mou", "mu",
    "na", "nai", "nan", "nang", "nao", "ne", "nei", "nen", "neng", "ni", "nian", "niang", "niao", "nie", "nin", "ning", "niu", "nong", "nu", "nv", "nuan", "nue", "nuo",
    "o", "ou",
    "pa", "pai", "pan", "pang", "pao", "pei", "pen", "peng", "pi", "pian", "piao", "pie", "pin", "ping", "po", "pou", "pu",
    "qi", "qia", "qian", "qiang", "qiao", "qie", "qin", "qing", "qiong", "qiu", "qu", "quan", "que", "qun",
    "ran", "rang", "rao", "re", "ren", "reng", "ri", "rong", "rou", "ru", "rua", "ruan", "rui", "run", "ruo",
    "sa", "sai", "san", "sang", "sao", "se", "sen", "seng", "sha", "shai", "shan", "shang", "shao", "she", "shen", "sheng", "shi", "shou", "shu", "shua", "shuai", "shuan", "shuang", "shui", "shun", "shuo", "si", "song", "sou", "su", "suan", "sui", "sun", "suo",
    "ta", "tai", "tan", "tang", "tao", "te", "teng", "ti", "tian", "tiao", "tie", "ting", "tong", "tou", "tu", "tuan", "tui", "tun", "tuo",
    "wa", "wai", "wan", "wang", "wei", "wen", "weng", "wo", "wu",
    "xi", "xia", "xian", "xiang", "xiao", "xie", "xin", "xing", "xiong", "xiu", "xu", "xuan", "xue", "xun",
    "ya", "yan", "yang", "yao", "ye", "yi", "yin", "ying", "yo", "yong", "you", "yu", "yuan", "yue", "yun",
    "za", "zai", "zan", "zang", "zao", "ze", "zei", "zen", "zeng", "zha", "zhai", "zhan", "zhang", "zhao", "zhe", "zhen", "zheng", "zhi", "zhong", "zhou", "zhu", "zhua", "zhuai", "zhuan", "zhuang", "zhui", "zhun", "zhuo", "zi", "zong", "zou", "zu", "zuan", "zui", "zun", "zuo"
};

// 数字序列到拼音的映射函数
// 返回的列表格式：对于单数字输入，返回 [拼音, 字母1, 字母2, ..., 字母N, 数字]
// 对于多数字输入，只返回拼音列表
char** t9DigitToPinyin(const char* digits, int* count)
{
    //printf("[T9 DEBUG] t9DigitToPinyin called with digits: %s\n", digits);
    
    if (!digits || !*digits) {
        *count = 0;
        return NULL;
    }

    int len = strlen(digits);
    if (len == 0) {
        *count = 0;
        return NULL;
    }

    //printf("[T9 DEBUG] t9DigitToPinyin: digit length = %d\n", len);
    
    // 计算需要的最大空间
    // 对于单数字：拼音 + 1个数字 + 英文 = 最多3个（去掉了单独的字母选项）
    // 对于多数字：只返回拼音
    int max_results = (len == 1) ? 10 : 100;
    char** result = (char**)fcitx_utils_malloc0(sizeof(char*) * max_results);
    int valid_count = 0;

    // 如果是单数字输入，添加对应的拼音、数字和英文选项
    if (len == 1) {
        int digit = digits[0] - '0';
        const char* key_chars = t9_key_map[digit];

        // 先添加匹配的拼音（只添加单字母拼音 a, b, c）
        if (key_chars && *key_chars) {
            for (int k = 0; key_chars[k] && valid_count < max_results - 3; k++) {
                char letter[2] = {tolower(key_chars[k]), '\0'};
                 //printf("[T9 DEBUG] t9DigitToPinyin: adding single letter pinyin[%d]: %s\n", valid_count, letter);
                result[valid_count] = strdup(letter);
                valid_count++;
            }
        }

        // 添加数字本身
        char digit_str[2] = {digits[0], '\0'};
         //printf("[T9 DEBUG] t9DigitToPinyin: adding digit[%d]: %s\n", valid_count, digit_str);
        result[valid_count] = strdup(digit_str);
        valid_count++;

        // 添加"英文"选项（用于显示大小写字母）
         //printf("[T9 DEBUG] t9DigitToPinyin: adding English option\n");
        result[valid_count] = strdup("英文");
        valid_count++;
    } else {
        // 多数字输入，生成有效的字母组合
        // 只保留：1) 本身是有效拼音；2) 是某个有效拼音的前缀

        // 获取每个数字对应的字母
        const char* key_chars[20];  // 增加到20
        int key_lens[20];  // 增加到20
        int total_combinations = 1;

        for (int i = 0; i < len && i < 20; i++) {
            int digit = digits[i] - '0';
            if (digit >= 0 && digit <= 9) {
                key_chars[i] = t9_key_map[digit];
                key_lens[i] = key_chars[i] ? strlen(key_chars[i]) : 0;
                if (key_lens[i] > 0) {
                    total_combinations *= key_lens[i];
                }
            } else {
                key_chars[i] = NULL;
                key_lens[i] = 0;
            }
        }

        // 性能优化：如果组合数过多（超过1000），直接返回数字本身
        // 使用特殊前缀 "#NUM#" 标记这是纯数字模式，不生成汉字候选词
        if (total_combinations > 1000) {
             //printf("[T9 DEBUG] t9DigitToPinyin: too many combinations (%d), returning digits only\n", total_combinations);
            char* numMarker = (char*)fcitx_utils_malloc0(strlen(digits) + 6);
            strcpy(numMarker, "#NUM#");
            strcat(numMarker, digits);
            result[0] = numMarker;
            valid_count = 1;
        } else {
             //printf("[T9 DEBUG] t9DigitToPinyin: generating valid combinations, total=%d\n", total_combinations);

            // 生成所有组合，但只保留有效的
            char combination[21];  // 增加到20+1，支持最长20位数字
            int indices[20];  // 增加到20
            // 初始化所有索引为0
            for (int idx = 0; idx < 20; idx++) {
                indices[idx] = 0;
            }
            int pinyin_count = sizeof(common_pinyin) / sizeof(common_pinyin[0]);
            int max_iterations = total_combinations < 1000 ? total_combinations : 1000;
            int iterations = 0;

            while (valid_count < max_results - 5 && iterations < max_iterations) {
                iterations++;

                // 构建当前组合
                int actual_len = (len < 20) ? len : 20;  // 确保不超过数组大小
                for (int i = 0; i < actual_len; i++) {
                    if (key_chars[i] && key_lens[i] > 0) {
                        combination[i] = tolower(key_chars[i][indices[i]]);
                    } else {
                        combination[i] = digits[i];
                    }
                }
                combination[actual_len] = '\0';

                // 检查这个组合是否有效
                boolean isValid = false;

                // 1. 检查是否是有效拼音
                for (int i = 0; i < pinyin_count && !isValid; i++) {
                    if (strcmp(common_pinyin[i], combination) == 0) {
                        isValid = true;
                    }
                }

                // 2. 检查是否是某个有效拼音的前缀
                if (!isValid) {
                    for (int i = 0; i < pinyin_count && !isValid; i++) {
                        if (strncmp(common_pinyin[i], combination, len) == 0) {
                            isValid = true;
                        }
                    }
                }

                // 如果有效，添加到结果
                if (isValid) {
                    // 检查是否已存在
                    boolean exists = false;
                    for (int j = 0; j < valid_count; j++) {
                        if (strcmp(result[j], combination) == 0) {
                            exists = true;
                            break;
                        }
                    }
                    if (!exists && valid_count < max_results - 5) {
                        result[valid_count] = strdup(combination);
                        valid_count++;
                    }
                }

                // 递增索引
                int pos = len - 1;
                while (pos >= 0) {
                    if (key_lens[pos] > 0) {
                        indices[pos]++;
                        if (indices[pos] < key_lens[pos]) {
                            break;
                        }
                        indices[pos] = 0;
                    }
                    pos--;
                }
                if (pos < 0) break;
            }
        }
    }

    *count = valid_count;
     //printf("[T9 DEBUG] t9DigitToPinyin: total matches = %d\n", valid_count);
    return result;
}

// 释放拼音列表
void t9FreePinyinList(char** pinyin_list, int count)
{
    if (pinyin_list) {
        for (int i = 0; i < count; i++) {
            if (pinyin_list[i]) {
                free(pinyin_list[i]);
            }
        }
        free(pinyin_list);
    }
}

// 获取常用拼音列表
const char** t9GetCommonPinyinList(void)
{
    return common_pinyin;
}

// 获取常用拼音数量
int t9GetCommonPinyinCount(void)
{
    return sizeof(common_pinyin) / sizeof(common_pinyin[0]);
}

// T9模式下的拼音解析
void ParseT9(FcitxPinyinConfig *pyconfig, const char *strDigits, ParsePYStruct *parsePY, FcitxPinyinState *pystate)
{
    // 初始化解析结构
    parsePY->iMode = PARSE_SINGLEHZ;
    parsePY->iHZCount = 0;
    
     //printf("[T9 DEBUG] ParseT9 called with digits: %s\n", strDigits);
    
    if (!strDigits || !*strDigits) {
         //printf("[T9 DEBUG] ParseT9: empty input\n");
        return;
    }
    
    // 检查是否需要重新生成拼音列表
    boolean needRegenerate = true;
    if (pystate->t9PinyinList && pystate->t9PinyinCount > 0) {
        // 检查当前的拼音列表是否匹配当前的数字序列
        // 通过检查第一个拼音/项的长度是否等于数字序列长度来判断
        const char* currentPinyin = pystate->t9PinyinList[0];
        int currentLen = strlen(currentPinyin);
        int inputLen = strlen(strDigits);
        
        // 长度匹配，且对于单数字输入，检查第一个字符是否匹配（拼音首字母或数字本身）
        if (currentLen == inputLen) {
            if (inputLen == 1) {
                // 单数字输入：检查缓存的第一个项是否对应当前的数字
                // 对于数字1，缓存的第一个项应该是 "1"
                // 对于数字2，缓存的第一个项应该是拼音（如 "a"）
                char firstChar = currentPinyin[0];
                char inputDigit = strDigits[0];
                
                // 检查是否匹配：如果是数字1，缓存项应该是 "1"；如果是其他数字，缓存项应该是字母
                boolean isDigit1Cache = (firstChar >= '0' && firstChar <= '9');
                boolean isDigit1Input = (inputDigit == '1');
                
                if (isDigit1Cache == isDigit1Input) {
                    needRegenerate = false;
                     /* printf("[T9 DEBUG] Reusing existing pinyin list, count=%d, current index=%d\n", 
                           pystate->t9PinyinCount, pystate->t9CurrentPinyinIndex); */
                } else {
                     /* printf("[T9 DEBUG] Cache mismatch: digit1 cache=%d, digit1 input=%d\n", 
                           isDigit1Cache, isDigit1Input); */
                }
            } else {
                // 多数字输入：长度匹配即可
                needRegenerate = false;
                /* printf("[T9 DEBUG] Reusing existing pinyin list, count=%d, current index=%d\n", 
                       pystate->t9PinyinCount, pystate->t9CurrentPinyinIndex); */
            }
        }
    }
    
    if (needRegenerate) {
        // 释放之前的拼音列表
        if (pystate->t9PinyinList) {
            for (int i = 0; i < pystate->t9PinyinCount; i++) {
                if (pystate->t9PinyinList[i]) {
                    free(pystate->t9PinyinList[i]);
                }
            }
            free(pystate->t9PinyinList);
            pystate->t9PinyinList = NULL;
            pystate->t9PinyinCount = 0;
            pystate->t9CurrentPinyinIndex = 0;
        }
        
        // 将数字转换为拼音
        pystate->t9PinyinList = t9DigitToPinyin(strDigits, &pystate->t9PinyinCount);
        
         //printf("[T9 DEBUG] t9DigitToPinyin returned %d pinyins\n", pystate->t9PinyinCount);
    }
    
    if (pystate->t9PinyinCount > 0) {
        int len = strlen(strDigits);
        
        // 确保当前索引在有效范围内
        if (pystate->t9CurrentPinyinIndex >= pystate->t9PinyinCount) {
            pystate->t9CurrentPinyinIndex = 0;
        }
        
        // 使用当前选择的项
        const char* selectedItem = pystate->t9PinyinList[pystate->t9CurrentPinyinIndex];
         //printf("[T9 DEBUG] Processing selected item: %s (index: %d)\n", selectedItem, pystate->t9CurrentPinyinIndex);
        
        // 检查是否是纯数字模式（超过阈值）
        boolean isNumberOnlyMode = (strncmp(selectedItem, "#NUM#", 5) == 0);
        
        // 对于单数字输入，只有第一个元素（拼音）需要调用 MapPY
        // 其他元素（字母和数字）直接作为候选词，不需要调用 MapPY
        if (isNumberOnlyMode) {
            // 纯数字模式，只显示数字，不生成汉字候选词
            const char* actualDigits = selectedItem + 5; // 跳过 "#NUM#" 前缀
            strcpy(parsePY->strPYParsed[parsePY->iHZCount], actualDigits);
            parsePY->strMap[parsePY->iHZCount][0] = '0';
            parsePY->strMap[parsePY->iHZCount][1] = '0';
            parsePY->strMap[parsePY->iHZCount][2] = '\0';
            parsePY->iHZCount++;
             //printf("[T9 DEBUG] Number only mode, added digits: %s\n", actualDigits);
        } else if (len == 1 && pystate->t9CurrentPinyinIndex == 0) {
            // 第一个元素是拼音，调用 MapPY
            MapPY(pyconfig, selectedItem, parsePY->strMap[parsePY->iHZCount], PY_PARSE_INPUT_USER);
            strcpy(parsePY->strPYParsed[parsePY->iHZCount++], selectedItem);
        } else if (len == 1 && pystate->t9CurrentPinyinIndex > 0) {
            // 其他元素（字母或数字），直接添加到候选词
            // 不调用 MapPY，直接设置解析结果
            strcpy(parsePY->strPYParsed[parsePY->iHZCount], selectedItem);
            parsePY->strMap[parsePY->iHZCount][0] = '0';
            parsePY->strMap[parsePY->iHZCount][1] = '0';
            parsePY->strMap[parsePY->iHZCount][2] = '\0';
            parsePY->iHZCount++;
        } else {
            // 多数字输入，调用 MapPY
            MapPY(pyconfig, selectedItem, parsePY->strMap[parsePY->iHZCount], PY_PARSE_INPUT_USER);
            strcpy(parsePY->strPYParsed[parsePY->iHZCount++], selectedItem);
        }
        //printf("[T9 DEBUG] iHZCount now: %d\n", parsePY->iHZCount);
    } else {
        //printf("[T9 DEBUG] No matching pinyins found\n");
        
        // 如果没有匹配到拼音，将输入的数字序列本身作为候选词
        // 这样用户可以看到自己输入了什么
        int digitsLen = strlen(strDigits);
        if (digitsLen > 0) {
            // 将数字序列作为"拼音"添加到解析结果
            strcpy(parsePY->strPYParsed[parsePY->iHZCount], strDigits);
            parsePY->strMap[parsePY->iHZCount][0] = '0';
            parsePY->strMap[parsePY->iHZCount][1] = '0';
            parsePY->strMap[parsePY->iHZCount][2] = '\0';
            parsePY->iHZCount++;
             //printf("[T9 DEBUG] Added digits as candidate: %s\n", strDigits);
        }
    }
    
    // 设置解析模式
    if (parsePY->iHZCount > 1) {
        parsePY->iMode = PARSE_PHRASE;
    } else {
        parsePY->iMode = PARSE_SINGLEHZ;
    }
    
     //printf("[T9 DEBUG] ParseT9 completed, iHZCount: %d, iMode: %d\n", parsePY->iHZCount, parsePY->iMode);
}
