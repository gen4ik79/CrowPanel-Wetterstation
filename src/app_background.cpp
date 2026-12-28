#include "app_background.h"



bool hasExtension(const char* filename, const char* ext) {
  const char* dot = strrchr(filename, '.');
  if (!dot || dot == filename) {
    return false; // kein Punkt oder versteckte Datei wie ".gitignore"
  }
  return strcasecmp(dot, ext) == 0;
}

//extern QueueHandle_t Pictures_Queue;
void printDirectory(File dir, int numTabs) {
  while (true) {
    File entry = dir.openNextFile();
    if (!entry) {
      break;
    }
    for (int i = 0; i < numTabs; i++) {
      Serial.print('\t');
    }
    Serial.print(entry.name());
    
    if (entry.isDirectory()) {
      Serial.println("/");
      printDirectory(entry, numTabs + 1);
    } else {
      Serial.print("\t\t");
      Serial.println(entry.size(), DEC);
    }
    entry.close();
  }
}

void anf(void)
{
    File root = SD.open("/");
  printDirectory(root, 0);
  root.close();
}

static uint16_t readLE16(const uint8_t *p) {
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

static uint32_t readLE32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

bool loadBmp565ToPsram(const char *path, lv_image_dsc_t *dsc,uint8_t *psramBuf) {
    if (!psramFound()) return false;

    File f = SD.open(path, FILE_READ);
    if (!f) return false;
    
    // 54 Byte Standard-Header + 12 Byte Bitfeld-Masken (R, G, B)
    uint8_t hdr[66];
    size_t got = f.read(hdr, sizeof(hdr));
    if (got < 54 || readLE16(hdr) != 0x4D42) {
        f.close();
        Serial.print("File read error");
        Serial.println(path);
        return false;
    }

    uint32_t pixelOffset = readLE32(hdr + 10);
    int32_t  w           = (int32_t)readLE32(hdr + 18);
    int32_t  hRaw        = (int32_t)readLE32(hdr + 22);
    uint16_t planes      = readLE16(hdr + 26);
    uint16_t bpp         = readLE16(hdr + 28);
    uint32_t compression = readLE32(hdr + 30);

    if (planes != 1 || bpp != 16 || compression != 3 || got < 66 || w <= 0 || hRaw == 0) {
        f.close();
        Serial.print("File format error");
        Serial.println(path);
        return false;
    }

    // Echte RGB565-Masken verifizieren (grenzt RGB565 von RGB555 ab)
    uint32_t rMask = readLE32(hdr + 54);
    uint32_t gMask = readLE32(hdr + 58);
    uint32_t bMask = readLE32(hdr + 62);
    if (rMask != 0xF800U || gMask != 0x07E0U || bMask != 0x001FU) {
        f.close();
        Serial.print("File bitmask error");
        Serial.println(path);
        return false;
    }

    bool topDown       = (hRaw < 0);
    uint32_t h         = (uint32_t)(topDown ? -hRaw : hRaw);
    uint32_t dstStride = (uint32_t)w * 2U;
    uint32_t srcStride = (dstStride + 3U) & ~3U;
    size_t   dataSize  = (size_t)dstStride * h;

    //uint8_t *psramBuf = (uint8_t *)heap_caps_malloc(dataSize, MALLOC_CAP_SPIRAM);
    if (!psramBuf) {
        f.close();
        Serial.print("psram error");
        Serial.println(path);
        return false;
    }

    f.seek(pixelOffset);

    // Schnellster Pfad: Top-Down-BMP ohne Zeilen-Padding in einem Rutsch lesen
    if (topDown && srcStride == dstStride) {
        bool ok = (f.read(psramBuf, dataSize) == dataSize);
        f.close();
        if (!ok) {
            heap_caps_free(psramBuf);
            Serial.print("File read data error");
            Serial.println(path);
            return false;
        }
    } else {
        uint32_t rowsPerChunk = max<uint32_t>(1, 32768U / srcStride);
        if (rowsPerChunk > h) rowsPerChunk = h;
        uint8_t *sramChunk = (uint8_t *)heap_caps_malloc((size_t)rowsPerChunk * srcStride,
                                                         MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        if (!sramChunk) {
            heap_caps_free(psramBuf);
            f.close();
            Serial.print("File sramChunk error");
            Serial.println(path);
            return false;
        }

        uint32_t row = 0;
        while (row < h) {
            uint32_t batch  = min(rowsPerChunk, h - row);
            size_t   toRead = (size_t)batch * srcStride;
            if (f.read(sramChunk, toRead) != toRead) {
                heap_caps_free(sramChunk);
                heap_caps_free(psramBuf);
                f.close();
                Serial.print("File read chuk error");
                Serial.println(path);
                return false;
            }
            for (uint32_t r = 0; r < batch; r++) {
                uint32_t dstY = topDown ? (row + r) : (h - 1 - (row + r));
                memcpy(psramBuf + (size_t)dstY * dstStride,
                       sramChunk + (size_t)r * srcStride,
                       dstStride);
            }
            row += batch;
        }
        heap_caps_free(sramChunk);
        f.close();
    }

    memset(dsc, 0, sizeof(*dsc));
    dsc->header.magic  = LV_IMAGE_HEADER_MAGIC;
    dsc->header.cf     = LV_COLOR_FORMAT_RGB565;
    dsc->header.w      = (uint32_t)w;
    dsc->header.h      = h;
    dsc->header.stride = dstStride;
    dsc->data_size     = dataSize;
    dsc->data          = psramBuf;
    return true;
}

void freeBmpPsram(lv_image_dsc_t *dsc) {
    if (dsc && dsc->data) {
        heap_caps_free((void *)dsc->data);
        dsc->data = nullptr;
        dsc->data_size = 0;
    }
}




static void loadbmp_task(void *param)
{
    (void)param;
    lv_image_dsc_t pic1;
    lv_image_dsc_t pic2;
    uint8_t *psramBuf1 = (uint8_t *)heap_caps_malloc(2*800*480, MALLOC_CAP_SPIRAM);
    uint8_t *psramBuf2 = (uint8_t *)heap_caps_malloc(2*800*480, MALLOC_CAP_SPIRAM);
    char buff[100];
    uint8_t bild_nummer=1;
    //sprintf(buff,"/wallpaper/wallpaper%i.bmp",bild_nummer);
    static lv_style_t style_img_background;
    static lv_obj_t * img_background ;//= lv_image_create(lv_screen_active());
    lv_lock();
    // Styles style_img_background
    lv_style_init(&style_img_background);
    lv_style_set_bg_opa(&style_img_background, LV_OPA_100);//LV_OPA_TRANSP  LV_OPA_10
    lv_style_set_bg_color(&style_img_background, lv_color_hex(0x000000));
    lv_style_set_radius(&style_img_background, 0);
    lv_style_set_pad_hor(&style_img_background, 0);
    lv_style_set_pad_ver(&style_img_background, 0);
    lv_style_set_text_color(&style_img_background, lv_color_hex(0xffffff));
    lv_style_set_text_font(&style_img_background, &lv_font_montserrat_20);
    lv_style_set_text_align(&style_img_background, LV_TEXT_ALIGN_CENTER);


    img_background = lv_image_create(lv_screen_active());
    lv_obj_add_style(img_background, &style_img_background, 0);
    lv_obj_set_pos(img_background, 0, 0);
    lv_obj_set_size(img_background, 800, 480);
    //lv_image_set_src(img_background, &wallpaper);

    lv_unlock();
    
    File bilder_path = SD.open("/wallpaper/");
    if(!bilder_path)
    {
        Serial.println("Error Open Path /wallpaper");
        while(1);
    }
    
    uint8_t stat=0;
    File anfang;
  for (;;) 
  {
    anfang = bilder_path.openNextFile();
    if (anfang) 
    {
       sprintf(buff,"/wallpaper/%s",anfang.name());
        Serial.println(buff);
        if(!anfang.isDirectory() && hasExtension(anfang.name(),".bmp"))
        {
            
            if(stat==0)
            {
                
                if(loadBmp565ToPsram(buff, &pic1,psramBuf1)) 
                {
                    
                    stat=1;
                    lv_lock();
                    lv_image_set_src(img_background, &pic1);
                    lv_unlock();
                    //vTaskDelay(pdMS_TO_TICKS(1 * 60 * 1000));
                }
            }
            else
            {
                
                if(loadBmp565ToPsram(buff, &pic2,psramBuf2)) 
                {
                    //Serial.println(anfang.name());
                    stat=0;
                    lv_lock();
                    lv_image_set_src(img_background, &pic2);
                    lv_unlock();
                    //vTaskDelay(pdMS_TO_TICKS(1 * 60 * 1000));
                }
            }
        }
        anfang.close();
    }
    else
    {
        bilder_path.rewindDirectory();
    }
    
    
    vTaskDelay(pdMS_TO_TICKS(100));

  }

}


void load_bmptask(void)
{

    xTaskCreatePinnedToCore(
      loadbmp_task,
      "loadbmp_task",
      loadbmp_task_StackDepth,
      nullptr,
      3,
      nullptr,
      1 // Core 0; leave Core 1 free for Arduino loop() if needed
  );
  
}




// lv_lock();
    // //lv_image_set_src(img_background, &pic2);
    // lv_unlock();

// sprintf(buff,"/wallpaper/wallpaper%i.bmp",bild_nummer);
    // // Serial.print("File Load ");
    // // Serial.println(buff);
    // loadBmp565ToPsram(buff, &pic1,psramBuf1);
    // // Serial.print("File Load Ok ");
    // // Serial.println(buff);
    // bild_nummer++;
    // if(bild_nummer>40)bild_nummer=1;
    // // Bckground image
    // lv_lock();
    // lv_image_set_src(img_background, &pic1);
    // lv_unlock();
    // //xQueueSend(Pictures_Queue, &pic1, portMAX_DELAY);

    // vTaskDelay(pdMS_TO_TICKS(5 * 60 * 1000));

    // sprintf(buff,"/wallpaper/wallpaper%i.bmp",bild_nummer);
    // // Serial.print("File Load ");
    // // Serial.println(buff);
    // loadBmp565ToPsram(buff, &pic2,psramBuf2);
    // // Serial.print("File Load Ok ");
    // // Serial.println(buff);
    // bild_nummer++;
    // if(bild_nummer>40)bild_nummer=1;