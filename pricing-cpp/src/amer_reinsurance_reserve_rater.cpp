// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceReserveRater::AmerReinsuranceReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance reserve");
    }
}

double AmerReinsuranceReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceReserveRater::baseRate(const AmerReinsuranceReserveInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_RESERVE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerReinsuranceReserveRater::validate(const AmerReinsuranceReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerReinsuranceReserveRater::rateReserveForPeril(const AmerReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RESERVE.RESERVEFORPERIL", 0.85);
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

double AmerReinsuranceReserveRater::rateBrokerageByAge(const AmerReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RESERVE.BROKERAGEBYAGE", 1.00);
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

double AmerReinsuranceReserveRater::rateSurchargeForPeril(const AmerReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RESERVE.SURCHARGEFORPERIL", 1.10);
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

double AmerReinsuranceReserveRater::rateReserveByRoute(const AmerReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RESERVE.RESERVEBYROUTE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceReserveRater::rateReserveByAge(const AmerReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RESERVE.RESERVEBYAGE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceReserveRater::rateLevyByRoute(const AmerReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_RESERVE.LEVYBYROUTE", 0.95);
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

}  // namespace qnm::pricing
