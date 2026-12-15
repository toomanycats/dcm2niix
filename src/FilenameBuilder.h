// Preview of the planned C++17 object-oriented layer. Not yet part of the build.
#pragma once

#include <cstdio>
#include <string>
#include <utility>

// Builds an output file name from a base (already expanded from the -f template)
// and a closed set of post-fixes. Post-fixes are appended in a fixed order, so the
// same inputs always give the same name. A name that already exists is an error:
// the caller must not overwrite it or invent a new suffix.
class FilenameBuilder {
  public:
	explicit FilenameBuilder(std::string base) : name_(std::move(base)) {}

	// Call in the documented order (see FILENAMING.md): coil, TR, echo, image number, noRF,
	// imaginary, fieldmaphz, real, ph, dixon, label, trigger delay, Raw, PS.
	FilenameBuilder &postfix(const std::string &tag) {
		name_ += tag;
		return *this;
	}

	std::string str() const { return sanitize(name_); }

	// Returns false when <path>.nii or <path>.nii.gz exists.
	static bool isFree(const std::string &path) {
		for (const char *ext : {".nii", ".nii.gz"}) {
			std::FILE *f = std::fopen((path + ext).c_str(), "rb");
			if (f) {
				std::fclose(f);
				return false;
			}
		}
		return true;
	}

  private:
	static std::string sanitize(std::string s) {
		if (s.empty())
			return "dcm2nii_invalidName";
		if (s[0] == '.')
			s[0] = '_'; // never a hidden file
		std::string out;
		for (char c : s) {
			const bool bad = std::string("\\ <>:;\"$*|?`").find(c) != std::string::npos || static_cast<unsigned char>(c) < 32;
			if (bad)
				c = '_';
			if (c == '_' && !out.empty() && out.back() == '_')
				continue; // collapse repeated underscores
			out += c;
		}
		return out;
	}

	std::string name_;
};
