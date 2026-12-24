#ifndef FLIGHT_PROCESSOR_H
#define FLIGHT_PROCESSOR_H

#include "Foundation/AgentBase/AgentBase.h"
#include "Infrastructure/DataStructures/FrameBuffer.h"
#include "Interfaces/Camera/GSCameraInterface.h"
#include "Common/Utils/CodecUtils/CodecUtils.h"
#include "Common/Utils/Calibration/CalibrationData.h"
#include "Common/Utils/Calibration/CalibrateDistortion.h"
#include "Common/Utils/Calibration/CalibrationUtils.h"
#include "Common/Utils/Calibration/CalibrationStruct.h"
#include "Common/Utils/Detection/BallDetector.h"
#include "Common/Camera/CameraStructs.h"
#include "Common/System/System.h"
#include <opencv2/opencv.hpp>
#include <libcamera/camera_manager.h>
#include <thread>
#include <atomic>
#include <memory>
#include <semaphore>
#include <queue>
#include <mutex>
#include "Infrastructure/Messaging/Messages/SystemCommandMsg.h"
#include "Infrastructure/Messaging/Messages/CameraConfigurationMsg.h"
#include "Infrastructure/Messaging/Messagers/MessagePublisher.h"

namespace PiTrac
{
/**
 * @brief The FlightProcessor class is responsible for operating a camera
 * through the Camera Interface and publishing raw camera frames to a
 * messaging system.
 *
 * At it's core, it will implement different camera operations such as
 * opening, configuring, capturing frames, and closing the camera.
 * The FlightProcessor will also enqueue captured frames into a FrameBuffer
 * to be consumed by the FrameProcessorAgent.
 *
 * On top of this, it will support different modes of operation to support
 * the functionality of the launch monitor system.
 */
class FlightProcessor : public AgentBase
{
  public:
    /**
     * @brief Constructs a FlightProcessor object.
     *
     * @param camera_index Index of the camera
     */
    FlightProcessor
    (
        const std::string &process_name = "FlightProcessor"
    );

    /**
     * @brief Destructor for the FlightProcessor class.
     *
     * Cleans up resources and performs necessary shutdown procedures
     * when a FlightProcessor object is destroyed.
     */
    ~FlightProcessor();

    /**
     * @brief Sets up the camera agent.
     *
     * This method initializes the camera agent and prepares it for operation.
     *
     * @return true if setup was successful, false otherwise.
     */
    bool setupProcess() override;

    /**
     * @brief Cleans up resources used by the camera agent.
     *
     * This method releases any camera resources, and joins the capture thread.
     */
    void cleanupProcess() override;

  protected:

    /**
     * @brief Handles a system command received from SystemManager.
     *
     * @param[in] command_msg The system command message to handle
     * @return true if the command was handled successfully, false otherwise
     */
    virtual bool handleSystemCommand
    (
        const SystemCommandMsg *command_msg
    ) override;

    /**
     * @brief Handles a change in the system mode.
     *
     * @param[in] command_msg The system command message containing the mode change request
     * @return true if the mode change was handled successfully, false otherwise
     */
    bool handleChangeMode
    (
        const SystemCommandMsg *command_msg
    );

    /**
     * @brief Processes a calibration command received from SystemManager.
     *
     * @param[in] command The calibration command to process
     * @return true if the calibration command was processed successfully, false otherwise
     */
    bool processCalibrationCommand
    (
        const SystemCommandMsg *command
    );

    /**
     * @brief Processes a configuration command received from SystemManager.
     *
     * @param[in] command The configuration command to process
     * @return true if the configuration command was processed successfully, false otherwise
     */
    bool processConfigurationCommand
    (
        const SystemCommandMsg *command
    );

    /**
     * @brief Configure the flight processor for standby mode.
     */
    bool configureStandby() override;

    /**
     * @brief Configures the flight processor for calibration mode.
     * @return true if the flight processor was successfully configured for calibration mode, false otherwise.
     */
    virtual bool configureCalibration() override;

    /**
     * @brief Configures the flight processor for launch monitor mode.
     * @return true if the flight processor was successfully configured for launch monitor mode, false otherwise.
     */
    virtual bool configureLaunchMonitor() override;

    /**
     * @brief Configures the flight processor for diagnostic mode.
     * @return true if the flight processor was successfully configured for diagnostic mode, false otherwise.
     */
    virtual bool configureDiagnostic() override;

    /**
     * @brief Starts the viewfinder mode operation in a separate thread.
     *
     * Viewfinder mode continuously captures frames from the camera and
     * publishes them to the messaging system.
     * @param frame The captured frame from the camera
     * @param camera_index The index of the camera that captured this frame
     */
    void viewfinderCallback
    (
        cv::Mat &frame,
        const uint32_t camera_index
    );

  private:

