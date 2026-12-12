#include <iostream>
#include <stdlib.h>
#include <opencv2/opencv.hpp>

#define WINDOW_NAME_IMAGE "Image"
#define WINDOW_NAME_SELECTION "Selection"
#define IMAGE_OUTPUT_FILE "../selection.png"

struct SelectionState{
    bool selectObject = false;//Modo de seleção de objeto
    bool eraseSelection = false;//Apaga a máscara de seleção
    bool trackObject = false;//Modo de rastreio de objeto
    cv::Mat* mask;
};

// Função callback do mouse
static void onMouse(int event, int x, int y, int flags, void* userdata){
    auto* state = static_cast<SelectionState*>(userdata);

    if(state->selectObject){
        cv::circle(*(state->mask), cv::Point(x,y), 20, cv::Scalar(255,255,255), cv::FILLED);
    }

    switch(event){
        case cv::EVENT_LBUTTONDOWN:
        {
            state->selectObject = true;
            state->trackObject = false;
            break;
        }

        case cv::EVENT_LBUTTONUP:
        {
            state->selectObject = false;
            state->eraseSelection = true;
            state->trackObject = true;
            break;
        }

        default:
        break;
    }
}

// Funções de callback para os trackbars
void on_trackbar_RGB(int value, void* userdata){*static_cast<int *>(userdata) = value;}

int main(int argc, char* argv[]){
    cv::Mat frame;
    cv::Mat image;    

    if(argc!=2){
        std::cerr << "Uso: " << argv[0] << " <image_file>" << std::endl;
        return -1;
    }
    frame = cv::imread(argv[1]);
    if(frame.empty()){
        std::cerr << "Erro ao carregar a imagem: " << argv[1] << std::endl;
        return -1;
    }

    cv::Mat mask = cv::Mat::zeros(frame.size(), CV_8U);
    SelectionState state{.mask=&mask};
    cv::Mat selected = cv::Mat::zeros(frame.size(), CV_8U);

    int rangeB = 0;
    int rangeG = 0;
    int rangeR = 0;
    cv::Scalar mean;
    cv::Scalar stddev;

    cv::namedWindow(WINDOW_NAME_IMAGE, cv::WINDOW_KEEPRATIO);
    cv::namedWindow(WINDOW_NAME_SELECTION, cv::WINDOW_KEEPRATIO);
    cv::createTrackbar("B-range", WINDOW_NAME_IMAGE, 0, 255, on_trackbar_RGB, &rangeB); 
    cv::createTrackbar("G-range", WINDOW_NAME_IMAGE, 0, 255, on_trackbar_RGB, &rangeG);
    cv::createTrackbar("R-range", WINDOW_NAME_IMAGE, 0, 255, on_trackbar_RGB, &rangeR);
    cv::setMouseCallback(WINDOW_NAME_IMAGE, onMouse, &state);
    for(;;){
        frame.copyTo(image);

        if(state.selectObject){
            // Inverte os valores dos canais BGR dentro da área selecionada.
            cv::bitwise_not(image, image, mask);
        }
        cv::imshow(WINDOW_NAME_IMAGE, image);

        if(state.trackObject){
            if(!state.selectObject){
                cv::meanStdDev(image, mean, stddev, *(state.mask));

                // 3 vezes o desvio padrão
                rangeB = 3 * stddev[0];
                cv::setTrackbarPos("B-range", WINDOW_NAME_IMAGE, rangeB);
                rangeG = 3 * stddev[1];
                cv::setTrackbarPos("G-range", WINDOW_NAME_IMAGE, rangeG);
                rangeR = 3 * stddev[2];
                cv::setTrackbarPos("R-range", WINDOW_NAME_IMAGE, rangeR);

                std::cout << "Average: " << mean << std::endl;
                std::cout << "Range min: " << mean - cv::Scalar(rangeB,rangeG,rangeR) << std::endl;
                std::cout << "Range max: " << mean + cv::Scalar(rangeB,rangeG,rangeR) << std::endl;

                
            }
            state.trackObject = false;
        }
        cv::inRange(frame, mean - cv::Scalar(rangeB,rangeG,rangeR), mean + cv::Scalar(rangeB,rangeG,rangeR), selected);
        cv::imshow(WINDOW_NAME_SELECTION, selected);
        
        if(state.eraseSelection){
            state.eraseSelection = false;
            mask = cv::Mat::zeros(image.size(), CV_8U);
        }
        

        char c = cv::waitKey(10);
        if(c==27) break; // ESC para sair
        if(cv::getWindowProperty(WINDOW_NAME_IMAGE, cv::WND_PROP_VISIBLE) < 1)break;
    }
    cv::imwrite(IMAGE_OUTPUT_FILE, selected);
    return 0;
}