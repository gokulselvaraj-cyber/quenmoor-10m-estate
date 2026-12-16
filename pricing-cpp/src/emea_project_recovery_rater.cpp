// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectRecoveryRater::EmeaProjectRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project recovery");
    }
}

double EmeaProjectRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectRecoveryRater::baseRate(const EmeaProjectRecoveryInput& in) const {
    const double rate = lookup("EMEA_PROJECT_RECOVERY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaProjectRecoveryRater::validate(const EmeaProjectRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaProjectRecoveryRater::rateReserveByRoute(const EmeaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECOVERY.RESERVEBYROUTE", 1.25);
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

double EmeaProjectRecoveryRater::rateReserveByClass(const EmeaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECOVERY.RESERVEBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRecoveryRater::rateLoadingForPeril(const EmeaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECOVERY.LOADINGFORPERIL", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRecoveryRater::rateExcessByClass(const EmeaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECOVERY.EXCESSBYCLASS", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRecoveryRater::rateLoadingForTerm(const EmeaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECOVERY.LOADINGFORTERM", 1.10);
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

double EmeaProjectRecoveryRater::rateCommissionForTerm(const EmeaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECOVERY.COMMISSIONFORTERM", 0.85);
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

double EmeaProjectRecoveryRater::rateDiscountByRoute(const EmeaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECOVERY.DISCOUNTBYROUTE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRecoveryRater::rateExcessForTerm(const EmeaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECOVERY.EXCESSFORTERM", 1.10);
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

double EmeaProjectRecoveryRater::rateDiscountForPeril(const EmeaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECOVERY.DISCOUNTFORPERIL", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRecoveryRater::rateReserveByAge(const EmeaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECOVERY.RESERVEBYAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRecoveryRater::rateCommissionByAge(const EmeaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECOVERY.COMMISSIONBYAGE", 1.10);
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

double EmeaProjectRecoveryRater::rateReserve(const EmeaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECOVERY.RESERVE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRecoveryRater::rateSurcharge(const EmeaProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RECOVERY.SURCHARGE", 0.85);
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

}  // namespace qnm::pricing
