// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoCancellationRater::GulfCargoCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo cancellation");
    }
}

double GulfCargoCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoCancellationRater::baseRate(const GulfCargoCancellationInput& in) const {
    const double rate = lookup("GULF_CARGO_CANCELLATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfCargoCancellationRater::validate(const GulfCargoCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double GulfCargoCancellationRater::rateBrokerageByRoute(const GulfCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CANCELLATION.BROKERAGEBYROUTE", 0.85);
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

double GulfCargoCancellationRater::rateDiscountByClass(const GulfCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CANCELLATION.DISCOUNTBYCLASS", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCancellationRater::rateSurchargeByAge(const GulfCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CANCELLATION.SURCHARGEBYAGE", 1.00);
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

double GulfCargoCancellationRater::rateSurchargeByClass(const GulfCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CANCELLATION.SURCHARGEBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCancellationRater::rateSurcharge(const GulfCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CANCELLATION.SURCHARGE", 1.10);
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

double GulfCargoCancellationRater::rateExcess(const GulfCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CANCELLATION.EXCESS", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCancellationRater::rateReserve(const GulfCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CANCELLATION.RESERVE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoCancellationRater::rateExcessByRoute(const GulfCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CANCELLATION.EXCESSBYROUTE", 0.85);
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

double GulfCargoCancellationRater::rateCommission(const GulfCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_CANCELLATION.COMMISSION", 1.00);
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

}  // namespace qnm::pricing
