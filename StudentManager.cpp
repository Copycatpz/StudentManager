#include "StudentManager.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <filesystem>
#include <sstream>
#include <unordered_set>
bool StudentManager::add(long long id, const std::string &name, double score)
{
    if (!std::isfinite(score) || score < 0 || score > 100)
        return 0;
    auto it = Students.find(id);
    if (it != Students.end())
    {
        if (it->second.exist)
            return 0;
        it->second.name = name;
        it->second.score = score;
        it->second.exist = 1;
    }
    else
    {
        Students.emplace(id, Student{name, score, 1});
        ids.push_back(id);
    }
    cache_valid = 0;
    return 1;
}
bool StudentManager::del(long long id)
{
    auto it = Students.find(id);
    if (it == Students.end() || !it->second.exist)
        return 0;
    it->second.exist = 0;
    cache_valid = 0;
    return 1;
}
const Student *StudentManager::findStudent(long long id) const
{
    auto it = Students.find(id);
    if (it == Students.end() || !it->second.exist)
        return nullptr;
    return &it->second;
}
void StudentManager::rebuildCache()
{
    cache.clear();
    for (auto id : ids)
    {
        if (Students.at(id).exist)
            cache.push_back(id);
    }
    std::sort(cache.begin(), cache.end(),
              [this](long long x, long long y)
              {
                  if (Students.at(x).score != Students.at(y).score)
                      return Students.at(x).score > Students.at(y).score;
                  else
                      return x < y;
              });
    cache_valid = 1;
}
const std::vector<long long> &StudentManager::getSortedIds()
{
    if (!cache_valid)
        rebuildCache();
    return cache;
}
bool StudentManager::updateScore(long long id, double score)
{
    if (!std::isfinite(score) || score < 0 || score > 100)
        return 0;
    auto it = Students.find(id);
    if (it == Students.end() || !it->second.exist)
        return 0;
    it->second.score = score;
    cache_valid = 0;
    return 1;
}
bool StudentManager::saveToFile(const std::string &filename) const
{
    std::ofstream out(filename);
    if (!out.is_open())
        return false;
    out << Students.size() << '\n';
    for (const auto &[id, student] : Students)
    {
        std::string tempName = student.name;
        std::replace(tempName.begin(), tempName.end(), ' ', '_');
        out << id << ' '
            << tempName << ' '
            << student.score << ' '
            << student.exist << '\n';
    }
    out << ids.size() << '\n';
    for (long long id : ids)
    {
        out << id << '\n';
    }
    return out.good();
}
bool StudentManager::loadFromFile(const std::string& filename)
{
    if (!std::filesystem::exists(filename))
        return 0;
    std::ifstream in(filename);
    if (!in.is_open())
        return 0;
    std::unordered_map<long long, Student> newStudents;
    std::vector<long long> newIds;
    long long num;
    if (!(in >> num) || num < 0)
        return 0;
    while (num--)
    {
        long long id;
        std::string name;
        double score;
        int exist;
        if (!(in >> id >> name >> score >> exist))
            return 0;
        if (exist != 0 && exist != 1)
            return 0;
        if (newStudents.find(id) != newStudents.end()
            || score < 0 || score > 100
            || !std::isfinite(score))
            return 0;
        std::replace(name.begin(), name.end(), '_', ' ');
        newStudents.emplace(
            id, Student{name, score, bool(exist)}
        );
    }
    if (!(in >> num) || num < 0)
        return 0;
    std::unordered_set<long long> temp;
    while (num--)
    {
        long long id;

        if (!(in >> id))
            return 0;

        if (!temp.insert(id).second)
            return 0;

        if (newStudents.find(id) == newStudents.end())
            return 0;

        newIds.push_back(id);
    }
    if (newStudents.size() != newIds.size())
        return 0;
    Students.swap(newStudents);
    ids.swap(newIds);
    cache.clear();
    cache_valid = 0;
    return 1;
}
