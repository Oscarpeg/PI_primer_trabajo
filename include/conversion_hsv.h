#ifndef CONVERSION_HSV_H
#define CONVERSION_HSV_H

#include <opencv2/opencv.hpp>

using namespace cv;

Mat convertir_a_hsv(const Mat& img_bgr);
Mat hsv_a_bgr(const Mat& img_hsv);
void mostrar_conversion_hsv(const Mat& img_bgr);

#endif
