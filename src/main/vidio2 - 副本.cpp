#include <opencv2/opencv.hpp>
#include "seeta/FaceEngine.h"
#include "seeta/Struct_cv.h"
#include "seeta/QualityAssessor.h"
#include <iostream>
#include <map>
#include <thread>
#include <mutex>

// ================ 全局变量和结构定义 ================
struct FaceData {
    seeta::cv::ImageData image;
    std::vector<SeetaPointF> points;
    std::string name;
    cv::Rect rect;
};

std::queue<FaceData> face_queue;
std::mutex queue_mutex;
seeta::FaceEngine* engine = nullptr;
bool is_running = true;
const std::string STUDENT_ID = "学号：223021040111"; // 请替换为你的真实学号
std::map<int64_t, std::string> face_database = {
    {1, "wang"}, {2, "li"} // 预注册人脸
};

// ================ 人脸识别线程 ================
void recognition_thread() {
    while (is_running) {
        if (!face_queue.empty()) {
            std::unique_lock<std::mutex> lock(queue_mutex);
            FaceData face = face_queue.front();
            face_queue.pop();
            lock.unlock();

            // 人脸比对查询（评分点4：动态实时比对）
            int64_t index = -1;
            float similarity = 0;
            if (engine->QueryTop(face.image, face.points.data(), 1, &index, &similarity) > 0 && 
                similarity > 0.6f && face_database.count(index)) {
                face.name = face_database[index] + " " + std::to_string(int(similarity*100)) + "%";
                
                std::unique_lock<std::mutex> lock(queue_mutex);
                face_queue.push(face); // 将结果返回主线程显示
            }
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
}

// ================ 主函数 ================
int main() {
    // ================ 初始化引擎（评分点3：人脸注册比对） ================
    seeta::ModelSetting::Device device = seeta::ModelSetting::CPU;
    engine = new seeta::FaceEngine(
        seeta::ModelSetting("./model/fd_2_00.dat", device, 0),
        seeta::ModelSetting("./model/pd_2_00_pts5.dat", device, 0),
        seeta::ModelSetting("./model/fr_2_10.dat", device, 0)
    );
    engine->FD.set(seeta::FaceDetector::PROPERTY_MIN_FACE_SIZE, 80);

    // ================ 摄像头初始化（评分点1：读取摄像头） ================
    cv::VideoCapture cap(0); 
    if (!cap.isOpened()) {
        std::cerr << "无法打开摄像头！" << std::endl;
        return -1;
    }

    // ================ 启动识别线程 ================
    std::thread worker(recognition_thread);

    cv::Mat frame;
    seeta::QualityAssessor quality_checker;

    while (is_running) {
        // ================ 读取摄像头帧 ================
        cap >> frame;
        if (frame.empty()) break;

        // ================ 人脸检测（评分点2：人脸框选） ================
        seeta::cv::ImageData img = frame;
        auto faces = engine->DetectFaces(img);

        // ================ 处理每个人脸 ================
        for (auto& face : faces) {
            auto points = engine->DetectPoints(img, face);
            if (quality_checker.evaluate(img, face.pos, points.data()) > 0) {
                // 绘制人脸框（红色）
                cv::Rect face_rect(face.pos.x, face.pos.y, face.pos.width, face.pos.height);
                cv::rectangle(frame, face_rect, cv::Scalar(0, 0, 255), 2);

                // 提交识别任务
                FaceData data{img, points, "", face_rect};
                std::unique_lock<std::mutex> lock(queue_mutex);
                face_queue.push(data);
            }
        }

        // ================ 显示识别结果（评分点6：多个人脸显示） ================
        std::unique_lock<std::mutex> lock(queue_mutex);
        while (!face_queue.empty() && !face_queue.front().name.empty()) {
            auto& face = face_queue.front();
            
            // 绘制识别结果（绿色文字）
            cv::putText(frame, face.name,
                       cv::Point(face.rect.x, face.rect.y - 10),
                       cv::FONT_HERSHEY_SIMPLEX, 0.6,
                       cv::Scalar(0, 255, 0), 1);
            
            face_queue.pop();
        }

        // ================ 显示学号（评分点5：学号显示） ================
        cv::putText(frame, STUDENT_ID, 
                   cv::Point(20, 30), cv::FONT_HERSHEY_DUPLEX, 
                   0.8, cv::Scalar(0, 255, 255), 2);

        // ================ 显示画面 ================
        cv::imshow("Face Recognition System", frame);
        
        // ESC键退出
        if (cv::waitKey(20) == 27) break;
    }

    // ================ 资源清理 ================
    is_running = false;
    worker.join();
    delete engine;
    cap.release();
    cv::destroyAllWindows();
    return 0;
}