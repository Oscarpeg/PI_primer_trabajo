# Proyecto de Procesamiento de Imágenes con OpenCV

## Descripción
Este proyecto implementa conversiones de espacios de color de forma manual usando OpenCV:
- **Escala de Grises**: Conversión ponderada RGB → Gris
- **YUV**: Separación de luminancia y crominancia
- **HSV**: Representación por matiz, saturación y valor

## Autor
[Tu Nombre]

## Fecha
Febrero 2026

## Estructura del Proyecto
```
ProcesamientoImagenes/
├── build/                 # Archivos de compilación
├── src/                   # Código fuente (.cpp)
├── include/               # Headers (.h)
├── CMakeLists.txt         # Configuración de CMake
├── main.cpp               # Programa principal
└── README.md              # Este archivo
```

## Requisitos
- C++11 o superior
- OpenCV 4.x
- CMake 3.10 o superior

## Compilación
```bash
cd build
cmake ..
make
```

## Uso
```bash
./procesamiento              # Usa imagen.jpg por defecto
./procesamiento foto.png     # Usa una imagen específica
```

## Funcionalidades
1. Conversión a Escala de Grises
2. Conversión a YUV (con canales separados)
3. Conversión a HSV (con canales separados)
4. Visualización de todas las conversiones