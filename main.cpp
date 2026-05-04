#include <bits/stdc++.h>

using namespace std;

struct Bogie
{
    string code;
    int distance;
};

/*
    @author: Bharg Mahajan
    @description: This program simulates the merging of two trains based on their station distances. It reads the train compositions from an input file, processes the bogies based on their distances from a specific station (HYB), and outputs the arrival and departure compositions of the trains. The program uses C++14 features and is designed to handle various edge cases, such as empty trains after merging.
    @time complexity: O(n log n) due to sorting the merged bogies, where n is the total number of bogies in both trains.
    @space complexity: O(n) for storing the bogies of both trains and the merged train, where n is the total number of bogies in both trains.
*/
class Train
{
public:
    map<string, int> stationDistances = {{"CHN", 0}, {"SLM", 350}, {"BLR", 550}, {"KRN", 900}, {"HYB", 1200}, {"NGP", 1600}, {"ITJ", 1900}, {"BPL", 2000}, {"AGA", 2500}, {"NDL", 2700}, {"TVC", 0}, {"SRR", 300}, {"MAQ", 600}, {"MAO", 1000}, {"PNE", 1400}, {"PTA", 3800}, {"NJP", 4200}, {"GHY", 4700}};

    map<string, int> getDistB()
    {
        map<string, int> db = stationDistances;
        db["HYB"] = 2000;
        db["NGP"] = 2400;
        db["ITJ"] = 2700;
        db["BPL"] = 2800;
        return db;
    }

    void processTrain(string line, vector<Bogie> &train, int hybDist, map<string, int> &distMap)
    {
        stringstream ss(line);
        string word;

        while (ss >> word)
        {
            if (word == "ENGINE")
                continue;
            int d = distMap[word];
            if (d >= hybDist)
                train.push_back({word, d});
        }
    }

    vector<Bogie> merge(vector<Bogie> &trainA, vector<Bogie> &trainB, map<string, int> &distMap)
    {
        vector<Bogie> merged;

        for (auto &b : trainA)
        {
            if (b.code != "HYB")
                merged.push_back({b.code, stationDistances[b.code] - 1200});
        }

        for (auto &b : trainB)
        {
            if (b.code != "HYB")
                merged.push_back({b.code, distMap[b.code] - 2000});
        }

        if (merged.empty())
            cout << "JOURNEY_ENDED" << endl;
        else
        {
            sort(merged.begin(), merged.end(), [](const Bogie &a, const Bogie &b)
                 {
            if (a.distance == b.distance) return false; 
            return a.distance > b.distance; });

        }
        return merged;
    }

    void printTrain(const vector<Bogie> &train)
    {
        for (const auto &b : train)
            cout << " " << b.code;
        cout << endl;
    }
};

int main(int argc, char *argv[])
{

    string filename = argv[1];
    ifstream inputFile(filename);

    if (!inputFile.is_open())
        return 0;

    string lineA, lineB;
    getline(inputFile, lineA);
    getline(inputFile, lineB);

    Train t;

    vector<Bogie> trainA, trainB;
    auto distBMap = t.getDistB();

    t.processTrain(lineA, trainA, 1200, t.stationDistances);
    t.processTrain(lineB, trainB, 2000, distBMap);

    cout << "ARRIVAL TRAIN_A ENGINE";
    t.printTrain(trainA);

    cout << "ARRIVAL TRAIN_B ENGINE";
    t.printTrain(trainB);

    vector<Bogie> merged=t.merge(trainA, trainB, t.stationDistances);

    cout << "DEPARTURE TRAIN_AB ENGINE ENGINE";
    t.printTrain(merged);

    inputFile.close();
    return 0;
}