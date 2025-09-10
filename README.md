# rosserial for MAX32655

Please see [rosserial on the ROS wiki](http://wiki.ros.org/rosserial) for more information.

## Getting started

After installing ROS noetic, install the dependencies with:

```shell
sudo apt install ros-noetic-rosserial ros-noetic-rosserial-client ros-noetic-rosserial-msgs ros-noetic-rosserial-python
```

Then, you can clone this repository and create a workspace:

```shell
source /opt/ros/noetic/setup.bash
mkdir -p ws/src
git clone <link to repo>
cp -avr rosserial_max32655 ws/src
cd ws
catkin_make
source devel/setup.bash
```

Now, you can copy one example application and make the libraries:

```shell
cp -avr ws/src/rosserial_max32655/src/ros_lib/examples/pubsub .
cd pubsub
rosrun rosserial_max32655 make_libraries.py .
```

Build that as a standard [MSDK](https://analogdevicesinc.github.io/msdk/USERGUIDE/) example.