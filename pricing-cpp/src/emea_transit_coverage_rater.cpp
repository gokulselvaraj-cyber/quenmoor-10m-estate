// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitCoverageRater::EmeaTransitCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit coverage");
    }
}

double EmeaTransitCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitCoverageRater::baseRate(const EmeaTransitCoverageInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaTransitCoverageRater::validate(const EmeaTransitCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaTransitCoverageRater::rateLevyByClass(const EmeaTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COVERAGE.LEVYBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCoverageRater::rateLoadingByAge(const EmeaTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COVERAGE.LOADINGBYAGE", 0.95);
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

double EmeaTransitCoverageRater::rateSurcharge(const EmeaTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COVERAGE.SURCHARGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCoverageRater::rateLevyByAge(const EmeaTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COVERAGE.LEVYBYAGE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCoverageRater::rateExcess(const EmeaTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COVERAGE.EXCESS", 1.00);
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

double EmeaTransitCoverageRater::rateBrokerageByRoute(const EmeaTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_COVERAGE.BROKERAGEBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
