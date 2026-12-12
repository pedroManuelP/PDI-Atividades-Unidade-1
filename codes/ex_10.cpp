#include <iostream>
#include <opencv2/opencv.hpp>

#define WND_NAME_CODED "Esteganografia - Codificada"
#define WND_NAME_DECODED "Esteganografia - Decodificada"

void decoder(cv::Mat* src, cv::Mat* image_host, cv::Mat* image_hidden){
    cv::Mat copy1, copy2;
    cv::Mat mask;
    uchar mask_value;

    //Imagem com os 5 MSBs
    mask_value = static_cast<uchar>(0xFFu << 3);
    mask = cv::Mat((*src).size(), (*src).type(), cv::Scalar(mask_value, mask_value, mask_value));
    copy1 = (*src).clone();
    cv::bitwise_and(copy1, mask, *image_host);

    //Imagem com os 3 LSBs
    mask_value = static_cast<uchar>(0xFFu >> 5);
    mask = cv::Mat((*src).size(), (*src).type(), cv::Scalar(mask_value, mask_value, mask_value));
    copy2 = (*src).clone();
    cv::bitwise_and(copy2, mask, *image_hidden);

    uchar* ptr;
    int total_elementos;
    for(int j = 0;j < (*image_hidden).rows;j++){
        ptr = (*image_hidden).ptr<uchar>(j);
    
        total_elementos = (*image_hidden).cols * (*image_hidden).channels();
        for(int w = 0; w < total_elementos; w++){
            ptr[w] = ptr[w] << 5;
        }
    }
}

int main(int argc, char* argv[]){
    if(argc!=2){
        std::cerr << "Uso: " << argv[0] << " <image_coded_path> <image_decoded_path>\n";
        return -1;
    }
    cv::Mat image_coded = cv::imread(argv[1], cv::IMREAD_COLOR);
    cv::Mat image_decoded = image_coded.clone();
    char* image_decoded_path = argv[2];
    if(image_coded.empty() || image_decoded.empty()){
        std::cerr << "Não foi possível abrir alguma das imagens.\n";
        return -1;
    }

    cv::Mat image_decoded_host;
    cv::Mat image_decoded_hidden;

    //Esteganografia - Codificado
    cv::namedWindow(WND_NAME_CODED, cv::WINDOW_KEEPRATIO);
    cv::imshow(WND_NAME_CODED, image_coded);

    //Esteganografia - Decodificado
    decoder(&image_coded, &image_decoded_host, &image_decoded_hidden);
    cv::hconcat(image_decoded_host, image_decoded_hidden, image_decoded);
    cv::namedWindow(WND_NAME_DECODED, cv::WINDOW_KEEPRATIO);
    cv::imshow(WND_NAME_DECODED, image_decoded);
    cv::imwrite(image_decoded_path, image_decoded);
 
    while(true){
        if(cv::waitKey(1) == 27) break;// ESC
        if(cv::getWindowProperty(WND_NAME_CODED, cv::WND_PROP_VISIBLE) < 1 ||
            cv::getWindowProperty(WND_NAME_DECODED, cv::WND_PROP_VISIBLE) < 1)break;
    }
    return 0;
}