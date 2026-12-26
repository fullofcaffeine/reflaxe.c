#include <stdio.h>

#include "raygui.h"

/* Draw one list frame. Button 1 means a new left press, 0 a released button. */
static int list_frame(Vector2 point, int button, int *scroll, int *active) {
  AutomationEvent move = {0, 7, {(int)point.x, (int)point.y, 0, 0}};
  AutomationEvent press = {0, (button != 0) ? 6u : 5u, {MOUSE_BUTTON_LEFT, 0, 0, 0}};
  PlayAutomationEvent(move);
  PlayAutomationEvent(press);
  BeginDrawing();
  int result = GuiListView((Rectangle){10, 10, 200, 200}, "first;second;third", scroll, active);
  EndDrawing();
  return result;
}

/* Draw one button frame while a finger is down or up at a fixed place. */
static int button_frame(Rectangle place, bool down) {
  AutomationEvent move = {0, 7, {60, 60, 0, 0}};
  AutomationEvent touch = {0, down ? 15u : 14u, {0, 0, 0, 0}};
  PlayAutomationEvent(move);
  PlayAutomationEvent(touch);
  BeginDrawing();
  int result = GuiButton(place, "delete");
  EndDrawing();
  return result;
}

/*
 * Prove why the editor stops the end of a press after its picture changed.
 *
 * A button works at the release, also when it came under the pointer during the
 * press. A lock in the release frame prevents that. The memory build never
 * reports the release of a mouse button, so this check uses a finger; raygui
 * reads both in the same way.
 */
static int check_moved_button(void) {
  const Rectangle elsewhere = {200, 150, 80, 30};
  const Rectangle below = {20, 40, 80, 40};
  if (button_frame(elsewhere, true) != RESULT_NONE) return 15;
  if (button_frame(below, false) != RESULT_PRESSED) return 16;
  if (button_frame(elsewhere, true) != RESULT_NONE) return 17;
  GuiLock();
  int locked = button_frame(below, false);
  GuiUnlock();
  return (locked == RESULT_NONE) ? 0 : 18;
}

/*
 * Click real list rows and pin what the application must ask for.
 *
 * A list is not a button: it reports a click as RESULT_CHANGED (2), never as
 * RESULT_PRESSED (1). A click on the marked row removes the mark. Caxecraft's
 * World List relies on both facts.
 */
static int check_list_clicks(void) {
  SetTraceLogLevel(LOG_WARNING);
  SetConfigFlags(FLAG_WINDOW_HIDDEN);
  InitWindow(320, 240, "raygui list check");
  GuiLoadStyleDefault();
  GuiSetState(STATE_NORMAL);
  int row = GuiGetStyle(LISTVIEW, LIST_ITEMS_HEIGHT) + GuiGetStyle(LISTVIEW, LIST_ITEMS_SPACING);
  Vector2 second = {60, (float)(10 + row + row / 2)};
  int scroll = 0;
  int active = -1;
  int failure = 0;
  if ((list_frame(second, 0, &scroll, &active) != RESULT_NONE) || (active != -1)) failure = 11;
  else if ((list_frame(second, 1, &scroll, &active) != RESULT_CHANGED) || (active != 1)) failure = 12;
  else if ((list_frame(second, 0, &scroll, &active) != RESULT_NONE) || (active != 1)) failure = 13;
  else if ((list_frame(second, 1, &scroll, &active) != RESULT_CHANGED) || (active != -1)) failure = 14;
  if (failure == 0) failure = check_moved_button();
  CloseWindow();
  return failure;
}

/*
 * Independent C consumer for the selected raygui ABI.
 *
 * This file is handwritten on purpose: it checks that the generated Haxe
 * declarations agree with a real C header and library rather than asking
 * haxe.c to validate its own output. The style checks need no window. The list
 * check opens a hidden one, which is only memory in Raylib's headless build.
 */
int main(void) {
  int (*list_view)(Rectangle, const char *, int *, int *) = &GuiListView;
  int (*text_box)(Rectangle, char *, int, bool) = &GuiTextBox;
  if ((list_view == NULL) || (text_box == NULL)) {
    return 3;
  }
  GuiLoadStyleDefault();
  GuiSetState(STATE_FOCUSED);
  if (GuiGetState() != STATE_FOCUSED) {
    return 1;
  }
  GuiSetStyle(DEFAULT, TEXT_SIZE, 19);
  if (GuiGetStyle(DEFAULT, TEXT_SIZE) != 19) {
    return 2;
  }
  GuiDisable();
  GuiEnable();
  /* A version line must not fall through and overwrite property zero. A final
   * unterminated line must be processed once, and an empty file must return. */
  FILE *style = fopen("style-reader.rgs", "wb");
  if (style == NULL) return 4;
  GuiSetStyle(DEFAULT, BORDER_COLOR_NORMAL, 0x11223344);
  if (fputs("# raygui style\nv 500\np 0 16 0x17", style) == EOF) return 5;
  if (fclose(style) != 0) return 6;
  GuiLoadStyle("style-reader.rgs");
  if ((GuiGetStyle(DEFAULT, BORDER_COLOR_NORMAL) != 0x11223344) ||
      (GuiGetStyle(DEFAULT, TEXT_SIZE) != 23)) return 7;
  style = fopen("style-reader.rgs", "wb");
  if ((style == NULL) || (fclose(style) != 0)) return 8;
  GuiLoadStyle("style-reader.rgs");
  if (GuiGetStyle(DEFAULT, TEXT_SIZE) != 23) return 9;
  if (remove("style-reader.rgs") != 0) return 10;
  int list_failure = check_list_clicks();
  if (list_failure != 0) return list_failure;
  puts("raygui-c-consumer: OK");
  return 0;
}
