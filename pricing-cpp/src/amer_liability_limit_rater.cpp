// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityLimitRater::AmerLiabilityLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability limit");
    }
}

double AmerLiabilityLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityLimitRater::baseRate(const AmerLiabilityLimitInput& in) const {
    const double rate = lookup("AMER_LIABILITY_LIMIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerLiabilityLimitRater::validate(const AmerLiabilityLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerLiabilityLimitRater::rateLevyByClass(const AmerLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LIMIT.LEVYBYCLASS", 1.10);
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

double AmerLiabilityLimitRater::rateExcessByAge(const AmerLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LIMIT.EXCESSBYAGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityLimitRater::rateReserveForTerm(const AmerLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LIMIT.RESERVEFORTERM", 1.25);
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

double AmerLiabilityLimitRater::rateBrokerageForTerm(const AmerLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LIMIT.BROKERAGEFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityLimitRater::rateLevyByAge(const AmerLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LIMIT.LEVYBYAGE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityLimitRater::rateExcessByClass(const AmerLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LIMIT.EXCESSBYCLASS", 0.95);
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

double AmerLiabilityLimitRater::rateLoadingByAge(const AmerLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LIMIT.LOADINGBYAGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityLimitRater::rateCommissionByAge(const AmerLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LIMIT.COMMISSIONBYAGE", 1.10);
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

double AmerLiabilityLimitRater::rateBrokerageByAge(const AmerLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LIMIT.BROKERAGEBYAGE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityLimitRater::rateCommissionByRoute(const AmerLiabilityLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_LIMIT.COMMISSIONBYROUTE", 1.25);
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

}  // namespace qnm::pricing
