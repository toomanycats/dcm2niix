// Preview of the planned C++17 object-oriented layer. Not yet part of the build.
#pragma once

#include <cstdio>
#include <memory>
#include <string>

// Writes a JSON object to a file one key at a time, in the exact layout the
// head side car uses today. Keys are written in call order; nothing is buffered
// beyond the string being escaped.
class JsonWriter {
  public:
	explicit JsonWriter(const std::string &path) : fp_(std::fopen(path.c_str(), "wb"), &std::fclose), path_(path) {
		if (fp_)
			std::fputs("{\n", fp_.get());
	}
	bool ok() const { return fp_ != nullptr && !failed_; }

	void str(const std::string &key, const std::string &value) {
		begin(key);
		if (fp_)
			std::fprintf(fp_.get(), "\"%s\"", escape(value).c_str());
	}
	void num(const std::string &key, double value) {
		if (!(value > 0.0)) // legacy json_Float: skip non-finite and non-positive values
			return;
		begin(key);
		if (fp_)
			std::fprintf(fp_.get(), "%g", value);
	}

	// Closes the object; returns false if any write or the close failed.
	bool finish() {
		if (!fp_)
			return false;
		std::fputs("\n}\n", fp_.get());
		failed_ = failed_ || std::ferror(fp_.get()) != 0;
		failed_ = (std::fclose(fp_.release()) != 0) || failed_;
		if (failed_)
			std::remove(path_.c_str()); // fail closed: never leave a truncated side car
		return !failed_;
	}

  private:
	void begin(const std::string &key) {
		if (!fp_)
			return;
		if (count_++ > 0)
			std::fputs(",\n", fp_.get());
		std::fprintf(fp_.get(), "\t\"%s\": ", key.c_str());
	}

	static std::string escape(const std::string &in) {
		std::string out;
		out.reserve(in.size() * 2);
		for (unsigned char c : in) {
			if (c == '"' || c == '\\') {
				out += '\\';
				out += static_cast<char>(c);
			} else if (c >= 1 && c <= 7) {
				continue;
			} else if (c >= 8 && c <= 13) {
				static const char *map[] = {"\\b", "\\t", "\\n", "\\\\", "\\f", "\\r"};
				out += map[c - 8];
			} else if (c >= 128) { // Latin-1 to UTF-8
				out += static_cast<char>(0xC0 | (c >> 6));
				out += static_cast<char>(0x80 | (c & 0x3F));
			} else {
				out += static_cast<char>(c);
			}
		}
		return out;
	}

	std::unique_ptr<std::FILE, int (*)(std::FILE *)> fp_;
	std::string path_;
	int count_ = 0;
	bool failed_ = false;
};
