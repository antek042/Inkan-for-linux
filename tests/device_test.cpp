#include "device.hpp"
#include <gtest/gtest.h>

TEST(DeviceTest, device_get_files_get_files)
{
	Device device("device_test_get_files_files/");
	auto files_vec = device.get_files();

	ASSERT_TRUE(files_vec.has_value())
		<< "Directory should exist with test files";

	ASSERT_EQ(files_vec->size(), 4) << "Should have 4 files";

	std::set<std::string> files_set;
	for (const auto &file : *files_vec) {
		files_set.insert(file.string());
	}

	for (int i = 0; i < 4; i++) {
		auto target_path = "device_test_get_files_files/" +
				   std::to_string(i) + ".txt";
		EXPECT_TRUE(files_set.count(target_path) > 0)
			<< "Missing file: " << target_path;
	}
}

TEST(DeviceTest, device_get_files_get_files_error)
{
	Device device("xyz/");
	auto files_vec = device.get_files();
	ASSERT_FALSE(files_vec.has_value())
		<< "Directory should return nullopt";
}

TEST(DeviceTest, device_copy_files)
{
	Device device("device_test_copy_files/source");
	auto source_files_vec = device.get_files().value();

	std::set<std::string> source_files_set;
	for (const auto &file : source_files_vec) {
		source_files_set.insert(file.filename().string());
	}

	device.copy_files(source_files_vec, "device_test_copy_files/dest");
	Device dest_device("device_test_copy_files/dest");
	auto dest_files_vec = dest_device.get_files().value();

	for (const auto &file : dest_files_vec) {
		EXPECT_TRUE(source_files_set.count(file.filename().string()) >
			    0)
			<< "Missing copied file: " << file.filename().string();
	}
}