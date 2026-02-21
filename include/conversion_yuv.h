#ifndef CONVERSION_YUV_H
#define CONVERSION_YUV_H

#include <opencv2/opencv.hpp>

using namespace cv;

Mat convertir_a_yuv(const Mat& img_bgr);
Mat yuv_a_bgr(const Mat& img_yuv);
void mostrar_conversion_yuv(const Mat& img_bgr);

#endif