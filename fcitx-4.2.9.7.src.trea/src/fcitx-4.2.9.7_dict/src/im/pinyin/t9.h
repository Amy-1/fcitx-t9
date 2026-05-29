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

#ifndef _T9_H
#define _T9_H

#include "pyconfig.h"
#include "pyParser.h"

/**
 * 将数字序列转换为可能的拼音列表
 * @param digits 数字序列
 * @param count 输出参数，返回拼音数量
 * @return 拼音列表，需要调用t9FreePinyinList释放
 */
char** t9DigitToPinyin(const char* digits, int* count);

/**
 * 释放拼音列表
 * @param pinyin_list 拼音列表
 * @param count 拼音数量
 */
void t9FreePinyinList(char** pinyin_list, int count);

/**
 * T9模式下的拼音解析
 * @param pyconfig 拼音配置
 * @param strDigits 数字序列
 * @param parsePY 解析结果
 * @param pystate 拼音状态
 */
void ParseT9(FcitxPinyinConfig *pyconfig, const char *strDigits, ParsePYStruct *parsePY, FcitxPinyinState *pystate);

/**
 * 获取常用拼音列表
 * @return 常用拼音列表
 */
const char** t9GetCommonPinyinList(void);

/**
 * 获取常用拼音数量
 * @return 常用拼音数量
 */
int t9GetCommonPinyinCount(void);

#endif
