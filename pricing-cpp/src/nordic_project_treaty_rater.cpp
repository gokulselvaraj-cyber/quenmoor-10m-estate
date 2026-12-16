// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectTreatyRater::NordicProjectTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project treaty");
    }
}

double NordicProjectTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectTreatyRater::baseRate(const NordicProjectTreatyInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_TREATY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicProjectTreatyRater::validate(const NordicProjectTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicProjectTreatyRater::rateSurchargeByRoute(const NordicProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_TREATY.SURCHARGEBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectTreatyRater::rateLevyByClass(const NordicProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_TREATY.LEVYBYCLASS", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectTreatyRater::rateDiscountByRoute(const NordicProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_TREATY.DISCOUNTBYROUTE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectTreatyRater::rateBrokerageByRoute(const NordicProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_TREATY.BROKERAGEBYROUTE", 1.25);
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

double NordicProjectTreatyRater::rateLoadingByClass(const NordicProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_TREATY.LOADINGBYCLASS", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectTreatyRater::rateCommissionByRoute(const NordicProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_TREATY.COMMISSIONBYROUTE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectTreatyRater::rateLoadingForPeril(const NordicProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_TREATY.LOADINGFORPERIL", 1.00);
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

}  // namespace qnm::pricing
