// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityAccumulationRater::ApacLiabilityAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability accumulation");
    }
}

double ApacLiabilityAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityAccumulationRater::baseRate(const ApacLiabilityAccumulationInput& in) const {
    const double rate = lookup("APAC_LIABILITY_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacLiabilityAccumulationRater::validate(const ApacLiabilityAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacLiabilityAccumulationRater::rateReserveForTerm(const ApacLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ACCUMULATION.RESERVEFORTERM", 0.85);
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

double ApacLiabilityAccumulationRater::rateCommissionByClass(const ApacLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ACCUMULATION.COMMISSIONBYCLASS", 1.00);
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

double ApacLiabilityAccumulationRater::rateLevyByClass(const ApacLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ACCUMULATION.LEVYBYCLASS", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAccumulationRater::rateLevy(const ApacLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ACCUMULATION.LEVY", 1.00);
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

double ApacLiabilityAccumulationRater::rateExcessForPeril(const ApacLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ACCUMULATION.EXCESSFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAccumulationRater::rateLoadingForPeril(const ApacLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ACCUMULATION.LOADINGFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAccumulationRater::rateCommissionForPeril(const ApacLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ACCUMULATION.COMMISSIONFORPERIL", 0.85);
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

double ApacLiabilityAccumulationRater::rateExcessByRoute(const ApacLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ACCUMULATION.EXCESSBYROUTE", 1.10);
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

}  // namespace qnm::pricing
