// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetCancellationRater::AmerFleetCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet cancellation");
    }
}

double AmerFleetCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetCancellationRater::baseRate(const AmerFleetCancellationInput& in) const {
    const double rate = lookup("AMER_FLEET_CANCELLATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerFleetCancellationRater::validate(const AmerFleetCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerFleetCancellationRater::rateBrokerageByClass(const AmerFleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CANCELLATION.BROKERAGEBYCLASS", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCancellationRater::rateSurchargeByAge(const AmerFleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CANCELLATION.SURCHARGEBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCancellationRater::rateDiscountForPeril(const AmerFleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CANCELLATION.DISCOUNTFORPERIL", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCancellationRater::rateDiscount(const AmerFleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CANCELLATION.DISCOUNT", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCancellationRater::rateLoadingForPeril(const AmerFleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CANCELLATION.LOADINGFORPERIL", 1.00);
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

double AmerFleetCancellationRater::rateReserveForTerm(const AmerFleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_CANCELLATION.RESERVEFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