    /**
     * @brief Streams a frame to the messaging system.
     * @param frame The frame to stream
     * @param camera_index The index of the camera that captured this frame
     * @param apply_calibration Whether to apply calibration to the frame before streaming
     */
    inline void streamFrame
    (
        cv::Mat &frame,
        const uint32_t camera_index,
        const bool apply_calibration = true
    );

    inline void configureCamera
    (
        std::unique_ptr<GSCameraInterface> &camera,
        const CameraControlSettings_Type &settings
    );

    inline const bool loadCameraInfo
    (
        std::unique_ptr<GSCameraInterface> &camera
    );


    void enableBallDetection
    (
        const bool enable
    );

    /**
     * @brief Loads camera settings from the calibration database and applies
     * them to the camera.
     *
     * @param[in] camera_index The index of the camera to load settings for
     */
    void loadCameraSettings
    (
        std::unique_ptr<GSCameraInterface> &camera
    );

    /**
     * @brief Cleans up resources used by the camera agent in
     * preparation for mode chang or shutdown.
     */
    inline void cleanUp();

    inline void configureCameraConstants
    (
        std::unique_ptr<GSCameraInterface> &camera,
        const float focal_length,
        const float sensor_width,
        const float sensor_height
    );

    inline void configureCameraStream
    (
        std::unique_ptr<GSCameraInterface> &camera,
        const uint32_t res_x,
        const uint32_t res_y,
        const float frame_rate,
        const TriggerMode trigger_mode
    );

    // Distortion calibration object to handle processing of calibration images and calculation of calibration parameters
    std::unique_ptr<CalibrateDistortion> distortion_calibrator_;
    // Calibration utility objects for each camera to assist with distortion correction and other calibration tasks
    std::array<CalUtils, static_cast<size_t>(PiTrac::LMCameras::NUM_CAMERAS)> cal_utils_;
    // Calibration database interface to store and retrieve calibration data and camera settings
    std::shared_ptr<CalibrationData> calibration_data_;
    // Ball detector object to handle ball detection in viewfinder mode
    std::unique_ptr<BallDetector> ball_detector_;
    // Messaging interfaces for publishing image frames
    std::unique_ptr<MessagePublisher> data_publisher_;
    // Buffers for storing captured frames from the cameras for potential use in calibration and streaming
    std::array<std::shared_ptr<FrameBuffer>, static_cast<size_t>(PiTrac::LMCameras::NUM_CAMERAS)> frame_buffer_;

    std::unique_ptr<FrameCodec> frame_codec_;

    std::shared_ptr<libcamera::CameraManager> camera_manager_;
    std::array<std::unique_ptr<GSCameraInterface>, static_cast<size_t>(PiTrac::LMCameras::NUM_CAMERAS)> camera_;
    std::array<std::atomic<bool>, static_cast<size_t>(PiTrac::LMCameras::NUM_CAMERAS)> pause_stream_;
    std::array<std::atomic<bool>, static_cast<size_t>(PiTrac::LMCameras::NUM_CAMERAS)> apply_calibrations_to_viewfinder_;
    std::array<std::atomic<bool>, static_cast<size_t>(PiTrac::LMCameras::NUM_CAMERAS)> realtime_pattern_detection_;
    std::atomic<bool> enable_ball_detection_;
    std::array<uint64_t, static_cast<size_t>(PiTrac::LMCameras::NUM_CAMERAS)> frame_counter_;
    CodecParams frame_codec_params_;
    // Calibration command handling
    std::mutex calibration_queue_mutex_;
    CalibrationModel current_calibration_model_;
    // Calibration data containers
    std::array<CameraIntrinsics_Type, static_cast<size_t>(PiTrac::LMCameras::NUM_CAMERAS)> camera_matrix_;
    std::array<CalibrationEntry_Type, static_cast<size_t>(PiTrac::LMCameras::NUM_CAMERAS)> cal_entry_;
    std::array<DistortionCoefficients_Type, static_cast<size_t>(PiTrac::LMCameras::NUM_CAMERAS)> dist_coeffs_;
    std::array<CameraControlSettings_Type, static_cast<size_t>(PiTrac::LMCameras::NUM_CAMERAS)> current_camera_settings_;
    // Buffers for accumulating calibration data
    std::array<std::vector<cv::Point2f>, static_cast<size_t>(PiTrac::LMCameras::NUM_CAMERAS)> last_corners_;
    std::array<std::vector<cv::Point3f>, static_cast<size_t>(PiTrac::LMCameras::NUM_CAMERAS)> last_object_points_;
    std::array<std::vector<std::vector<cv::Point2f> >, static_cast<size_t>(PiTrac::LMCameras::NUM_CAMERAS)> calibration_corners_buffer_;
    std::array<std::vector<std::vector<cv::Point3f> >, static_cast<size_t>(PiTrac::LMCameras::NUM_CAMERAS)> calibration_object_points_buffer_;
};
} // namespace PiTrac

#endif // CAMERA_AGENT_H