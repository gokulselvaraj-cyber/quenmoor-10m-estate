// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineInsuredRater::ApacMarineInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine insured");
    }
}

double ApacMarineInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineInsuredRater::baseRate(const ApacMarineInsuredInput& in) const {
    const double rate = lookup("APAC_MARINE_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacMarineInsuredRater::validate(const ApacMarineInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacMarineInsuredRater::rateLoadingForPeril(const ApacMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSURED.LOADINGFORPERIL", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineInsuredRater::rateReserveForPeril(const ApacMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSURED.RESERVEFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineInsuredRater::rateExcess(const ApacMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSURED.EXCESS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineInsuredRater::rateLevyByRoute(const ApacMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSURED.LEVYBYROUTE", 0.85);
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

}  // namespace qnm::pricing
