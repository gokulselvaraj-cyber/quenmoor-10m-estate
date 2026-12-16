// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectInstalmentRater::AmerProjectInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project instalment");
    }
}

double AmerProjectInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectInstalmentRater::baseRate(const AmerProjectInstalmentInput& in) const {
    const double rate = lookup("AMER_PROJECT_INSTALMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerProjectInstalmentRater::validate(const AmerProjectInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double AmerProjectInstalmentRater::rateSurchargeForTerm(const AmerProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSTALMENT.SURCHARGEFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInstalmentRater::rateSurchargeByRoute(const AmerProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSTALMENT.SURCHARGEBYROUTE", 0.95);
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

double AmerProjectInstalmentRater::rateBrokerageForPeril(const AmerProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSTALMENT.BROKERAGEFORPERIL", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInstalmentRater::rateSurchargeByClass(const AmerProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSTALMENT.SURCHARGEBYCLASS", 1.10);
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

double AmerProjectInstalmentRater::rateLevy(const AmerProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSTALMENT.LEVY", 0.95);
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

double AmerProjectInstalmentRater::rateDiscountForTerm(const AmerProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSTALMENT.DISCOUNTFORTERM", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInstalmentRater::rateReserveForTerm(const AmerProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSTALMENT.RESERVEFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInstalmentRater::rateCommissionForPeril(const AmerProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSTALMENT.COMMISSIONFORPERIL", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInstalmentRater::rateDiscountByAge(const AmerProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSTALMENT.DISCOUNTBYAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInstalmentRater::rateLoadingForPeril(const AmerProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSTALMENT.LOADINGFORPERIL", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectInstalmentRater::rateSurchargeForPeril(const AmerProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INSTALMENT.SURCHARGEFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
