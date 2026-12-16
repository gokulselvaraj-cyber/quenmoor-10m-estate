// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitInsuredRater::TransitInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit insured");
    }
}

double TransitInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitInsuredRater::baseRate(const TransitInsuredInput& in) const {
    const double rate = lookup("TRANSIT_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> TransitInsuredRater::validate(const TransitInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double TransitInsuredRater::rateExcessByClass(const TransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSURED.EXCESSBYCLASS", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitInsuredRater::rateExcessByAge(const TransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSURED.EXCESSBYAGE", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitInsuredRater::rateCommission(const TransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSURED.COMMISSION", 1.00);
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

double TransitInsuredRater::rateDiscountByClass(const TransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSURED.DISCOUNTBYCLASS", 1.25);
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

double TransitInsuredRater::rateLoadingByClass(const TransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSURED.LOADINGBYCLASS", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitInsuredRater::rateExcessForTerm(const TransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSURED.EXCESSFORTERM", 1.25);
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

double TransitInsuredRater::rateLoading(const TransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSURED.LOADING", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
