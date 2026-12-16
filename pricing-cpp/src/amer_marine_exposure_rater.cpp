// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineExposureRater::AmerMarineExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine exposure");
    }
}

double AmerMarineExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineExposureRater::baseRate(const AmerMarineExposureInput& in) const {
    const double rate = lookup("AMER_MARINE_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerMarineExposureRater::validate(const AmerMarineExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerMarineExposureRater::rateBrokerageByAge(const AmerMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXPOSURE.BROKERAGEBYAGE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExposureRater::rateExcessForTerm(const AmerMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXPOSURE.EXCESSFORTERM", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExposureRater::rateLevyForTerm(const AmerMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXPOSURE.LEVYFORTERM", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExposureRater::rateCommissionByRoute(const AmerMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXPOSURE.COMMISSIONBYROUTE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExposureRater::rateReserveByAge(const AmerMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXPOSURE.RESERVEBYAGE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExposureRater::rateDiscountForTerm(const AmerMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXPOSURE.DISCOUNTFORTERM", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExposureRater::rateSurcharge(const AmerMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXPOSURE.SURCHARGE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExposureRater::rateExcessByClass(const AmerMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXPOSURE.EXCESSBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExposureRater::rateCommissionForTerm(const AmerMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXPOSURE.COMMISSIONFORTERM", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExposureRater::rateExcessByAge(const AmerMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXPOSURE.EXCESSBYAGE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExposureRater::rateLoadingByRoute(const AmerMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXPOSURE.LOADINGBYROUTE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExposureRater::rateLevyByClass(const AmerMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXPOSURE.LEVYBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExposureRater::rateBrokerageByClass(const AmerMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXPOSURE.BROKERAGEBYCLASS", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineExposureRater::rateDiscountByRoute(const AmerMarineExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_EXPOSURE.DISCOUNTBYROUTE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
