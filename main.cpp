#include <opencv2/opencv.hpp>
#include <iostream>
#include "conversion_gris.h"
#include "conversion_yuv.h"
#include "conversion_hsv.h"

using namespace cv;
using namespace std;

void mostrar_menu() {
    cout << "\n========================================" << endl;
    cout << "  PROCESAMIENTO DE IMÁGENES - OPENCV" << endl;
    cout << "========================================" << endl;
    cout << "1. Conversión a Escala de Grises" << endl;
    cout << "2. Conversión a YUV" << endl;
    cout << "3. Conversión a HSV" << endl;
    cout << "4. Mostrar todas las conversiones" << endl;
    cout << "0. Salir" << endl;
    cout << "========================================" << endl;
    cout << "Seleccione una opción: ";
}

int main(int argc, char** argv) {
    string ruta_imagen = "imagen.jpg";
    
    if (argc > 1) {
        ruta_imagen = argv[1];
    }
    
    Mat img = imread(ruta_imagen);
    
    if (img.empty()) {
        cout << "Error: No se pudo cargar la imagen '" << ruta_imagen << "'" << endl;
        cout << "Uso: ./procesamiento [ruta_imagen]" << endl;
        return -1;
    }
    
    cout << "Imagen cargada exitosamente!" << endl;
    cout << "Dimensiones: " << img.cols << "x" << img.rows << endl;
    
    int opcion;
    
    do {
        mostrar_menu();
        cin >> opcion;
        
        switch(opcion) {
            case 1:
                cout << "\n--- Conversión a Escala de Grises ---" << endl;
                mostrar_conversion_gris(img);
                break;
                
            case 2:
                cout << "\n--- Conversión a YUV ---" << endl;
                mostrar_conversion_yuv(img);
                break;
                
            case 3:
                cout << "\n--- Conversión a HSV ---" << endl;
                mostrar_conversion_hsv(img);
                break;
                
            case 4:
                cout << "\n--- Todas las Conversiones ---" << endl;
                mostrar_conversion_gris(img);
                mostrar_conversion_yuv(img);
                mostrar_conversion_hsv(img);
                break;
                
            case 0:
                cout << "Saliendo del programa..." << endl;
                break;
                
            default:
                cout << "Opción inválida. Intente de nuevo." << endl;
        }
        
    } while(opcion != 0);
    
    return 0;
}