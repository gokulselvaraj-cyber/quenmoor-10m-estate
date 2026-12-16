// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityAccumulationRater::AmerLiabilityAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability accumulation");
    }
}

double AmerLiabilityAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityAccumulationRater::baseRate(const AmerLiabilityAccumulationInput& in) const {
    const double rate = lookup("AMER_LIABILITY_ACCUMULATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerLiabilityAccumulationRater::validate(const AmerLiabilityAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerLiabilityAccumulationRater::rateLoadingByClass(const AmerLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ACCUMULATION.LOADINGBYCLASS", 1.25);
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

double AmerLiabilityAccumulationRater::rateLoading(const AmerLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ACCUMULATION.LOADING", 1.25);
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

double AmerLiabilityAccumulationRater::rateLevyByRoute(const AmerLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ACCUMULATION.LEVYBYROUTE", 1.00);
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

double AmerLiabilityAccumulationRater::rateBrokerageByClass(const AmerLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ACCUMULATION.BROKERAGEBYCLASS", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAccumulationRater::rateCommissionByClass(const AmerLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ACCUMULATION.COMMISSIONBYCLASS", 1.25);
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

double AmerLiabilityAccumulationRater::rateLevy(const AmerLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ACCUMULATION.LEVY", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAccumulationRater::rateExcessByClass(const AmerLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ACCUMULATION.EXCESSBYCLASS", 0.95);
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

double AmerLiabilityAccumulationRater::rateExcess(const AmerLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ACCUMULATION.EXCESS", 1.25);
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

double AmerLiabilityAccumulationRater::rateExcessByAge(const AmerLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ACCUMULATION.EXCESSBYAGE", 1.10);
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

double AmerLiabilityAccumulationRater::rateSurchargeByAge(const AmerLiabilityAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ACCUMULATION.SURCHARGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
