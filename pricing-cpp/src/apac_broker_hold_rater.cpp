// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerHoldRater::ApacBrokerHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker hold");
    }
}

double ApacBrokerHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerHoldRater::baseRate(const ApacBrokerHoldInput& in) const {
    const double rate = lookup("APAC_BROKER_HOLD.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacBrokerHoldRater::validate(const ApacBrokerHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacBrokerHoldRater::rateDiscountForPeril(const ApacBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_HOLD.DISCOUNTFORPERIL", 0.95);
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

double ApacBrokerHoldRater::rateReserve(const ApacBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_HOLD.RESERVE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerHoldRater::rateCommission(const ApacBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_HOLD.COMMISSION", 1.00);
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

double ApacBrokerHoldRater::rateCommissionByClass(const ApacBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_HOLD.COMMISSIONBYCLASS", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerHoldRater::rateCommissionForTerm(const ApacBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_HOLD.COMMISSIONFORTERM", 1.25);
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

double ApacBrokerHoldRater::rateDiscountByAge(const ApacBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_HOLD.DISCOUNTBYAGE", 1.00);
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

double ApacBrokerHoldRater::rateLevyByRoute(const ApacBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_HOLD.LEVYBYROUTE", 1.25);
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

double ApacBrokerHoldRater::rateReserveByRoute(const ApacBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_HOLD.RESERVEBYROUTE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerHoldRater::rateSurchargeForPeril(const ApacBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_HOLD.SURCHARGEFORPERIL", 0.95);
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

double ApacBrokerHoldRater::rateDiscountForTerm(const ApacBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_HOLD.DISCOUNTFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerHoldRater::rateLevyByClass(const ApacBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_HOLD.LEVYBYCLASS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
