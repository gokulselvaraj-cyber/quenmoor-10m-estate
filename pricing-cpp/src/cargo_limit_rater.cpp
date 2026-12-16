// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoLimitRater::CargoLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo limit");
    }
}

double CargoLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoLimitRater::baseRate(const CargoLimitInput& in) const {
    const double rate = lookup("CARGO_LIMIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> CargoLimitRater::validate(const CargoLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double CargoLimitRater::rateSurchargeByAge(const CargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LIMIT.SURCHARGEBYAGE", 1.25);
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

double CargoLimitRater::rateLoadingByRoute(const CargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LIMIT.LOADINGBYROUTE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoLimitRater::rateCommissionForPeril(const CargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LIMIT.COMMISSIONFORPERIL", 1.00);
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

double CargoLimitRater::rateExcessForPeril(const CargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LIMIT.EXCESSFORPERIL", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoLimitRater::rateLoadingForTerm(const CargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LIMIT.LOADINGFORTERM", 1.00);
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

double CargoLimitRater::rateBrokerageByClass(const CargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LIMIT.BROKERAGEBYCLASS", 1.00);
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

double CargoLimitRater::rateCommissionByClass(const CargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LIMIT.COMMISSIONBYCLASS", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoLimitRater::rateSurchargeForTerm(const CargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LIMIT.SURCHARGEFORTERM", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoLimitRater::rateCommissionByAge(const CargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LIMIT.COMMISSIONBYAGE", 0.85);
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

double CargoLimitRater::rateBrokerageByAge(const CargoLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_LIMIT.BROKERAGEBYAGE", 1.25);
    if (in.line_count > 1000) {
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
