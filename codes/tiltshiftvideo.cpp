#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include <opencv2/opencv.hpp>

namespace {

constexpr char kWindowName[] = "Tilt-shift";
constexpr double kFocusHeightRatio = 0.50;
constexpr double kFocusCenterRatio = 0.50;
constexpr double kDecayStrength = 0.33;

void applyTiltShift(const cv::Mat& sourceImage, cv::Mat& outputImage) {
  const int imageHeight = sourceImage.rows;
  const double focusHeight = imageHeight * kFocusHeightRatio;
  const double focusCenter = imageHeight * kFocusCenterRatio;
  const double focusTop = focusCenter - focusHeight / 2.0;
  const double focusBottom = focusCenter + focusHeight / 2.0;

  cv::Mat sharpMask(imageHeight, sourceImage.cols, CV_32FC1);
  for (int y = 0; y < imageHeight; ++y) {
    const double distance = y < focusTop
                                ? focusTop - y
                                : (y > focusBottom ? y - focusBottom : 0.0);
    const float maskValue = static_cast<float>(
        std::exp(-kDecayStrength * 50.0 * distance / imageHeight));
    sharpMask.row(y).setTo(maskValue);
  }

  cv::Mat colorMask;
  cv::merge(std::vector<cv::Mat>{sharpMask, sharpMask, sharpMask}, colorMask);
  const cv::Mat inverseMask = cv::Scalar::all(1.0) - colorMask;

  cv::Mat gaussian1D = cv::getGaussianKernel(31, 5.0, CV_32F);
  cv::Mat gaussianKernel = gaussian1D * gaussian1D.t();
  cv::Mat blurredImage;
  cv::filter2D(sourceImage, blurredImage, -1, gaussianKernel,
               cv::Point(-1, -1), 0.0, cv::BORDER_REPLICATE);

  cv::Mat sourceFloat;
  cv::Mat blurredFloat;
  sourceImage.convertTo(sourceFloat, CV_32FC3, 1.0 / 255.0);
  blurredImage.convertTo(blurredFloat, CV_32FC3, 1.0 / 255.0);

  cv::Mat sharpPart;
  cv::Mat blurredPart;
  cv::multiply(sourceFloat, colorMask, sharpPart);
  cv::multiply(blurredFloat, inverseMask, blurredPart);
  cv::Mat resultFloat;
  cv::addWeighted(sharpPart, 1.0, blurredPart, 1.0, 0.0, resultFloat);
  resultFloat.convertTo(outputImage, CV_8UC3, 255.0);
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) {
    std::cerr << "Uso: " << argv[0]
              << " <video-de-entrada> [video-de-saida.mp4]\n";
    return 1;
  }

  const std::string inputPath = argv[1];
  const std::string outputPath =
      argc == 3 ? argv[2] : "../tiltshift_result.mp4";
  if (inputPath == outputPath) {
    std::cerr << "O arquivo de saida deve ser diferente do video de entrada.\n";
    return 1;
  }

  cv::VideoCapture inputVideo(inputPath);
  if (!inputVideo.isOpened()) {
    std::cerr << "Nao foi possivel abrir o video de entrada: " << inputPath
              << '\n';
    return 1;
  }

  const double framesPerSecond = inputVideo.get(cv::CAP_PROP_FPS);
  if (!std::isfinite(framesPerSecond) || framesPerSecond <= 0.0) {
    std::cerr << "Nao foi possivel determinar a taxa de quadros do video.\n";
    return 1;
  }

  cv::namedWindow(kWindowName, cv::WINDOW_AUTOSIZE);
  cv::VideoWriter outputVideo;
  cv::Mat sourceImage;
  cv::Mat outputImage;
  int frameIndex = 0;
  const int frameDelay = std::max(1, cvRound(1000.0 / framesPerSecond));
  while (inputVideo.read(sourceImage)) {
    const bool keepFrame = frameIndex % 5 == 0;
    ++frameIndex;
    if (!keepFrame) {
      continue;
    }

    if (!outputVideo.isOpened()) {
      outputVideo.open(outputPath, cv::VideoWriter::fourcc('m', 'p', '4', 'v'),
                       framesPerSecond, sourceImage.size());
      if (!outputVideo.isOpened()) {
        std::cerr << "Nao foi possivel criar o video de saida: " << outputPath
                  << '\n';
        return 1;
      }
    }

    applyTiltShift(sourceImage, outputImage);
    outputVideo.write(outputImage);
    cv::imshow(kWindowName, outputImage);

    const int key = cv::waitKey(frameDelay);
    if (key == 27 || key == 'q' || key == 'Q') {
      break;
    }
  }

  outputVideo.release();
  inputVideo.release();
  if (frameIndex == 0) {
    std::cerr << "O video de entrada nao contem quadros.\n";
    return 1;
  }

  std::cout << "Video salvo em: " << outputPath << '\n';
  return 0;
}
