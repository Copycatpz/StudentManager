#include "StudentManager.h"
#include "Student.h"
#include <iostream>
#include <filesystem>
int main()
{
    StudentManager s;
    while (true)
    {
        std::cout << "Load existing data? (Y/N)\n";
        std::string choice;
        std::getline(std::cin, choice);
        if (choice == "Y" || choice == "y")
        {
            std::string filename;
            std::cout << "Enter filename:";
            std::getline(std::cin, filename);
            if (s.loadFromFile(filename))
            {
                std::cout << "Loaded successfully!\n";
                break;
            }
            else
            {
                std::cout << "Couldn't load file. Try again.\n";
            }
        }
        else if (choice == "N" || choice == "n")
        {
            std::cout << "Starting with an empty database.\n";
            break;
        }
        else
        {
            std::cout << "Invalid input.\n";
        }
    }
    while (1)
    {
        std::cout << "0.Exit\n"
                  << "1.Add a new student\n"
                  << "2.Delete a student\n"
                  << "3.Find a student\n"
                  << "4.Sort by score\n"
                  << "5.Update the score\n"
                  << "6.Save to file\n"
                  << "7.Load from file\n"
                  << "Choose your action:";
        int choice;
        std::cin >> choice;
        switch (choice)
        {
        default:
            continue;
        case 0:
        {
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');
            bool done = 0;
            while (!done)
            {
                std::cout << "\nSave? (Y/N)\n";
                std::string temp;
                std::getline(std::cin, temp);
                if (temp == "Y" || temp == "y")
                {
                    std::string filename;
                    std::cout << "\nEnter filename to save as:";
                    std::getline(std::cin, filename);
                    bool saved = s.saveToFile(filename);
                    if (saved)
                    {
                        std::cout << "Saved.\n";
                        done = 1;
                    }
                    else
                    {
                        std::cout << "Couldn't be saved.\n";
                    }
                }
                else if (temp == "N" || temp == "n")
                {
                    done = 1;
                }
                else
                {
                    std::cout << "Invalid input. Please enter Y or N.\n";
                }
            }
            return 0;
        }
        case 1:
        {
            std::cout << "\nStudent ID:";
            long long id;
            std::string name;
            double score;
            std::cin >> id;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\nStudent name:";
            std::getline(std::cin, name);
            std::cout << "\nStudent score:";
            std::cin >> score;
            bool ok = s.add(id, name, score);
            if (ok)
                std::cout << "\nStudent added successfully!\n";
            else
                std::cout << "\nStudent couldn't be added.\n";
            break;
        }
        case 2:
        {
            std::cout << "\nStudent ID:";
            long long id;
            std::cin >> id;
            bool ok = s.del(id);
            if (ok)
                std::cout << "\nStudent deleted successfully!\n";
            else
                std::cout << "\nStudent couldn't be deleted.\n";
            break;
        }
        case 3:
        {
            std::cout << "\nStudent ID:";
            long long id;
            std::cin >> id;
            const Student *it = s.findStudent(id);
            if (it != nullptr)
                std::cout << "\nStudent was found!\n"
                          << "Student ID:" << id << '\n'
                          << "Student name:" << (*it).name << '\n'
                          << "Student score:" << (*it).score << '\n';
            else
                std::cout << "\nStudent couldn't be found.\n";
            break;
        }
        case 4:
        {
            std::cout << '\n';
            const std::vector<long long> &c = s.getSortedIds();
            for (long long i = 0; i < c.size(); i++)
            {
                const Student *it = s.findStudent(c[i]);
                std::cout << "Student No." << i << '\n'
                          << "Student ID:" << c[i] << '\n'
                          << "Student name:" << (*it).name << '\n'
                          << "Student score:" << (*it).score << '\n';
                std::cout << '\n';
            }
            break;
        }
        case 5:
        {
            long long id;
            double score;
            std::cout << "\nStudent ID:";
            std::cin >> id;
            std::cout << "\nStudent score:";
            std::cin >> score;
            bool ok = s.updateScore(id, score);
            if (ok)
                std::cout << "Score was updated!\n";
            else
                std::cout << "Score couldn't be updated\n";
            break;
        }
        case 6:
        {
            std::string filename;
            std::cout << "\nEnter filename to save as:";
            std::cin >> filename;
            bool ok = s.saveToFile(filename);
            if (ok)
                std::cout << "Saved.\n";
            else
                std::cout << "Couldn't be saved.\n";
            break;
        }
        case 7:
        {
            std::string filename;
            std::cout << "\nEnter filename to load from:";
            std::cin >> filename;
            bool ok = s.loadFromFile(filename);
            if (ok)
                std::cout << "Loaded.\n";
            else
                std::cout << "Couldn't be Loaded.\n";
            break;
        }
        }
    }
    return 0;
}