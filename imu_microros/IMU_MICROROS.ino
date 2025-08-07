#include <micro_ros_arduino.h>
#include <Wire.h>
#include <LSM6.h>

#include <stdio.h>
#include <rcl/rcl.h>
#include <rcl/error_handling.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>

#include <sensor_msgs/msg/imu.h>

#define LED_PIN 2
#define LSB_m_s_2 0.00059820565
#define LSB_rad_s 2*PI*4.375/(1000*180)

#define RCCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){error_loop();}}
#define RCSOFTCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){}}

rcl_publisher_t publisher;
sensor_msgs__msg__Imu msg;
rclc_executor_t executor;
rclc_support_t support;
rcl_allocator_t allocator;
rcl_node_t node;

LSM6 imu;

void error_loop(){
  while(1){
    Serial.print("ddrt");
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    delay(100);
  }
}

void setup() {
  set_microros_wifi_transports("maheshwari", "maheshwari65", "192.168.0.108", 8888);

  allocator = rcl_get_default_allocator();
  Wire.begin();

  if (!imu.init())
  {
    Serial.println("Failed to detect and initialize IMU!");
    while (1);
  }
  imu.enableDefault();

  //create init_options
  RCCHECK(rclc_support_init(&support, 0, NULL, &allocator));

  // create node
  RCCHECK(rclc_node_init_default(&node, "publisher_node", "", &support));

  RCCHECK(rclc_publisher_init_default(
    &publisher,
    &node,
    ROSIDL_GET_MSG_TYPE_SUPPORT(sensor_msgs, msg, Imu),
    "imu/data_raw"));

  msg.angular_velocity.x = 0;
  msg.angular_velocity.y = 0;
  msg.angular_velocity.z = 0;

  msg.linear_acceleration.x = 0;
  msg.linear_acceleration.y = 0;
  msg.linear_acceleration.z = 0;

  msg.orientation.x = 0;
  msg.orientation.y = 0;
  msg.orientation.z = 0;
  msg.orientation.w = 1;


  // create executor
  RCCHECK(rclc_executor_init(&executor, &support.context, 1, &allocator));
  Serial.begin(115200);
}

void loop() {
  imu.read();

  struct timespec ts;
  clock_gettime(CLOCK_REALTIME, &ts);

  msg.header.stamp.sec = ts.tv_sec;
  msg.header.stamp.nanosec = ts.tv_nsec;
  msg.header.frame_id.data = (char*)"imu_link";  // Example frame ID
  msg.header.frame_id.size = strlen(msg.header.frame_id.data);
  msg.header.frame_id.capacity = msg.header.frame_id.size + 1;

  msg.angular_velocity.x = LSB_rad_s*imu.g.x;
  msg.angular_velocity.y = LSB_rad_s*imu.g.y;
  msg.angular_velocity.z = LSB_rad_s*imu.g.z;

  msg.linear_acceleration.x = LSB_m_s_2*imu.a.x;
  msg.linear_acceleration.y = LSB_m_s_2*imu.a.y;
  msg.linear_acceleration.z = LSB_m_s_2*imu.a.z;


  RCSOFTCHECK(rcl_publish(&publisher, &msg, NULL));
  RCCHECK(rclc_executor_spin_some(&executor, RCL_MS_TO_NS(100)));
  delay(50);
}
