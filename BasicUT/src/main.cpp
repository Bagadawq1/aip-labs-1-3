#include "Converter.h"
#include "MassConverter.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

void Help()
{
    std::cout << "Usage: BasicUT [--mode length|mass] --in <number> --ct <type>\n"
              << "length: 0 mm->m, 1 cm->m, 2 dm->m, 3 m->km\n"
              << "mass:   0 mg->g, 1 g->kg, 2 kg->t, 3 t->kg, 4 lb->kg\n";
}

int main(int argc, char* argv[])
{
    if (argc == 1 || (argc == 2 && std::string(argv[1]) == "--help"))
    {
        Help();
        return 0;
    }

    std::string mode = "length";
    double input = 0;
    int type = -1;
    bool hasInput = false, hasType = false, hasMode = false;

    try
    {
        for (int i = 1; i < argc; i += 2)
        {
            if (i + 1 == argc)
                throw std::invalid_argument("Missing argument value");

            std::string key = argv[i], value = argv[i + 1];
            std::size_t end = 0;
            if (key == "--in" && !hasInput)
            {
                input = std::stod(value, &end);
                if (end != value.size() || !std::isfinite(input))
                    throw std::invalid_argument("Invalid number");
                hasInput = true;
            }
            else if (key == "--ct" && !hasType)
            {
                type = std::stoi(value, &end);
                if (end != value.size())
                    throw std::invalid_argument("Invalid type");
                hasType = true;
            }
            else if (key == "--mode" && !hasMode)
            {
                mode = value;
                hasMode = true;
            }
            else
                throw std::invalid_argument("Unknown or repeated argument: " + key);
        }

        if (!hasInput || !hasType)
            throw std::invalid_argument("Both --in and --ct are required");

        const char* name;
        double result;
        if (mode == "mass")
        {
            const char* names[] = {"MilligramToGram", "GramToKilogram",
                "KilogramToTon", "TonToKilogram", "PoundToKilogram"};
            auto ct = static_cast<NMassConverter::EMassConversionType>(type);
            result = NMassConverter::Convert(input, ct);
            name = names[type];
        }
        else if (mode == "length")
        {
            const char* names[] = {"MillimeterToMeter", "CentimeterToMeter",
                "DecimeterToMeter", "MeterToKilometer"};
            auto ct = static_cast<NConverter::EConversionType>(type);
            result = NConverter::Convert(input, ct);
            name = names[type];
        }
        else
            throw std::invalid_argument("Expected length or mass");

        std::cout << std::setprecision(12) << input << ' ' << name
                  << " equals " << result << '\n';
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
