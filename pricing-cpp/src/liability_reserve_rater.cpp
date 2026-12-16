// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityReserveRater::LiabilityReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability reserve");
    }
}

double LiabilityReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityReserveRater::baseRate(const LiabilityReserveInput& in) const {
    const double rate = lookup("LIABILITY_RESERVE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> LiabilityReserveRater::validate(const LiabilityReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double LiabilityReserveRater::rateLoadingForPeril(const LiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RESERVE.LOADINGFORPERIL", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityReserveRater::rateCommissionForTerm(const LiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RESERVE.COMMISSIONFORTERM", 1.00);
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

double LiabilityReserveRater::rateCommissionByClass(const LiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RESERVE.COMMISSIONBYCLASS", 1.25);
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

double LiabilityReserveRater::rateBrokerageForPeril(const LiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RESERVE.BROKERAGEFORPERIL", 1.25);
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

double LiabilityReserveRater::rateSurchargeByRoute(const LiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RESERVE.SURCHARGEBYROUTE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityReserveRater::rateExcessByRoute(const LiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RESERVE.EXCESSBYROUTE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityReserveRater::rateBrokerage(const LiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_RESERVE.BROKERAGE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
