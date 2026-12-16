// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectPremiumRater::GulfProjectPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project premium");
    }
}

double GulfProjectPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectPremiumRater::baseRate(const GulfProjectPremiumInput& in) const {
    const double rate = lookup("GULF_PROJECT_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfProjectPremiumRater::validate(const GulfProjectPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double GulfProjectPremiumRater::rateCommission(const GulfProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PREMIUM.COMMISSION", 1.10);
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

double GulfProjectPremiumRater::rateLoading(const GulfProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PREMIUM.LOADING", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectPremiumRater::rateBrokerage(const GulfProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PREMIUM.BROKERAGE", 0.85);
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

double GulfProjectPremiumRater::rateDiscountByClass(const GulfProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PREMIUM.DISCOUNTBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectPremiumRater::rateBrokerageByRoute(const GulfProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PREMIUM.BROKERAGEBYROUTE", 1.25);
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

double GulfProjectPremiumRater::rateSurchargeForPeril(const GulfProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PREMIUM.SURCHARGEFORPERIL", 1.00);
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

double GulfProjectPremiumRater::rateLoadingByAge(const GulfProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PREMIUM.LOADINGBYAGE", 0.85);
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

double GulfProjectPremiumRater::rateExcessForTerm(const GulfProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PREMIUM.EXCESSFORTERM", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectPremiumRater::rateReserveForPeril(const GulfProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PREMIUM.RESERVEFORPERIL", 1.00);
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

double GulfProjectPremiumRater::rateReserveByRoute(const GulfProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PREMIUM.RESERVEBYROUTE", 1.25);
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

double GulfProjectPremiumRater::rateDiscountByAge(const GulfProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PREMIUM.DISCOUNTBYAGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
