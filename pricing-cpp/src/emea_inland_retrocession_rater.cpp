// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandRetrocessionRater::EmeaInlandRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland retrocession");
    }
}

double EmeaInlandRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandRetrocessionRater::baseRate(const EmeaInlandRetrocessionInput& in) const {
    const double rate = lookup("EMEA_INLAND_RETROCESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaInlandRetrocessionRater::validate(const EmeaInlandRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaInlandRetrocessionRater::rateReserve(const EmeaInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RETROCESSION.RESERVE", 0.85);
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

double EmeaInlandRetrocessionRater::rateDiscountByAge(const EmeaInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RETROCESSION.DISCOUNTBYAGE", 1.25);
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

double EmeaInlandRetrocessionRater::rateExcessByRoute(const EmeaInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RETROCESSION.EXCESSBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRetrocessionRater::rateDiscountByRoute(const EmeaInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RETROCESSION.DISCOUNTBYROUTE", 1.00);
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

double EmeaInlandRetrocessionRater::rateBrokerageByAge(const EmeaInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RETROCESSION.BROKERAGEBYAGE", 0.85);
    if (in.gross_amount > 1000) {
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
