// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectPremiumRater::AmerProjectPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project premium");
    }
}

double AmerProjectPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectPremiumRater::baseRate(const AmerProjectPremiumInput& in) const {
    const double rate = lookup("AMER_PROJECT_PREMIUM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerProjectPremiumRater::validate(const AmerProjectPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double AmerProjectPremiumRater::rateSurcharge(const AmerProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PREMIUM.SURCHARGE", 0.85);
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

double AmerProjectPremiumRater::rateLoadingForTerm(const AmerProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PREMIUM.LOADINGFORTERM", 1.00);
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

double AmerProjectPremiumRater::rateLoading(const AmerProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PREMIUM.LOADING", 1.10);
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

double AmerProjectPremiumRater::rateReserve(const AmerProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PREMIUM.RESERVE", 0.85);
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

double AmerProjectPremiumRater::rateCommissionByRoute(const AmerProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PREMIUM.COMMISSIONBYROUTE", 1.25);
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

double AmerProjectPremiumRater::rateSurchargeByAge(const AmerProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PREMIUM.SURCHARGEBYAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPremiumRater::rateSurchargeForTerm(const AmerProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PREMIUM.SURCHARGEFORTERM", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPremiumRater::rateLoadingByClass(const AmerProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PREMIUM.LOADINGBYCLASS", 1.10);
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

double AmerProjectPremiumRater::rateBrokerageForTerm(const AmerProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PREMIUM.BROKERAGEFORTERM", 0.95);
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

double AmerProjectPremiumRater::rateLoadingByRoute(const AmerProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PREMIUM.LOADINGBYROUTE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectPremiumRater::rateCommissionForPeril(const AmerProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_PREMIUM.COMMISSIONFORPERIL", 1.00);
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

}  // namespace qnm::pricing
