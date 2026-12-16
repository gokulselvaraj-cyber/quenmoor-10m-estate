// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoInsuredRater::NordicCargoInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo insured");
    }
}

double NordicCargoInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoInsuredRater::baseRate(const NordicCargoInsuredInput& in) const {
    const double rate = lookup("NORDIC_CARGO_INSURED.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicCargoInsuredRater::validate(const NordicCargoInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicCargoInsuredRater::rateReserveByAge(const NordicCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSURED.RESERVEBYAGE", 1.25);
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

double NordicCargoInsuredRater::rateCommission(const NordicCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSURED.COMMISSION", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoInsuredRater::rateSurchargeByRoute(const NordicCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSURED.SURCHARGEBYROUTE", 0.85);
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

double NordicCargoInsuredRater::rateDiscountForTerm(const NordicCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSURED.DISCOUNTFORTERM", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoInsuredRater::rateReserve(const NordicCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSURED.RESERVE", 0.95);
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

double NordicCargoInsuredRater::rateExcessByAge(const NordicCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSURED.EXCESSBYAGE", 1.10);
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

double NordicCargoInsuredRater::rateDiscount(const NordicCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSURED.DISCOUNT", 1.00);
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

double NordicCargoInsuredRater::rateDiscountByClass(const NordicCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSURED.DISCOUNTBYCLASS", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoInsuredRater::rateBrokerageByRoute(const NordicCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSURED.BROKERAGEBYROUTE", 1.25);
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

double NordicCargoInsuredRater::rateCommissionForPeril(const NordicCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSURED.COMMISSIONFORPERIL", 1.00);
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

double NordicCargoInsuredRater::rateReserveForTerm(const NordicCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSURED.RESERVEFORTERM", 0.85);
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

}  // namespace qnm::pricing
