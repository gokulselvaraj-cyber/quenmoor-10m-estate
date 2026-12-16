// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectPremiumRater::IberiaProjectPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project premium");
    }
}

double IberiaProjectPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectPremiumRater::baseRate(const IberiaProjectPremiumInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaProjectPremiumRater::validate(const IberiaProjectPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaProjectPremiumRater::rateCommission(const IberiaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PREMIUM.COMMISSION", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPremiumRater::rateSurchargeByRoute(const IberiaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PREMIUM.SURCHARGEBYROUTE", 1.10);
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

double IberiaProjectPremiumRater::rateLevyForTerm(const IberiaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PREMIUM.LEVYFORTERM", 0.95);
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

double IberiaProjectPremiumRater::rateBrokerageByClass(const IberiaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PREMIUM.BROKERAGEBYCLASS", 1.10);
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

double IberiaProjectPremiumRater::rateDiscountByAge(const IberiaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PREMIUM.DISCOUNTBYAGE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPremiumRater::rateCommissionForTerm(const IberiaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PREMIUM.COMMISSIONFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPremiumRater::rateDiscountForPeril(const IberiaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PREMIUM.DISCOUNTFORPERIL", 1.10);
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

double IberiaProjectPremiumRater::rateDiscountByClass(const IberiaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PREMIUM.DISCOUNTBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPremiumRater::rateLoadingByAge(const IberiaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PREMIUM.LOADINGBYAGE", 0.95);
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

double IberiaProjectPremiumRater::rateLoadingByRoute(const IberiaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PREMIUM.LOADINGBYROUTE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPremiumRater::rateExcessByRoute(const IberiaProjectPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PREMIUM.EXCESSBYROUTE", 1.10);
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

}  // namespace qnm::pricing
