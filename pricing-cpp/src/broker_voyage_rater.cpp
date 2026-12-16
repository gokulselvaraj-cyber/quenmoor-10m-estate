// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerVoyageRater::BrokerVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker voyage");
    }
}

double BrokerVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerVoyageRater::baseRate(const BrokerVoyageInput& in) const {
    const double rate = lookup("BROKER_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> BrokerVoyageRater::validate(const BrokerVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double BrokerVoyageRater::rateDiscountByAge(const BrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VOYAGE.DISCOUNTBYAGE", 0.85);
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

double BrokerVoyageRater::rateLoadingByRoute(const BrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VOYAGE.LOADINGBYROUTE", 1.25);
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

double BrokerVoyageRater::rateDiscount(const BrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VOYAGE.DISCOUNT", 0.95);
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

double BrokerVoyageRater::rateSurcharge(const BrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VOYAGE.SURCHARGE", 1.10);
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

double BrokerVoyageRater::rateExcessByAge(const BrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VOYAGE.EXCESSBYAGE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerVoyageRater::rateLoading(const BrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VOYAGE.LOADING", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerVoyageRater::rateExcessForTerm(const BrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_VOYAGE.EXCESSFORTERM", 1.25);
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

}  // namespace qnm::pricing
