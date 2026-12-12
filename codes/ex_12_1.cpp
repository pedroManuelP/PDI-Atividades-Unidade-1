#include <iostream>
#include <opencv2/opencv.hpp>

int main(int argc, char* argv[]){
    cv::Mat image;
    cv::Mat grayImage;
    cv::Mat equalizedImage;

    // Dimensões efetivas do vídeo.
    int width, height;

    cv::VideoCapture cap;
    int key;

    // Abre a primeira câmera disponível usando o backend DirectShow no Windows.
    cap.open(0, cv::CAP_DSHOW);
    if(!cap.isOpened()){
        std::cout << "cameras indisponiveis";
        return -1;
    }

    // Solicita uma resolução para os frames capturados.
    cap.set(cv::CAP_PROP_FRAME_WIDTH, 1280);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 960);  

    // Lê e exibe a resolução realmente aceita pela câmera.
    width = cap.get(cv::CAP_PROP_FRAME_WIDTH);
    height = cap.get(cv::CAP_PROP_FRAME_HEIGHT);

    std::cout << "largura = " << width << std::endl;
    std::cout << "altura  = " << height << std::endl;

    cv::namedWindow("Escala de cinza", cv::WINDOW_KEEPRATIO);
    cv::namedWindow("Histograma equalizado", cv::WINDOW_KEEPRATIO);

    // Processa continuamente os frames até a tecla ESC ser pressionada.
    while(1){
        cap >> image;
        if(image.empty()) break;

        cv::cvtColor(image, grayImage, cv::COLOR_BGR2GRAY);
        cv::equalizeHist(grayImage, equalizedImage);

        cv::imshow("Escala de cinza", grayImage);
        cv::imshow("Histograma equalizado", equalizedImage);
        key = cv::waitKey(30);
        if(key == 27) break;
    }
    return 0;
}