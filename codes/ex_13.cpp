#include <iostream>
#include <opencv2/opencv.hpp>

#define WND_NAME_IMAGE "Imagem Original"
#define WND_NAME_CORRECTED "Correcao da Imagem"

struct rectPoints{
    std::vector<cv::Point2f> pointsArray;
    int numPoints = 0;
};

static void onMouse(int event, int x, int y, int flags, void* userdata){
    auto* rectArea = static_cast<rectPoints*>(userdata);

    switch(event){
        case cv::EVENT_LBUTTONDOWN:
        {
            if(rectArea->numPoints < 4){//Inseri um novo ponto
                std::cout << '(' << x << ',' << y << ")\n";
                rectArea->pointsArray.push_back(cv::Point2f(x,y));
                rectArea->numPoints++;
            }
            break;
        }

        default:
        break;
    }
}

int main(int argc, char* argv[]){
    if(argc!=2){
        std::cerr << "Argumentos insuficientes! Uso: " << argv[0] << " <image_file_path>\n";
        return -1;
    }
    cv::Mat image = cv::imread(argv[1], cv::IMREAD_COLOR);
    if(image.empty()){
        std::cerr << "Não foi possível abrir a imagem!\n";
        return -1;
    }

    rectPoints srcPoints;
    int largura, altura;

    cv::Mat correctedImage = image.clone();
    std::vector<cv::Point2f> dstPoints;
    cv::Mat perspectiveMatrix;

    cv::namedWindow(WND_NAME_IMAGE, cv::WINDOW_KEEPRATIO);
    cv::namedWindow(WND_NAME_CORRECTED, cv::WINDOW_KEEPRATIO);
    cv::setMouseCallback(WND_NAME_IMAGE, onMouse, &srcPoints);
    cv::imshow(WND_NAME_IMAGE, image);
    cv::imshow(WND_NAME_CORRECTED, correctedImage);

    std::cout << "Defina os pontos em sentido horario na janela '" << WND_NAME_IMAGE << "'.\n";
    while(true){
        if(srcPoints.numPoints == 4){            
            largura = cv::max(cv::norm(srcPoints.pointsArray[0].x - srcPoints.pointsArray[1].x),
                            cv::norm(srcPoints.pointsArray[2].x - srcPoints.pointsArray[3].x));
            altura = cv::max(cv::norm(srcPoints.pointsArray[0].y - srcPoints.pointsArray[2].y),
                            cv::norm(srcPoints.pointsArray[1].y - srcPoints.pointsArray[3].y));

            std::cout << "Largura: " << largura << std::endl;
            std::cout << "Altura: " << altura << std::endl;

            //Define os 4 pontos de destino
            dstPoints.push_back(cv::Point2f(0, 0));//Canto superior esquerdo
            dstPoints.push_back(cv::Point2f(largura, 0));//Canto superior direito
            dstPoints.push_back(cv::Point2f(largura, altura));//Canto inferior direito
            dstPoints.push_back(cv::Point2f(0, altura));//Canto inferior esquerdo

            //Calcula a matrix de Transformação de Perspectiva
            perspectiveMatrix = cv::getPerspectiveTransform(srcPoints.pointsArray, dstPoints);

            //Aplica a matrix em uma imagem
            cv::warpPerspective(image, correctedImage, perspectiveMatrix, cv::Size(largura,altura));

            //Atualiza a imagem original e corrigida
            cv::imshow(WND_NAME_IMAGE, image);
            cv::imshow(WND_NAME_CORRECTED, correctedImage);

            srcPoints.numPoints = 0;
            srcPoints.pointsArray.clear();
            dstPoints.clear();
            std::cout << "Defina os pontos em sentido horario.\n";
        }        
        if(cv::waitKey(10) == 27)break;
    }
    cv::imwrite("../image_corrected.jpg", correctedImage);
    return 0;
}