// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitExclusionRater::ApacTransitExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit exclusion");
    }
}

double ApacTransitExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitExclusionRater::baseRate(const ApacTransitExclusionInput& in) const {
    const double rate = lookup("APAC_TRANSIT_EXCLUSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacTransitExclusionRater::validate(const ApacTransitExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacTransitExclusionRater::rateBrokerageForTerm(const ApacTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXCLUSION.BROKERAGEFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExclusionRater::rateLevyByAge(const ApacTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXCLUSION.LEVYBYAGE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExclusionRater::rateReserve(const ApacTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXCLUSION.RESERVE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExclusionRater::rateCommissionByAge(const ApacTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXCLUSION.COMMISSIONBYAGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExclusionRater::rateExcessByRoute(const ApacTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXCLUSION.EXCESSBYROUTE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
