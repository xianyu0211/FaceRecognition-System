#include <opencv2/opencv.hpp>
#include "seeta/FaceEngine.h"
#include "seeta/Struct_cv.h"
#include "seeta/QualityAssessor.h"
#include <iostream>
#include <vector>
#include <map>
#include <chrono>
#include <thread>
#include <queue>
#include <mutex>

struct MyFaces {
    seeta::cv::ImageData image;
    std::vector<SeetaPointF> points;
    std::string info_text;
    cv::Rect face_rect;
};

std::queue<MyFaces> face_queue;
std::mutex mtx;
int64_t face_index = -1;
seeta::FaceEngine* engine = nullptr;
bool thread_alive = true;

void recognition_handle() {
    while (thread_alive) {
        if (face_queue.empty()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            continue;
        }

        std::unique_lock<std::mutex> lock(mtx);
        MyFaces face = face_queue.front();
        face_queue.pop();
        lock.unlock();

        int64_t index = -1;
        float similarity = 0.0f;
        int queried = engine->QueryTop(face.image, face.points.data(), 1, &index, &similarity);
        
        if (queried > 0 && similarity > 0.6f) {
            std::unique_lock<std::mutex> lock(mtx);
            face_index = index;
        }
    }
}

int main() {
    // 初始化引擎
    seeta::ModelSetting::Device device = seeta::ModelSetting::CPU;
    engine = new seeta::FaceEngine(
        seeta::ModelSetting("./model/fd_2_00.dat", device, 0),
        seeta::ModelSetting("./model/pd_2_00_pts5.dat", device, 0),
        seeta::ModelSetting("./model/fr_2_10.dat", device, 0)
    );
    engine->FD.set(seeta::FaceDetector::PROPERTY_MIN_FACE_SIZE, 80);

    // 注册人脸库
    std::vector<std::string> image_filenames = {
        "wangjunkai.png",
        "yangyang.png",
        "yiyangqianxi.png"
    };
    std::map<int64_t, std::string> image_map;

    for (const auto& filename : image_filenames) {
        seeta::cv::ImageData image = cv::imread(filename);
        if (!image.data) {
            std::cerr << "Failed to load image: " << filename << std::endl;
            continue;
        }
        
        int64_t index = engine->Register(image);
        if (index >= 0) {
            image_map[index] = filename;
            std::cout << "Registered: " << filename << " with ID: " << index << std::endl;
        }
    }

    // 打开视频
    cv::VideoCapture video("tf.mp4");
    if (!video.isOpened()) {
        std::cerr << "Failed to open video!" << std::endl;
        delete engine;
        return -1;
    }

    // 启动识别线程
    std::thread t1(recognition_handle);

    cv::Mat frame;
    seeta::QualityAssessor qa;
    int interval = 0;

    while (video.read(frame)) {
        seeta::cv::ImageData image = frame;
        auto faces = engine->DetectFaces(image);

        for (auto& face : faces) {
            auto points = engine->DetectPoints(image, face);
            if (qa.evaluate(image, face.pos, points.data()) <= 0) {
                continue;
            }

            if (++interval % 2 == 0) {
                // 绘制人脸框和特征点
                cv::rectangle(frame, 
                    cv::Rect(face.pos.x, face.pos.y, face.pos.width, face.pos.height),
                    cv::Scalar(0, 0, 255), 2);
                
                for (auto& point : points) {
                    cv::circle(frame, 
                        cv::Point(point.x, point.y),
                        2, 
                        cv::Scalar(0, 255, 0), 
                        -1);
                }

                // 提交识别任务
                MyFaces face_data = {image, points, "", 
                    cv::Rect(face.pos.x, face.pos.y, face.pos.width, face.pos.height)};
                
                std::unique_lock<std::mutex> lock(mtx);
                face_queue.push(face_data);
            }

            // 显示识别结果
            if (face_index != -1) {
                auto it = image_map.find(face_index);
                if (it != image_map.end()) {
                    cv::putText(frame, 
                        it->second,
                        cv::Point(face.pos.x, face.pos.y - 10),
                        cv::FONT_HERSHEY_SIMPLEX,
                        1, 
                        cv::Scalar(255,255,255), 
                        1.5);
                }
                face_index = -1;
            }
        }

        cv::imshow("Face Recognition", frame);
        if (cv::waitKey(20) == 27) break;
    }

    // 清理资源
    thread_alive = false;
    t1.join();
    delete engine;
    video.release();
    cv::destroyAllWindows();
    return 0;
}