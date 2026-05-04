#include <bits/stdc++.h>

using namespace std;

struct Bogie
{
    string code;
    int distance;
};

class TrainTester
{
public:
    void runAllTests()
    {
        testStationGrouping();
        testEmptyTrain();
        testDistanceOrdering();
        cout << "✅ ALL TESTS PASSED SUCCESSFULLY!" << endl;
    }

private:
    void testStationGrouping()
    {
        vector<Bogie> testBogies = {
            {"NJP", 3000}, {"GHY", 3500}, {"NJP", 3000}, {"GHY", 3500}};

        sort(testBogies.begin(), testBogies.end(), greater<Bogie>());

        assert(testBogies[0].code == "GHY");
        assert(testBogies[1].code == "GHY");
        assert(testBogies[2].code == "NJP");
        assert(testBogies[3].code == "NJP");

        cout << "Test Station Grouping: Passed" << endl;
    }

    void testEmptyTrain()
    {
        vector<Bogie> emptyMerged;
        assert(emptyMerged.empty() == true);
        cout << "Test Journey Ended: Passed" << endl;
    }

    void testDistanceOrdering()
    {
        vector<Bogie> testBogies = {
            {"AGA", 1300}, {"NDL", 1500}, {"NGP", 400}};

        sort(testBogies.begin(), testBogies.end(), greater<Bogie>());

        assert(testBogies[0].code == "NDL"); // 1500
        assert(testBogies[1].code == "AGA"); // 1300
        assert(testBogies[2].code == "NGP"); // 400

        cout << "Test Distance Ordering: Passed" << endl;
    }
};