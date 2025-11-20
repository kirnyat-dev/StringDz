#include <iostream>
#include <Windows.h>
#include <string>

char toLower(char c)
{
    if (c >= -64 && c <= -33)
    { 
        return c + 32;
    }
    if (c == -88)
    {
        return -72;
    }
    if (c >= 'A' && c <= 'Z')
    {
        return c - 'A' + 'a';
    }
    return c;
}

char toUpper(char c)
{
    if (c >= -32 && c <= -1)
    {
        return c - 32;
    }
    if (c == -72)
    {
        return -88;
    }
    if (c >= 'a' && c <= 'z')
    {
        return c - 'a' + 'A';
    }
    return c;
}

bool isSpace(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

bool isPunct(char c)
{
    return c == '.' || c == ',' || c == '!' || c == '?' || c == ';' || c == ':';
}

std::string processSentence(const std::string& input)
{
    bool onlySpaces = true;
    bool newWord = true;
    std::string result;

    for (int i = 0; i < input.length(); i++)
    {
        if (!isSpace(input[i]))
        {
            onlySpaces = false;
            break;
        }
    }

    if (onlySpaces || input.empty())
    {
        std::cout << "Введена пустая строка\n";
        return "";
    }

    for (int i = 0; i < input.length(); i++)
    {
        char c = input[i];

        if (isSpace(c))
        {
            if (!result.empty() && !isSpace(result.back()))
            {
                result += ' ';
            }
            newWord = true;
        }
        else
        {
            if (newWord)
            {
                result += toUpper(c);
                newWord = false;
            }
            else
            {
                result += toLower(c);
            }
        }
    }

    while (!result.empty() && isSpace(result.back()))
    {
        result.pop_back();
    }

    if (!result.empty() && result.back() != '.')
    {
        result += '.';
    }

    return result;
}

bool findWord(const std::string& sentence, const std::string& targetWord)
{    
    std::string currentWord;
    bool inWord = false;

    if (sentence.empty() || targetWord.empty())
    {
        return false;
    }

    for (int i = 0; i <= sentence.length(); i++)
    {
        char c;

        if (i < sentence.length())
        {
            c = sentence[i];
        }
        else
        {
            c = ' ';
        }

        if (isSpace(c) || isPunct(c))
        {
            if (inWord && !currentWord.empty())
            {
                if (currentWord.length() == targetWord.length())
                {
                    bool match = true;
                    for (int j = 0; j < currentWord.length(); j++)
                    {
                        if (toLower(currentWord[j]) != toLower(targetWord[j]))
                        {
                            match = false;
                            break;
                        }
                    }
                    if (match)
                    {
                        return true;
                    }
                }
                currentWord.clear();
            }
            inWord = false;
        }
        else
        {
            if (!inWord)
            {
                inWord = true;
            }
            currentWord += c;
        }
    }

    return false;
}

bool findWordTwo(const std::string& sentence, const std::string& targetWord)
{      
    std::string currentWord;
    bool inWord = false;

    if (sentence.empty() || targetWord.empty())
    {
        return false;
    }

    for (int i = 0; i <= sentence.length(); i++)
    {
        char c;

        if (i < sentence.length())
        {
            c = sentence[i];
        }
        else
        {
            c = ' ';
        }

        if (isSpace(c) || isPunct(c))
        {
            if (inWord && !currentWord.empty())
            {
                if (currentWord == targetWord)
                {
                    return true;
                }
                currentWord.clear();
            }
            inWord = false;
        }
        else
        {
            if (!inWord)
            {
                inWord = true;
            }
            currentWord += c;
        }
    }

    return false;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::string sentence;
    std::cout << "Введите предложение: ";
    std::getline(std::cin, sentence, '\n');

    std::string processed = processSentence(sentence);

    if (!processed.empty())
    {
        std::string searchWord;
        std::cout << processed << "\n";

        std::cout << "Введите слово для поиска: ";
        std::cin >> searchWord;

        bool found1 = findWordTwo(processed, searchWord);
        std::cout << "Поиск с учетом регистра: ";
        if (found1)
        {
            std::cout << "найдено\n";
        }
        else
        {
            std::cout << "не найдено\n";
        }

        bool found2 = findWord(processed, searchWord);
        std::cout << "Поиск без учета регистра: ";
        if (found2)
        {
            std::cout << "найдено\n";
        }
        else
        {
            std::cout << "не найдено\n";
        }
    }

    return 0;
}