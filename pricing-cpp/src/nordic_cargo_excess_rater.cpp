// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoExcessRater::NordicCargoExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo excess");
    }
}

double NordicCargoExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoExcessRater::baseRate(const NordicCargoExcessInput& in) const {
    const double rate = lookup("NORDIC_CARGO_EXCESS.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicCargoExcessRater::validate(const NordicCargoExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicCargoExcessRater::rateExcessForPeril(const NordicCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCESS.EXCESSFORPERIL", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExcessRater::rateLevyForTerm(const NordicCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCESS.LEVYFORTERM", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExcessRater::rateExcessByClass(const NordicCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCESS.EXCESSBYCLASS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExcessRater::rateReserveByRoute(const NordicCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCESS.RESERVEBYROUTE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExcessRater::rateDiscountForPeril(const NordicCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCESS.DISCOUNTFORPERIL", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExcessRater::rateBrokerageForTerm(const NordicCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCESS.BROKERAGEFORTERM", 0.95);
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

double NordicCargoExcessRater::rateLoadingByAge(const NordicCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCESS.LOADINGBYAGE", 0.95);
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

double NordicCargoExcessRater::rateSurchargeByAge(const NordicCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCESS.SURCHARGEBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExcessRater::rateCommission(const NordicCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCESS.COMMISSION", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExcessRater::rateCommissionForTerm(const NordicCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCESS.COMMISSIONFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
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
