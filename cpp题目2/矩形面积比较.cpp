#include <iostream>
using namespace std;
#include <string>

int a1, b1, a2, b2;
class Rectangle
{
public:
	int x;
	int y;
	int S;
	int area(int x, int y)
	{
		int S = x * y;
		return S;
	}
	void display()
	{
		cout << "矩形的长宽分别为：" << x << "," << y <<" 面积为："<<S<< endl;
	}
	Rectangle operator>(Rectangle& other)
	{
		if (this->area(a1, b1) > other.area(a2, b2))
		{
			return *this;
		}
		else
		{
			return other;
		}
	}
};

int main()
{
	int a1, b1, a2, b2;
	cin >> a1 >> b1 >> a2 >> b2;
	Rectangle r1;
	r1.x = a1;
	r1.y = b1;
	
	Rectangle r2;
	r2.x = a2;
	r2.y = b2;
	
	Rectangle larger = r1 > r2;
	larger.display();
	return 0;


}
