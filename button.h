#ifndef __BUTTON__
#define __BUTTON__
#include <easyx.h>

extern ExMessage msg;

class Button {
public:
	Button(int x, int y, IMAGE img1,
		IMAGE img2, int pian_li_x, int pian_li_y) {
		rect.x = x;
		rect.y = y;
		rect.pyl_x = pian_li_x;
		rect.pyl_y = pian_li_y;
		rect.img1 = img1;
		rect.img2 = img2;
	}

	void Draw() {
		if (thing == Place::normal)
		{
			putimage(rect.x, rect.y , &rect.img1);
		}
		else if (thing == Place::peng)
		{
			putimage(rect.x, rect.y, &rect.img2);
		}
		if (!peng_mouse())
		{
			thing = Place::normal;
		}
		else if (peng_mouse())
		{
			thing = Place::peng;
			if (msg.message == WM_LBUTTONUP)
			{
				On_CLICK();
			}
		}
	}

	virtual void On_CLICK() = 0;

private:
	bool peng_mouse() {
		return msg.x >= rect.x && msg.x <=
			(rect.x + rect.pyl_x) && msg.y >= rect.y && msg.y <= (rect.y + rect.pyl_y);
	}

	enum class Place {
		normal, peng
	};

	struct RECTS
	{
		int x = 0;
		int y = 0;
		int pyl_x = 0;
		int pyl_y = 0;
		IMAGE img1;
		IMAGE img2;
	};

	Place thing = Place::normal;
	RECTS rect;
};

class KsButton : public Button {
public:
	KsButton(int x, int y, IMAGE img1,
		IMAGE img2, int pian_li_x, int pian_li_y) : Button(x, y, img1, img2, pian_li_x, pian_li_y) {
	}

	void On_CLICK();
private:

};

class SZ1Button : public Button {
public:
	SZ1Button(int x, int y, IMAGE img1,
		IMAGE img2, int pian_li_x, int pian_li_y) : Button(x, y, img1, img2, pian_li_x, pian_li_y) {
	}

	void On_CLICK();
private:

};

class SZ2Button : public Button {
public:
	SZ2Button(int x, int y, IMAGE img1,
		IMAGE img2, int pian_li_x, int pian_li_y) : Button(x, y, img1, img2, pian_li_x, pian_li_y) {
	}

	void On_CLICK();
private:

};

class TuiChuButton : public Button {
public:
	TuiChuButton(int x, int y, IMAGE img1,
		IMAGE img2, int pian_li_x, int pian_li_y) : Button(x, y, img1, img2, pian_li_x, pian_li_y) {
	}

	void On_CLICK();
private:

};

#endif // !__BUTTON__