// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerAdjusterRater::ApacBrokerAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker adjuster");
    }
}

double ApacBrokerAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerAdjusterRater::baseRate(const ApacBrokerAdjusterInput& in) const {
    const double rate = lookup("APAC_BROKER_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacBrokerAdjusterRater::validate(const ApacBrokerAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacBrokerAdjusterRater::rateLoadingByAge(const ApacBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ADJUSTER.LOADINGBYAGE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerAdjusterRater::rateBrokerageForTerm(const ApacBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ADJUSTER.BROKERAGEFORTERM", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerAdjusterRater::rateDiscountByRoute(const ApacBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ADJUSTER.DISCOUNTBYROUTE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerAdjusterRater::rateDiscount(const ApacBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ADJUSTER.DISCOUNT", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerAdjusterRater::rateExcessByClass(const ApacBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ADJUSTER.EXCESSBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerAdjusterRater::rateDiscountForPeril(const ApacBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ADJUSTER.DISCOUNTFORPERIL", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerAdjusterRater::rateLoading(const ApacBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ADJUSTER.LOADING", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerAdjusterRater::rateBrokerageByClass(const ApacBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ADJUSTER.BROKERAGEBYCLASS", 1.10);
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

double ApacBrokerAdjusterRater::rateBrokerageByRoute(const ApacBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ADJUSTER.BROKERAGEBYROUTE", 0.85);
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

double ApacBrokerAdjusterRater::rateDiscountByAge(const ApacBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ADJUSTER.DISCOUNTBYAGE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerAdjusterRater::rateExcessForTerm(const ApacBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ADJUSTER.EXCESSFORTERM", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
