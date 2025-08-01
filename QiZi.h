#ifndef __QIZI__
#define __QIZI__

#include <easyx.h>

#pragma comment(lib, "MSIMG32.LIB")

inline void putimage_alpha(int x, int y, IMAGE* img) {
	int w = img->getwidth();
	int h = img->getheight();
	AlphaBlend(GetImageHDC(NULL), x, y, w, h,
		GetImageHDC(img), 0, 0, w, h, { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA });
}

int QiZiishere[10][9] {
	{0, 0, 0, 0, 0, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 0, 0, 0, 0},
	{0, 0, 0, 0, 0, 0, 0, 0, 0}
};

class QiZi {
public:
	QiZi(int x, int y, IMAGE* img, bool red_black) : x(x), y(y), img(img), static_x(x), static_y(y), red_black(red_black) {
		this->x = spos_x[x];
		this->y = spos_y[y];
		if (red_black == true)
		{
			QiZiishere[y][x] = -1;
		}
		if (red_black == false)
		{
			QiZiishere[y][x] = -2;
		}
	}

	virtual void move() = 0;

	void Produce() {
		if_die = false;
		x = static_x;
		y = static_y;
	}

	void Draw() {
		if (if_die == false)
		{
			if (if_dian == true)
			{
				move_in_mouse();
				mciSendString(_T("play bgm4 from 0"), NULL, 0, NULL);
			}
			move_part();
			move();
		}
	}

protected:
	void die() {
		if_die = true;
	}

	bool peng_mouse() {
		return msg.x >= (x + 17) && msg.x <=
			(50 + x) && msg.y >= (y + 17) && msg.y <= (50 + y);
	}

	const int static_x;
	const int static_y;
	bool if_dian = false;
	bool if_die = false;
	const bool red_black;
	int x;
	int y;
	int past_x;
	int past_y;
	int My_x = 0;
	int My_y = 0;
	int Xsuiji = 0;
	int Ysuiji = 0;
	IMAGE* img;

	int spos_x[9] {
		300, 372, 450, 530, 606, 685, 765, 840, 916
	};
	int spos_y[10] {
		-5, 60, 140, 220, 296, 366, 446, 520, 590, 670
	};

	int Return_x(int my_x) {
		for (int i = 0; i <= 9; i++)
		{
			if (my_x == spos_x[i])
			{
				return spos_x[i];
			}
		}
	}

	int Return_y(int my_y) {
		for (int i = 0; i <= 10; i++)
		{
			if (my_y == spos_y[i])
			{
				return spos_y[i];
			}
		}
	}

	int Return_Msg_x() {
		if (msg.x > spos_x[8] || msg.x < spos_x[0])
		{
			return -1;
		}
		else
		{
			for (int i = 0; i < 9; i++)
			{
				if (msg.x > spos_x[i])
				{
					continue;
				}
				if (msg.x < spos_x[i])
				{
					if (My_x != spos_x[i])
					{
						return -2;
					}
					return -4;
				}
			}
			for (int i = 0; i < 9; i++)
			{
				if (msg.x < spos_x[i])
				{
					continue;
				}
				if (msg.x > spos_x[i])
				{
					if (My_x != spos_x[i])
					{
						return -3;
					}
					return -4;
				}
			}
		}
	}

	int Return_Msg_y() {
		if (msg.y > spos_y[9] || msg.y < spos_y[0])
		{
			return -1;
		}
		else
		{
			for (int i = 0; i < 9; i++)
			{
				if (msg.y > spos_y[i])
				{
					continue;
				}
				if (msg.y < spos_y[i])
				{
					if (My_y != spos_y[i])
					{
						return -2;
					}
					return -4;
				}
			}
			for (int i = 0; i < 9; i++)
			{
				if (msg.y < spos_y[i])
				{
					continue;
				}
				if (msg.y > spos_y[i])
				{
					if (My_y != spos_y[i])
					{
						return -3;
					}
					return -4;
				}
			}
		}
	}

