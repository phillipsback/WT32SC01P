#include <WT32SC01P.h>
#include "ArialUni12.c"

void btn_event_cb(lv_event_t* e){
  lv_event_code_t code = lv_event_get_code(e);
  lv_obj_t * btn = lv_event_get_target(e);
  if(code == LV_EVENT_CLICKED) {
    static uint8_t cnt = 0;
    cnt++;

    /*Get the first child of the button which is the label and change its text*/
    lv_obj_t * label = lv_obj_get_child(btn, 0);
    lv_obj_set_style_text_font(label, &ArialUni12, 0);
    lv_label_set_text_fmt(label, "按鍵: %d", cnt);
  }
}

void ui_Screen_init(void)
{
    lv_obj_t *ui_Btn = lv_btn_create(lv_scr_act());
      lv_obj_set_pos(ui_Btn, 10, 10);
      lv_obj_set_size(ui_Btn, 120, 50);
      lv_obj_add_event_cb(ui_Btn, 
                          btn_event_cb, 
                          LV_EVENT_ALL, 
                          NULL);
      lv_obj_t *ui_BtnText = lv_label_create(ui_Btn);
        lv_label_set_text(ui_BtnText, "Button");
        lv_obj_center(ui_BtnText);
}


void ui_init(void){
    lv_disp_t*  Screen = lv_disp_get_default();                                       //顯示器
    lv_theme_t* theme  = lv_theme_default_init(Screen,                                //配色主題
                                               lv_palette_main(LV_PALETTE_BLUE), 
                                               lv_palette_main(LV_PALETTE_RED),
                                               false, 
                                               LV_FONT_DEFAULT);
    lv_disp_set_theme(Screen, theme);                                                 //設置主題
    ui_Screen_init();                                                                 //設置UI
    lv_scr_load(lv_scr_act());                                                        //載入目前螢幕
}

void setup() {
  M5.begin(Base_Mode|LVGL_ON);
  ui_init();
}

void loop() {
  lv_timer_handler();
  delay(5);
}
