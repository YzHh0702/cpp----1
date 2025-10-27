#include <iostream>
using namespace std;
#include <string>

int a1, b1, a2, b2;
class Rectangle
{public:
	int len;
	int wid;
	Rectangle(int x=0,int y=0):len(x), wid (y)
	{

	}
public:
	
	
	int area()
	{
		
		return len*wid;
	}
	void display()
	{
		cout << "矩形的长宽分别为：" << len<< "," << wid << " 面积为：" << len*wid<< endl;
	}
	
	Rectangle operator>( Rectangle& other)
	{
		if (this->area() > other.area())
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
	
	cin >> a1 >> b1 >> a2 >> b2;
	Rectangle r1;
	r1.len = a1;
	r1.wid= b1;

	Rectangle r2;
	r2.len = a2;
	r2.wid= b2;

	Rectangle larger = r1 > r2;
	larger.display();
	return 0;


}
