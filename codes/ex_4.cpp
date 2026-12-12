#include <iostream>
#include <fstream>
#include <string>
#include <opencv2/opencv.hpp>

int main(int argc, char** argv){
    cv::Mat image;
    std::ofstream file;
    std::string img_path;
    std::string matrix_path;
    std::string line_path;

    for(int i = 0; i < 2; i++){
        img_path = (std::string)"../sementes" + std::to_string(i+1) + (std::string)".png";
        image = cv::imread(img_path, cv::IMREAD_GRAYSCALE);
        if(!image.data){
            std::cout << "Não foi possível abrir a imagem" << std::endl;
            return -1;
        }

        std::cout << "Largura: " << image.cols << std::endl;
        std::cout << "Altura: " << image.rows << std::endl;

        matrix_path = (std::string)"../matrix" + std::to_string(i+1) + (std::string)".txt";
        file.open(matrix_path);
        for(int i = 0;i < image.rows;i++){
            for(int j = 0;j < image.cols;j++){
                file << (int)(image.at<uchar>(i,j)) << " ";
            }
            file << "\n";
        }
        file.close();

        line_path = (std::string)"../line" + std::to_string(i+1) + (std::string)".txt";
        file.open(line_path);
        for(int i = 0;i < image.cols;i++){
            file << (int)(image.at<uchar>(image.rows/2, i)) << "\n";
        }
        file.close();
    }
    
    return 0;
}