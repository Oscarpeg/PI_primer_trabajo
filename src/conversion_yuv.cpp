#include "conversion_yuv.h"
#include <iostream>

using namespace cv;
using namespace std;

Mat convertir_a_yuv(const Mat& img_bgr) {
    if (img_bgr.empty()) {
        cout << "Error: imagen vacía" << endl;
        return Mat();
    }
    
    int rows = img_bgr.rows;
    int cols = img_bgr.cols;
    
    Mat img_yuv(rows, cols, CV_8UC3);
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Vec3b pixel = img_bgr.at<Vec3b>(i, j);
            
            double B = pixel[0];
            double G = pixel[1];
            double R = pixel[2];
            
            // Fórmulas BGR -> YUV
            double Y = 0.299 * R + 0.587 * G + 0.114 * B;
            double U = 0.492 * (B - Y) + 128;
            double V = 0.877 * (R - Y) + 128;
            
            uchar Y_val = saturate_cast<uchar>(Y);
            uchar U_val = saturate_cast<uchar>(U);
            uchar V_val = saturate_cast<uchar>(V);
            
            img_yuv.at<Vec3b>(i, j) = Vec3b(Y_val, U_val, V_val);
        }
    }
    
    return img_yuv;
}

Mat yuv_a_bgr(const Mat& img_yuv) {
    if (img_yuv.empty()) {
        cout << "Error: imagen vacía" << endl;
        return Mat();
    }
    
    int rows = img_yuv.rows;
    int cols = img_yuv.cols;
    
    Mat img_bgr(rows, cols, CV_8UC3);
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Vec3b pixel = img_yuv.at<Vec3b>(i, j);
            
            double Y = pixel[0];
            double U = pixel[1] - 128;
            double V = pixel[2] - 128;
            
            // Fórmulas YUV -> BGR
            double R = Y + 1.140 * V;
            double G = Y - 0.395 * U - 0.581 * V;
            double B = Y + 2.032 * U;
            
            uchar R_val = saturate_cast<uchar>(R);
            uchar G_val = saturate_cast<uchar>(G);
            uchar B_val = saturate_cast<uchar>(B);
            
            img_bgr.at<Vec3b>(i, j) = Vec3b(B_val, G_val, R_val);
        }
    }
    
    return img_bgr;
}

void mostrar_conversion_yuv(const Mat& img_bgr) {
    Mat img_yuv = convertir_a_yuv(img_bgr);
    
    if (img_yuv.empty()) {
        return;
    }
    
    // Separar canales manualmente
    Mat canal_Y(img_yuv.rows, img_yuv.cols, CV_8UC1);
    Mat canal_U(img_yuv.rows, img_yuv.cols, CV_8UC1);
    Mat canal_V(img_yuv.rows, img_yuv.cols, CV_8UC1);
    
    for (int i = 0; i < img_yuv.rows; i++) {
        for (int j = 0; j < img_yuv.cols; j++) {
            Vec3b pixel = img_yuv.at<Vec3b>(i, j);
            canal_Y.at<uchar>(i, j) = pixel[0];
            canal_U.at<uchar>(i, j) = pixel[1];
            canal_V.at<uchar>(i, j) = pixel[2];
        }
    }
    
    Mat img_reconstruida = yuv_a_bgr(img_yuv);
    
    imshow("Original BGR", img_bgr);
    imshow("YUV Completo", img_yuv);
    imshow("Canal Y (Luminancia)", canal_Y);
    imshow("Canal U (Cb)", canal_U);
    imshow("Canal V (Cr)", canal_V);
    imshow("Reconstruida desde YUV", img_reconstruida);
    
    cout << "Conversión a YUV completada." << endl;
    cout << "Presiona cualquier tecla para continuar..." << endl;
    
    waitKey(0);
    destroyAllWindows();
}