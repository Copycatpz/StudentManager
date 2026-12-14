#pragma once
#include"Student.h"
#include<unordered_map>
#include<vector>
#include<string>
class StudentManager
{
    private:
        std::unordered_map<long long, Student> Students;
        std::vector<long long> ids;
        std::vector<long long> cache;
        bool cache_valid=0;
        void rebuildCache();
    public:
        StudentManager()=default;
        bool add(long long id,const std::string& name, double score);
        bool del(long long id);
        const Student* findStudent(long long id) const;
        const std::vector<long long>& getSortedIds();
        bool updateScore(long long id,double score);
        bool saveToFile(const std::string& filename) const;
        bool loadFromFile(const std::string& filename);
};