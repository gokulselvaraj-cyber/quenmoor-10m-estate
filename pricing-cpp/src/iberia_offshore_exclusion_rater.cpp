// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_offshore_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaOffshoreExclusionRater::IberiaOffshoreExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia offshore exclusion");
    }
}

double IberiaOffshoreExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaOffshoreExclusionRater::baseRate(const IberiaOffshoreExclusionInput& in) const {
    const double rate = lookup("IBERIA_OFFSHORE_EXCLUSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaOffshoreExclusionRater::validate(const IberiaOffshoreExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaOffshoreExclusionRater::rateLoading(const IberiaOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_EXCLUSION.LOADING", 1.25);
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

double IberiaOffshoreExclusionRater::rateLevyForPeril(const IberiaOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_EXCLUSION.LEVYFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreExclusionRater::rateDiscountForPeril(const IberiaOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_EXCLUSION.DISCOUNTFORPERIL", 1.25);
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

double IberiaOffshoreExclusionRater::rateExcessByAge(const IberiaOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_EXCLUSION.EXCESSBYAGE", 1.25);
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

double IberiaOffshoreExclusionRater::rateReserveForTerm(const IberiaOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_EXCLUSION.RESERVEFORTERM", 0.85);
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

double IberiaOffshoreExclusionRater::rateBrokerageByRoute(const IberiaOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_EXCLUSION.BROKERAGEBYROUTE", 1.10);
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

double IberiaOffshoreExclusionRater::rateReserveByAge(const IberiaOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_EXCLUSION.RESERVEBYAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreExclusionRater::rateExcessForPeril(const IberiaOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_EXCLUSION.EXCESSFORPERIL", 0.85);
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

}  // namespace qnm::pricing
