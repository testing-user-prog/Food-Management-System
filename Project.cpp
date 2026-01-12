#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include<map>
using namespace std;
bool isequal(vector<char>c, string s)
{
	if (c.size() != s.size())
		return false;
	for (int i = 0;i < s.size();i++)
	{
		if (c[i] != s[i])
			return false;
	}
	return true;
}
void deleteline( string f_name, string name) 
{
	
	ifstream temp_file(f_name);
	ofstream temp_file1("temp.txt");

	string line;
	while (getline(temp_file, line)) {
		if (line.find(',' + name + ',') == string::npos) {
			temp_file1 << line << '\n';
		}
	}

	temp_file.close();
	temp_file1.close();

	
	ofstream clearfile(f_name, ios::trunc);
	clearfile.close();

	
	ifstream tempfile("temp.txt");
	ofstream originalfile(f_name);

	while (getline(tempfile, line)) {
		originalfile << line << '\n';
	}

	tempfile.close();
	ofstream clearfile2("temp.txt", ios::trunc);
	clearfile2.close();
	originalfile.close();

	
}
template<typename n>
void deleteptrarray(n** a, int size)
{
	for (int i = 0;i < size;i++)
		delete[] a[i];
	delete[]a;
}
template<typename t>
void resize(int &size, t**& ptr)
{
	
	t** ptr1 = new t * [size * 2]();
	for (int i = 0;i < size;i++)
	{
		ptr1[i] = ptr[i];
	}
	size *= 2;
	delete[]ptr;
	ptr = ptr1;
	ptr1 = nullptr;
	


}
template<typename t1>
void red_size(int& size, t1**& ptr1)
{
	if (ptr1[size - 1] == nullptr)
	{
		int size_temp = 0;
		for (int i = 0;i < size;i++)
		{
			if (ptr1[i] != nullptr)
				size_temp++;
			else break;
		}
		t1** temp = new t1 * [size_temp];
		for (int i = 0;i < size_temp;i++)
		{
			temp[i] = ptr1[i];
		}
		delete[]ptr1;
		ptr1 = temp;
		temp = nullptr;
		size = size_temp;

	}
	
}
struct food
{
	
	string name;
	int price;
	int stock;
	string recepie;
	
	
	food()
	{
		
	}
	food(string n, int p, int s)
	{
		name = n;
		price = p;
		stock = s;
		

	}
	
	void displayinfo()
	{
		cout << "Name: " << name << "Price: " << price << endl;
	}


};
struct menu
{

	food **f=nullptr;
	int size = 5;
	
	menu()
	{
		
		f = new food * [size]();
		
	}
	void addinmenu(food* f1)
	{
		for (int i = 0;i < size;i++)
		{
			if (i == size - 1 && f[i] != nullptr)
			{
				resize(size, f);
			}
			if (f[i] == nullptr)
			{
				f[i] = f1;
				break;
			}
		}
		red_size(size, f);
	}
	void displayinfo()
	{
		for (int i = 0;i < size;i++)
		{
			if (f[i] != nullptr)
			{
				f[i]->displayinfo();
			}
		}
	}
	bool incfoodquantity(string s,int val)
	{
		for (int i = 0;i < size;i++)
		{
			if (f[i] != nullptr && f[i]->name == s)
			{
				f[i]->stock += val;
				return 1;
			}
		}
		return 0;
	}
	bool addrecepie(string s,string r)
	{
		fstream info("recepies.txt", ios::in | ios::out | ios::app);
		
		for (int i = 0;i < size;i++)
		{
			if (f[i] != nullptr && s == f[i]->name)
			{
				f[i]->recepie = r;
				info << s << ':' << r << '\n';
				info.close();
				return 1;

				
			}
		}
		return 0;
	}
	~menu() {
		for (int i = 0; i < size; i++) {
			delete f[i];  
		}
		delete[] f; 
		f = nullptr;
	}


};

struct employee
{
	string name;
	
	int id;
	string pass;
	employee()
	{ }
	employee(string n, int i,string p)
	{
		name = n;
		
		id = i;
		pass = p;
	}
	

	

};
struct admin :public employee
{
	employee** e = nullptr;
	int e_count;
	admin()
	{
		e_count = 5;
		e = new employee * [e_count]();
	}
	admin(string name, int a, string p) :employee(name, a, p)
	{
		e_count = 5;
		e = new employee * [e_count]();


	}
	void addemployee(employee *emp)
	{
		for (int i = 0;i < e_count;i++)
		{
			if (i == e_count - 1&&e[i]!=nullptr)
			{
				resize(e_count, e);
			}

			if (e[i] == nullptr)
			{
				e[i] = emp;
				break;
			}
		}
		red_size(e_count, e);
		
	}
	bool removeemployee(string s)
	{
		for (int i = 0; i < e_count; i++)
		{
			if (e[i] != nullptr && e[i]->name == s)
			{
				delete e[i];
				e[i] = nullptr;

				
				deleteline("credentials.txt", s);
				return true;
			}
		}
		return false;
	}

			
	~admin() {
		for (int i = 0; i < e_count; i++) {
			delete e[i];  
		}
		delete[] e;  
		e = nullptr;
	}


		

};
struct manager :public employee
{
	manager()
	{ }
	manager(string n, int a,  string p):employee(n,a,p)
	{ }
	void addinmenu(food* f,menu &m)

