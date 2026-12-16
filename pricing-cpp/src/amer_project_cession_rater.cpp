// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectCessionRater::AmerProjectCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project cession");
    }
}

double AmerProjectCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectCessionRater::baseRate(const AmerProjectCessionInput& in) const {
    const double rate = lookup("AMER_PROJECT_CESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerProjectCessionRater::validate(const AmerProjectCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double AmerProjectCessionRater::rateExcessByClass(const AmerProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CESSION.EXCESSBYCLASS", 0.95);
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

double AmerProjectCessionRater::rateLoadingByRoute(const AmerProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CESSION.LOADINGBYROUTE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCessionRater::rateLevyByClass(const AmerProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CESSION.LEVYBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCessionRater::rateBrokerageForPeril(const AmerProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CESSION.BROKERAGEFORPERIL", 1.10);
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

double AmerProjectCessionRater::rateCommissionByAge(const AmerProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CESSION.COMMISSIONBYAGE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCessionRater::rateLoadingByAge(const AmerProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CESSION.LOADINGBYAGE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCessionRater::rateLoadingForTerm(const AmerProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CESSION.LOADINGFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCessionRater::rateSurchargeForTerm(const AmerProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CESSION.SURCHARGEFORTERM", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCessionRater::rateExcessForTerm(const AmerProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CESSION.EXCESSFORTERM", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCessionRater::rateLevyForPeril(const AmerProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CESSION.LEVYFORPERIL", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCessionRater::rateExcessByRoute(const AmerProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CESSION.EXCESSBYROUTE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectCessionRater::rateDiscountForPeril(const AmerProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_CESSION.DISCOUNTFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
