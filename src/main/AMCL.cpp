#include "opencv2/opencv.hpp"
#include "iostream"

int main(int argc, char const *argv[])
{
    cv::Mat image;
    int width; int high;int a=0;
   

    while(true)
    {
       cv::VideoCapture vidio(a);
       if(vidio.isOpened())
       {
        std::cout << "摄像头已打开,设备序号为："<<std::endl;
        std::cout << a;
        break;
       }
       else{

        a++;
        std::cout << "faied"<<std::endl;
        if(a==10000)break;
       }
    }

    cv::VideoCapture vidio(a);
    if(!vidio.isOpened())
    {

        std::cerr << "视频d打开失败" << std::endl;
        return -1;
    }   

    cv::namedWindow("video");

    while(true)
    {

        vidio.read(image);

        if(image.empty())
        {

            break;
        }

        width = image.cols;
        high = image.rows;

        cv::putText(image,"36",cv::Point((int)width/2,high-20),
        cv::FONT_HERSHEY_COMPLEX,1,cv::Scalar(0,0,255));

        cv::imshow("video",image);

        char key = cv::waitKey(33);

        if(key == 'q' || key == 27)
        {
            break;
        }

        
    }
    
    cv::destroyAllWindows();
    vidio.release();
    return 0;
}


