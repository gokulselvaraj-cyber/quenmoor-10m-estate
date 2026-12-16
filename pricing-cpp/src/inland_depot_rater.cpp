// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandDepotRater::InlandDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland depot");
    }
}

double InlandDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandDepotRater::baseRate(const InlandDepotInput& in) const {
    const double rate = lookup("INLAND_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> InlandDepotRater::validate(const InlandDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double InlandDepotRater::rateDiscountByAge(const InlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEPOT.DISCOUNTBYAGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandDepotRater::rateExcessByAge(const InlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEPOT.EXCESSBYAGE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandDepotRater::rateReserve(const InlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEPOT.RESERVE", 0.95);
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

double InlandDepotRater::rateLoading(const InlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEPOT.LOADING", 0.85);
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

}  // namespace qnm::pricing
