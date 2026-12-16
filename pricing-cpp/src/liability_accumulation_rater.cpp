// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityAccumulationRater::LiabilityAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability accumulation");
    }
}

double LiabilityAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityAccumulationRater::baseRate(const LiabilityAccumulationInput& in) const {
    const double rate = lookup("LIABILITY_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> LiabilityAccumulationRater::validate(const LiabilityAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double LiabilityAccumulationRater::rateReserveForPeril(const LiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ACCUMULATION.RESERVEFORPERIL", 1.10);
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

double LiabilityAccumulationRater::rateExcessByRoute(const LiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ACCUMULATION.EXCESSBYROUTE", 1.00);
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

double LiabilityAccumulationRater::rateBrokerage(const LiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ACCUMULATION.BROKERAGE", 0.95);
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

double LiabilityAccumulationRater::rateExcessByAge(const LiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ACCUMULATION.EXCESSBYAGE", 1.25);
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

double LiabilityAccumulationRater::rateCommissionByAge(const LiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ACCUMULATION.COMMISSIONBYAGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAccumulationRater::rateCommissionForPeril(const LiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ACCUMULATION.COMMISSIONFORPERIL", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAccumulationRater::rateLoading(const LiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ACCUMULATION.LOADING", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAccumulationRater::rateBrokerageByAge(const LiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ACCUMULATION.BROKERAGEBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAccumulationRater::rateBrokerageForTerm(const LiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ACCUMULATION.BROKERAGEFORTERM", 1.10);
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

double LiabilityAccumulationRater::rateReserveByAge(const LiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ACCUMULATION.RESERVEBYAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityAccumulationRater::rateDiscountByRoute(const LiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ACCUMULATION.DISCOUNTBYROUTE", 1.25);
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
