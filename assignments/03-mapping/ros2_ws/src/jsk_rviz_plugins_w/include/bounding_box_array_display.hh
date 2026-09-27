//
// @Walker
//

#pragma once

#include <memory>

#include <jsk_recognition_msgs/msg/bounding_box_array.hpp>
#include <rviz_common/display.hpp>
#include <rviz_common/properties/color_property.hpp>
#include <rviz_common/properties/float_property.hpp>
#include <rviz_default_plugins/displays/marker/marker_common.hpp>
#include <rviz_default_plugins/displays/marker_array/marker_array_display.hpp>

namespace jsk {
namespace rviz_plugins {

class BoundingBoxArrayDisplay
  : public rviz_common::RosTopicDisplay<jsk_recognition_msgs::msg::BoundingBoxArray>
{
  Q_OBJECT

public:
  using MarkerCommon = rviz_default_plugins::displays::MarkerCommon;
  using Marker = visualization_msgs::msg::Marker;
  using BoundingBox = jsk_recognition_msgs::msg::BoundingBox;
  using BoundingBoxArray = jsk_recognition_msgs::msg::BoundingBoxArray;

  BoundingBoxArrayDisplay();
  void onInitialize() override;
  void load(const rviz_common::Config& config) override;
  void update(float wall_dt, float ros_dt) override;
  void reset() override;

private Q_SLOTS:
  void updateProperty();

private:
  void processMessage(BoundingBoxArray::ConstSharedPtr array) override;

  // Convert box message to a marker message
  Marker::SharedPtr get_marker(const BoundingBox& box) const;

  std::unique_ptr<MarkerCommon> marker_common_;
  BoundingBoxArray::ConstSharedPtr msg_cache_{};
  rviz_common::properties::ColorProperty* no_label_color_property_;
  rviz_common::properties::ColorProperty* left_cone_color_property_;
  rviz_common::properties::ColorProperty* right_cone_color_property_;
  rviz_common::properties::ColorProperty* start_cone_color_property_;
  rviz_common::properties::ColorProperty* other_color_property_;
  rviz_common::properties::FloatProperty* alpha_property_;
};

}
}
