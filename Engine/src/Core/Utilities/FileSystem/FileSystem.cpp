#include "Lumina/Core/Utilities/FileSystem/FileSystem.h"
#include "Lumina/Core/Utilities/Log/Log.h"
#include <fstream>

namespace Lumina 
{
	bool FileSystem::Exists(const std::filesystem::path& path)
	{
		bool result = std::filesystem::exists(path);

		if (!result) LM_CORE_ERROR("Path does not exist : '{}'", path.string());

		return result;
	}

	bool FileSystem::CreateDirectory(const std::filesystem::path& path)
	{
		bool result = std::filesystem::create_directories(path);

		if (!result) LM_CORE_ERROR("Failed to create directory : '{}'", path.string());

		return result;
	}

	bool FileSystem::Remove(const std::filesystem::path& path)
	{
		bool result = std::filesystem::remove(path);

		if (!result) LM_CORE_ERROR("Failed to remove file or empty directory : '{}'", path.string());

		return result;
	}

	bool FileSystem::Copy(
		const std::filesystem::path& from,
		const std::filesystem::path& to)
	{
		std::error_code ec;
		bool result = std::filesystem::copy_file(
			from,
			to,
			std::filesystem::copy_options::overwrite_existing,
			ec);

		if (ec)
		{
			LM_CORE_ERROR("Failed to copy '{}' -> '{}': {}",
				from.string(),
				to.string(),
				ec.message());
		}

		return result;
	}

	std::string FileSystem::ReadText(const std::filesystem::path& path)
	{
		std::ifstream file(path, std::ios::in);

		if (!file.is_open())
		{
			LM_CORE_ERROR("Failed to open file: {}", path.string());
			return {};
		}

		std::stringstream stream;
		stream << file.rdbuf();

		return stream.str();
	}

	bool FileSystem::WriteText(
		const std::filesystem::path& path,
		const std::string& text)
	{
		std::ofstream file(path, std::ios::out);

		if (!file.is_open())
		{
			LM_CORE_ERROR("Failed to write file: {}", path.string());
			return false;
		}

		file << text;

		file.flush();

		return true;
	}

	std::vector<uint8_t> FileSystem::ReadBinary(
		const std::filesystem::path& path)
	{
		std::ifstream file(path, std::ios::binary | std::ios::ate);

		if (!file.is_open())
		{
			LM_CORE_ERROR("Failed to open file: {}", path.string());
			return {};
		}

		std::streamsize size = file.tellg();

		if (size <= 0)
		{
			LM_CORE_ERROR("Invalid file size: {}", path.string());
			return {};
		}

		file.seekg(0, std::ios::beg);

		std::vector<uint8_t> buffer(size);

		if (!file.read(reinterpret_cast<char*>(buffer.data()), size))
		{
			LM_CORE_ERROR("Failed to read binary file: {}", path.string());
			return {};
		}

		return buffer;
	}

	bool FileSystem::WriteBinary(
		const std::filesystem::path& path,
		const std::vector<uint8_t>& data)
	{
		std::ofstream file(path, std::ios::binary);

		if (!file.is_open())
		{
			LM_CORE_ERROR("Failed to write binary file: {}", path.string());
			return false;
		}

		file.write(
			reinterpret_cast<const char*>(data.data()),
			data.size());

		file.flush();

		return true;
	}

	std::filesystem::path FileSystem::GetWorkingDirectory()
	{
		return std::filesystem::current_path();
	}

	bool FileSystem::SetWorkingDirectory(
		const std::filesystem::path& path)
	{
		std::error_code ec;

		std::filesystem::current_path(path, ec);

		if (ec)
		{
			LM_CORE_ERROR(
				"Failed to set working directory '{}': {}",
				path.string(),
				ec.message());

			return false;
		}

		return true;
	}
}