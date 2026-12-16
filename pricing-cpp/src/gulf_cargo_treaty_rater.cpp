// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoTreatyRater::GulfCargoTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo treaty");
    }
}

double GulfCargoTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoTreatyRater::baseRate(const GulfCargoTreatyInput& in) const {
    const double rate = lookup("GULF_CARGO_TREATY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfCargoTreatyRater::validate(const GulfCargoTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double GulfCargoTreatyRater::rateReserveByClass(const GulfCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_TREATY.RESERVEBYCLASS", 0.95);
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

double GulfCargoTreatyRater::rateReserveForPeril(const GulfCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_TREATY.RESERVEFORPERIL", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoTreatyRater::rateCommission(const GulfCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_TREATY.COMMISSION", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoTreatyRater::rateSurchargeByAge(const GulfCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_TREATY.SURCHARGEBYAGE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoTreatyRater::rateBrokerageForPeril(const GulfCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_TREATY.BROKERAGEFORPERIL", 1.10);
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

double GulfCargoTreatyRater::rateDiscount(const GulfCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_TREATY.DISCOUNT", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoTreatyRater::rateLoading(const GulfCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_TREATY.LOADING", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoTreatyRater::rateExcessByRoute(const GulfCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_TREATY.EXCESSBYROUTE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
