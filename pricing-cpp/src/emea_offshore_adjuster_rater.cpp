// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreAdjusterRater::EmeaOffshoreAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore adjuster");
    }
}

double EmeaOffshoreAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreAdjusterRater::baseRate(const EmeaOffshoreAdjusterInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaOffshoreAdjusterRater::validate(const EmeaOffshoreAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaOffshoreAdjusterRater::rateReserveForPeril(const EmeaOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ADJUSTER.RESERVEFORPERIL", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAdjusterRater::rateLevy(const EmeaOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ADJUSTER.LEVY", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAdjusterRater::rateCommissionForPeril(const EmeaOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ADJUSTER.COMMISSIONFORPERIL", 0.95);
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

double EmeaOffshoreAdjusterRater::rateDiscountByClass(const EmeaOffshoreAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ADJUSTER.DISCOUNTBYCLASS", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
