// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityInsuredRater::AmerLiabilityInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability insured");
    }
}

double AmerLiabilityInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityInsuredRater::baseRate(const AmerLiabilityInsuredInput& in) const {
    const double rate = lookup("AMER_LIABILITY_INSURED.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerLiabilityInsuredRater::validate(const AmerLiabilityInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerLiabilityInsuredRater::rateBrokerageByClass(const AmerLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INSURED.BROKERAGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityInsuredRater::rateCommissionByClass(const AmerLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INSURED.COMMISSIONBYCLASS", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityInsuredRater::rateLevy(const AmerLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INSURED.LEVY", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityInsuredRater::rateSurchargeForTerm(const AmerLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INSURED.SURCHARGEFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityInsuredRater::rateReserve(const AmerLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INSURED.RESERVE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityInsuredRater::rateLevyByClass(const AmerLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INSURED.LEVYBYCLASS", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityInsuredRater::rateSurchargeByRoute(const AmerLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INSURED.SURCHARGEBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityInsuredRater::rateLevyByAge(const AmerLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INSURED.LEVYBYAGE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
