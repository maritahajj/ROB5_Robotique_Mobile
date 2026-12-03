from pathlib import Path

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    package_share = Path(get_package_share_directory('robmob_bringup'))
    config = package_share / 'rviz' / 'robmob.rviz'

    return LaunchDescription([
        Node(
            package='rviz2',
            executable='rviz2',
            arguments=['-d', str(config)],
            parameters=[{'use_sim_time': True}],
            output='screen',
        ),
    ])
