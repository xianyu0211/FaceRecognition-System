#!/bin/bash
g++ facerec.cpp -o facerec \
		-I/home/$USER/mywork/facereconize/SeetaFace2-master/build/install/include \
		-L/home/$USER/mywork/facereconize/SeetaFace2-master/build/install/lib \
		-lSeetaFaceDetector -lSeetaFaceLandmarker -lSeetaFaceRecognizer \
		-lSeetaFaceTracker -lSeetaNet -lSeetaQualityAssessor \
		-std=c++11 -lpthread \
		`pkg-config --cflags --libs opencv`
