#include "WT32SC01P.h"

WT32SC01P::WT32SC01P() {
}

WT32SC01P::~WT32SC01P() {
}
uint16_t screenWidth;
uint16_t screenHeight;

static lv_disp_draw_buf_t draw_buf;
static lv_color_t* buf;

void Disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
  uint32_t w = (area->x2 - area->x1 + 1);
  uint32_t h = (area->y2 - area->y1 + 1);
  //M5.Lcd.pushImage(area->x1, area->y1, w, h, &color_p->full);
  M5.Lcd.startWrite();
  M5.Lcd.setAddrWindow(area->x1, area->y1, w, h);
  M5.Lcd.writePixels((lgfx::rgb565_t *)&color_p->full, w * h);
  M5.Lcd.endWrite();
  lv_disp_flush_ready(disp);
}

void Touch_read(lv_indev_drv_t *indev_driver, lv_indev_data_t *data) {
    M5.update();
    if (!M5.touch.istouched) { data->state = LV_INDEV_STATE_REL; }
    else {
      data->state = LV_INDEV_STATE_PR;
      data->point.x = M5.touch.X;
      data->point.y = M5.touch.Y;
    }
}

void WT32SC01P::lv_setup(){

  screenWidth = Lcd.width();
  screenHeight = Lcd.height();
  buf = (lv_color_t*)malloc(sizeof(lv_color_t)* screenWidth * screenHeight / 10);
  
  lv_init();
  lv_disp_draw_buf_init(&draw_buf, buf, NULL, screenWidth * screenHeight / 10);  

  /*Initialize the display*/
  static lv_disp_drv_t disp_drv;                  // 顯示驅動器
  lv_disp_drv_init(&disp_drv);                    // 初始化
  disp_drv.hor_res = screenWidth;                 // 設置驅動器寬度
  disp_drv.ver_res = screenHeight;                // 設置驅動器高度
  disp_drv.flush_cb = Disp_flush;              // 設置顯示的回呼函數
  disp_drv.draw_buf = &draw_buf;                  // 設置緩衝記憶體
  lv_disp_drv_register(&disp_drv);                // 註冊驅動器

  /*Initialize the input device driver*/
  static lv_indev_drv_t indev_drv;                // 輸入驅動器 (觸控屏)
  lv_indev_drv_init(&indev_drv);                  // 初始化
  indev_drv.type = LV_INDEV_TYPE_POINTER;         // 類別:指向器 
  indev_drv.read_cb = Touch_read;              // 讀取回呼: 觸控
  lv_indev_drv_register(&indev_drv);              // 註冊輸入驅動器
}

void WT32SC01P::begin(uint8_t M5Mode){
	INITMODE Mode;
	Mode.Value = M5Mode;

    if (Mode.Serial) {
        Serial.begin(115200);
        Serial.flush();
        delay(1200);
        Serial.println("WT32SC01P initializing...OK");
    }
	
    // I2C init
    if (Mode.I2C) {
        Wire.begin(6, 5);
    }
	
    if (Mode.LCD) {
        Lcd.init();
        M5.Lcd.setRotation(1);
		
        Lcd.setCursor(1, 2);
    }

	if (Mode.LVGL) {
		lv_setup();
	}


    // TF Card
    if (Mode.SD == true) {
		SPI.begin(SD_CLK, SD_MISO, SD_MOSI, SD_CS);
		if (!SD.begin(SD_CS)) {
			Serial.println("Card Mount Failed");
			return;
		}
	}

}

void WT32SC01P::update() {
	touch.istouched = Lcd.getTouch(&touch.X, &touch.Y);
}

WT32SC01P M5;
