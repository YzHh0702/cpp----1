#include <iostream>
using namespace std;
#include <string>



int main()
{
	string sentence;
	cout << "请输入一段英文句子并将单词间用空格分隔，句子以句号结束：" << endl;
	getline(cin, sentence);
	if (!sentence.empty() && sentence.back() == '.')
	{
			sentence.pop_back();
	}
	int wordcount = 0;
	int maxlength = 0;
	int index = 0;
	int wordlengths[100];
	string longestword;
	string currentword;
	string words[100];
	for (char c : sentence)
	{
		if (c == ' ')
		{
			if (!currentword.empty())
			{
				words[index] =currentword;
				wordlengths[index] = currentword.length();
				wordcount++;
				index++;
				if (currentword.length() > maxlength)
				{
					maxlength = currentword.length();
					longestword = currentword;
				}
				currentword.clear();
			}
		}
		else
		{
			currentword += c;
		}
		
	}
	if (!currentword.empty())
	{
		words[index] = currentword;
		wordlengths[index] = currentword.length();
		wordcount++;
		if (currentword.length() > maxlength)
		{
			maxlength = currentword.length();
			longestword = currentword;
		}
	}
	for (int i = 0; i = 0 < wordcount - 1; i++)
	{
		for (int j = 0; j < wordcount - i - 1; j++)
		{
			if (wordlengths[j] > wordlengths[j + 1])
			{
				int templength = wordlengths[j];
				wordlengths[j] = wordlengths[j + 1];
				wordlengths[j + 1] = templength;
				string tempword = words[j];
				words[j] = words[j + 1];
				words[j + 1] = tempword;
			}
		}
	}
	cout << "单词总数为：" << wordcount << endl;
	cout << "最长单词为：" << longestword << " 其长度为；" << maxlength << endl;
	cout << "按单词长度排序结果为：" << endl;
	for (int i = 0; i < wordcount; i++)
	{
		cout << words[i] << " ";

	}
	cout << endl;
	
	return  0;
	
}
