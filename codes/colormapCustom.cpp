#include <opencv2/opencv.hpp>
#include <vector>

int main(int argc, const char* argv[]){
  cv::Mat image, imagecolor;
  
  if(argc != 2){
    printf("Uso: %s <image_path>\n", argv[0]);
    return 1;
  }
  image = imread(argv[1], cv::IMREAD_GRAYSCALE);
  if(!image.data){
    printf("Nao abriu a imagem\n");
    return 1;
  }

  cv::Mat colormap_custom(256, 1, CV_8UC3);
  int b_value, g_value, r_value;
  for(int i = 0; i < 256; i++){
    b_value = i*1;
    if(b_value > 255) b_value = 255;
    if(b_value < 0) b_value = 0;

    g_value = i*1.5;
    if(g_value > 255) g_value = 255;
    if(g_value < 0) g_value = 0;

    r_value = i*0.5;
    if(r_value > 255) r_value = 255;
    if(r_value < 0) r_value = 0;
    colormap_custom.at<cv::Vec3b>(i, 0) = cv::Vec3b(b_value, g_value, r_value);
  }

  // colormaps são tabelas de cores para colorir uma imagem em escala cinza. 
  // são usadas para destacar certas informações
  cv::namedWindow("COLORMAP_CUSTOM", cv::WINDOW_KEEPRATIO);
  cv::setWindowProperty("COLORMAP_CUSTOM", cv::WND_PROP_FULLSCREEN, 1);
  cv::applyColorMap(image, imagecolor, colormap_custom);
  cv::imshow("COLORMAP_CUSTOM", imagecolor);
  while(true){
    if(cv::waitKey(1) == 27) {
      cv::destroyWindow("COLORMAP_CUSTOM");
      break;
    }
    if(cv::getWindowProperty("COLORMAP_CUSTOM", cv::WND_PROP_VISIBLE) < 1) break;
  }
  return 0;
}