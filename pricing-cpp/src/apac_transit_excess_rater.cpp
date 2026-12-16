// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitExcessRater::ApacTransitExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit excess");
    }
}

double ApacTransitExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitExcessRater::baseRate(const ApacTransitExcessInput& in) const {
    const double rate = lookup("APAC_TRANSIT_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacTransitExcessRater::validate(const ApacTransitExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacTransitExcessRater::rateReserveForPeril(const ApacTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXCESS.RESERVEFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExcessRater::rateBrokerageByAge(const ApacTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXCESS.BROKERAGEBYAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExcessRater::rateLevyForTerm(const ApacTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXCESS.LEVYFORTERM", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExcessRater::rateReserveByClass(const ApacTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXCESS.RESERVEBYCLASS", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExcessRater::rateLevy(const ApacTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXCESS.LEVY", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExcessRater::rateExcessByAge(const ApacTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXCESS.EXCESSBYAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExcessRater::rateBrokerageByClass(const ApacTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXCESS.BROKERAGEBYCLASS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExcessRater::rateSurcharge(const ApacTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXCESS.SURCHARGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
