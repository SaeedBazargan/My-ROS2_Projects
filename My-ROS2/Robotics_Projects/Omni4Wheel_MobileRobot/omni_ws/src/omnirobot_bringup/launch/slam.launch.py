import os

from launch import LaunchDescription
from launch.actions import EmitEvent, RegisterEventHandler
from launch_ros.actions import LifecycleNode
from launch_ros.event_handlers import OnStateTransition
from launch_ros.events.lifecycle import ChangeState
from launch.events import matches_action
from ament_index_python.packages import get_package_share_path
from lifecycle_msgs.msg import Transition

def generate_launch_description():
    pkg_path = get_package_share_path('omnirobot_bringup')
    slam_params = os.path.join(pkg_path, 'config', 'slam_params.yaml')

    slam_node = LifecycleNode(
        package='slam_toolbox',
        executable='async_slam_toolbox_node',
        name='slam_toolbox',
        namespace='',
        output='screen',
        parameters=[
            slam_params,
            {'use_sim_time': True}
        ]
    )

    # Step 1: Configure SLAM Toolbox
    configure_event = EmitEvent(
        event=ChangeState(
            lifecycle_node_matcher=matches_action(slam_node),
            transition_id=Transition.TRANSITION_CONFIGURE)
    )

    # Step 2: Activate SLAM Toolbox after configuration
    activate_event = RegisterEventHandler(
        OnStateTransition(
            target_lifecycle_node=slam_node,
            goal_state='inactive',
            entities=[
                EmitEvent(
                    event=ChangeState(
                        lifecycle_node_matcher=matches_action(slam_node),
                        transition_id=Transition.TRANSITION_ACTIVATE
                    )
                )
            ]
        )
    )

    return LaunchDescription([
        slam_node,
        activate_event,
        configure_event
    ])