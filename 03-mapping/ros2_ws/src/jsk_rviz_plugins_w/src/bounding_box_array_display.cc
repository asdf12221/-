#include <bounding_box_array_display.hh>

namespace jsk {
namespace rviz_plugins {

BoundingBoxArrayDisplay::BoundingBoxArrayDisplay()
  : rviz_common::RosTopicDisplay<jsk_recognition_msgs::msg::BoundingBoxArray>()
  , marker_common_(std::make_unique<MarkerCommon>(this))
{
  no_label_color_property_ = new rviz_common::properties::ColorProperty(
    "No Label Color",
    QColor(255.0, 255.0, 255.0),
    "Color to draw unlabelled boundingboxes.",
    this,
    SLOT(updateProperty()));
  left_cone_color_property_ = new rviz_common::properties::ColorProperty(
    "Left Cone Color",
    QColor(255.0, 0, 0),
    "Color to draw left boundingboxes.",
    this,
    SLOT(updateProperty()));
  right_cone_color_property_ = new rviz_common::properties::ColorProperty(
    "Right Cone Color",
    QColor(0, 0, 255.0),
    "Color to draw right boundingboxes.",
    this,
    SLOT(updateProperty()));
  start_cone_color_property_ = new rviz_common::properties::ColorProperty(
    "Start Cone Color",
    QColor(0, 255.0, 255.0),
    "Color to draw cyclist boundingboxes.",
    this,
    SLOT(updateProperty()));
  other_color_property_ = new rviz_common::properties::ColorProperty(
    "Other Color",
    QColor(0, 0, 0),
    "Color to draw other boundingboxes.",
    this,
    SLOT(updateProperty()));

  alpha_property_ = new rviz_common::properties::FloatProperty(
    "Alpha",
    0.7f,
    "Amount of transparency to apply to the boundingbox.",
    this,
    SLOT(updateProperty()));
  alpha_property_->setMin(0);
  alpha_property_->setMax(1);
}

void
BoundingBoxArrayDisplay::onInitialize()
{
  RTDClass::onInitialize();
  marker_common_->initialize(context_, scene_node_);

  topic_property_->setValue("bounding_box_array");
  topic_property_->setDescription("BoundingBoxArray topic to subscribe to.");
}

void
BoundingBoxArrayDisplay::load(const rviz_common::Config& config)
{
  Display::load(config);
  marker_common_->load(config);
}

void
BoundingBoxArrayDisplay::updateProperty()
{
  if (msg_cache_ != nullptr) {
    processMessage(msg_cache_);
  }
}

void
BoundingBoxArrayDisplay::processMessage(BoundingBoxArray::ConstSharedPtr msg)
{
  msg_cache_ = msg;
  marker_common_->clearMarkers();
  for (auto idx = 0u; idx < msg->boxes.size(); idx++) {
    const auto marker_ptr = get_marker(msg->boxes[idx]);
    marker_ptr->ns = "bounding_box";
    marker_ptr->header = msg->header;
    marker_ptr->id = static_cast<int>(idx);
    marker_common_->addMessage(marker_ptr);
  }
}

visualization_msgs::msg::Marker::SharedPtr
BoundingBoxArrayDisplay::get_marker(const BoundingBox& box) const
{
  auto marker = std::make_shared<Marker>();

  marker->type = Marker::CUBE;
  marker->action = Marker::ADD;
  marker->color.a = alpha_property_->getFloat();

  QColor color;
  switch (box.label) {
    case 0:
      color = left_cone_color_property_->getColor();
      break;
    case 1:
      color = right_cone_color_property_->getColor();
      break;
    case 2:
      color = start_cone_color_property_->getColor();
      break;
    case 100:
      color = no_label_color_property_->getColor();
      break;
    default:
      color = other_color_property_->getColor();
      break;
  }

  marker->color.r = static_cast<float>(color.redF());
  marker->color.g = static_cast<float>(color.greenF());
  marker->color.b = static_cast<float>(color.blueF());
  marker->pose.position.x = static_cast<double>(box.pose.position.x);
  marker->pose.position.y = static_cast<double>(box.pose.position.y);
  marker->pose.position.z = static_cast<double>(box.pose.position.z) + static_cast<double>(box.dimensions.z / 2);
  marker->pose.orientation.x = static_cast<double>(box.pose.orientation.x);
  marker->pose.orientation.y = static_cast<double>(box.pose.orientation.y);
  marker->pose.orientation.z = static_cast<double>(box.pose.orientation.z);
  marker->pose.orientation.w = static_cast<double>(box.pose.orientation.w);
  marker->scale.x = static_cast<double>(box.dimensions.x);
  marker->scale.y = static_cast<double>(box.dimensions.y);
  marker->scale.z = static_cast<double>(box.dimensions.z);

  return marker;
}

void
BoundingBoxArrayDisplay::update(float wall_dt, float ros_dt)
{
  marker_common_->update(wall_dt, ros_dt);
}

void
BoundingBoxArrayDisplay::reset()
{
  RosTopicDisplay::reset();
  marker_common_->clearMarkers();
}

}
}

#include <pluginlib/class_list_macros.hpp>
PLUGINLIB_EXPORT_CLASS(jsk::rviz_plugins::BoundingBoxArrayDisplay, rviz_common::Display)

