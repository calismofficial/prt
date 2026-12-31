#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <string_view>
#include <vector>

int main(int argc, char* argv[])
{
  if (argc < 2)
    std::cout << "Usage: prt <command>\n";

  std::vector<std::string> args{};
  for (std::size_t i = 1; i < argc; ++i)
    args.push_back(argv[i]);

  const char* env{ std::getenv("HOME") };
  if (env == nullptr)
    return -2;

  std::filesystem::path home{ std::string{ env } };
  std::filesystem::path data_dir{ home / ".local/share/prt" };
  if (!std::filesystem::is_directory(data_dir))
    std::filesystem::create_directories(data_dir);

  std::filesystem::path db_path{ data_dir / "prt.db" };
  std::fstream file{ db_path, std::ios::in };
  if (!file.is_open())
  {
    if (!std::filesystem::exists(db_path))
    {
      file.close();
      file.open(db_path, std::ios::out);
    }
    else
      return -1;
  }

  std::vector<std::string> projects{};
  std::string project{};
  while (std::getline(file, project))
    projects.push_back(project);

  file.close();

  /// NEXT SESSION:
  /// open up a database here of all the projects in the queue
  /// order needs to be maintained. the database should be located
  /// in the data_dir path. then, prt just parses the command
  /// and returns what it wants from the queue.
  /// commands to implement:
  /// recent, list, upcoming.

  std::string cmd{ args.front() };
  if (cmd.empty())
    return -3;

  if (cmd == "recent")
  {
    if (projects.empty())
    {
      std::cout << "No projects...\n";
      return 0;
    }

    std::cout << projects.front() << '\n';
  }

  if (cmd == "add")
  {
    if (args.size() > 1)
      for (std::size_t i{ 1 }; i < args.size(); ++i)
        projects.push_back(args[i]);
    else
      std::cout << "Usage: prt add [name of project]\n";
  }

  if (cmd == "remove")
  {
    if (projects.empty())
    {
      std::cout << "No projects to remove\n";
      return 0;
    }

    if (args.size() > 1)
    {
      std::vector<std::vector<std::string>::iterator> its{};
      its.reserve(args.size() - 1);
      for (std::size_t i{ 1 }; i < args.size(); ++i)
      {
        std::vector<std::string>::iterator it{ std::find_if(projects.begin(), projects.end(), [&args, &i](std::string s) { return s == args[i]; }) };
        its.push_back(it);
      }

      for (auto& i : its)
      {
        if (i != projects.end())
          projects.erase(i);
      }
    }
    else
      std::cout << "Usage: prt remove [name of project]\n";
  }

  file.open(db_path, std::ios::out | std::ios::trunc);
  for (const auto& p : projects)
    file << p << '\n';
  file.close();

  return 0;
}
