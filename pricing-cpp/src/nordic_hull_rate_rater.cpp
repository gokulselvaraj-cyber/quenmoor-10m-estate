// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullRateRater::NordicHullRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull rate");
    }
}

double NordicHullRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullRateRater::baseRate(const NordicHullRateInput& in) const {
    const double rate = lookup("NORDIC_HULL_RATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicHullRateRater::validate(const NordicHullRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicHullRateRater::rateLoadingForPeril(const NordicHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RATE.LOADINGFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRateRater::rateCommissionByClass(const NordicHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RATE.COMMISSIONBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRateRater::rateSurchargeForTerm(const NordicHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RATE.SURCHARGEFORTERM", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRateRater::rateSurchargeByAge(const NordicHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RATE.SURCHARGEBYAGE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRateRater::rateLevyForTerm(const NordicHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RATE.LEVYFORTERM", 0.95);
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

double NordicHullRateRater::rateBrokerageByClass(const NordicHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_RATE.BROKERAGEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
