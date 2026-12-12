#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;

int main(int argc, char** argv){
    cv::Mat image;
    int midcol = 0; int midrow = 0;
    image = cv::imread("../biel.png", cv::IMREAD_GRAYSCALE);
    if(!image.data){
        std::cout << "Falha em carregar a imagem!" << std::endl;
    }
    std::cout << "Dimensoes da imagem: " << image.cols << 'x' << image.rows << std::endl;
    
    if(image.cols%2 == 0){
        midcol = image.cols/2;
    }else{
        midcol = (image.cols-1)/2;
    }
    if(image.rows%2 == 0){
        midrow = image.rows/2;
    }else{
        midrow = (image.rows-1)/2;
    }
 
    for(int i = 0;i < midcol;i++){
        for(int j = 0;j < midrow;j++){
            int temp = image.at<uchar>(j,i);
            image.at<uchar>(j,i) = image.at<uchar>(j+midrow,i+midcol);
            image.at<uchar>(j+midrow,i+midcol) = temp;

            temp = image.at<uchar>(j+midrow,i);
            image.at<uchar>(j+midrow,i) = image.at<uchar>(j,i+midcol);
            image.at<uchar>(j,i+midcol) = temp;
        }
    }
    
    cv::imwrite("../biel_trocado.png", image);
    cv::namedWindow("janela", cv::WINDOW_AUTOSIZE);  //cria uma janela com nome. WINDOW_AUTOSIZE restringe o tamanho da janela somente ao tamanho da imagem
    cv::imshow("janela", image);
    while(true){
        int tecla = cv::waitKey(30);
        if(tecla >= 0) break; // Se alguma tecla foi pressionada, sai do loop

        if(cv::getWindowProperty("janela", cv::WND_PROP_VISIBLE) < 1) break;
    }
    return 0;
}