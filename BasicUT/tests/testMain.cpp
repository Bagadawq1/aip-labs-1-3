#include "Converter.h"
#include "MassConverter.h"
#include <cmath>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class CFixture
{
    struct Test
    {
        std::string name;
        std::function<bool()> run;
    };
    std::vector<Test> tests;

public:
    void AddTest(const std::string& name, std::function<bool()> run)
    {
        tests.push_back({name, run});
    }

    int Run() const
    {
        int failed = 0;
        std::cout << "Running " << tests.size() << " tests...\n";
        for (const Test& t : tests)
        {
            bool ok = false;
            try
            {
                ok = t.run();
            }
            catch (const std::exception& e)
            {
                std::cout << e.what() << '\n';
            }
            if (!ok)
                ++failed;
            std::cout << (ok ? "[PASS] " : "[FAIL] ") << t.name << '\n';
        }
        std::cout << "Results: " << tests.size() - failed << " passed, "
                  << failed << " failed\n";
        return failed == 0 ? 0 : 1;
    }
};

bool Equal(double actual, double expected)
{
    return std::fabs(actual - expected) < 1e-9;
}

bool ThrowsInvalid(std::function<void()> action)
{
    try
    {
        action();
    }
    catch (const std::invalid_argument&)
    {
        return true;
    }
    return false;
}

int main()
{
    CFixture f;
    using L = NConverter::EConversionType;
    using M = NMassConverter::EMassConversionType;

    auto length = [&](std::string name, L type, double input, double expected)
    {
        f.AddTest(name, [=] { return Equal(NConverter::Convert(input, type), expected); });
        f.AddTest(name + "Zero", [=] { return Equal(NConverter::Convert(0, type), 0); });
    };
    length("MillimeterToMeter", L::MillimeterToMeter, 1500, 1.5);
    length("CentimeterToMeter", L::CentimeterToMeter, 75, 0.75);
    length("DecimeterToMeter", L::DecimeterToMeter, 23, 2.3);
    length("MeterToKilometer", L::MeterToKilometer, 4500, 4.5);
    f.AddTest("NegativeLength", [] {
        return ThrowsInvalid([] { NConverter::Convert(-1, L::MillimeterToMeter); });
    });
    f.AddTest("UnsupportedLength", [] {
        return ThrowsInvalid([] { NConverter::Convert(12, L::UnsupportedConversion); });
    });

    auto mass = [&](std::string name, M type, double input, double expected)
    {
        f.AddTest(name, [=] {
            return Equal(NMassConverter::Convert(input, type), expected);
        });
    };
    mass("MilligramToGram", M::MilligramToGram, 1250, 1.25);
    mass("GramToKilogram", M::GramToKilogram, 500, 0.5);
    mass("KilogramToTon", M::KilogramToTon, 2700, 2.7);
    mass("TonToKilogram", M::TonToKilogram, 1.5, 1500);
    mass("PoundToKilogram", M::PoundToKilogram, 2, 0.90718474);
    mass("ZeroMass", M::MilligramToGram, 0, 0);
    mass("SmallMass", M::GramToKilogram, 0.001, 0.000001);
    mass("LargeMass", M::TonToKilogram, 1000000, 1000000000);
    f.AddTest("NegativeMass", [] {
        return ThrowsInvalid([] { NMassConverter::Convert(-1, M::TonToKilogram); });
    });
    f.AddTest("UnsupportedMass", [] {
        return ThrowsInvalid([] { NMassConverter::Convert(1, M::UnsupportedConversion); });
    });
    return f.Run();
}
