/*
 *  music.c  —— 在 Windows 控制台播放一个 mp3/wav 等音频文件
 *  编译（MSVC）:
 *      cl /W4 /utf-8 music.c winmm.lib
 *  编译（MinGW）:
 *      gcc music.c -o music.exe -lwinmm
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>

#ifdef _MSC_VER
 /* 仅在 MSVC 下使用 #pragma comment；GCC/Clang 用 -lwinmm 即可 */
#pragma comment(lib, "winmm.lib")
#endif

/* 播放单个音频文件；播完才返回。成功返回 0，失败返回非 0 */
int play_music(const char* file_path)
{
    /* 1. 文件存在性检查 */
    if (GetFileAttributesA(file_path) == INVALID_FILE_ATTRIBUTES) {
        fprintf(stderr, "文件不存在: %s\n", file_path);
        return 1;
    }

    /* 2. 先关闭可能残留的同名 alias */
    mciSendStringA("close bgm", NULL, 0, NULL);

    /* 3. 构造 open 命令，注意路径可能包含空格，用双引号包围 */
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "open \"%s\" type mpegvideo alias bgm", file_path);

    /* 4. 打开设备 */
    if (mciSendStringA(cmd, NULL, 0, NULL) != 0) {
        fprintf(stderr, "无法打开音频文件: %s\n", file_path);
        return 2;
    }

    /* 5. 播放，直到结束（wait 关键字） */
    if (mciSendStringA("play bgm wait", NULL, 0, NULL) != 0) {
        fprintf(stderr, "播放失败\n");
        mciSendStringA("close bgm", NULL, 0, NULL);
        return 3;
    }

    /* 6. 关闭设备 */
    mciSendStringA("close bgm", NULL, 0, NULL);
    return 0;
}

int main(void)
{
    const char* file = "music.mp3";      /* 相对路径示例 */
    /* const char *file = "C:\\Users\\User\\Music\\sample.mp3"; */

    if (play_music(file) != 0) {
        return EXIT_FAILURE;
    }

    puts("播放完成，按 Enter 键退出...");
    getchar();      /* 跨平台等待按键 */
    return EXIT_SUCCESS;
}
//#include<stdio.h>
//#include<conio.h>
//#include<windows.h>
//#include<Mmsystem.h>
//#pragma comment(lib,"winmm.lib")
//void music(const char* musicPath) {
//    if (!PathFileExistsA(musicPath)) {
//        printf("音乐文件不存在：%s\n", musicPath);
//        return;
//    }
//
//    mciSendString("close bgm", NULL, 0, NULL); // 关闭之前的
//    char cmd[256];
//    snprintf(cmd, sizeof(cmd), "open \"%s\" alias bgm", musicPath);
//    if (mciSendString(cmd, NULL, 0, NULL) != 0) {
//        printf("无法打开音乐文件。\n");
//        return;
//    }
//    mciSendString("play bgm", NULL, 0, NULL);
//}
////void music(const char* music)
////{
////	static int i = 0;
////	char cmd[100] = { 0 };
////	wsprintf(cmd, "open %s alias bgm%d", music, i);
////	MCIERROR ret=mciSendString(cmd, NULL, 0, NULL);
////	if (ret != 0)
////	{
////		char err[100] = { 0 };
////		mciGetErrorString(ret, err, sizeof(err));
////		printf("%s", err);
////	}
////	wsprintf(cmd, "play bgm%d",i);
////	i++;
////}
//int main() {
//	music("C:/Users/user/Desktop/music.mp3");
//	_getch();
//	return 0;
//}
//
//
//
//
//
//
//
//
//
//



























//#define music_background 0
//#define music_up 1
//#define music_down 2
//#define music_title 3
//
////音乐别名和路径
//const wchar_t musicPath[4][2][128] = {
//    L"background",  L"./mus_xpart_a.wav",
//    L"up",        L"./music/up.wav",
//    L"down",       L"./music/down.wav",
//    L"title",       L"./music/title.wav"
//};
//
//
///*
//    播放指定音乐
//    参数:
//        choose: 选择的音乐
//        isRepeat: 是否循环播放
//            1 循环播放
//            0 单次播放
//*/
//void playMusic(int choose, int isRepeat) {
//    wchar_t cmd[MAX_PATH];
//    wsprintf(cmd, L"open %s alias %s type mpegvideo", musicPath[choose][1], musicPath[choose][0]);
//    mciSendString(cmd, 0, NULL, NULL);
//    wsprintf(cmd, isRepeat ? L"play %s repeat from 0" : L"play %s from 0", musicPath[choose][0]);
//    mciSendString(cmd, NULL, 0, NULL);
//    return;
//};
//
///*
//    继续指定音乐
//    参数:
//        choose: 选择的音乐
//        isRepeat: 是否循环播放
//            1 循环播放
//            0 单次播放
//    返回值:
//        调用是否成功
//        1 播放成功
//        0 播放失败
//*/
//void resumeMusic(int choose, int isRepeat) {
//    wchar_t cmd[MAX_PATH];
//    wsprintf(cmd, isRepeat ? L"play %s repeat" : L"play %s", musicPath[choose][0]);
//    mciSendString(cmd, NULL, 0, NULL);
//    return;
//};
//
//
///*
//        暂停播放指定音乐
//        参数:
//                choose: 选择的音乐
//*/
//void pauseMusic(int choose) {
//    wchar_t cmd[MAX_PATH];
//    wsprintf(cmd, L"pause %s", musicPath[choose][0]);
//    mciSendString(cmd, NULL, 0, NULL);
//    return;
//}
//
///*
//        停止播放指定音乐
//        参数:
//                choose: 选择的音乐
//*/
//void stopMusic(int choose) {
//    wchar_t cmd[MAX_PATH];
//    wsprintf(cmd, L"close %s", musicPath[choose][0]);
//    mciSendString(cmd, NULL, 0, NULL);
//    return;
//}
//
///*
//        设置指定音乐的音量
//        参数:
//                choose: 选择的音乐
//                volume: 音量大小(0~1000)
//*/
//void setVolume(int choose, int volume) {
//    wchar_t cmd[MAX_PATH];
//    wsprintf(cmd, L"setaudio %s volume to %d", musicPath[choose][0], volume);
//    mciSendString(cmd, NULL, 0, NULL);
//    return;
//}
//
//
//
//int main() {
//    playMusic(music_background, 1);
//    _getch();
//    return 0;
//}
//
//