	virtual void move_in_mouse() = 0;

private:
	void move_part() {
		putimage_alpha(x, y, img); // 606 670
		if (if_dian == false)
		{
			if (msg.message == WM_LBUTTONUP && peng_mouse())
			{
				past_x = x;
				past_y = y;
				if_dian = true;
			}
		}
		if (if_dian == true)
		{
			putimage_alpha(x, y, &yinying);
			if (msg.message == WM_LBUTTONDOWN && !peng_mouse() 
				|| Return_Msg_x() == -1 || Return_Msg_y() == -1)
			{
				//if_dian = false;
			}
		}
	}
};

class Jiang : public QiZi {
public:
	Jiang(int x, int y, IMAGE* img, bool red_black) : QiZi(x, y, img, red_black) {
		
	}

	void move() {
		My_x = Return_x(x);
		My_y = Return_y(y);
		if (msg.message == WM_LBUTTONUP && !peng_mouse())
		{
			if_dian = false;
		}
	}

	void move_in_mouse() {
		for (int i = 0; i <= 8; i++)
		{
			if (Return_Msg_x() != -1)
			{
				if (spos_x[i] >= msg.x)
				{
					if (msg.x >= (spos_x[8] - 33))
					{
						x = spos_x[i];
						past_x = i;
					}
					else
					{
						Xsuiji = --i;
						past_x = --i;
						x = spos_x[Xsuiji];
					}
					break;
				}
			}
		}
		for (int i = 0; i <= 9; i++)
		{
			if (Return_Msg_y() != -1)
			{
				if (spos_y[i] >= msg.y)
				{
					if (msg.y >= (spos_y[9] - 33))
					{
						y = spos_y[i];
						past_y = i;
					}
					else
					{
						Ysuiji = --i;
						past_y = i;
						y = spos_y[Ysuiji];
					}
					break;
				}
			}
		}
	}

private:
	
};

class Ju : public QiZi {
public:
	Ju(int x, int y, IMAGE* img, bool red_black) : QiZi(x, y, img, red_black) {

	}

	void move() {
		My_x = Return_x(x);
		My_y = Return_y(y);
		if (msg.message == WM_LBUTTONUP && !peng_mouse())
		{
			if_dian = false;
		}
	}

	void move_in_mouse() {
		for (int i = 0; i <= 8; i++)
		{
			if (Return_Msg_x() != -1)
			{
				if (spos_x[i] >= msg.x)
				{
					if (msg.x >= (spos_x[8] - 33))
					{
						x = spos_x[i];
					}
					else
					{
						x = spos_x[--i];
					}
					break;
				}
			}
		}
		for (int i = 0; i <= 9; i++)
		{
			if (Return_Msg_y() != -1)
			{
				if (spos_y[i] >= msg.y)
				{
					if (msg.y >= (spos_y[9] - 33))
					{
						y = spos_y[i];
					}
					else
					{
						y = spos_y[--i];
					}
					break;
				}
			}
		}
	}

private:

};

class Ma : public QiZi {
public:
	Ma(int x, int y, IMAGE* img, bool red_black) : QiZi(x, y, img, red_black) {

	}

	void move() {
		My_x = Return_x(x);
		My_y = Return_y(y);
		if (msg.message == WM_LBUTTONUP && !peng_mouse())
		{
			if_dian = false;
		}
	}

	void move_in_mouse() {
		for (int i = 0; i <= 8; i++)
		{
			if (Return_Msg_x() != -1)
			{
				if (spos_x[i] >= msg.x)
				{
					if (msg.x >= (spos_x[8] - 33))
					{
						x = spos_x[i];
					}
					else
					{
						x = spos_x[--i];
					}
					break;
				}
			}
		}
		for (int i = 0; i <= 9; i++)
		{
			if (Return_Msg_y() != -1)
			{
				if (spos_y[i] >= msg.y)
				{
					if (msg.y >= (spos_y[9] - 33))
					{
						y = spos_y[i];
					}
					else
					{
						y = spos_y[--i];
					}
					break;
				}
			}
		}
	}
private:

};

class Xiang : public QiZi {
public:
	Xiang(int x, int y, IMAGE* img, bool red_black) : QiZi(x, y, img, red_black) {

	}

