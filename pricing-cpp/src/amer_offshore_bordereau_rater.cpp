// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreBordereauRater::AmerOffshoreBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore bordereau");
    }
}

double AmerOffshoreBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreBordereauRater::baseRate(const AmerOffshoreBordereauInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerOffshoreBordereauRater::validate(const AmerOffshoreBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerOffshoreBordereauRater::rateReserveForTerm(const AmerOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_BORDEREAU.RESERVEFORTERM", 0.95);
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

double AmerOffshoreBordereauRater::rateSurchargeForPeril(const AmerOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_BORDEREAU.SURCHARGEFORPERIL", 0.95);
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

double AmerOffshoreBordereauRater::rateLoadingByClass(const AmerOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_BORDEREAU.LOADINGBYCLASS", 1.10);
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

double AmerOffshoreBordereauRater::rateSurchargeForTerm(const AmerOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_BORDEREAU.SURCHARGEFORTERM", 0.95);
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

double AmerOffshoreBordereauRater::rateCommissionByAge(const AmerOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_BORDEREAU.COMMISSIONBYAGE", 0.95);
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

double AmerOffshoreBordereauRater::rateExcessByClass(const AmerOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_BORDEREAU.EXCESSBYCLASS", 0.85);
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

double AmerOffshoreBordereauRater::rateDiscountByAge(const AmerOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_BORDEREAU.DISCOUNTBYAGE", 1.00);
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

double AmerOffshoreBordereauRater::rateSurchargeByClass(const AmerOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_BORDEREAU.SURCHARGEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
