#include "game.h"

typedef enum DemoMode {
	DEMO_MENU,
	DEMO_LOADING,
	DEMO_RPG
} DemoMode;

static DemoMode demo_mode = DEMO_MENU;
static int loading_frames = 0;

static void demo_menu_update(void) {
	if((pad & PADLcross) && !(opad & PADLcross)) {
		loading_frames = 0;
		demo_mode = DEMO_LOADING;
	}
}

static void demo_menu_draw(void) {
	FntPrint("\n\n\n\n\n\n");
	FntPrint("             PSY-Q DEMO DISC\n\n");
	FntPrint("               SELECT A GAME\n\n\n");
	FntPrint("          > demo\n\n");
	FntPrint("\n\n\n               X: START\n");
}

static void demo_loading_draw(void) {
	FntPrint("\n\n\n\n\n\n\n\n\n\n\n\n");
	FntPrint("               LOADING...\n");
}

/* Called after presentation: both buffers must contain the loading screen. */
static void demo_loading_update(void) {
	loading_frames++;
	if(loading_frames < 2) return;
	DrawSync(0);
	game_load();
	demo_mode = DEMO_RPG;
}

int main() {
	psInit();

	while(1) {
		psClear();
		if(demo_mode == DEMO_MENU) {
			demo_menu_update();
			if(demo_mode == DEMO_LOADING) demo_loading_draw();
			else demo_menu_draw();
		} else if(demo_mode == DEMO_LOADING) {
			demo_loading_draw();
		} else if(demo_mode == DEMO_RPG) {
			if(scene.status == SCENE_LOAD && DSR_callback_id == 0){
				scene.load_callback();
				scene.status = SCENE_READY;
			}
			if(scene.status == SCENE_READY){
				game_update();
				game_draw();
			}
		}

		psDisplay();
		if(demo_mode == DEMO_LOADING) demo_loading_update();
	}

	return 0;
}
