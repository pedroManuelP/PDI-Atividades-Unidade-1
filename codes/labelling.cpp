#include <iostream>
#include <opencv2/opencv.hpp>

int main(int argc, char* argv[]){
    cv::Mat image;
    int width, height;
    int nobjects;
    int totalLabels;
    cv::Mat labels;

    if(argc!=2){
        std::cerr << "Uso: " << argv[0] << " <image_path>\n";
        return -1;
    }
    image = cv::imread(argv[1], cv::IMREAD_GRAYSCALE);
    if(image.empty()){
        std::cerr << "Não foi possível abrir a imagem!\n";
        return -1;
    }
    
    width = image.cols;
    height = image.rows;
    std::cout << width << "x" << height << std::endl;

    //Busca objetos presentes
    totalLabels = cv::connectedComponents(image, labels, 8, CV_32S);
    nobjects = totalLabels - 1; // exclui o fundo
    std::cout << "a figura tem " << nobjects << " bolhas\n";

    //cv::imshow("image", labels);
    cv::imwrite("../labeling.png", labels);
    cv::waitKey();

    return 0;
}