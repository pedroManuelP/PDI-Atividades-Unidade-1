#include <opencv2/opencv.hpp>
#include <vector>

int main(int argc, const char* argv[]){
  cv::Mat image, imagecolor;
  cv::String window_name[5] = {"COLORMAP_BONE", "COLORMAP_SUMMER", "COLORMAP_AUTUMN",
                      "COLORMAP_WINTER", "COLORMAP_SPRING"};
  int colormaps[5] = {cv::COLORMAP_BONE, cv::COLORMAP_SUMMER, cv::COLORMAP_AUTUMN, 
                      cv::COLORMAP_WINTER, cv::COLORMAP_SPRING};
  
  if(argc != 2){
    printf("Uso: %s <image_path>\n", argv[0]);
    return 1;
  }
  image = imread(argv[1], cv::IMREAD_GRAYSCALE);
  if(!image.data){
    printf("Nao abriu a imagem\n");
    return 1;
  }

  // colormaps são tabelas de cores para colorir uma imagem em escala cinza. 
  // são usadas para destacar certas informações
  for(int i = 0; i < 5; i++){
    cv::namedWindow(window_name[i], cv::WINDOW_KEEPRATIO);
    cv::setWindowProperty(window_name[i], cv::WND_PROP_FULLSCREEN, 1);
    cv::applyColorMap(image, imagecolor, colormaps[i]);
    cv::imshow(window_name[i], imagecolor);
    while(true){
      if(cv::waitKey(1) == 27) {
        cv::destroyWindow(window_name[i]);
        break;
      }
      if(cv::getWindowProperty(window_name[i], cv::WND_PROP_VISIBLE) < 1) break;
    }
  }
  return 0;
}