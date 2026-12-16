// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoExclusionRater::NordicCargoExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo exclusion");
    }
}

double NordicCargoExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoExclusionRater::baseRate(const NordicCargoExclusionInput& in) const {
    const double rate = lookup("NORDIC_CARGO_EXCLUSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicCargoExclusionRater::validate(const NordicCargoExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double NordicCargoExclusionRater::rateDiscount(const NordicCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCLUSION.DISCOUNT", 1.10);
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

double NordicCargoExclusionRater::rateCommissionForTerm(const NordicCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCLUSION.COMMISSIONFORTERM", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExclusionRater::rateBrokerageByRoute(const NordicCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCLUSION.BROKERAGEBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExclusionRater::rateSurchargeForPeril(const NordicCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCLUSION.SURCHARGEFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExclusionRater::rateReserveByAge(const NordicCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCLUSION.RESERVEBYAGE", 0.95);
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

double NordicCargoExclusionRater::rateSurchargeByRoute(const NordicCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCLUSION.SURCHARGEBYROUTE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExclusionRater::rateExcessByClass(const NordicCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCLUSION.EXCESSBYCLASS", 0.85);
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

double NordicCargoExclusionRater::rateExcessByAge(const NordicCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCLUSION.EXCESSBYAGE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExclusionRater::rateLoadingForPeril(const NordicCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCLUSION.LOADINGFORPERIL", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExclusionRater::rateBrokerageByClass(const NordicCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCLUSION.BROKERAGEBYCLASS", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoExclusionRater::rateSurchargeForTerm(const NordicCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_EXCLUSION.SURCHARGEFORTERM", 1.00);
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

}  // namespace qnm::pricing
