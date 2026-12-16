// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoRetrocessionRater::NordicCargoRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo retrocession");
    }
}

double NordicCargoRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoRetrocessionRater::baseRate(const NordicCargoRetrocessionInput& in) const {
    const double rate = lookup("NORDIC_CARGO_RETROCESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicCargoRetrocessionRater::validate(const NordicCargoRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicCargoRetrocessionRater::rateBrokerageByClass(const NordicCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RETROCESSION.BROKERAGEBYCLASS", 1.00);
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

double NordicCargoRetrocessionRater::rateDiscountByRoute(const NordicCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RETROCESSION.DISCOUNTBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRetrocessionRater::rateDiscountForPeril(const NordicCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RETROCESSION.DISCOUNTFORPERIL", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRetrocessionRater::rateReserve(const NordicCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RETROCESSION.RESERVE", 1.00);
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

double NordicCargoRetrocessionRater::rateExcessByAge(const NordicCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RETROCESSION.EXCESSBYAGE", 1.00);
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

double NordicCargoRetrocessionRater::rateReserveForTerm(const NordicCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RETROCESSION.RESERVEFORTERM", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRetrocessionRater::rateReserveByClass(const NordicCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RETROCESSION.RESERVEBYCLASS", 1.10);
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

double NordicCargoRetrocessionRater::rateCommissionByAge(const NordicCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RETROCESSION.COMMISSIONBYAGE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoRetrocessionRater::rateCommissionForTerm(const NordicCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RETROCESSION.COMMISSIONFORTERM", 1.10);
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

double NordicCargoRetrocessionRater::rateBrokerageForTerm(const NordicCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RETROCESSION.BROKERAGEFORTERM", 1.25);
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

double NordicCargoRetrocessionRater::rateLoadingForPeril(const NordicCargoRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_RETROCESSION.LOADINGFORPERIL", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
