#include <iostream>
#include <opencv2/opencv.hpp>
#include "camera.hpp"

cv::Mat createMeanMask(int size) {
  return cv::Mat::ones(size, size, CV_32F) / static_cast<float>(size * size);
}

int main(int, char **) {
  cv::VideoCapture cap;
  int camera;
  cv::Mat frame, framegray, frame32f, frameFiltered;
  cv::Mat mask = createMeanMask(3);
  cv::Mat result;
  char key;

  camera = cameraEnumerator();
  cap.open(camera);

  if (!cap.isOpened()) 
    return -1;

  cap.set(cv::CAP_PROP_FRAME_WIDTH, 1280);
  cap.set(cv::CAP_PROP_FRAME_HEIGHT, 960);

  cv::namedWindow("filtroespacial", cv::WINDOW_NORMAL);
  cv::namedWindow("original", cv::WINDOW_NORMAL);

  std::cout << "Filtro da media: pressione 1=3x3, 2=5x5, 3=7x7, "
               "4=11x11 ou 5=21x21. ESC para sair."
            << std::endl;

  for (;;) {
    cap >> frame;  // captura nova imagem da camera
    cv::cvtColor(frame, framegray, cv::COLOR_BGR2GRAY);
    cv::flip(framegray, framegray, 1);
    cv::imshow("original", framegray);
    framegray.convertTo(frame32f, CV_32F);
    cv::filter2D(frame32f, frameFiltered, frame32f.depth(), mask,
                 cv::Point(-1, -1), cv::BORDER_REPLICATE);
    frameFiltered.convertTo(result, CV_8U);

    cv::imshow("filtroespacial", result);

    key = (char)cv::waitKey(10);
    if (key == 27) break;  // tecla ESC pressionada!
    switch (key) {
      case '1':
        mask = createMeanMask(3);
        std::cout << "Mascara da media: 3x3" << std::endl;
        break;
      case '2':
        mask = createMeanMask(5);
        std::cout << "Mascara da media: 5x5" << std::endl;
        break;
      case '3':
        mask = createMeanMask(7);
        std::cout << "Mascara da media: 7x7" << std::endl;
        break;
      case '4':
        mask = createMeanMask(11);
        std::cout << "Mascara da media: 11x11" << std::endl;
        break;
      case '5':
        mask = createMeanMask(21);
        std::cout << "Mascara da media: 21x21" << std::endl;
        break;
      default:
        break;
    }
  }
  return 0;
}