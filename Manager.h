#ifndef __MANAGER__
#define __MANAGER__

#include <easyx.h>
#include "Load.h"
#include "button.h"
#include "Shuiyin.h"
#include "QiZi.h"

#pragma comment(lib, "Winmm.lib")

extern void putimage_alpha(int x, int y, IMAGE* img);

enum Places
{
	ks, sz, play
};

enum Dui
{
	dan, shuang
};

ExMessage msg;
Dui sz_dui;
Places places = Places::ks;

void KsButton::On_CLICK() {
	places = Places::sz;
}

void SZ1Button::On_CLICK() {
	places = Places::play;
	sz_dui = Dui::dan;
}

void SZ2Button::On_CLICK() {
	places = Places::play;
	sz_dui = Dui::shuang;
}

void TuiChuButton::On_CLICK() {
	places = Places::ks;
}

Jiang HOjiang_1(4, 9, &Hjiang, true); // ºì
Jiang Hjiang_2(4, 0, &HOjiang, false); // ºÚ
Ju Hju_1(0, 9, &Hche, false); // ºÚ
Ju Hju_2(8, 9, &Hche, false); // ºÚ
Ju HOju_1(0, 0, &HOche, true); // ºì
Ju HOju_2(8, 0, &HOche, true); // ºì
Ma Hma_1(1, 9, &Hma, false); // ºÚ
Ma Hma_2(7, 9, &Hma, false); // ºÚ
Ma HOma_1(1, 0, &HOma, true); // ºì
Ma HOma_2(7, 0, &HOma, true); // ºì
Xiang Hxiang_1(2, 9, &Hxiang, false); // ºÚ
Xiang Hxiang_2(6, 9, &Hxiang, false); // ºÚ
Xiang HOxiang_1(2, 0, &HOxiang, true); // ºì
Xiang HOxiang_2(6, 0, &HOxiang, true); // ºì
Shi Hshi_1(3, 9, &Hshi, false); // ºÚ
Shi Hshi_2(5, 9, &Hshi, false); // ºÚ
Shi HOshi_1(3, 0, &HOshi, true); // ºì
Shi HOshi_2(5, 0, &HOshi, true); // ºì
Pao Hpao_1(1, 7, &Hpao, false); // ºÚ
Pao Hpao_2(7, 7, &Hpao, false); // ºÚ
Pao HOpao_1(1, 2, &HOpao, true); // ºì
Pao HOpao_2(7, 2, &HOpao, true); // ºì

Bing Hbing_1(0, 6, &Hbing, false); // ºÚ
Bing Hbing_2(2, 6, &Hbing, false); // ºÚ
Bing Hbing_3(4, 6, &Hbing, false); // ºÚ
Bing Hbing_4(6, 6, &Hbing, false); // ºÚ
Bing Hbing_5(8, 6, &Hbing, false); // ºÚ

Bing HObing_1(0, 3, &HObing, true); // ºì
Bing HObing_2(2, 3, &HObing, true); // ºì
Bing HObing_3(4, 3, &HObing, true); // ºì
Bing HObing_4(6, 3, &HObing, true); // ºì
Bing HObing_5(8, 3, &HObing, true); // ºì

class Manager
{
public:
	Manager() {
		mciSendString(_T("open sound/Crucified.mp3 alias bgm1")
			, NULL, 0, NULL);
		mciSendString(_T("open sound/Jotaro_theme.mp3 alias bgm2")
			, NULL, 0, NULL);
		mciSendString(_T("open sound/Normal_No_More.mp3 alias bgm3")
			, NULL, 0, NULL);
		mciSendString(_T("open sound/µÍÒôÇÃ»÷.wav alias bgm4")
			, NULL, 0, NULL);

		////////////////////////////////////////////
		//mciSendString(_T("play bgm2 repeat from 0"), NULL, 0, NULL);
		//mciSendString(_T("stop bgm2"), NULL, 0, NULL);
		ALL_Load();
	}

	void choose(int i_place) {
		switch (i_place) {
		case 1:
			places = Places::ks;
			break;
		case 2:
			places = Places::sz;
			break;
		case 3:
			places = Places::play;
			break;
		default:
			break;
		}
	}

public:
	void print_QIZI() {
		Hjiang_2.Draw();
		HOjiang_1.Draw();
		Hju_1.Draw();
		Hju_2.Draw();
		HOju_1.Draw();
		HOju_2.Draw();
		Hma_1.Draw();
		Hma_2.Draw();
		HOma_1.Draw();
		HOma_2.Draw();
		Hxiang_1.Draw();
		Hxiang_2.Draw();
		HOxiang_1.Draw();
		HOxiang_2.Draw();
		Hshi_1.Draw();
		Hshi_2.Draw();
		HOshi_1.Draw();
		HOshi_2.Draw();
		Hpao_1.Draw();
		Hpao_2.Draw();
		HOpao_1.Draw();
		HOpao_2.Draw();

		Hbing_1.Draw();
		Hbing_2.Draw();
		Hbing_3.Draw();
		Hbing_4.Draw();
		Hbing_5.Draw();

		HObing_1.Draw();
		HObing_2.Draw();
		HObing_3.Draw();
		HObing_4.Draw();
		HObing_5.Draw();
	}

	void run() {
		KsButton ks_button(300, 300, ks_normal, ks_dian, 600, 200);
		Shuiyin sy1(qi, 500);
		SZ1Button sz1(50, 500, danren, danren1, 500, 200);
		SZ2Button sz2(750, 500, shuangren, shuangren1, 500, 200);
		TuiChuButton tuichu_1(0, 0, tuichu, tuichu1, 200, 200);
		//////////////////////////////////////////
		

		initgraph(1280, 720);
		BeginBatchDraw();
		while (running) {
			while (peekmessage(&msg)) {

			}
			cleardevice();
			if (places == Places::ks)
			{
				putimage(0, 0, &bg);
				putimage_alpha(300, 0, &title);
				ks_button.Draw();
			}
			else if (places == Places::sz)
			{
				putimage(0, 0, &bg);
				sy1.Draw();
				tuichu_1.Draw();
				sz1.Draw();
				sz2.Draw();
			}
			else if (places == Places::play)
			{
				putimage(0, 0, &playing);
				tuichu_1.Draw();
				// *** *** *** *** ***
				print_QIZI();
			}
			FlushBatchDraw();
		}
		EndBatchDraw();
	}

	bool running = true;
};

#endif // !__MANAGER__