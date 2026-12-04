#include <iostream>
#include "STRING_UTILS.h"
#include <algorithm>
#include <cctype>
#include <string>
#include <windows.h>
#include <locale.h>
bool isPalindrome(std::string s)
{
    std::string clean = "";
    for (char c : s)
    {
        // ИСПРАВЛЕНО: приводим к unsigned char для безопасности с кириллицей
        if (std::isalnum(static_cast<unsigned char>(c)))
        {
            clean += std::tolower(static_cast<unsigned char>(c));
        }
    }
    std::string rev = clean;
    std::reverse(rev.begin(), rev.end());
    return clean == rev;
}
bool isAnagram(std::string s1, std::string s2)
{
    // Если длины разные - это точно не анаграммы
    if (s1.length() != s2.length())
        return false;

    // Сортируем обе строки и сравниваем
    std::sort(s1.begin(), s1.end());
    std::sort(s2.begin(), s2.end());
    return s1 == s2;
}
int countWords(std::string s)
{
    int count = 0;
    bool inWord = false;
    for (char c : s)
    {
        if (std::isspace(static_cast<unsigned char>(c)))
        {
            inWord = false; // Пробел - конец слова
        }
        else if (!inWord)
        {
            inWord = true; // Начало нового слова
            count++;
        }
    }
    return count;
}
using namespace std;
int main()
{
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, "Russian");
    std::cout << "--- Тесты ---\n";
    std::cout << "Палиндром 'hello': " << (isPalindrome("hello") ? "Да" : "Нет") << "\n";
    std::cout << "Палиндром 'A man, a plan, a canal: Panama': " << (isPalindrome("A man, a plan, a canal: Panama") ? "Да" : "Нет") << "\n";
    std::cout << "Анаграмма 'listen' и 'silent': " << (isAnagram("listen", "silent") ? "Да" : "Нет") << "\n";
    std::cout << "Анаграмма 'hello' и 'world': " << (isAnagram("hello", "world") ? "Да" : "Нет") << "\n";
    std::cout << "Слов в 'Hello world from C++': " << countWords("Hello world from C++") << "\n";
    std::cout << "Слов в '   ' (только пробелы): " << countWords("   ") << "\n";
    return 0;
}