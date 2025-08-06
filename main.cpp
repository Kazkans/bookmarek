#include <fstream>
#include <string>
#include <cerrno>
#include <format>
#include <print>
#include <filesystem>
#include <stdexcept>
#include "winui.h"

// https://insanecoding.blogspot.com/2011/11/how-to-read-in-file-in-c.html
std::string get_file_contents(const char *filename)
{
  std::ifstream in(filename, std::ios::in | std::ios::binary);
  if (!in) {
    throw std::runtime_error(std::format("Cannot open file '{}' for reading.", filename));
  }
  
  std::string contents;
  in.seekg(0, std::ios::end);
  contents.resize(in.tellg());
  in.seekg(0, std::ios::beg);
  in.read(&contents[0], contents.size());
  in.close();
  
  return(contents);
}

void append_to_file(const std::string& path, const std::string& content) {
    std::ofstream file(path, std::ios::out | std::ios::app);
    if (!file) throw std::runtime_error("Cannot open file for appending.");
    file << content;
    if (!file) {
        throw std::runtime_error("Error writing to file for appending.");
    }
}

void overwrite_file(const std::string& path, const std::string& content) {
    std::ofstream file(path, std::ios::out | std::ios::trunc);
    if (!file) throw std::runtime_error("Cannot open file for writing.");
    file << content;
    if (!file) {
        throw std::runtime_error("Error writing to file.");
    }
}

void initialize(const std::string& filename) {
	const std::string html = R"(<!DOCTYPE html>
<html lang=\"en\">
<head>
  <meta charset=\"CP-1250\" />
  <meta name=\"viewport\" content=\"width=device-width, initial-scale=1\" />
  <title>URL and Description Table</title>
  <style>
    table {
      border-collapse: collapse;
      width: 60%;
      margin: 20px auto;
      font-family: Arial, sans-serif;
    }
    th, td {
      border: 1px solid #999;
      padding: 8px 12px;
      text-align: left;
    }
    th {
      background-color: #eee;
    }
    a {
      color: #1a0dab;
      text-decoration: none;
    }
    a:hover {
      text-decoration: underline;
    }
  </style>
</head>
<body>
  <table>
    <thead>
      <tr>
        <th>URL</th>
        <th>Description</th>
      </tr>
    </thead>)";
	overwrite_file(filename, html);
}
  
void append_entry(const std::string& filename, const std::string& url, const std::string& desc) {
	if(!std::filesystem::exists(filename)) {
		initialize(filename);
	}
	append_to_file(filename, std::format(R"(
	<tr>
		<td><a href="{}">{}</a></td>
		<td>{}</td>
	</tr>)", url, url, desc));
}
  
void general(const std::string& category) {
	auto [url, desc] = run_app(255, 255, 255);
	std::string filename = category + ".html";
	append_entry(filename, url, desc);
}

void specific(const std::string& category) {
	auto [_, new_category] = run_app(255, 255, 0);
	auto [url, desc] = run_app(255, 255, 255);
	std::string filename = new_category + ".html";
	append_entry(filename, url, desc);
}

void change_category() {
	auto [_, new_category] = run_app(255, 255, 0);
	if(new_category == "")
		new_category = "general";
	overwrite_file("category.txt", new_category);
}

int main(int argc, char* argv[]) {
    std::span args(argv, argc);
	if (args.size() < 2) {
        std::print("Usage: {} <mode>\n", args[0]);
        return 1;
    }

	if(!std::filesystem::exists("category.txt"))
		overwrite_file("category.txt", "general");
	std::string category = get_file_contents("category.txt");
    std::string_view mode = args[1];

    if (mode == "specific") {
        specific(category);
    } else if (mode == "category") {
        change_category();
    } else if (mode == "general") {
        general(category);
    } else {
        std::print("Unknown mode: '{}'\n", mode);
        return 1;
    }

    return 0;
}