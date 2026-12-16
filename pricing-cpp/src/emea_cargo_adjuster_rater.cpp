// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoAdjusterRater::EmeaCargoAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo adjuster");
    }
}

double EmeaCargoAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoAdjusterRater::baseRate(const EmeaCargoAdjusterInput& in) const {
    const double rate = lookup("EMEA_CARGO_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaCargoAdjusterRater::validate(const EmeaCargoAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaCargoAdjusterRater::rateSurchargeByRoute(const EmeaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ADJUSTER.SURCHARGEBYROUTE", 0.95);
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

double EmeaCargoAdjusterRater::rateReserveByRoute(const EmeaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ADJUSTER.RESERVEBYROUTE", 1.25);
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

double EmeaCargoAdjusterRater::rateDiscountByAge(const EmeaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ADJUSTER.DISCOUNTBYAGE", 1.25);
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

double EmeaCargoAdjusterRater::rateCommissionByRoute(const EmeaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ADJUSTER.COMMISSIONBYROUTE", 0.95);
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

double EmeaCargoAdjusterRater::rateReserveForPeril(const EmeaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ADJUSTER.RESERVEFORPERIL", 1.25);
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

double EmeaCargoAdjusterRater::rateBrokerageByAge(const EmeaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ADJUSTER.BROKERAGEBYAGE", 1.10);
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

double EmeaCargoAdjusterRater::rateDiscountForPeril(const EmeaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ADJUSTER.DISCOUNTFORPERIL", 0.85);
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

double EmeaCargoAdjusterRater::rateExcessByClass(const EmeaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_ADJUSTER.EXCESSBYCLASS", 0.85);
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
