#include <iostream>
#include <cmath>
#include <opencv2/opencv.hpp>

int main() {
  const std::string inputPath = "../vasos720p.mp4";
  const std::string outputPath = "../vasos720p_laplaciano.mp4";

  cv::VideoCapture input(inputPath);
  if (!input.isOpened()) {
    std::cerr << "Nao foi possivel abrir o video: " << inputPath << std::endl;
    return 1;
  }

  cv::Mat frame;
  if (!input.read(frame) || frame.empty()) {
    std::cerr << "O video nao contem quadros legiveis: " << inputPath
              << std::endl;
    return 1;
  }

  const double fps = input.get(cv::CAP_PROP_FPS);
  if (fps <= 0.0) {
    std::cerr << "Nao foi possivel determinar o FPS do video." << std::endl;
    return 1;
  }

  const cv::Size frameSize = frame.size();
  cv::VideoWriter output(
      outputPath, cv::VideoWriter::fourcc('m', 'p', '4', 'v'), fps, frameSize,
      true);
  if (!output.isOpened()) {
    std::cerr << "Nao foi possivel criar o video de saida: " << outputPath
              << std::endl;
    return 1;
  }

  float laplacianValues[] = {0, -1, 0, 
                            -1, 4, -1, 
                            0, -1, 0};
  const cv::Mat mask(3, 3, CV_32F, laplacianValues);
  cv::Mat grayFrame;
  cv::Mat filteredFrame;
  cv::cvtColor(frame, grayFrame, cv::COLOR_BGR2GRAY);
  grayFrame.convertTo(grayFrame, CV_32F);
  cv::filter2D(grayFrame, filteredFrame, CV_32F, mask, cv::Point(1, 1),
               cv::BORDER_REPLICATE);

  cv::Mat maximumLaplacian = cv::abs(filteredFrame);
  cv::Mat outputFrame = frame.clone();
  output.write(outputFrame);

  while (input.read(frame) && !frame.empty()) {
    cv::cvtColor(frame, grayFrame, cv::COLOR_BGR2GRAY);
    grayFrame.convertTo(grayFrame, CV_32F);
    cv::filter2D(grayFrame, filteredFrame, CV_32F, mask, cv::Point(1, 1),
                 cv::BORDER_REPLICATE);

    for (int y = 0; y < frame.rows; ++y) {
      const float *laplacianRow = filteredFrame.ptr<float>(y);
      float *maximumRow = maximumLaplacian.ptr<float>(y);
      const cv::Vec3b *sourceRow = frame.ptr<cv::Vec3b>(y);
      cv::Vec3b *outputRow = outputFrame.ptr<cv::Vec3b>(y);

      for (int x = 0; x < frame.cols; ++x) {
        const float response = std::abs(laplacianRow[x]);
        if (response > maximumRow[x]) {
          maximumRow[x] = response;
          outputRow[x] = sourceRow[x];
        }
      }
    }

    output.write(outputFrame);
  }

  std::cout << "Video processado e salvo em: " << outputPath << std::endl;
  return 0;
}
