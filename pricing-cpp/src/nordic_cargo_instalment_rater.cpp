// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoInstalmentRater::NordicCargoInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo instalment");
    }
}

double NordicCargoInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoInstalmentRater::baseRate(const NordicCargoInstalmentInput& in) const {
    const double rate = lookup("NORDIC_CARGO_INSTALMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicCargoInstalmentRater::validate(const NordicCargoInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicCargoInstalmentRater::rateDiscountByClass(const NordicCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSTALMENT.DISCOUNTBYCLASS", 1.25);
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

double NordicCargoInstalmentRater::rateExcessForPeril(const NordicCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSTALMENT.EXCESSFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoInstalmentRater::rateSurchargeByRoute(const NordicCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSTALMENT.SURCHARGEBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoInstalmentRater::rateLoadingForPeril(const NordicCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSTALMENT.LOADINGFORPERIL", 0.85);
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

double NordicCargoInstalmentRater::rateExcess(const NordicCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSTALMENT.EXCESS", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoInstalmentRater::rateDiscountForTerm(const NordicCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSTALMENT.DISCOUNTFORTERM", 1.10);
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

double NordicCargoInstalmentRater::rateLoadingForTerm(const NordicCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSTALMENT.LOADINGFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoInstalmentRater::rateDiscountByRoute(const NordicCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSTALMENT.DISCOUNTBYROUTE", 0.85);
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

double NordicCargoInstalmentRater::rateLoadingByAge(const NordicCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSTALMENT.LOADINGBYAGE", 1.00);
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

double NordicCargoInstalmentRater::rateLevyForPeril(const NordicCargoInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_INSTALMENT.LEVYFORPERIL", 1.25);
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

}  // namespace qnm::pricing
