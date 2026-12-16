// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandInsuredRater::AmerInlandInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland insured");
    }
}

double AmerInlandInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandInsuredRater::baseRate(const AmerInlandInsuredInput& in) const {
    const double rate = lookup("AMER_INLAND_INSURED.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerInlandInsuredRater::validate(const AmerInlandInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerInlandInsuredRater::rateExcess(const AmerInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSURED.EXCESS", 1.00);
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

double AmerInlandInsuredRater::rateCommission(const AmerInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSURED.COMMISSION", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandInsuredRater::rateExcessByAge(const AmerInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSURED.EXCESSBYAGE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandInsuredRater::rateBrokerage(const AmerInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSURED.BROKERAGE", 1.00);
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

double AmerInlandInsuredRater::rateReserve(const AmerInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSURED.RESERVE", 1.25);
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

double AmerInlandInsuredRater::rateLoadingForTerm(const AmerInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSURED.LOADINGFORTERM", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandInsuredRater::rateSurchargeByAge(const AmerInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSURED.SURCHARGEBYAGE", 1.00);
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

double AmerInlandInsuredRater::rateCommissionForTerm(const AmerInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSURED.COMMISSIONFORTERM", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandInsuredRater::rateCommissionForPeril(const AmerInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSURED.COMMISSIONFORPERIL", 0.95);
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

double AmerInlandInsuredRater::rateLevyByClass(const AmerInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSURED.LEVYBYCLASS", 1.10);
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

}  // namespace qnm::pricing
