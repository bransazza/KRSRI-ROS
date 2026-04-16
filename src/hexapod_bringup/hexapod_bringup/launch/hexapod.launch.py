from launch import LaunchDescription
from launch.actions import ExecuteProcess

def generate_launch_description():

    return LaunchDescription([

        # ===============================
        # SENSOR NODE
        # ===============================
        ExecuteProcess(
            cmd=[
                'gnome-terminal', '--', 'bash', '-c',
                'source ~/KRSRI2026/install/setup.bash && ros2 run hexapod_sensor sensor_uart_node; exec bash'
            ],
            output='screen'
        ),

        # ===============================
        # ACTUATOR NODE
        # ===============================
        ExecuteProcess(
            cmd=[
                'gnome-terminal', '--', 'bash', '-c',
                'source ~/KRSRI2026/install/setup.bash && ros2 run aktuator actuator_uart_node; exec bash'
            ],
            output='screen'
        ),

        # ===============================
        # FSM NODE
        # ===============================
        ExecuteProcess(
            cmd=[
                'gnome-terminal', '--', 'bash', '-c',
                'source ~/KRSRI2026/install/setup.bash && ros2 run hexapod_controller fsm_node; exec bash'
            ],
            output='screen'
        ),

    ])