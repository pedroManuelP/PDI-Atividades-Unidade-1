#include <iostream>
#include <string>

#include <opencv2/opencv.hpp>

int main(int argc, char* argv[]) {
    if (argc < 2 || argc > 3) {
        std::cerr << "Uso: " << argv[0]
                  << " <video> [prefixo_saida]\n"
                  << "Exemplo: " << argv[0]
                  << " light_painting.avi resultado\n";
        return 1;
    }

    const std::string videoPath = argv[1];
    const std::string outputPrefix = argc == 3 ? argv[2] : "light_painting";

    cv::VideoCapture video(videoPath);
    if (!video.isOpened()) {
        std::cerr << "Nao foi possivel abrir o video: " << videoPath << '\n';
        return 1;
    }

    cv::Mat frame;
    cv::Mat brightest;
    cv::Mat average;
    cv::Mat frameFloat;
    std::size_t frameCount = 0;

    while (video.read(frame)) {
        if (frame.empty()) {
            continue;
        }

        if (frameCount == 0) {
            brightest = frame.clone();
            frame.convertTo(average, CV_32FC3);
            frameCount = 1;
            continue;
        }

        if (frame.size() != brightest.size() || frame.type() != brightest.type()) {
            std::cerr << "Os frames do video possuem tamanhos ou formatos diferentes.\n";
            return 1;
        }

        // O maximo por canal preserva a posicao mais brilhante de cada frame.
        cv::max(brightest, frame, brightest);

        // Media progressiva dos frames, calculada em ponto flutuante.
        frame.convertTo(frameFloat, CV_32FC3);
        const double currentWeight = 1.0 / static_cast<double>(frameCount + 1);
        const double accumulatedWeight = 1.0 - currentWeight;
        cv::addWeighted(average, accumulatedWeight,
                        frameFloat, currentWeight, 0.0, average);
        ++frameCount;
    }

    video.release();

    if (frameCount == 0) {
        std::cerr << "O video nao contem frames validos.\n";
        return 1;
    }

    cv::Mat averageImage;
    average.convertTo(averageImage, CV_8UC3);

    const std::string maximumPath = outputPrefix + "_maximo.png";
    const std::string averagePath = outputPrefix + "_media.png";
    if (!cv::imwrite(maximumPath, brightest) ||
        !cv::imwrite(averagePath, averageImage)) {
        std::cerr << "Nao foi possivel salvar uma ou mais imagens de saida.\n";
        return 1;
    }

    std::cout << "Frames combinados: " << frameCount << '\n'
              << "Composicao pelo maximo: " << maximumPath << '\n'
              << "Composicao pela media: " << averagePath << '\n';

    cv::namedWindow("Light painting - maximo", cv::WINDOW_NORMAL);
    cv::namedWindow("Light painting - media", cv::WINDOW_NORMAL);
    cv::imshow("Light painting - maximo", brightest);
    cv::imshow("Light painting - media", averageImage);
    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}
