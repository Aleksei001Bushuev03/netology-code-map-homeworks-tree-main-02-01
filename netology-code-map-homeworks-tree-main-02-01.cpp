#include<iostream>	
#include<thread>
#include<atomic>
#include<chrono>

using namespace std;

atomic<int>client_count{ 0 };

int max_clients = 10;

atomic < bool>all_client_done{ false };

void client_tread()
{
	while (true)
	{
		this_thread::sleep_for(chrono::seconds(1));

		int current = client_count.load(memory_order_seq_cst);
		if (current >= max_clients)
		{
			all_client_done.store(true, memory_order_seq_cst);
			break;
		}
		client_count.fetch_add(1, memory_order_seq_cst);

		cout << " [КЛИЕНТ] Пришёл клиент.Всего:  \t" << client_count.load(memory_order_seq_cst) << endl;

	}
}

void operator_thread()
{
	while (true)
	{
		this_thread::sleep_for(chrono::seconds(2));

		int current = client_count.load(memory_order_seq_cst);

		if (current > 0)
		{
			client_count.fetch_sub(1, memory_order_seq_cst);

			cout << " [ОПЕРАТОР] Обслужен клиент. Осталось: \t" << client_count.load(memory_order_seq_cst) << endl;
		}
		else if (all_client_done.load(memory_order_seq_cst))
		{
			cout << " [ОПЕРАТОР] Все клиенты обслужены. Завершение." << endl;

			break;
		}
	}
}

int main()
{
	setlocale(LC_ALL, "ru");

	cout<< "Введите максимальное количество клиентов: ";

	cin >> max_clients;

	cout << endl;

	thread t1(client_tread);

	thread t2(operator_thread);

	t1.join();

	t2.join();

	cout << "Работа завершена.\n";

	return 0;
}