#include <iostream>
using namespace std;
#include <string>
#include<vector>
using std::vector;

class Spaceship
{
protected:
	string model;
	int speed;
	int energy;
public:
	Spaceship(string m, int s, int e) :model(m), speed(s), energy(e)
	{
    }
	virtual void showStats()
	{
		cout << "型号：" << model << endl;
		cout << "速度：" << speed << endl;
		cout << "能量：" << energy << endl;
    }
	virtual void action() = 0;
};
class Cargoship :public Spaceship 
{
private:
	int cargocapacity;
public:
	Cargoship(string m, int s, int e, int c) :Spaceship(m, s, e), cargocapacity(c) 
	{

	}
	virtual void action()
	{
		cout << "飞船正在装载货物" << endl;
	}
	void loadCargo(int cargo)
	{
		if (cargo < cargocapacity) 
		{
			cargocapacity -= cargo;
			cout << "运输飞船正在装载货物" << "剩余货物容量为：" << cargocapacity << endl;
		}
		else
		{
			cout << "货物超过可装载最大容量" << endl;
		}
	}
	void showStats()
	{
		Spaceship::showStats();
		cout << "飞船的货物容量为：" << cargocapacity << endl;
	}

};
class BattleShip :public Spaceship
{
private:
	int weaponpower;
public:
	BattleShip(string m, int s, int e, int w) :Spaceship(m, s, e), weaponpower(w)
	{

	}
	void action()
	{
		cout << "战斗飞船即将发射激光" << endl;
	}
	void fireLaser()
	{
		int energycostfire= 1;
		if (energy >= energycostfire)
		{
			energy -= energycostfire;
			cout << "已发射激光，剩余能量为；" << energy << endl;
		}
		else
		{
			cout << "能量不足，无法发射" << endl;
		}
	}
	void showStats()
	{
		Spaceship::showStats();
		cout << "武器威力为：" << weaponpower << endl;
	}
};
class ExplorerShip :public Spaceship
{
private:
	int scanRange;
public:
	ExplorerShip(string m,int s,int e,int sc):Spaceship(m,s,e),scanRange(sc)
	{
	}
	void action()
	{
		cout << "飞船正在扫描星球" << endl;

	}
	void scanPlanet()
	{
		int energycostscan = 2;
		if (energy >= energycostscan)
		{
			energy -= energycostscan;
			cout << "已扫描星球，剩余能量为：" << energy << endl;
		}
		else
		{
			cout << "能量不足，无法扫描" << endl;
		}
	}
	void showStats()
	{
			Spaceship::showStats();
			cout << "扫面范围为：" << scanRange << endl;

	}
};



class SpaceshipFleet
{
private:
	vector<Spaceship*>ships;

	int cargocount = 0, battlecount = 0, explorercount = 0;
public:
	~SpaceshipFleet()
	{
		for (auto ship : ships)
		{
			delete ship;
		}
	}
	void addship()
	{
		int type, model, speed, energy, extra;
		string models[3][3] =
		{
			{"运输型C1","运输型C2","运输型C3"},
			{"战斗型B1","战斗型B2","战斗型B3"},
			{"探索型E1","探索型E2","探索型E3"},

		};
		cout << "请选择飞船类型：1-运输飞船，2-战斗飞船，3-探索飞船" << endl;
		cin >> type;
		cout << "请选择型号1-3" << endl;
		cin >> model;
		cout << "请输入速度：" << endl;
		cin >> speed;
		cout << "请输入能量：" << endl;
		cin >> energy;
		cout << "请输入特有属性：" << endl;
		cin >> extra;
		if (type == 1)
		{
			ships.push_back(new Cargoship(models[0][model - 1], speed, energy, extra));
			cargocount++;
		}
		else if (type == 2)
		{
			ships.push_back(new BattleShip(models[1][model - 1], speed, energy, extra ));
			battlecount++;
		}
		else if (type == 3)
		{
			ships.push_back(new ExplorerShip(models[2][model - 1], speed, energy, extra));
			explorercount++;
		}
		cout << "飞船添加成功" << endl;
	};
	void rentship()
	{
		if (ships.empty())
		{
			cout << "飞船库中无飞船，请先添加飞船" << endl;
			return;
		}
		int index;
		cout << "请选择要租赁飞船的索引（0-" << ships.size() - 1 << "):" << endl;
		for (int i = 0; i < ships.size(); i++)
		{
			ships[i]->showStats();
		}
		Flag:
		cin >> index;
		if (index < 0 || index >= ships.size())
		{
			cout << "无效索引,请重新输入" << endl;
			goto Flag;
		}
		ships[index]->action();
		if (Cargoship* cargo = dynamic_cast<Cargoship*>(ships[index]))
		{
			int load;
			cout << "请输入载货量：" << endl;
			cin >> load;
			cargo->loadCargo(load);
		}
		else if (BattleShip* battle = dynamic_cast<BattleShip*>(ships[index]))
		{
			battle->fireLaser();
		}
		else if (ExplorerShip* explorer = dynamic_cast<ExplorerShip*>(ships[index]))
		{
			explorer->scanPlanet();
		}
	}
	void viewships()
	{
		cout << "运输飞船数量：" << cargocount << endl;
		cout << "战斗飞船数量：" << battlecount << endl;
		cout << "探索飞船数量：" << explorercount << endl;

	}
	void Menu()
	{
		int choice;
		while (true)
		{
			cout << "星际飞船管理系统" << endl;
			cout << "1.租赁飞船" << endl;
			cout << "2.增加飞船" << endl;
			cout << "3.查看飞船数量" << endl;
			cout << "0.退出系统" << endl;
			cout << "请输入想进行操作的序号：" << endl;
			cin >> choice;
			switch (choice)
			{
			case 1:
				rentship();
				break;
			case 2:
				addship();
				break;
			case 3:
				viewships();
				break;
			case 0:
				cout << "程序已退出" << endl;
			default:
				cout << "无效，请重新选择" << endl;

			}
		}
	}

};

int main()
{
	SpaceshipFleet fleet;
	fleet.Menu();
	return 0;






}