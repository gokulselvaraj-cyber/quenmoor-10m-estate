// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectDeductibleRater::EmeaProjectDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project deductible");
    }
}

double EmeaProjectDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectDeductibleRater::baseRate(const EmeaProjectDeductibleInput& in) const {
    const double rate = lookup("EMEA_PROJECT_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaProjectDeductibleRater::validate(const EmeaProjectDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaProjectDeductibleRater::rateLoadingForPeril(const EmeaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEDUCTIBLE.LOADINGFORPERIL", 1.10);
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

double EmeaProjectDeductibleRater::rateReserveForPeril(const EmeaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEDUCTIBLE.RESERVEFORPERIL", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDeductibleRater::rateLevyByRoute(const EmeaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEDUCTIBLE.LEVYBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDeductibleRater::rateCommission(const EmeaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEDUCTIBLE.COMMISSION", 1.10);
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

double EmeaProjectDeductibleRater::rateLevyByAge(const EmeaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEDUCTIBLE.LEVYBYAGE", 0.85);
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

double EmeaProjectDeductibleRater::rateExcess(const EmeaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEDUCTIBLE.EXCESS", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDeductibleRater::rateLoading(const EmeaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEDUCTIBLE.LOADING", 0.85);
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

double EmeaProjectDeductibleRater::rateExcessForPeril(const EmeaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEDUCTIBLE.EXCESSFORPERIL", 1.10);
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

double EmeaProjectDeductibleRater::rateSurchargeForPeril(const EmeaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEDUCTIBLE.SURCHARGEFORPERIL", 0.95);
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

double EmeaProjectDeductibleRater::rateLoadingForTerm(const EmeaProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEDUCTIBLE.LOADINGFORTERM", 0.85);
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

}  // namespace qnm::pricing
