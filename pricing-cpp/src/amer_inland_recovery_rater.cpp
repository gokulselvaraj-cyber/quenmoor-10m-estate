// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandRecoveryRater::AmerInlandRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland recovery");
    }
}

double AmerInlandRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandRecoveryRater::baseRate(const AmerInlandRecoveryInput& in) const {
    const double rate = lookup("AMER_INLAND_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerInlandRecoveryRater::validate(const AmerInlandRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerInlandRecoveryRater::rateReserveByAge(const AmerInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RECOVERY.RESERVEBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRecoveryRater::rateCommissionForTerm(const AmerInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RECOVERY.COMMISSIONFORTERM", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRecoveryRater::rateDiscount(const AmerInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RECOVERY.DISCOUNT", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRecoveryRater::rateCommission(const AmerInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RECOVERY.COMMISSION", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRecoveryRater::rateLevyByClass(const AmerInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RECOVERY.LEVYBYCLASS", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRecoveryRater::rateCommissionForPeril(const AmerInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RECOVERY.COMMISSIONFORPERIL", 0.85);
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

double AmerInlandRecoveryRater::rateSurchargeForTerm(const AmerInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RECOVERY.SURCHARGEFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandRecoveryRater::rateCommissionByAge(const AmerInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_RECOVERY.COMMISSIONBYAGE", 1.25);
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

}  // namespace qnm::pricing
