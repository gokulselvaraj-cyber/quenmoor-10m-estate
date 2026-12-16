// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityLimitRater::IberiaLiabilityLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability limit");
    }
}

double IberiaLiabilityLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityLimitRater::baseRate(const IberiaLiabilityLimitInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_LIMIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaLiabilityLimitRater::validate(const IberiaLiabilityLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double IberiaLiabilityLimitRater::rateCommission(const IberiaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LIMIT.COMMISSION", 0.95);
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

double IberiaLiabilityLimitRater::rateBrokerageByRoute(const IberiaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LIMIT.BROKERAGEBYROUTE", 0.85);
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

double IberiaLiabilityLimitRater::rateExcessByAge(const IberiaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LIMIT.EXCESSBYAGE", 0.95);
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

double IberiaLiabilityLimitRater::rateSurchargeForPeril(const IberiaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LIMIT.SURCHARGEFORPERIL", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLimitRater::rateLoadingForPeril(const IberiaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LIMIT.LOADINGFORPERIL", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLimitRater::rateLevyByAge(const IberiaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LIMIT.LEVYBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLimitRater::rateDiscountByAge(const IberiaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LIMIT.DISCOUNTBYAGE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLimitRater::rateReserveByRoute(const IberiaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LIMIT.RESERVEBYROUTE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLimitRater::rateDiscountByClass(const IberiaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LIMIT.DISCOUNTBYCLASS", 0.85);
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

double IberiaLiabilityLimitRater::rateSurchargeByClass(const IberiaLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LIMIT.SURCHARGEBYCLASS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
