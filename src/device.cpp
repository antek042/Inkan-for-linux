#include "device.hpp"

Device::Device(fs::path path_)
{
	path = path_;
}

std::optional<std::vector<fs::path>> Device::get_files() const
{
	if (!fs::exists(path) || !fs::is_directory(path))
		return {};

	std::vector<fs::path> vec;

	for (const auto &file : fs::directory_iterator(path))
		vec.emplace_back(file);

	return vec;
}

bool Device::copy_files(std::vector<fs::path> &files,
			fs::path destination) const
{
	if (!fs::exists(destination))
		return false;

	for (auto &file : files)
		fs::copy_file(file, destination / file.filename(),
			      fs::copy_options::overwrite_existing);

	return true;
}

void Device::set_path(fs::path path_) noexcept
{
	path = path_;
}
