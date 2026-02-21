#include "conversion_gris.h"
#include <iostream>

using namespace cv;
using namespace std;

Mat convertir_a_gris(const Mat& img_bgr) {
    if (img_bgr.empty()) {
        cout << "Error: imagen vacía" << endl;
        return Mat();
    }
    
    int rows = img_bgr.rows;
    int cols = img_bgr.cols;
    
    Mat img_gris(rows, cols, CV_8UC1);
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Vec3b pixel = img_bgr.at<Vec3b>(i, j);
            
            // Fórmula ponderada
            uchar gris = 0.114 * pixel[0] +  // B
                        0.587 * pixel[1] +  // G
                        0.299 * pixel[2];   // R
            
            img_gris.at<uchar>(i, j) = gris;
        }
    }
    
    return img_gris;
}

void mostrar_conversion_gris(const Mat& img_bgr) {
    Mat img_gris = convertir_a_gris(img_bgr);
    
    if (img_gris.empty()) {
        return;
    }
    
    imshow("Original BGR", img_bgr);
    imshow("Escala de Grises", img_gris);
    
    cout << "Conversión a escala de grises completada." << endl;
    cout << "Presiona cualquier tecla para continuar..." << endl;
    
    waitKey(0);
    destroyAllWindows();
}