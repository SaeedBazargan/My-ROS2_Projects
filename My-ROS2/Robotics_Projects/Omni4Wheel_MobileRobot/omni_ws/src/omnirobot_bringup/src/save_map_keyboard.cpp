#include <rclcpp/rclcpp.hpp>
#include <slam_toolbox/srv/save_map.hpp>
#include <iostream>
#include <memory>
#include <thread>
#include <functional>

/*
* This code replaces this command:
* ros2 service call /slam_toolbox/save_map slam_toolbox/srv/SaveMap "{name: {data: 'mymap'}}"
*/

class SaveMapKeyboard : public rclcpp::Node
{
public:
    SaveMapKeyboard() : Node("save_map_keyboard")
    {
        client_ = this->create_client<slam_toolbox::srv::SaveMap>("/slam_toolbox/save_map");
        keyboard_thread_ = std::thread(&SaveMapKeyboard::keyboard_listener, this);
        RCLCPP_INFO(this->get_logger(), "Press 'Q' to save the map.");
    }

    ~SaveMapKeyboard()
    {
        if(keyboard_thread_.joinable())
        {
            keyboard_thread_.detach();
        }
    }

private:
    rclcpp::Client<slam_toolbox::srv::SaveMap>::SharedPtr client_;
    std::thread keyboard_thread_;

    void keyboard_listener()
    {
        char key;
        while(rclcpp::ok())
        {
            if(!(std::cin >> key))
            {
                break;
            }

            RCLCPP_INFO(this->get_logger(), "Key pressed: %c", key);

            if(key == 'q' || key == 'Q')
            {
                save_map();
            }
        }
    }

    void save_map()
    {
        RCLCPP_INFO(this->get_logger(), "Saving map...");

        if(!client_->wait_for_service(std::chrono::seconds(2)))
        {
            RCLCPP_ERROR(this->get_logger(), "SaveMap service is not available!");
            return;
        }

        auto request = std::make_shared<slam_toolbox::srv::SaveMap::Request>();
        request->name.data = "mymap2";
        client_->async_send_request(request, std::bind(
                &SaveMapKeyboard::save_map_callback,
                this,
                std::placeholders::_1));

        RCLCPP_INFO(this->get_logger(), "SaveMap request sent.");
    }

    void save_map_callback(rclcpp::Client<slam_toolbox::srv::SaveMap>::SharedFuture future)
    {
        auto response = future.get();

        // RCLCPP_INFO(this->get_logger(), "1111111111: %d", response->result);
        if(response->result == response->RESULT_SUCCESS)
        {
            RCLCPP_INFO(this->get_logger(), "Map saved successfully!");
        }
        else
        {
            RCLCPP_ERROR(this->get_logger(), "Failed to save map!");
        }
    }
};

int main(int argc, char ** argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<SaveMapKeyboard>();
    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}