// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoLineslipRater::NordicCargoLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo lineslip");
    }
}

double NordicCargoLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoLineslipRater::baseRate(const NordicCargoLineslipInput& in) const {
    const double rate = lookup("NORDIC_CARGO_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicCargoLineslipRater::validate(const NordicCargoLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicCargoLineslipRater::rateDiscountByClass(const NordicCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LINESLIP.DISCOUNTBYCLASS", 1.10);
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

double NordicCargoLineslipRater::rateCommissionByAge(const NordicCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LINESLIP.COMMISSIONBYAGE", 0.85);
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

double NordicCargoLineslipRater::rateDiscountForTerm(const NordicCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LINESLIP.DISCOUNTFORTERM", 1.25);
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

double NordicCargoLineslipRater::rateCommissionForPeril(const NordicCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LINESLIP.COMMISSIONFORPERIL", 0.85);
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

double NordicCargoLineslipRater::rateSurchargeByRoute(const NordicCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LINESLIP.SURCHARGEBYROUTE", 0.95);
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

double NordicCargoLineslipRater::rateSurchargeForPeril(const NordicCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LINESLIP.SURCHARGEFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoLineslipRater::rateCommissionByRoute(const NordicCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LINESLIP.COMMISSIONBYROUTE", 1.25);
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

double NordicCargoLineslipRater::rateReserveForPeril(const NordicCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LINESLIP.RESERVEFORPERIL", 0.85);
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

double NordicCargoLineslipRater::rateLevyForTerm(const NordicCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LINESLIP.LEVYFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoLineslipRater::rateDiscountForPeril(const NordicCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_LINESLIP.DISCOUNTFORPERIL", 1.10);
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

}  // namespace qnm::pricing
