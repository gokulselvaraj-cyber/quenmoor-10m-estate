// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineLineslipRater::ApacMarineLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine lineslip");
    }
}

double ApacMarineLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineLineslipRater::baseRate(const ApacMarineLineslipInput& in) const {
    const double rate = lookup("APAC_MARINE_LINESLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacMarineLineslipRater::validate(const ApacMarineLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacMarineLineslipRater::rateReserve(const ApacMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_LINESLIP.RESERVE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineLineslipRater::rateCommissionByAge(const ApacMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_LINESLIP.COMMISSIONBYAGE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineLineslipRater::rateSurchargeForTerm(const ApacMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_LINESLIP.SURCHARGEFORTERM", 1.00);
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

double ApacMarineLineslipRater::rateSurcharge(const ApacMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_LINESLIP.SURCHARGE", 1.25);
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

double ApacMarineLineslipRater::rateCommissionForTerm(const ApacMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_LINESLIP.COMMISSIONFORTERM", 1.25);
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

}  // namespace qnm::pricing
