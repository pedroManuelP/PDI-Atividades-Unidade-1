#include <cstdio>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include <opencv2/opencv.hpp>

namespace {

constexpr int kSliderMax = 100;
constexpr char kWindowName[] = "Tilt-shift";

cv::Mat sourceImage;
cv::Mat blurredImage;
cv::Mat outputImage;
std::string outputPath = "../tiltshift_result.jpg";

int focusHeightSlider = 25;
int decayStrengthSlider = 50;
int focusCenterSlider = 50;

void updateTiltShift(int, void*) {
  const int imageHeight = sourceImage.rows;
  const double focusHeight =
      imageHeight * static_cast<double>(focusHeightSlider) / kSliderMax;
  const double focusCenter =
      imageHeight * static_cast<double>(focusCenterSlider) / kSliderMax;
  const double focusTop = focusCenter - focusHeight / 2.0;
  const double focusBottom = focusCenter + focusHeight / 2.0;
  const double decayStrength =
      static_cast<double>(decayStrengthSlider) / kSliderMax;

  cv::Mat sharpMask(imageHeight, sourceImage.cols, CV_32FC1);
  for (int y = 0; y < imageHeight; ++y) {
    const double distance = y < focusTop
                                ? focusTop - y
                                : (y > focusBottom ? y - focusBottom : 0.0);
    const float maskValue = static_cast<float>(
        std::exp(-decayStrength * 50.0 * distance / imageHeight));
    sharpMask.row(y).setTo(maskValue);
  }

  cv::Mat colorMask;
  cv::merge(std::vector<cv::Mat>{sharpMask, sharpMask, sharpMask}, colorMask);
  cv::Mat inverseMask = cv::Scalar::all(1.0) - colorMask;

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

  cv::namedWindow(kWindowName, cv::WINDOW_KEEPRATIO);
  cv::imshow(kWindowName, outputImage);
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) {
    std::cerr << "Uso: " << argv[0]
              << " <imagem-de-entrada> [arquivo-de-saida]\n";
    return 1;
  }

  const std::string inputPath = argv[1];
  if (argc == 3) {
    outputPath = argv[2];
  }
  if (inputPath == outputPath) {
    std::cerr << "O arquivo de saida deve ser diferente da imagem de entrada.\n";
    return 1;
  }

  sourceImage = cv::imread(inputPath, cv::IMREAD_COLOR);
  if (sourceImage.empty()) {
    std::cerr << "Nao foi possivel abrir a imagem de entrada: " << inputPath
              << '\n';
    return 1;
  }

  cv::Mat gaussian1D = cv::getGaussianKernel(31, 5.0, CV_32F);
  cv::Mat gaussianKernel = gaussian1D * gaussian1D.t();
  cv::filter2D(sourceImage, blurredImage, -1, gaussianKernel, cv::Point(-1, -1),
               0.0, cv::BORDER_REPLICATE);

  cv::namedWindow(kWindowName, cv::WINDOW_AUTOSIZE);
  cv::createTrackbar("Altura do foco (%)", kWindowName, &focusHeightSlider,
                     kSliderMax, updateTiltShift);
  cv::createTrackbar("Decaimento do borrado", kWindowName,
                     &decayStrengthSlider, kSliderMax, updateTiltShift);
  cv::createTrackbar("Centro vertical (%)", kWindowName, &focusCenterSlider,
                     kSliderMax, updateTiltShift);
  updateTiltShift(0, nullptr);

  cv::waitKey(0);
  if (!cv::imwrite(outputPath, outputImage)) {
    std::cerr << "Nao foi possivel salvar a imagem em: " << outputPath << '\n';
    return 1;
  }

  std::cout << "Imagem salva em: " << outputPath << '\n';
  return 0;
}
