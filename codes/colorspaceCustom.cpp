#include <iostream>
#include <opencv2\opencv.hpp>
#include <vector>

int main(int argc, char* argv[]){
    cv::Mat image;
    std::vector<cv::Mat> planes;
    cv::Mat image_h;

    if(argc!=2){
        std::cerr << "Uso: " << "colospace.exe <Image_Path>\n";
        return -1;
    }
    image = cv::imread(argv[1], cv::IMREAD_COLOR);
    if(!image.data){
        std::cerr << "Nao abriu: " << argv[1] << "\n";
        return -1;
    }

    cv::cvtColor(image, image, cv::COLOR_BGR2HSV_FULL);
    cv::split(image,planes);  

    cv::Mat colormap_custom(256, 1, CV_8UC3);
    int b_value, g_value, r_value;
    for(int i = 0; i < 256; i++){
        b_value = i*3;
        if(b_value > 255) b_value = 255;
        if(b_value < 0) b_value = 0;

        g_value = i*1.5;
        if(g_value > 255) g_value = 255;
        if(g_value < 0) g_value = 0;

        r_value = i*1;
        if(r_value > 255) r_value = 255;
        if(r_value < 0) r_value = 0;
        colormap_custom.at<cv::Vec3b>(i, 0) = cv::Vec3b(b_value, g_value, r_value);
    }
    cv::namedWindow("COLORMAP_CUSTOM", cv::WINDOW_KEEPRATIO);

    cv::applyColorMap(planes[0], image_h, colormap_custom);
    cv::imshow("COLORMAP_CUSTOM", image_h);
    while(true){
        if(cv::waitKey(30) == 27){
            cv::destroyWindow("COLORMAP_CUSTOM");
            break;
        }
        if(cv::getWindowProperty("COLORMAP_CUSTOM", cv::WND_PROP_VISIBLE) < 1) break;
    }
    return 0;
}