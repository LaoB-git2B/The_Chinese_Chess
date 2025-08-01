#include "Manager.h" /*导入头文件 Manager.h */

Manager* root = new Manager;

int main() {
	root->run();
	delete root;/*new出来的给我delete掉！*/
	return 0;
}