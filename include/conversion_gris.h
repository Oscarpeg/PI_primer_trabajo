#ifndef CONVERSION_GRIS_H
#define CONVERSION_GRIS_H

#include <opencv2/opencv.hpp>

using namespace cv;

Mat convertir_a_gris(const Mat& img_bgr);
void mostrar_conversion_gris(const Mat& img_bgr);

#endif