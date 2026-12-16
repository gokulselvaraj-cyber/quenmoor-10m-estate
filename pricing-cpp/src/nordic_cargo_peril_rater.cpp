// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoPerilRater::NordicCargoPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo peril");
    }
}

double NordicCargoPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoPerilRater::baseRate(const NordicCargoPerilInput& in) const {
    const double rate = lookup("NORDIC_CARGO_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicCargoPerilRater::validate(const NordicCargoPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double NordicCargoPerilRater::rateSurchargeByRoute(const NordicCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PERIL.SURCHARGEBYROUTE", 1.00);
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

double NordicCargoPerilRater::rateReserveForTerm(const NordicCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PERIL.RESERVEFORTERM", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPerilRater::rateDiscount(const NordicCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PERIL.DISCOUNT", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPerilRater::rateExcessByAge(const NordicCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PERIL.EXCESSBYAGE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPerilRater::rateSurchargeByAge(const NordicCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PERIL.SURCHARGEBYAGE", 1.00);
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

double NordicCargoPerilRater::rateReserveByClass(const NordicCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PERIL.RESERVEBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPerilRater::rateBrokerageByAge(const NordicCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PERIL.BROKERAGEBYAGE", 1.25);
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

double NordicCargoPerilRater::rateLevy(const NordicCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PERIL.LEVY", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPerilRater::rateExcessForTerm(const NordicCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PERIL.EXCESSFORTERM", 0.85);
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

double NordicCargoPerilRater::rateLoadingByRoute(const NordicCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PERIL.LOADINGBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPerilRater::rateCommissionByRoute(const NordicCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PERIL.COMMISSIONBYROUTE", 1.25);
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

double NordicCargoPerilRater::rateDiscountByAge(const NordicCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PERIL.DISCOUNTBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoPerilRater::rateDiscountByClass(const NordicCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_PERIL.DISCOUNTBYCLASS", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
