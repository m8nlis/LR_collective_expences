#include <iostream>
#include <string>
#include <cstring>
#include <vector>
#include <fstream>
#include <iomanip>
#include <map>

using namespace std;

struct User
{
	string name;
	double paid = 0.0;
	double norma = 0.0;
	double balance = 0.0; // в итоге должно равняться 0 у всех
};

int main()
{
	// открываем файл и читаем количество людей
	ifstream input("input.txt");
	int amount;
	input >> amount;

	// делаем динамический массив для хранения информации по людям
	User *users = new User[amount];

	// заполняем имена людей
	string name;
	for (int i = 0; i < amount; i++)
	{
		input >> name;
		users[i].name = name;
	}

	// читаем строчки с тратами
	string full_line;

	// каждая итерация - одна трата
	while (getline(input, full_line)) // отслеживаем конец файла
	{
		if (full_line.length() == 0) // если прочиталась пустая строка
			continue;

		vector<string> line_tokens; // после разделения строки по пробелам все элементы будут лежать здесь
		vector<string> excluded; // имена исключенных из траты

		// вынимаем данные из прочитанной строки
		char *string_element = strtok(&full_line[0], " ");
		while (string_element != NULL)
		{
			line_tokens.push_back(string_element);
			string_element = strtok(NULL, " ");
		}

		name = line_tokens.at(0); // кто потратил (плательщик)
		double expance = stod(line_tokens.at(1)); // сколько потратил -> в double

		if (line_tokens.size() > 2) // если есть исключенные из траты
		{
			for (int excluded_index = 3; excluded_index < line_tokens.size(); excluded_index++) // "/": индекс 2, имена с индекса 3
				excluded.push_back(line_tokens.at(excluded_index));	// заполняем список исключенных
		}

		int amount_of_payers = amount - excluded.size(); // сколько людей должны разделить поровну трату

		// проходим по массиву с людьми, изменяем баланс каждого (трата: -; должен вернуть, т.е. не потратил: +)
		for (int user_index = 0; user_index < amount; user_index++)
		{
			if (users[user_index].name == name) // попался плательщик
			{
				users[user_index].paid += expance; // добавляем трату к плательщику
				users[user_index].balance -= (amount_of_payers - 1) * (expance / (amount_of_payers)); // сколько плательщик заплатил лишнего за других (не учитываем часть плательщика)
			}
			else
			{
				bool is_excluded = false;
				for (int excluded_index = 0; excluded_index < excluded.size(); excluded_index++) // проверяем, не исключен ли человек из траты
				{
					if (excluded.at(excluded_index) == users[user_index].name)
					{
						is_excluded = true;
						break;
					}
				}

				if (!is_excluded) // если не исключен из траты, не оплатил свою часть этой траты
					users[user_index].balance += expance / amount_of_payers;
			}
		} // перебор людей
	} // прочитали строку с тратой

	input.close();

	// открываем файл для записи ответа
	ofstream output("output.txt");

	map<string, double> debts; // для хранения имен должников и их долгов

	// для каждого человека считаем норму и записываем первую часть ответа в файл
	for (int user_index = 0; user_index < amount; user_index++)
	{
		users[user_index].norma = users[user_index].paid + users[user_index].balance;

		if (users[user_index].balance > 0) // если является должником
			debts.insert({users[user_index].name, users[user_index].balance}); // в словарь должников

		output << users[user_index].name << " " << fixed << setprecision(1) << users[user_index].paid << " " << fixed << setprecision(1) << users[user_index].norma << endl;
	}

	// перебираем должников (словарь)
	for (const auto &[name, debt] : debts)
	{
		double current_debt = debt; // текущий долг должника

		// для каждого должника перебираем остальных людей и пытаемся отдать им долги
		for (int user_index = 0; (user_index < amount) && (current_debt > 0); user_index++)
		{
			if (users[user_index].balance < 0) // плательщик, которому надо вернуть долг
			{
				double to_give = min(current_debt, abs(users[user_index].balance)); // сколько отдать
				current_debt -= to_give; // забираем у должника
				users[user_index].balance += to_give; // отдаем плательщику

				// записываем транзакцию в файл
				output << name << " " << fixed << setprecision(1) << to_give << " " << users[user_index].name << endl;
			}
		}
	} // перебор должников

	output.close();

	delete[] users;
	return 0;
}