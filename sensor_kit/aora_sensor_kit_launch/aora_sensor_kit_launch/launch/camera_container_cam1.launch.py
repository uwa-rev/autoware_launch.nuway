# Copyright 2022 Clyde McQueen
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#    http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

"""
Example pipeline using rclcpp_components.

This launches the gscam and other nodes into a container so that they run in the same process.
"""

from launch import LaunchDescription
from launch_ros.actions import ComposableNodeContainer
from launch_ros.descriptions import ComposableNode


def generate_launch_description():
    cam1_config = (
    'udpsrc port=5000 caps="application/x-rtp,media=video,encoding-name=H264,payload=96" '
    '! rtph264depay '
    '! avdec_h264 '
    '! videoconvert '
    '! videoflip method=rotate-180'
    )
    cam2_config = (
    'udpsrc port=5001 caps="application/x-rtp,media=video,encoding-name=H264,payload=96" '
    '! rtph264depay '
    '! avdec_h264 '
    '! videoconvert '
    '! videoflip method=rotate-180'
    )
    camera_info_url = 'package://gscam/examples/uncalibrated_parameters.ini'

    return LaunchDescription([ComposableNodeContainer(
        name='gscam_container_cam_1',
        namespace='',
        package='rclcpp_components',
        executable='component_container_mt',
        composable_node_descriptions=[

            # GSCam driver
            ComposableNode(
                namespace='cam_1',
                package='gscam',
                plugin='gscam::GSCam',
                name='gscam_node_cam_1',
                parameters=[{
                    'gscam_config': cam1_config,
                    'camera_info_url': camera_info_url,
                    'frame_id': 'cam_1'
                }],
                # Future-proof: enable zero-copy IPC when it is available
                # https://github.com/ros-perception/image_common/issues/212
                extra_arguments=[{'use_intra_process_comms': True}],
            ),
        ],
        output='screen',
    )])
