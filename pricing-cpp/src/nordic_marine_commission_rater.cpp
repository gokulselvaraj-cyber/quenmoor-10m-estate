// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineCommissionRater::NordicMarineCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine commission");
    }
}

double NordicMarineCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineCommissionRater::baseRate(const NordicMarineCommissionInput& in) const {
    const double rate = lookup("NORDIC_MARINE_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicMarineCommissionRater::validate(const NordicMarineCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double NordicMarineCommissionRater::rateCommissionForTerm(const NordicMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_COMMISSION.COMMISSIONFORTERM", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineCommissionRater::rateLoadingByAge(const NordicMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_COMMISSION.LOADINGBYAGE", 0.95);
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

double NordicMarineCommissionRater::rateBrokerageByClass(const NordicMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_COMMISSION.BROKERAGEBYCLASS", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineCommissionRater::rateDiscountByAge(const NordicMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_COMMISSION.DISCOUNTBYAGE", 0.95);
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

double NordicMarineCommissionRater::rateLoading(const NordicMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_COMMISSION.LOADING", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
