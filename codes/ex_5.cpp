#define _USE_MATH_DEFINES

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <opencv2/opencv.hpp>

void gerar_matrix_line_txt(std::string img1_path, std::string img2_path, std::string line_path){
    cv::Mat image1 = cv::imread(img1_path, cv::IMREAD_GRAYSCALE);
    if(!image1.data){
        std::cout << "Não foi possível abrir a imagem" << std::endl;
        return;
    }
    cv::Mat image2 = cv::imread(img2_path, cv::IMREAD_GRAYSCALE);
    if(!image2.data){
        std::cout << "Não foi possível abrir a imagem" << std::endl;
        return;
    }

    std::ofstream file;
    file.open(line_path);
    for(int i = 0;i < image1.cols;i++){
        file << (int)(image1.at<uchar>(image1.rows/2, i) - image2.at<uchar>(image2.rows/2, i)) << "\n";
    }
    file.close();
}

void gerar_senoide(cv::Mat* image, std::stringstream* ss_img, std::stringstream* ss_yml, int SIDE, int PERIODOS){
    (*ss_yml).str("");
    *ss_yml << "../senoide-" << SIDE << "-" << PERIODOS << ".yml";
    *image = cv::Mat::zeros(SIDE, SIDE, CV_32FC1);

    cv::FileStorage fs((*ss_yml).str(), cv::FileStorage::WRITE);

    for(int i = 0; i < SIDE; i++){
        for(int j = 0; j < SIDE; j++){
            (*image).at<float>(i, j) = 127*sin(2*M_PI*PERIODOS*(static_cast<float>(j)/SIDE)) + 128;
        }
    }

    fs << "mat" << *image;
    fs.release();

    cv::normalize(*image, *image, 0, 255, cv::NORM_MINMAX);
    (*image).convertTo(*image, CV_8U);

    (*ss_img).str("");
    *ss_img << "../senoide-" << SIDE << "-" << PERIODOS << ".png";
    cv::imwrite((*ss_img).str(), *image);

    fs.open((*ss_yml).str(), cv::FileStorage::READ);
    fs["mat"] >> *image;

    cv::normalize(*image, *image, 0, 255, cv::NORM_MINMAX);
    (*image).convertTo(*image, CV_8U);
}

int main(int argc, char** argv){
    std::stringstream ss_img, ss_yml;
    cv::Mat image;
    std::ofstream file;

    gerar_senoide(&image, &ss_img, &ss_yml, 256, 8);
    cv::namedWindow("filestorage");
    cv::imshow("filestorage", image);
    while(true){
        int tecla = cv::waitKey(30);
        if(tecla >= 0) break;
        if(cv::getWindowProperty("filestorage", cv::WND_PROP_VISIBLE) < 1) break;
    }

    gerar_senoide(&image, &ss_img, &ss_yml, 256, 4);
    cv::namedWindow("filestorage");
    cv::imshow("filestorage", image);
    while(true){
        int tecla = cv::waitKey(30);
        if(tecla >= 0) break;
        if(cv::getWindowProperty("filestorage", cv::WND_PROP_VISIBLE) < 1) break;
    }

    gerar_matrix_line_txt("../senoide-256-8.png", "../senoide-256-4.png", "../line_difference.txt");
    return 0;
}