#include "image_provider.h"

TfLiteStatus GetImage(int image_width, int image_height, int channels, int8_t* image_data, uint8_t origin_imagedata[272][480][2]) {

  int8_t image_data_model[56][56][3];
  int32_t index = 0;

  for (int i = 0; i < 56; i++) {
    for (int j = 0; j < 56; j++) {
        int x = (image_width / 56) * i;
        int y = (image_height / 56) * j;
        image_data_model[i][j][0] = (RGB565_GET_B_BYTE(origin_imagedata[x][y][0]) - 128);
        image_data_model[i][j][1] = (RGB565_GET_G_BYTE(origin_imagedata[x][y][0], origin_imagedata[x][y][1]) - 128);
        image_data_model[i][j][2] = (RGB565_GET_R_BYTE(origin_imagedata[x][y][1]) - 128);
        image_data[index++] =	image_data_model[i][j][0];
        image_data[index++] =	image_data_model[i][j][1];
        image_data[index++] =	image_data_model[i][j][2];
    }
  }
  return kTfLiteOk;
}
