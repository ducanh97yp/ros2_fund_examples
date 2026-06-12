/*
* @file minimal_pub.cpp
* @brief A simple ROS 2 publisher node that publishes String messages to a topic.
* This example demonstrates how to create a publisher node in ROS 2 using C++. The node publishes a String message containing a greeting and a count that increments with each published message. The publisher uses a timer to publish messages at regular intervals (every 500 milliseconds). The node also logs informational messages when it starts and each time it publishes a message.      
* @author anhnd
* @date 2024-06-01
* @version 1.0
*
*copyright (c) 2024 anhnd. All rights reserved.
*/

#include "rclcpp/rclcpp.hpp"  // Include the ROS 2 C++ client library header
#include "std_msgs/msg/string.hpp"  // Include the header for the String message type

using namespace std::chrono_literals;  // Use the chrono literals for time durations

class MinimalPublisher : public rclcpp::Node  // Define a class that inherits from rclcpp::Node
{
public:
  MinimalPublisher() : Node("minimal_publisher"), count_(0)  // Constructor initializes the node and count
  {
    publisher_ = this->create_publisher<std_msgs::msg::String>("topic1", 10);  // Create a publisher for String messages on the "topic1" with a queue size of 10
    timer_ = this->create_wall_timer(500ms, std::bind(&MinimalPublisher::timer_callback, this));  // Create a timer that calls the timer_callback function every 500 milliseconds
  
    RCLCPP_INFO(this->get_logger(), "Publisher node has been started.");  // Log an informational message when the publisher node starts
  }

  void timer_callback()  // Define the callback function that will be called by the timer
  {
    auto message = std_msgs::msg::String();  // Create a new String message
    message.data = "Hello, world! " + std::to_string(count_++);  // Set the data field of the message to a string with the current count
    publisher_->publish(message);  // Publish the message to the topic
    RCLCPP_INFO(this->get_logger(), "Published: '%s'", message.data.c_str());  // Log an informational message with the published data
  }

private:
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;  // Declare a shared pointer for the publisher
  rclcpp::TimerBase::SharedPtr timer_;
  size_t count_;  // Declare a variable to keep track of the count of messages published

};

int main(int argc, char * argv[])  // Main function
{
  rclcpp::init(argc, argv);  // Initialize the ROS 2 system
  rclcpp::spin(std::make_shared<MinimalPublisher>());  // Create an instance of the MinimalPublisher class and spin it to process callbacks
  rclcpp::shutdown();  // Shutdown the ROS 2 system when done
  return 0;  // Return success
}