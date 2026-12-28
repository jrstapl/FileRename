#include <algorithm>
#include <cstdlib>
#include <deque>
#include <filesystem>
#include <iostream>
#include <vector>

bool argument_present(char **begin, char **end, const std::string &argument) {
  return std::find(begin, end, argument) != end;
}

char *get_argument(char **begin, char **end, const std::string &argument) {

  char **it = std::find(begin, end, argument);
  if (it != end && ++it != end) {
    return *it;
  }
  return 0;
}

int main(int argc, char *argv[]) {
  if (argc < 4 || argument_present(argv, argv + argc, "-h")) {
    std::cout
        << "Usage:\n"
        << "fr -d <directory to search> -p <pattern to search for> -t <pattern "
           "replace>\nOptional Flags:\n-r (recursive)\n-v (verbose)\n--dry-run "
           "(dry "
           "run)\n--remove (remove pattern)"
        << std::endl;
    return EXIT_FAILURE;
  }
  bool recursive = argument_present(argv, argv + argc, "-r");
  bool verbose = argument_present(argv, argv + argc, "-v");
  bool dry_run = argument_present(argv, argv + argc, "--dry-run");
  bool should_remove_pattern = argument_present(argv, argv + argc, "--remove");

  char *input_directory = get_argument(argv, argv + argc, "-d");
  if (input_directory == 0) {
    std::cerr << "Please provide input directory [-d]" << std::endl;
    return EXIT_FAILURE;
  }
  char *search_pattern = get_argument(argv, argv + argc, "-p");
  if (search_pattern == 0) {
    std::cerr << "Please provide search pattern [-p]" << std::endl;
    return EXIT_FAILURE;
  }
  std::string search_string = std::string(search_pattern);
  char *replace_pattern = get_argument(argv, argv + argc, "-t");

  if (replace_pattern == 0 && !should_remove_pattern) {
    std::cerr << "Please provide replace pattern [-t] or specify pattern is to "
                 "be removed [--remove]"
              << std::endl;
    return EXIT_FAILURE;
  }
  std::string replace_string;
  if (should_remove_pattern) {
    replace_string = std::string("");
  } else {

    replace_string = std::string(replace_pattern);
  }

  if (verbose) {
    std::cerr << "Searching: " << input_directory << "\n";
    std::cerr << "\tFor `" << search_pattern << "`" << "\n";
    if (should_remove_pattern) {
      std::cerr << "\t And removing." << std::endl;

    } else {
      std::cerr << "\tReplacing With `" << replace_string << "`" << std::endl;
    }
  }

  const std::filesystem::path search_directory = input_directory;
  if (!std::filesystem::exists(search_directory)) {
    std::cerr << "Unable to find search directory " << search_directory
              << std::endl;
    return EXIT_FAILURE;
  }

  std::deque<std::filesystem::path> dirs_to_search{search_directory};

  // TODO: is recursive_directory_iterator better?

  while (!dirs_to_search.empty()) {
    const auto current_search_dir = dirs_to_search.front();
    for (const auto &entry :
         std::filesystem::directory_iterator(current_search_dir)) {
      auto entry_name = entry.path().filename().string();
      if (entry.is_directory()) {
        dirs_to_search.push_back(entry);
        continue;
      }
      auto start_pos = entry_name.find(search_string);
      if (start_pos != std::string::npos) {
        entry_name.replace(start_pos, search_string.length(), replace_string);
        std::filesystem::path new_file = entry.path().filename().parent_path();
        new_file += entry_name;
        if (dry_run) {
          std::cerr << "Found: " << entry.path() << std::endl;
          std::cerr << "Replacing: " << entry.path().parent_path() / new_file
                    << std::endl;
        } else {
          std::filesystem::rename(entry.path(),
                                  entry.path().parent_path() / new_file);
        }
      }
    }
    dirs_to_search.pop_front();
  }

  return EXIT_SUCCESS;
}
