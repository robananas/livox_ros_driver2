from pathlib import Path
import unittest


class ScoutQosContractTest(unittest.TestCase):
    def test_pointcloud_is_reliable_and_imu_uses_sensor_qos(self) -> None:
        source = Path("src/lddc.cpp").read_text(encoding="utf-8")
        normalized_source = " ".join(source.split())

        self.assertIn(
            "rclcpp::SensorDataQoS().keep_last(queue_size)", normalized_source
        )
        self.assertIn(
            "rclcpp::QoS(rclcpp::KeepLast(queue_size)).reliable().durability_volatile()",
            normalized_source,
        )
        self.assertIn(
            "create_publisher<PointCloud2>(topic_name, pointcloud_qos)",
            normalized_source,
        )
        self.assertIn(
            "create_publisher<CustomMsg>(topic_name, pointcloud_qos)",
            normalized_source,
        )
        self.assertIn(
            "create_publisher<ImuMsg>(topic_name, sensor_qos)",
            normalized_source,
        )


if __name__ == "__main__":
    unittest.main()
