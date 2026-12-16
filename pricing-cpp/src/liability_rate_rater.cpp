// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityRateRater::LiabilityRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability rate");
    }
}

double LiabilityRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityRateRater::baseRate(const LiabilityRateInput& in) const {
    const double rate = lookup("LIABILITY_RATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> LiabilityRateRater::validate(const LiabilityRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double LiabilityRateRater::rateBrokerageByClass(const LiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RATE.BROKERAGEBYCLASS", 1.00);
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

double LiabilityRateRater::rateReserveForPeril(const LiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RATE.RESERVEFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityRateRater::rateBrokerageByAge(const LiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RATE.BROKERAGEBYAGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityRateRater::rateLevyByRoute(const LiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RATE.LEVYBYROUTE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