	{
		m.addinmenu(f);
	}
	void incstock(food* f,menu&m,int q)
	{
		for (int i = 0;i < m.size;i++)
		{
			if (f->name == m.f[i]->name)
			{
				m.f[i]->stock += q;
				break;
			}
		}
	}
};
struct chef :public employee
{
	void addrecepie(string n,string s,menu &m)
	{
		for (int i = 0;i < m.size;i++)
		{
			if (m.f[i]->name == n)
			{
				m.f[i]->recepie = s;
				break;
			}
		}
	}
};
struct salesemployee:public employee
{
	void displaymenu(menu& m)
	{
		m.displayinfo();
	}
	salesemployee(string n, int a, string p) : employee(n, a, p)
	{
	}
	void order(menu&m)
	{
		map<string, int>bill;
		
		char choice = '!';
		bool flag = 0;
		while (choice != 'n')
		{
			if (!flag&&choice!='!')
			{
				cout << "The item is not in the list...\n";
			}
			
			flag = 0;
			cout << "Enter the name of the item that you want to order: \n";
			m.displayinfo();
			string n;
			cin >> n;
			for (int i = 0;i < m.size;i++)
			{
				if (m.f[i] != nullptr && n == m.f[i]->name)
				{
					flag = 1;
					int quantity;
					cout << "Enter the quantity that you want to order: \n";
					cin >> quantity;
					while (quantity < 0)
					{
						cout << "Enter a valid number: ";
						cin >> quantity;

					}
					if (quantity > m.f[i]->stock)
					{
						cout <<"The sufficient quanitity of the item is not available\n";
						cout << "Please re-consider your order\n";
						flag = 1;
						break;
					}
					int old = m.f[i]->stock;
					m.f[i]->stock -= quantity;
					cout << m.f[i]->name << " is successfully ordered \n";
					fstream record("sales.txt", ios::in | ios::out | ios::app);
					record << n << " is ordered and left quantity is " << quantity << '\n';
					bill[n] = (m.f[i]->price) * (old - quantity);




				}
				
			}
			
			if (flag)
			{
				cout << "Do you want to order any other item. Reply 'y' for yes and 'n' for no: ";
				cin >> choice;
				while (choice != 'y' && choice != 'n')
				{
					cout << "Invalid parameter is passed.\nPlease re-enter your choice: ";
					cin >> choice;
				}
				if (choice == 'n')
					break;
			}
			
			

		}

		cout << "Name: " << "  " << "Price: " << endl;
		for (auto p : bill)
		{
			cout << p.first << " " << p.second << endl;
		}
		bill.clear();
		
	}
	

};
void formenu(menu *m)
{
	const int quantity = 10;//quantity by default is set to 10
	

	string line;
	fstream info("menu.txt", ios::in | ios::out | ios::app);
	vector<char> f_name, temp_price;
	int price = 0;
	
	
	
	while (getline(info, line))
	{
		int comma_check = 0;
		
		for (int i = 0;i < line.size();i++)
		{
			if (line[i] == ',')
			{
				i++;
				comma_check++;
				
			}
			if (!comma_check)
			{
				f_name.push_back(line[i]);
			}
			else if (comma_check == 1)
			{
				temp_price.push_back (line[i]);
			}
			
		}
		string temp1(temp_price.begin(), temp_price.end()), temp2(f_name.begin(),f_name.end());
		price = stoi(temp1);


		m->addinmenu(new food(temp2, price, quantity));
		
		temp_price.clear();
		f_name.clear();

	}
	
	
}

