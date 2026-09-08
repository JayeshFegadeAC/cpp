#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class DataProcessor
{
public:
    virtual void loadData(const string& source) = 0;
    virtual void processData() = 0;
    virtual void exportResult(const string& destination) = 0;
    virtual string processorType() const = 0;
    virtual int recordCount() const = 0;

    virtual void printSummary() const
    {
        cout << "Processor: " << processorType() << endl;
        cout << "Records: " << recordCount() << endl;
    }

    virtual ~DataProcessor() {}
};


class CSVProcessor : public DataProcessor
{
    vector<string> records;

public:
    void loadData(const string& source) override
    {
        records = {
            "name,john",
            "city,mumbai",
            "course,cpp",
            "marks,85",
            "status,pass"
        };
    }

    void processData() override
    {
        for (string& s : records)
            transform(s.begin(), s.end(), s.begin(), ::toupper);
    }

    void exportResult(const string& destination) override
    {
        cout << "[CSV EXPORT -> " << destination << "]" << endl;

        for (string s : records)
            cout << s << endl;
    }

    string processorType() const override
    {
        return "CSV Processor";
    }

    int recordCount() const override
    {
        return records.size();
    }
};


class SensorStreamProcessor : public DataProcessor
{
    vector<double> readings;
    double mean, minimum, maximum;

public:
    void loadData(const string& source) override
    {
        readings = {23.4, 21.8, 25.1, 24.6,
                    22.9, 26.3, 23.8, 24.2};
    }

    void processData() override
    {
        double sum = 0;

        minimum = readings[0];
        maximum = readings[0];

        for (double x : readings)
        {
            sum += x;

            if (x < minimum)
                minimum = x;

            if (x > maximum)
                maximum = x;
        }

        mean = sum / readings.size();
    }

    void exportResult(const string& destination) override
    {
        cout << "[SENSOR EXPORT -> " << destination << "]" << endl;
        cout << "Mean: " << mean << endl;
        cout << "Min: " << minimum << endl;
        cout << "Max: " << maximum << endl;
    }

    string processorType() const override
    {
        return "Sensor Stream Processor";
    }

    int recordCount() const override
    {
        return readings.size();
    }

    double getMean() const
    {
        return mean;
    }
};


int main()
{
    vector<DataProcessor*> pipeline;

    pipeline.push_back(new CSVProcessor());
    pipeline.push_back(new SensorStreamProcessor());

    for (auto* p : pipeline)
    {
        p->loadData("source_data");
        p->processData();
        p->printSummary();
        p->exportResult("output_dir");

        cout << "-------------------" << endl;
    }

    // DataProcessor dp;
    // Error: DataProcessor is an abstract class.

    for (auto* p : pipeline)
        delete p;

    return 0;
}

/*
Output-

Processor: CSV Processor
Records: 5
[CSV EXPORT -> output_dir]
NAME,JOHN
CITY,MUMBAI
COURSE,CPP
MARKS,85
STATUS,PASS
-------------------
Processor: Sensor Stream Processor
Records: 8
[SENSOR EXPORT -> output_dir]
Mean: 24.0125
Min: 21.8
Max: 26.3
-------------------
*/