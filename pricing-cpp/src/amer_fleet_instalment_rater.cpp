// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetInstalmentRater::AmerFleetInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet instalment");
    }
}

double AmerFleetInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetInstalmentRater::baseRate(const AmerFleetInstalmentInput& in) const {
    const double rate = lookup("AMER_FLEET_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerFleetInstalmentRater::validate(const AmerFleetInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerFleetInstalmentRater::rateExcessForPeril(const AmerFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSTALMENT.EXCESSFORPERIL", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetInstalmentRater::rateBrokerage(const AmerFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSTALMENT.BROKERAGE", 0.95);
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

double AmerFleetInstalmentRater::rateDiscountByRoute(const AmerFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSTALMENT.DISCOUNTBYROUTE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetInstalmentRater::rateLoadingByAge(const AmerFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSTALMENT.LOADINGBYAGE", 0.85);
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

double AmerFleetInstalmentRater::rateLevy(const AmerFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSTALMENT.LEVY", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetInstalmentRater::rateLevyByRoute(const AmerFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSTALMENT.LEVYBYROUTE", 1.00);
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

double AmerFleetInstalmentRater::rateCommissionForTerm(const AmerFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSTALMENT.COMMISSIONFORTERM", 1.10);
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

double AmerFleetInstalmentRater::rateDiscountForPeril(const AmerFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSTALMENT.DISCOUNTFORPERIL", 0.85);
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

double AmerFleetInstalmentRater::rateCommission(const AmerFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSTALMENT.COMMISSION", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetInstalmentRater::rateLoadingForPeril(const AmerFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSTALMENT.LOADINGFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetInstalmentRater::rateExcess(const AmerFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSTALMENT.EXCESS", 1.10);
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

}  // namespace qnm::pricing
