#pragma once
#include <filesystem>
#include <optional>
#include <vector>

namespace fs = std::filesystem;
class Device
{
public:
	Device() = default;
	Device(fs::path path_);

	std::optional<std::vector<fs::path>> get_files() const;
	bool copy_files(std::vector<fs::path> &files,
			fs::path destination) const;
	void set_path(fs::path path_) noexcept;

private:
	fs::path path;
	std::vector<fs::path> files;
};