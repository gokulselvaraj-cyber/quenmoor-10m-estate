// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineRetrocessionRater::MarineRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine retrocession");
    }
}

double MarineRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineRetrocessionRater::baseRate(const MarineRetrocessionInput& in) const {
    const double rate = lookup("MARINE_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> MarineRetrocessionRater::validate(const MarineRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double MarineRetrocessionRater::rateSurchargeForPeril(const MarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RETROCESSION.SURCHARGEFORPERIL", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineRetrocessionRater::rateExcessByAge(const MarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RETROCESSION.EXCESSBYAGE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineRetrocessionRater::rateSurchargeByAge(const MarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RETROCESSION.SURCHARGEBYAGE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineRetrocessionRater::rateLoadingForTerm(const MarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_RETROCESSION.LOADINGFORTERM", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
