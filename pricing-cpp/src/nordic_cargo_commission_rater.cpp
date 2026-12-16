// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoCommissionRater::NordicCargoCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo commission");
    }
}

double NordicCargoCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoCommissionRater::baseRate(const NordicCargoCommissionInput& in) const {
    const double rate = lookup("NORDIC_CARGO_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicCargoCommissionRater::validate(const NordicCargoCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicCargoCommissionRater::rateSurchargeByRoute(const NordicCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COMMISSION.SURCHARGEBYROUTE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCommissionRater::rateCommissionByRoute(const NordicCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COMMISSION.COMMISSIONBYROUTE", 1.25);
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

double NordicCargoCommissionRater::rateLevyByClass(const NordicCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COMMISSION.LEVYBYCLASS", 1.10);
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

double NordicCargoCommissionRater::rateLoading(const NordicCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COMMISSION.LOADING", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCommissionRater::rateBrokerageForTerm(const NordicCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COMMISSION.BROKERAGEFORTERM", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCommissionRater::rateDiscount(const NordicCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COMMISSION.DISCOUNT", 0.95);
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

double NordicCargoCommissionRater::rateLoadingByRoute(const NordicCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COMMISSION.LOADINGBYROUTE", 0.95);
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

double NordicCargoCommissionRater::rateBrokerage(const NordicCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COMMISSION.BROKERAGE", 0.95);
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

double NordicCargoCommissionRater::rateBrokerageByAge(const NordicCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COMMISSION.BROKERAGEBYAGE", 1.25);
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

double NordicCargoCommissionRater::rateExcessForTerm(const NordicCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_COMMISSION.EXCESSFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
