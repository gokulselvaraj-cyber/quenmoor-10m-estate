// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectPerilRater::AmerProjectPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project peril");
    }
}

double AmerProjectPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectPerilRater::baseRate(const AmerProjectPerilInput& in) const {
    const double rate = lookup("AMER_PROJECT_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerProjectPerilRater::validate(const AmerProjectPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerProjectPerilRater::rateSurchargeByAge(const AmerProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PERIL.SURCHARGEBYAGE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPerilRater::rateLevyByRoute(const AmerProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PERIL.LEVYBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPerilRater::rateCommissionByRoute(const AmerProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PERIL.COMMISSIONBYROUTE", 0.95);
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

double AmerProjectPerilRater::rateExcessByClass(const AmerProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PERIL.EXCESSBYCLASS", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPerilRater::rateSurchargeByRoute(const AmerProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PERIL.SURCHARGEBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPerilRater::rateLoadingByClass(const AmerProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PERIL.LOADINGBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPerilRater::rateLoading(const AmerProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PERIL.LOADING", 0.85);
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

double AmerProjectPerilRater::rateCommissionForTerm(const AmerProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PERIL.COMMISSIONFORTERM", 1.00);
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

double AmerProjectPerilRater::rateLoadingByRoute(const AmerProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PERIL.LOADINGBYROUTE", 1.10);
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

double AmerProjectPerilRater::rateLevyByAge(const AmerProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PERIL.LEVYBYAGE", 1.10);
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
