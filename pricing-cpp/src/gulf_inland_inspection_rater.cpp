// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandInspectionRater::GulfInlandInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland inspection");
    }
}

double GulfInlandInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandInspectionRater::baseRate(const GulfInlandInspectionInput& in) const {
    const double rate = lookup("GULF_INLAND_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> GulfInlandInspectionRater::validate(const GulfInlandInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfInlandInspectionRater::rateDiscountByRoute(const GulfInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INSPECTION.DISCOUNTBYROUTE", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInspectionRater::rateCommission(const GulfInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INSPECTION.COMMISSION", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInspectionRater::rateLoadingForPeril(const GulfInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INSPECTION.LOADINGFORPERIL", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInspectionRater::rateSurcharge(const GulfInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INSPECTION.SURCHARGE", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInspectionRater::rateLevyByRoute(const GulfInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INSPECTION.LEVYBYROUTE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInspectionRater::rateLoadingForTerm(const GulfInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INSPECTION.LOADINGFORTERM", 1.10);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandInspectionRater::rateReserve(const GulfInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_INSPECTION.RESERVE", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
