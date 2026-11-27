#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

struct Person {
    string name;
    int age;
};

int main() {
    int n;
    cout << "Enter number of persons: ";
    cin >> n;

    // Step 1: save the persons in persons.txt
    ofstream outFile("persons.txt");
    for (int i = 0; i < n; i++) {
        Person p;
        cout << "Enter name and age for person " << (i + 1) << ": ";
        cin >> p.name >> p.age;
        outFile << p.name << " " << p.age << "\n";
    }
    outFile.close();

    // Step 2: load them into a vector of Person
    ifstream inFile("persons.txt");
    vector<Person> persons;
    Person temp;
    while (inFile >> temp.name >> temp.age) {
        persons.push_back(temp);
    }
    inFile.close();

    if (persons.empty()) {
        cout << "No data found in file.\n";
        return 0;
    }

    Person youngest = persons[0];
    Person oldest = persons[0];

    for (size_t i = 1; i < persons.size(); i++) {
        if (persons[i].age < youngest.age) {
            youngest = persons[i];
        }
        if (persons[i].age > oldest.age) {
            oldest = persons[i];
        }
    }

    // Save the youngest and the oldest in results.txt
    ofstream resFile("results.txt");
    resFile << "Youngest person: " << youngest.name << " (" << youngest.age << ")\n";
    resFile << "Oldest person: " << oldest.name << " (" << oldest.age << ")\n";
    resFile.close();

    cout << "Youngest: " << youngest.name << " (" << youngest.age << ")\n";
    cout << "Oldest: " << oldest.name << " (" << oldest.age << ")\n";
    cout << "Results saved to results.txt\n";

    return 0;
}
