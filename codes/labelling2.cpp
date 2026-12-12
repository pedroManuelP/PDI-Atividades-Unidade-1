#include <iostream>
#include <vector>
#include <opencv2/opencv.hpp>

int main(int argc, char* argv[]){
    cv::Mat image;

    if(argc!=2){
        std::cerr << "Uso: " << argv[0] << " <image_path>\n";
        return -1;
    }
    image = cv::imread(argv[1], cv::IMREAD_GRAYSCALE);
    if(image.empty()){
        std::cerr << "Não foi possível abrir a imagem!\n";
        return -1;
    }

    std::cout << image.cols << "x" << image.rows << std::endl;

    cv::Mat binary;

    cv::Mat borderMask = cv::Mat::zeros(image.size(), CV_8U);
    cv::rectangle(borderMask, cv::Rect(0, 0, image.cols, 1), cv::Scalar(255), cv::FILLED);
    cv::rectangle(borderMask, cv::Rect(0, image.rows - 1, image.cols, 1), cv::Scalar(255), cv::FILLED);
    cv::rectangle(borderMask, cv::Rect(0, 0, 1, image.rows), cv::Scalar(255), cv::FILLED);
    cv::rectangle(borderMask, cv::Rect(image.cols - 1, 0, 1, image.rows), cv::Scalar(255), cv::FILLED);

    double thresholdValue = cv::threshold(image, binary, 0, 255,
                                          cv::THRESH_BINARY | cv::THRESH_OTSU);

    if(thresholdValue <= 0.0 || thresholdValue >= 255.0){
        thresholdValue = 127.0;
    }

    cv::Mat borderPixels;
    cv::inRange(image, cv::Scalar(thresholdValue), cv::Scalar(255), borderPixels);
    cv::bitwise_and(borderPixels, borderMask, borderPixels);
    int borderLightPixels = cv::countNonZero(borderPixels);
    int borderPixelCount = cv::countNonZero(borderMask);
    double borderLightRatio = static_cast<double>(borderLightPixels) /
                              static_cast<double>(borderPixelCount);

    if(borderLightRatio > 0.5){
        cv::threshold(image, binary, 0, 255,
                      cv::THRESH_BINARY_INV);
    }else{
        cv::threshold(image, binary, thresholdValue, 255, cv::THRESH_BINARY);
    }

    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Vec4i> hierarchy;
    cv::findContours(binary, contours, hierarchy, cv::RETR_CCOMP,
                     cv::CHAIN_APPROX_SIMPLE);

    int bubbles = 0;
    int bubblesWithHoles = 0;

    for(std::size_t i = 0; i < contours.size(); ++i){
        if(hierarchy[i][3] != -1){
            continue;
        }

        bool touchesBorder = false;
        for(const cv::Point& point : contours[i]){
            if(point.x == 0 || point.y == 0 ||
               point.x == image.cols - 1 || point.y == image.rows - 1){
                touchesBorder = true;
                break;
            }
        }
        if(touchesBorder){
            continue;
        }

        int holes = 0;
        for(std::size_t j = 0; j < contours.size(); ++j){
            if(hierarchy[j][3] == static_cast<int>(i)){
                ++holes;
            }
        }

        ++bubbles;
        if(holes > 0){
            ++bubblesWithHoles;
        }
    }

    int bubblesWithoutHoles = bubbles - bubblesWithHoles;
    std::cout << "a figura tem " << bubbles << " bolhas\n";
    std::cout << bubblesWithoutHoles << " bolhas sem buracos\n";
    std::cout << bubblesWithHoles << " bolhas com buracos\n";

    return 0;
}