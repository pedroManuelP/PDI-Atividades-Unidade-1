#include <iostream>
#include <opencv2\opencv.hpp>
#include <vector>

int main(int argc, char* argv[]){
    cv::Mat image;
    std::vector<cv::Mat> planes;
    cv::Mat image_h;
    int colormaps[5] = {cv::COLORMAP_COOL, cv::COLORMAP_HOT, cv::COLORMAP_HSV, cv::COLORMAP_PLASMA, cv::COLORMAP_PARULA};
    cv::String window_names[5] = {"COLORMAP_COOL", "COLORMAP_HOT", "COLORMAP_HSV", "COLORMAP_PLASMA", "COLORMAP_PARULA"};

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
    for(int i = 0; i < 5; i++){
        cv::namedWindow(window_names[i], cv::WINDOW_KEEPRATIO);

        cv::applyColorMap(planes[0], image_h, colormaps[i]);
        cv::imshow(window_names[i], image_h);
        while(true){
            if(cv::waitKey(30) == 27){
                cv::destroyWindow(window_names[i]);
                break;
            }
            if(cv::getWindowProperty(window_names[i], cv::WND_PROP_VISIBLE) < 1) break;
        }
    }
    return 0;
}