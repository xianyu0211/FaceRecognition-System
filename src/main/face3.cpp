#include <opencv2/opencv.hpp>
#include <iostream>
#include "seeta/FaceTracker.h"
#include "seeta/Struct_cv.h"
#include "seeta/FaceDetector.h"//人脸追踪器
#include "seeta/FaceLandmarker.h"//人脸特征识别器
#include "seeta/FaceRecognizer.h"//特征点比较器

int main(int argc,char const *argv[]){
    //指定运算的硬件单元
    seeta::ModelSetting::Device device = seeta::ModelSetting::CPU;
    //加载人脸检测模型
    seeta::ModelSetting fd_model("./model/fd_2_00.dat",device,0);
    //加载人脸特征识别模型
    seeta::ModelSetting fl_model("./model/pd_2_00_pts5.dat",device,0);

	//实例化一个人脸追踪器
	    seeta::FaceTracker ft(fd_model);
    //实例化一个人脸追踪器
    seeta::FaceDetector fd(fd_model);
    //实例化特征点识别器
    seeta::FaceLandmarker fl(fl_model);
    //实例化特征点比较器，只用到比较器中的裁剪人脸功能
    seeta::FaceRecognizer fr;

    //视频优先
    ft.set(seeta::FaceTracker::PROPERTY_VIDEO_STABLE,1);
    cv::Mat mat;
    //视频捕捉对象，指定需要播放的视频名称
    cv::VideoCapture video(0);//只需要把参数改成e即可读取摄像头的画面
    cv::namedWindow("video");//创建窗口命名video
    cv::moveWindow("video",0,0);

   
    if(!video.isOpened())//判断是否打开成功
    {
        std::cerr<<"读取失败，检查路径是否正确"<<std::endl;
        return -1;
    }

    while(1)
    {
        //读取视频文件的一帧画面
        video.read(mat);
        if(mat.empty())//发生错误或读取结束
        {
            break;
        }

  


    //seeta::cV::ImageData转置为cv::Mat
    //cv::Mat mat = face2.toMat();
    //绘制人脸特征点
    // 创建显示用的Mat（使用原始图像）  
   // cv::Mat display_mat = image.toMat().clone(); 
    
   seeta::cv::ImageData image=mat;
   //追踪图像人脸
   auto faces=ft.track(image);

    for(int i=0;i<faces.size ;i++)
    {
        //根据计算点位绘制脸部框
        auto &face=faces.data[i];
        auto points = fl.mark(image, face.pos); 
        cv::rectangle(mat,cv::Rect(face.pos.x,face.pos.y,
            face.pos.width,face.pos.height),cv::Scalar(255,0,0),2);

            for (auto &point : points)
    {
        std::cout << point.x<<","<<point.y<<std::endl;
        cv::circle(mat,cv::Point(point.x,point.y),3,cv::Scalar(0,255,0),-1);
    }
    }

         //显示图像
	cv::imshow("video",mat);
         //等待输入时间 毫秒
         char key =cv::waitKey(15);
         if(key=='q' || key==27)//按键q输入或者退出键
         {
             break;
         }
}
//关闭窗口
cv::destroyAllWindows();
//释放视频对象
video.release();
    return 0;
}
