#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;

int main(int argc, char* argv[]){
    cv::Mat image;
    int p1[2]; int p2[2];

    image = cv::imread(argv[1], cv::IMREAD_GRAYSCALE);
    if(!image.data){
        std::cout << "Falha em carregar a imagem!" << std::endl;
    }
    std::cout << "Dimensões da imagem: " << image.cols << 'x' << image.rows << std::endl;

    cout << "Coordenada do ponto 1: "; cin >> p1[0] >> p1[1];
    cout << "P1 = (" << p1[0] << ',' << p1[1] << ')' << endl;
    cout << "Coordenada do ponto 2: "; cin >> p2[0] >> p2[1];
    cout << "P2 = (" << p2[0] << ',' << p2[1] << ')';

    for(int i = p1[0];i < p2[0];i++){
        for(int j = p1[1];j < p2[1];j++){
            image.at<uchar>(j,i) = 255 - image.at<uchar>(j,i);
        }
    }

    cv::namedWindow("janela", cv::WINDOW_AUTOSIZE);  //cria uma janela com nome. WINDOW_AUTOSIZE restringe o tamanho da janela somente ao tamanho da imagem
    cv::imshow("janela", image);
    while(true){
        int tecla = cv::waitKey(30);
        if(tecla >= 0) break; // Se alguma tecla foi pressionada, sai do loop

        if(cv::getWindowProperty("janela", cv::WND_PROP_VISIBLE) < 1) break;
    }
    return 0;
}