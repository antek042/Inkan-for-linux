#include "device.hpp"

Device::Device(fs::path path_)
{
	path = path_;
}

std::optional<std::vector<fs::path>> Device::get_files() const
{
	if (!can_proceed())
		return {};

	std::vector<fs::path> vec;

	for (const auto &file : fs::directory_iterator(path))
		vec.emplace_back(file);

	return vec;
}

void Device::set_path(fs::path path_) noexcept
{
	path = path_;
}

bool Device::can_proceed() const
{
	return !fs::exists(path) || !fs::is_directory(path) ? false : true;
}