// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoLimitRater::IberiaCargoLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo limit");
    }
}

double IberiaCargoLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoLimitRater::baseRate(const IberiaCargoLimitInput& in) const {
    const double rate = lookup("IBERIA_CARGO_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaCargoLimitRater::validate(const IberiaCargoLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double IberiaCargoLimitRater::rateExcessByClass(const IberiaCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LIMIT.EXCESSBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLimitRater::rateSurchargeForTerm(const IberiaCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LIMIT.SURCHARGEFORTERM", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLimitRater::rateBrokerageForTerm(const IberiaCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LIMIT.BROKERAGEFORTERM", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLimitRater::rateSurchargeByClass(const IberiaCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LIMIT.SURCHARGEBYCLASS", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLimitRater::rateBrokerageForPeril(const IberiaCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LIMIT.BROKERAGEFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLimitRater::rateDiscountByAge(const IberiaCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LIMIT.DISCOUNTBYAGE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLimitRater::rateReserveForTerm(const IberiaCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LIMIT.RESERVEFORTERM", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLimitRater::rateBrokerageByClass(const IberiaCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LIMIT.BROKERAGEBYCLASS", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLimitRater::rateDiscount(const IberiaCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LIMIT.DISCOUNT", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLimitRater::rateExcessForPeril(const IberiaCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LIMIT.EXCESSFORPERIL", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLimitRater::rateLevyByAge(const IberiaCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LIMIT.LEVYBYAGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLimitRater::rateBrokerage(const IberiaCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LIMIT.BROKERAGE", 1.25);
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

double IberiaCargoLimitRater::rateLoadingByClass(const IberiaCargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LIMIT.LOADINGBYCLASS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
