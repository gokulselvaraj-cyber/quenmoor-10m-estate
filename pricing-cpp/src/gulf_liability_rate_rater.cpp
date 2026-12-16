// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityRateRater::GulfLiabilityRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability rate");
    }
}

double GulfLiabilityRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityRateRater::baseRate(const GulfLiabilityRateInput& in) const {
    const double rate = lookup("GULF_LIABILITY_RATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfLiabilityRateRater::validate(const GulfLiabilityRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double GulfLiabilityRateRater::rateSurchargeForTerm(const GulfLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RATE.SURCHARGEFORTERM", 1.00);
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

double GulfLiabilityRateRater::rateBrokerageByRoute(const GulfLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RATE.BROKERAGEBYROUTE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityRateRater::rateLevyByClass(const GulfLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RATE.LEVYBYCLASS", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityRateRater::rateExcess(const GulfLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RATE.EXCESS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
