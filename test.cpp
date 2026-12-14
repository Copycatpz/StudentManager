
#include <iostream>
#include <cassert>
#include <fstream>
#include <vector>
#include <filesystem>

#include "StudentManager.h"

using namespace std;

int main()
{
    const string filename = "student_test.txt";
    const string badFile = "student_bad_test.txt";

    cout << "========== StudentManager Test ==========\n\n";

    // =====================================
    // Test 1: 创建数据并保存
    // =====================================
    cout << "[Test 1] Add students and save\n";

    StudentManager manager1;

    assert(manager1.add(1001, "Zhang San", 90));
    assert(manager1.add(1002, "Li Si", 85));
    assert(manager1.add(1003, "Wang Wu", 95));

    // 删除一个学生，测试逻辑删除的持久化
    assert(manager1.del(1002));

    assert(manager1.saveToFile(filename));

    cout << "PASS\n\n";


    // =====================================
    // Test 2: 从文件恢复数据
    // =====================================
    cout << "[Test 2] Load students\n";

    StudentManager manager2;

    assert(manager2.loadFromFile(filename));

    const Student* p1 = manager2.findStudent(1001);
    const Student* p2 = manager2.findStudent(1002);
    const Student* p3 = manager2.findStudent(1003);

    assert(p1 != nullptr);
    assert(p2 == nullptr);
    assert(p3 != nullptr);

    assert(p1->name == "Zhang San");
    assert(p1->score == 90);

    assert(p3->name == "Wang Wu");
    assert(p3->score == 95);

    cout << "PASS\n\n";


    // =====================================
    // Test 3: 排序缓存重建
    // =====================================
    cout << "[Test 3] Rebuild cache\n";

    vector<long long> expected1 = {1003, 1001};

    auto sorted1 = manager2.getSortedIds();

    assert(sorted1 == expected1);

    cout << "Sorted IDs: ";
    for (long long id : sorted1)
        cout << id << " ";
    cout << "\nPASS\n\n";


    // =====================================
    // Test 4: 重复加载
    // =====================================
    cout << "[Test 4] Load the same file twice\n";

    assert(manager2.loadFromFile(filename));

    auto sorted2 = manager2.getSortedIds();

    assert(sorted2 == expected1);
    assert(sorted2.size() == 2);

    cout << "PASS\n\n";


    // =====================================
    // Test 5: 重新激活逻辑删除的学生
    // =====================================
    cout << "[Test 5] Reactivate deleted student\n";

    assert(manager2.add(1002, "Li Si", 88));

    vector<long long> expected2 = {
        1003, 1001, 1002
    };

    auto sorted3 = manager2.getSortedIds();

    assert(sorted3 == expected2);

    cout << "Sorted IDs: ";
    for (long long id : sorted3)
        cout << id << " ";
    cout << "\nPASS\n\n";


    // =====================================
    // Test 6: 损坏文件加载失败
    // =====================================
    cout << "[Test 6] Load malformed file\n";

    {
        ofstream bad(badFile);

        // 故意缺少 score 和 exist
        bad << "1\n";
        bad << "1004 Broken\n";
    }

    assert(!manager2.loadFromFile(badFile));

    // 原来的数据应该完整保留
    assert(manager2.findStudent(1001) != nullptr);
    assert(manager2.findStudent(1002) != nullptr);
    assert(manager2.findStudent(1003) != nullptr);
    assert(manager2.findStudent(1004) == nullptr);

    auto sorted4 = manager2.getSortedIds();

    assert(sorted4 == expected2);

    cout << "PASS\n\n";


    // =====================================
    // Test 7: 文件不存在
    // =====================================
    cout << "[Test 7] Load nonexistent file\n";

    assert(!manager2.loadFromFile("this_file_does_not_exist.txt"));

    // 原数据仍然存在
    assert(manager2.findStudent(1001) != nullptr);
    assert(manager2.getSortedIds() == expected2);

    cout << "PASS\n\n";


    cout << "=========================================\n";
    cout << "ALL TESTS PASSED!\n";
    cout << "=========================================\n";

    return 0;
}
