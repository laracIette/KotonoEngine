#include "File/File.h"

#include "Macros/Ensure.h"

#include <iostream>
#include <sstream>

UFile::UFile(UPath&& path)
    : path_{ Move(path) }
{
}

UFile::UFile(UPath const& path)
    : path_{ path }
{
}

auto UFile::Exists() const -> b8
{
    return path_.Exists();
}

auto UFile::Path() const -> UPath const&
{
    return path_;
}

auto UFile::Directory() const -> UPath
{
    return path_.Directory();
}

auto UFile::Name() const -> std::string
{
    return path_.Name();
}

auto UFile::Extension() const -> std::string
{
    return path_.Extension();
}

auto UFile::Stem() const -> std::string
{
    return path_.Stem();
}

auto UFile::LastWriteTime() const -> std::chrono::file_clock::time_point
{
	return std::filesystem::last_write_time(path_.ToPath());
}

auto UFile::ReadString() const -> std::optional<std::string>
{
    // Check if path exists.
    if (Ensure(Exists(), Warning, "Failed to find a file at {0}", path_.ToString()))
    {
        // Open file
        std::ifstream file{ path_.ToPath() };

        if (Ensure(file.is_open(), Warning, "Failed to open the file at {0}", path_.ToString()))
        {
            // Read file
            std::ostringstream fileContents;
            fileContents << file.rdbuf();

            file.close();

            return fileContents.str();
        }
    }

    return std::nullopt;
}

auto UFile::ReadBinary() const -> UList<u8>
{
    // Check if path exists.
    if (Ensure(Exists(), Warning, "Failed to find a file at {0}", path_.ToString()))
    {
        // Open file
        std::ifstream file{ path_.ToPath(), std::ios::ate | std::ios::binary };

        if (Ensure(file.is_open(), Warning, "Failed to open the file at {0}", path_.ToString()))
        {
            auto const fileSize{ static_cast<size>(file.tellg()) };

            UList<u8> buffer{};
            buffer.Resize(fileSize);

            file.seekg(0);
            file.read(reinterpret_cast<char*>(buffer.Data()), fileSize);

            file.close();

            return buffer;
        }
    }

    return {};
}

void UFile::WriteString(std::string_view data) const
{
    // Open file for writing in binary mode
    auto file{ OpenWrite() };

    if (Ensure(file.is_open(), Warning, "Failed to open the file at {0}", path_.ToString()))
    {
        // Write data to file
        file << data;

        // Close file
        file.close();
    }
}

void UFile::WriteBinary(USpan<u32 const> data) const
{
    // Open file for writing in binary mode
    auto file{ OpenWrite() };

    if (Ensure(file.is_open(), Warning, "Failed to open the file at {0}", path_.ToString()))
    {
        // Write data to file as binary
        file.write(reinterpret_cast<const char*>(data.Data()), data.SizeBytes());

        // Close file
        file.close();
    }
}

auto UFile::OpenWrite() const -> std::ofstream
{
    auto const parentDir{ path_.ToPath().parent_path() };

    // Create the directories if they don't exist
    if (!parentDir.empty())
    {
        std::filesystem::create_directories(parentDir);
    }

    return std::ofstream{ path_.ToPath(), std::ios::binary | std::ios::trunc };
}
