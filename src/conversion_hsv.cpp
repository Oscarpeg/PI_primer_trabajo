#include "conversion_hsv.h"
#include <iostream>
#include <cmath>
#include <algorithm>

using namespace cv;
using namespace std;

Mat convertir_a_hsv(const Mat& img_bgr) {
    if (img_bgr.empty()) {
        cout << "Error: imagen vacía" << endl;
        return Mat();
    }
    
    int rows = img_bgr.rows;
    int cols = img_bgr.cols;
    
    Mat img_hsv(rows, cols, CV_8UC3);
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Vec3b pixel = img_bgr.at<Vec3b>(i, j);
            
            // Normalizar a [0, 1]
            double b = pixel[0] / 255.0;
            double g = pixel[1] / 255.0;
            double r = pixel[2] / 255.0;
            
            // Calcular Cmax, Cmin, Delta
            double Cmax = max({r, g, b});
            double Cmin = min({r, g, b});
            double delta = Cmax - Cmin;
            
            // Calcular H (Hue)
            double H = 0;
            if (delta != 0) {
                if (Cmax == r) {
                    H = 60 * fmod((g - b) / delta, 6.0);
                } else if (Cmax == g) {
                    H = 60 * ((b - r) / delta + 2);
                } else if (Cmax == b) {
                    H = 60 * ((r - g) / delta + 4);
                }
            }
            if (H < 0) H += 360;
            
            // Calcular S (Saturación)
            double S = (Cmax == 0) ? 0 : (delta / Cmax);
            
            // Calcular V (Valor)
            double V = Cmax;
            
            // Convertir a rangos OpenCV
            uchar H_opencv = H / 2;        // [0, 180]
            uchar S_opencv = S * 255;      // [0, 255]
            uchar V_opencv = V * 255;      // [0, 255]
            
            img_hsv.at<Vec3b>(i, j) = Vec3b(H_opencv, S_opencv, V_opencv);
        }
    }
    
    return img_hsv;
}

Mat hsv_a_bgr(const Mat& img_hsv) {
    if (img_hsv.empty()) {
        cout << "Error: imagen vacía" << endl;
        return Mat();
    }
    
    int rows = img_hsv.rows;
    int cols = img_hsv.cols;
    
    Mat img_bgr(rows, cols, CV_8UC3);
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Vec3b pixel = img_hsv.at<Vec3b>(i, j);
            
            // Desnormalizar
            double H = pixel[0] * 2.0;
            double S = pixel[1] / 255.0;
            double V = pixel[2] / 255.0;
            
            double C = V * S;
            double X = C * (1 - fabs(fmod(H / 60.0, 2) - 1));
            double m = V - C;
            
            double r_prima, g_prima, b_prima;
            
            if (H >= 0 && H < 60) {
                r_prima = C; g_prima = X; b_prima = 0;
            } else if (H >= 60 && H < 120) {
                r_prima = X; g_prima = C; b_prima = 0;
            } else if (H >= 120 && H < 180) {
                r_prima = 0; g_prima = C; b_prima = X;
            } else if (H >= 180 && H < 240) {
                r_prima = 0; g_prima = X; b_prima = C;
            } else if (H >= 240 && H < 300) {
                r_prima = X; g_prima = 0; b_prima = C;
            } else {
                r_prima = C; g_prima = 0; b_prima = X;
            }
            
            uchar R = (r_prima + m) * 255;
            uchar G = (g_prima + m) * 255;
            uchar B = (b_prima + m) * 255;
            
            img_bgr.at<Vec3b>(i, j) = Vec3b(B, G, R);
        }
    }
    
    return img_bgr;
}

void mostrar_conversion_hsv(const Mat& img_bgr) {
    Mat img_hsv = convertir_a_hsv(img_bgr);
    
    if (img_hsv.empty()) {
        return;
    }
    
    // Separar canales manualmente
    Mat canal_H(img_hsv.rows, img_hsv.cols, CV_8UC1);
    Mat canal_S(img_hsv.rows, img_hsv.cols, CV_8UC1);
    Mat canal_V(img_hsv.rows, img_hsv.cols, CV_8UC1);
    
    for (int i = 0; i < img_hsv.rows; i++) {
        for (int j = 0; j < img_hsv.cols; j++) {
            Vec3b pixel = img_hsv.at<Vec3b>(i, j);
            canal_H.at<uchar>(i, j) = pixel[0];
            canal_S.at<uchar>(i, j) = pixel[1];
            canal_V.at<uchar>(i, j) = pixel[2];
        }
    }
    
    Mat img_reconstruida = hsv_a_bgr(img_hsv);
    
    imshow("Original BGR", img_bgr);
    imshow("HSV Completo", img_hsv);
    imshow("Canal H (Matiz)", canal_H);
    imshow("Canal S (Saturación)", canal_S);
    imshow("Canal V (Valor)", canal_V);
    imshow("Reconstruida desde HSV", img_reconstruida);
    
    cout << "Conversión a HSV completada." << endl;
    cout << "Presiona cualquier tecla para continuar..." << endl;
    
    waitKey(0);
    destroyAllWindows();
}