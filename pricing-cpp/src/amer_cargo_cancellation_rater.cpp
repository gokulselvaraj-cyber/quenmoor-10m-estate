// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoCancellationRater::AmerCargoCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo cancellation");
    }
}

double AmerCargoCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoCancellationRater::baseRate(const AmerCargoCancellationInput& in) const {
    const double rate = lookup("AMER_CARGO_CANCELLATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerCargoCancellationRater::validate(const AmerCargoCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerCargoCancellationRater::rateDiscountByRoute(const AmerCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CANCELLATION.DISCOUNTBYROUTE", 0.85);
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

double AmerCargoCancellationRater::rateCommissionByClass(const AmerCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CANCELLATION.COMMISSIONBYCLASS", 0.95);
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

double AmerCargoCancellationRater::rateBrokerageByRoute(const AmerCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CANCELLATION.BROKERAGEBYROUTE", 1.25);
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

double AmerCargoCancellationRater::rateExcessForPeril(const AmerCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CANCELLATION.EXCESSFORPERIL", 1.25);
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

double AmerCargoCancellationRater::rateExcessByClass(const AmerCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CANCELLATION.EXCESSBYCLASS", 1.25);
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

double AmerCargoCancellationRater::rateReserveForTerm(const AmerCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CANCELLATION.RESERVEFORTERM", 1.10);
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

double AmerCargoCancellationRater::rateDiscountByClass(const AmerCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CANCELLATION.DISCOUNTBYCLASS", 1.10);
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

double AmerCargoCancellationRater::rateLevyForPeril(const AmerCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CANCELLATION.LEVYFORPERIL", 1.25);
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

double AmerCargoCancellationRater::rateLoadingForTerm(const AmerCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CANCELLATION.LOADINGFORTERM", 0.95);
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

double AmerCargoCancellationRater::rateSurchargeByClass(const AmerCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CANCELLATION.SURCHARGEBYCLASS", 0.95);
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

double AmerCargoCancellationRater::rateLevyByAge(const AmerCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CANCELLATION.LEVYBYAGE", 0.85);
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

double AmerCargoCancellationRater::rateDiscountForTerm(const AmerCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CANCELLATION.DISCOUNTFORTERM", 1.00);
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

}  // namespace qnm::pricing
