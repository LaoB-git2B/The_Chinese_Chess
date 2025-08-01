#ifndef __SHUIYIN__
#define __SHUIYIN__

#include <easyx.h>

class Shuiyin {
public:
	Shuiyin(IMAGE img, int x = 0, int y = 0) :
		img(img), x(x), y(y) {}

	void Draw() {
		putimage(x, y, &img);
	}

private:
	int x;
	int y;
	IMAGE img;
};

#endif // !__SHUIYIN__