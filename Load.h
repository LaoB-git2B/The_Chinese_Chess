#ifndef __LOAD__
#define __LOAD__
#include <easyx.h>

////////////////////////声音

////////////////////////图片
IMAGE bg;
IMAGE ks_normal;
IMAGE ks_dian;
IMAGE title;
IMAGE qi;
IMAGE danren;
IMAGE danren1;
IMAGE shuangren;
IMAGE shuangren1;
IMAGE tuichu;
IMAGE tuichu1;
IMAGE playing;
////////////////////////////// 黑
IMAGE Hbing;
IMAGE Hpao;
IMAGE Hche;
IMAGE Hma;
IMAGE Hxiang;
IMAGE Hshi;
IMAGE Hjiang;
////////////////////////////// 红
IMAGE HObing;
IMAGE HOpao;
IMAGE HOche;
IMAGE HOma;
IMAGE HOxiang;
IMAGE HOshi;
IMAGE HOjiang;
/////////////////////////
IMAGE yinying; // 阴影

void ALL_Load();
void Load_image();
void Load_sound();

void ALL_Load() {
	Load_image();
	Load_sound();
}

void Load_image() {
	//////////////////////
	loadimage(&bg, _T("image/背景.png"));
	loadimage(&ks_normal, _T("image/开始.png"));
	loadimage(&ks_dian, _T("image/开始1.png"));
	loadimage(&title, _T("image/标题.png"));
	loadimage(&qi, _T("image/shuiyin.png"));
	loadimage(&danren, _T("image/单人.png"));
	loadimage(&danren1, _T("image/单人2.png"));
	loadimage(&shuangren, _T("image/双人.png"));
	loadimage(&shuangren1, _T("image/双人1.png"));
	loadimage(&tuichu, _T("image/退出.png"));
	loadimage(&tuichu1, _T("image/退出1.png"));
	loadimage(&playing, _T("image/正在游戏.png"));
	////////////////////////////
	loadimage(&Hbing, _T("image/黑兵.png"));
	loadimage(&Hpao, _T("image/黑炮.png"));
	loadimage(&Hche, _T("image/黑车.png"));
	loadimage(&Hma, _T("image/黑马.png"));
	loadimage(&Hxiang, _T("image/黑象.png"));
	loadimage(&Hshi, _T("image/黑士.png"));
	loadimage(&Hjiang, _T("image/黑将.png"));
	////////////////////////////
	loadimage(&HObing, _T("image/红兵.png"));
	loadimage(&HOpao, _T("image/红炮.png"));
	loadimage(&HOche, _T("image/红车.png"));
	loadimage(&HOma, _T("image/红马.png"));
	loadimage(&HOxiang, _T("image/红相.png"));
	loadimage(&HOshi, _T("image/红士.png"));
	loadimage(&HOjiang, _T("image/红帅.png"));
	loadimage(&yinying, _T("image/阴影.png"));
}

void Load_sound() {

}

#endif // !__LOAD__