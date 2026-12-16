// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityInsuredRater::IberiaLiabilityInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability insured");
    }
}

double IberiaLiabilityInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityInsuredRater::baseRate(const IberiaLiabilityInsuredInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_INSURED.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaLiabilityInsuredRater::validate(const IberiaLiabilityInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaLiabilityInsuredRater::rateSurchargeByClass(const IberiaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSURED.SURCHARGEBYCLASS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInsuredRater::rateLevyByRoute(const IberiaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSURED.LEVYBYROUTE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInsuredRater::rateSurcharge(const IberiaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSURED.SURCHARGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInsuredRater::rateSurchargeForPeril(const IberiaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSURED.SURCHARGEFORPERIL", 0.85);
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

double IberiaLiabilityInsuredRater::rateDiscountByClass(const IberiaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSURED.DISCOUNTBYCLASS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInsuredRater::rateExcessForTerm(const IberiaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSURED.EXCESSFORTERM", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityInsuredRater::rateDiscountForPeril(const IberiaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INSURED.DISCOUNTFORPERIL", 0.85);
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

}  // namespace qnm::pricing
