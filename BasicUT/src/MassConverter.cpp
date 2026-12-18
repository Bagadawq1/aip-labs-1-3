#include "MassConverter.h"
#include <cmath>
#include <stdexcept>

namespace NMassConverter
{
double Convert(double in, EMassConversionType ct)
{
    if (!std::isfinite(in) || in < 0)
        throw std::invalid_argument("Mass must be finite and non-negative");

    switch (ct)
    {
        case EMassConversionType::MilligramToGram:
        case EMassConversionType::GramToKilogram:
        case EMassConversionType::KilogramToTon:
            return in / 1000.0;
        case EMassConversionType::TonToKilogram:
            return in * 1000.0;
        case EMassConversionType::PoundToKilogram:
            return in * 0.45359237;
        default:
            throw std::invalid_argument("Invalid mass conversion type");
    }
}
}