	void move() {
		My_x = Return_x(x);
		My_y = Return_y(y);
		if (msg.message == WM_LBUTTONUP && !peng_mouse())
		{
			if_dian = false;
		}
	}

	void move_in_mouse() {
		for (int i = 0; i <= 8; i++)
		{
			if (Return_Msg_x() != -1)
			{
				if (spos_x[i] >= msg.x)
				{
					if (msg.x >= (spos_x[8] - 33))
					{
						x = spos_x[i];
					}
					else
					{
						x = spos_x[--i];
					}
					break;
				}
			}
		}
		for (int i = 0; i <= 9; i++)
		{
			if (Return_Msg_y() != -1)
			{
				if (spos_y[i] >= msg.y)
				{
					if (msg.y >= (spos_y[9] - 33))
					{
						y = spos_y[i];
					}
					else
					{
						y = spos_y[--i];
					}
					break;
				}
			}
		}
	}
private:
	
};

class Shi : public QiZi {
public:
	Shi(int x, int y, IMAGE* img, bool red_black) : QiZi(x, y, img, red_black) {

	}

	void move() {
		My_x = Return_x(x);
		My_y = Return_y(y);
		if (msg.message == WM_LBUTTONUP && !peng_mouse())
		{
			if_dian = false;
		}
	}

	void move_in_mouse() {
		for (int i = 0; i <= 8; i++)
		{
			if (Return_Msg_x() != -1)
			{
				if (spos_x[i] >= msg.x)
				{
					if (msg.x >= (spos_x[8] - 33))
					{
						x = spos_x[i];
					}
					else
					{
						x = spos_x[--i];
					}
					break;
				}
			}
		}
		for (int i = 0; i <= 9; i++)
		{
			if (Return_Msg_y() != -1)
			{
				if (spos_y[i] >= msg.y)
				{
					if (msg.y >= (spos_y[9] - 33))
					{
						y = spos_y[i];
					}
					else
					{
						y = spos_y[--i];
					}
					break;
				}
			}
		}
	}
private:

};

class Bing : public QiZi {
public:
	Bing(int x, int y, IMAGE* img, bool red_black) : QiZi(x, y, img, red_black) {

	}

	void move() {
		My_x = Return_x(x);
		My_y = Return_y(y);
		if (msg.message == WM_LBUTTONUP && !peng_mouse())
		{
			if_dian = false;
		}
	}

	void move_in_mouse() {
		for (int i = 0; i <= 8; i++)
		{
			if (Return_Msg_x() != -1)
			{
				if (spos_x[i] >= msg.x)
				{
					if (msg.x >= (spos_x[8] - 33))
					{
						x = spos_x[i];
					}
					else
					{
						x = spos_x[--i];
					}
					break;
				}
			}
		}
		for (int i = 0; i <= 9; i++)
		{
			if (Return_Msg_y() != -1)
			{
				if (spos_y[i] >= msg.y)
				{
					if (msg.y >= (spos_y[9] - 33))
					{
						y = spos_y[i];
					}
					else
					{
						y = spos_y[--i];
					}
					break;
				}
			}
		}
	}
private:

};

class Pao : public QiZi {
public:
	Pao(int x, int y, IMAGE* img, bool red_black) : QiZi(x, y, img, red_black) {

	}

	void move() {
		My_x = Return_x(x);
		My_y = Return_y(y);
		if (msg.message == WM_LBUTTONUP && !peng_mouse())
		{
			if_dian = false;
		}
	}

	void move_in_mouse() {
		for (int i = 0; i <= 8; i++)
		{
			if (Return_Msg_x() != -1)
			{
				if (spos_x[i] >= msg.x)
				{
					if (msg.x >= (spos_x[8] - 33))
					{
						x = spos_x[i];
					}
					else
					{
						x = spos_x[--i];
					}
					break;
				}
			}
		}
		for (int i = 0; i <= 9; i++)
		{
			if (Return_Msg_y() != -1)
			{
				if (spos_y[i] >= msg.y)
				{
					if (msg.y >= (spos_y[9] - 33))
					{
						y = spos_y[i];
					}
					else
					{
						y = spos_y[--i];
					}
					break;
				}
			}
		}
	}
private:

};

#endif // !__QIZI__