void foremployee(admin& a)
{
	

	fstream info("credentials.txt", ios::in | ios::out | ios::app);
	string line;
	vector<char> type1;
	vector<char> name1;
	vector<char> pass1;
	int emp_ID = 0;
	while (getline(info, line))
	{
		

		int comma_count = 0;
		for (int i = 0;i < line.size();i++)
		{
			if (line[i] == ',')
			{
				comma_count++;
				
				i++;
			}
			if (line[i] != ',' && !comma_count)
			{
				type1.push_back(line[i]);
			}
			else if (line[i] != ',' && comma_count == 1)
			{
				name1.push_back(line[i]);
			}
			else if (comma_count == 2)
			{
				pass1.push_back(line[i]);
			}
			

		}
		string ret1(name1.begin(), name1.end()), ret2(pass1.begin(), pass1.end());
		a.addemployee(new employee(ret1, emp_ID++, ret2));
		type1.clear();
		name1.clear();
		pass1.clear();

		

	}
	
	

}
int main()
{
	menu m;
	formenu(&m);
	int emp_id = 0;
	char choice = 'y';
	while (choice != 'n')
	{
		string user_type;
		string name;
		string password;
		cout << "Enter the user type: ";
		cin >> user_type;
		cout << "\nEnter the name of the employee: ";
		cin >> name;
		cout << "Enter the password: ";
		cin >> password;
		fstream info("credentials.txt", ios::in | ios::out | ios::app);
		string line;
		vector<char> type1;
		vector<char> name1;
		vector<char> pass1;
		bool flag = 0;
		while (getline(info, line))
		{
			

			int comma_count = 0;
			for (int i = 0;i < line.size();i++)
			{
				if (line[i] == ',')
				{
					comma_count++;
					
					i++;
				}
				if (line[i] != ',' && !comma_count)
				{
					type1.push_back( line[i]);
				}
				else if (line[i] != ',' && comma_count == 1)
				{
					name1.push_back(line[i]);
				}
				else if (comma_count == 2)
				{
					pass1.push_back( line[i]);
				}
				

			}
			if (isequal(name1, name) && isequal(type1, user_type) && isequal(pass1, password))
			{
				flag = 1;
				break;

			}
			name1.clear(), type1.clear(), pass1.clear();
		}

		if (flag)
		{
			fstream info("logs.txt", ios::in | ios::out | ios::app);
			int choice = -1;
			
			emp_id++;
			if (user_type == "admin")
			{

				admin* a = new admin(name, emp_id, password);
				foremployee(*a);
				cout << "Press 1 to add an employee, 2 to remove an employee, 3 to see the employee records and 4 to see the activity logs of the system\n";
				cin >> choice;
				
				while (choice < 0 || choice >4)
				{
					cout << "Invalid parameter is passed\nPlease re-enter the value: \n";
					cin >> choice;
				}
				if (choice == 1)
				{
					
					string name;
					cout << "Enter the name for the employee: ";
					cin >> name;
					cout << "Create a password for the employee: ";
					string pass;
					cin >> pass;
					cout << "Enter the role of the employee: ";
					string roll;
					cin >> roll;
					string IDtotext = to_string(emp_id);
					a->addemployee(new employee(name, emp_id, pass));
					ofstream cre("credentials.txt", ios::app);
					cre << roll << ',' << name << ',' << pass << '\n';
					cre.close();
				}
				else if (choice == 2)
				{
					string t_name;
					cout << "Enter the name of the employee whose name you want to be removed: \n";
					cin >> t_name;
					if (t_name == name)
					{
						cout << "The given employee can not be remnoved\n";
					}
				  else if (!a->removeemployee(t_name))
					{

						cout << "The employee with this name does not exist\n";
					}
				}
				else if (choice == 3)
				{
					string line;
					fstream info("credentials.txt", ios::in | ios::out | ios::app);
					cout << "Name: " << ',' << "ID: " << ',' << "Pass: " << endl;
					while (getline(info, line))
					{
						cout << line << endl;
					}


				}
				else 
				{
					
					string line;
					while (getline(info, line))
					{
						cout << line << endl;
					}
				}



			}
			else if (user_type == "manager")
			{
				cout << "Enter 1 to add new food items in the menu, 2 to increase the stock quantity of any item, 3 to view overall sales\n";
				cin >> choice;
				while (choice > 3||choice<1)
				{
					cout << "Invalid parameter passed.\n Please re-enter the correct number: ";
					cin >> choice;
				}
				if (choice == 1)
				{
					cout << "Enter the name of the new food item: \n";
					string name;
					cin >> name;
					cout << "Enter the price of the item: \n";
					int price;
					cin >> price;
					cout << "Enter the required quanity of the item: \n";
					int quantity;
					cin >> quantity;
					cout << "Enter the category of the item: \n";
					string category;
					cin >> category;
					m.addinmenu(new food(name, price, quantity));
					fstream menu("menu.txt", ios::in | ios::out | ios::app);
					menu << name << ',' << price <<'\n';



					
				}
				else if (choice == 2)
				{
					cout << "Enter the name of the food for which you want to increase the quantity: ";
					string name;
					cin >> name;
					cout << "Enter the quantity of food that you want to add: ";
					int value;
					cin >> value;
					while (value <= 0)
					{
						cout << "Invalid parameter passed. Please enter the correct value: ";
						cin >> value;
					}
					if (!m.incfoodquantity(name, value))
					{
						cout << "Item with this name does not exist\n";
					}
				}
				else if (choice==3)
				{
					fstream sale("sales.txt", ios::in | ios::out | ios::app);
					string line;
					while (getline(sale, line))
					{
						cout << line << endl;
					}

				}
			}
			else if (user_type == "chef")
			{
				cout << "Enter the name of the food item for which you want to add the recepie: \n";
				string name;
				cin >> name;
				string rec="Add halftablespoon of wheat";//hardcoded recepie for simplification
				cout << "(For the sake of simplicity the recepie has been hardcoded)\n";

				m.addrecepie(name, rec);
					
				
			}
			else
			{
				salesemployee s(name,emp_id,password);
					
					s.order(m);




			}
			info << user_type << ':' << name << " has logged in the system\n";
		}
		else
		{
			cout << "The employee with such credentials does not exist. Please re-check your credentials\n";
			name1.clear(), type1.clear(), pass1.clear();
		}
	}
}
