// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreAccumulationRater::OffshoreAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore accumulation");
    }
}

double OffshoreAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreAccumulationRater::baseRate(const OffshoreAccumulationInput& in) const {
    const double rate = lookup("OFFSHORE_ACCUMULATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> OffshoreAccumulationRater::validate(const OffshoreAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double OffshoreAccumulationRater::rateLoadingByRoute(const OffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ACCUMULATION.LOADINGBYROUTE", 0.95);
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

double OffshoreAccumulationRater::rateCommissionForPeril(const OffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ACCUMULATION.COMMISSIONFORPERIL", 1.25);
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

double OffshoreAccumulationRater::rateBrokerageByRoute(const OffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ACCUMULATION.BROKERAGEBYROUTE", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreAccumulationRater::rateBrokerageForTerm(const OffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ACCUMULATION.BROKERAGEFORTERM", 0.85);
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

}  // namespace qnm::pricing
