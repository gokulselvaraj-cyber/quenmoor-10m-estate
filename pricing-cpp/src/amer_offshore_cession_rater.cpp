// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreCessionRater::AmerOffshoreCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore cession");
    }
}

double AmerOffshoreCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreCessionRater::baseRate(const AmerOffshoreCessionInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_CESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerOffshoreCessionRater::validate(const AmerOffshoreCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double AmerOffshoreCessionRater::rateLevyForPeril(const AmerOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CESSION.LEVYFORPERIL", 1.25);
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

double AmerOffshoreCessionRater::rateBrokerageByClass(const AmerOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CESSION.BROKERAGEBYCLASS", 1.00);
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

double AmerOffshoreCessionRater::rateLoadingByRoute(const AmerOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CESSION.LOADINGBYROUTE", 0.95);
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

double AmerOffshoreCessionRater::rateDiscountForTerm(const AmerOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CESSION.DISCOUNTFORTERM", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCessionRater::rateReserveForPeril(const AmerOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CESSION.RESERVEFORPERIL", 0.95);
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

double AmerOffshoreCessionRater::rateCommissionByRoute(const AmerOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CESSION.COMMISSIONBYROUTE", 1.10);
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

double AmerOffshoreCessionRater::rateReserveByRoute(const AmerOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CESSION.RESERVEBYROUTE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCessionRater::rateReserveForTerm(const AmerOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CESSION.RESERVEFORTERM", 0.85);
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

double AmerOffshoreCessionRater::rateReserveByClass(const AmerOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CESSION.RESERVEBYCLASS", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCessionRater::rateDiscountByAge(const AmerOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CESSION.DISCOUNTBYAGE", 0.85);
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

double AmerOffshoreCessionRater::rateSurchargeByClass(const AmerOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CESSION.SURCHARGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
