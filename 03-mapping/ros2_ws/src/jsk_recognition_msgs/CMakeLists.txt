cmake_minimum_required(VERSION 3.16)
project(jsk_recognition_msgs)

find_package(ament_cmake REQUIRED)

find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(pcl_msgs REQUIRED)
find_package(jsk_footstep_msgs REQUIRED)

find_package(rosidl_default_generators REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/Accuracy.msg"
  "msg/BoundingBoxArray.msg"
  "msg/BoundingBoxMovement.msg"
  "msg/BoundingBox.msg"
  "msg/BoundingBoxArrayWithCameraInfo.msg"
  "msg/Circle2DArray.msg"
  "msg/Circle2D.msg"
  "msg/ClassificationResult.msg"
  "msg/ClusterPointIndices.msg"
  "msg/ColorHistogramArray.msg"
  "msg/ColorHistogram.msg"
  "msg/DepthCalibrationParameter.msg"
  "msg/DepthErrorResult.msg"
  "msg/ExifTags.msg"
  "msg/ExifGPSInfo.msg"
  "msg/HeightmapConfig.msg"
  "msg/Histogram.msg"
  "msg/HistogramWithRangeBin.msg"
  "msg/HistogramWithRange.msg"
  "msg/HistogramWithRangeArray.msg"
  "msg/HumanSkeleton.msg"
  "msg/HumanSkeletonArray.msg"
  "msg/ICPResult.msg"
  "msg/ImageDifferenceValue.msg"
  "msg/Int32Stamped.msg"
  "msg/Label.msg"
  "msg/LabelArray.msg"
  "msg/LineArray.msg"
  "msg/Line.msg"
  "msg/ModelCoefficientsArray.msg"
  "msg/Object.msg"
  "msg/ObjectArray.msg"
  "msg/PanoramaInfo.msg"
  "msg/ParallelEdgeArray.msg"
  "msg/ParallelEdge.msg"
  "msg/PlotData.msg"
  "msg/PointsArray.msg"
  "msg/PolygonArray.msg"
  "msg/PosedCameraInfo.msg"
  "msg/RectArray.msg"
  "msg/Rect.msg"
  "msg/RotatedRect.msg"
  "msg/RotatedRectStamped.msg"
  "msg/SimpleHandle.msg"
  "msg/SimpleOccupancyGridArray.msg"
  "msg/SimpleOccupancyGrid.msg"
  "msg/SlicedPointCloud.msg"
  "msg/SnapItRequest.msg"
  "msg/SparseImage.msg"
  "msg/SparseOccupancyGridArray.msg"
  "msg/SparseOccupancyGridCell.msg"
  "msg/SparseOccupancyGridColumn.msg"
  "msg/SparseOccupancyGrid.msg"
  "msg/Spectrum.msg"
  "msg/TimeRange.msg"
  "msg/TorusArray.msg"
  "msg/Torus.msg"
  "msg/TrackerStatus.msg"
  "msg/TrackingStatus.msg"
  "msg/BoolStamped.msg"
  "msg/VectorArray.msg"
  "msg/WeightedPoseArray.msg"
  "msg/ContactSensor.msg"
  "msg/ContactSensorArray.msg"
  "msg/PlotDataArray.msg"
  "msg/Segment.msg"
  "msg/SegmentStamped.msg"
  "msg/SegmentArray.msg"
  "msg/PeoplePose.msg"
  "msg/PeoplePoseArray.msg"
  "msg/HandPose.msg"
  "msg/HandPoseArray.msg"
  "srv/CallPolygon.srv"
  "srv/CallSnapIt.srv"
  "srv/CheckCircle.srv"
  "srv/CheckCollision.srv"
  "srv/EnvironmentLock.srv"
  "srv/EuclideanSegment.srv"
  "srv/ICPAlign.srv"
  "srv/ICPAlignWithBox.srv"
  "srv/NonMaximumSuppression.srv"
  "srv/PolygonOnEnvironment.srv"
  "srv/RobotPickupReleasePoint.srv"
  "srv/SaveMesh.srv"
  "srv/SetDepthCalibrationParameter.srv"
  "srv/SetLabels.srv"
  "srv/SetPointCloud2.srv"
  "srv/SetTemplate.srv"
  "srv/SnapFootstep.srv"
  "srv/SwitchTopic.srv"
  "srv/TowerPickUp.srv"
  "srv/TowerRobotMoveCommand.srv"
  "srv/TransformScreenpoint.srv"
  "srv/UpdateOffset.srv"
  "srv/WhiteBalancePoints.srv"
  "srv/WhiteBalance.srv"
  DEPENDENCIES pcl_msgs jsk_footstep_msgs
  )


# From https://github.com/jsk-ros-pkg/jsk_recognition/pull/2345
# Install header files directly into ${CATKIN_PACKAGE_INCLUDE_DESTINATION}.
# If the package has setup.py and modules under src/${PROJECT_NAME}/,
# install python executables directly into ${CATKIN_PACKAGE_BIN_DESTINATION}.
# However, if it doesn't have setup.py, directories including python executables
# should be installed recursively into ${CATKIN_PACKAGE_SHARE_DESTINATION}.
# Also, other directories like 'launch' or 'sample' must be installed
# recursively into ${CATKIN_PACKAGE_SHARE_DESTINATION}.
# Be careful that 'launch' and 'launch/' are different: the former is directory
# and the latter is each content.
install(DIRECTORY sample scripts
  DESTINATION share/${PROJECT_NAME}
  USE_SOURCE_PERMISSIONS
)

ament_package()
