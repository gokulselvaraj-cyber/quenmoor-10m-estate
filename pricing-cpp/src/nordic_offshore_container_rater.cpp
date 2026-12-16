// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_offshore_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicOffshoreContainerRater::NordicOffshoreContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic offshore container");
    }
}

double NordicOffshoreContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicOffshoreContainerRater::baseRate(const NordicOffshoreContainerInput& in) const {
    const double rate = lookup("NORDIC_OFFSHORE_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicOffshoreContainerRater::validate(const NordicOffshoreContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicOffshoreContainerRater::rateLoadingByAge(const NordicOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_CONTAINER.LOADINGBYAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreContainerRater::rateExcessByClass(const NordicOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_CONTAINER.EXCESSBYCLASS", 1.00);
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

double NordicOffshoreContainerRater::rateLoadingForTerm(const NordicOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_CONTAINER.LOADINGFORTERM", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreContainerRater::rateCommission(const NordicOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_CONTAINER.COMMISSION", 0.95);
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

double NordicOffshoreContainerRater::rateDiscountByAge(const NordicOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_CONTAINER.DISCOUNTBYAGE", 0.95);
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

}  // namespace qnm::pricing
