// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityInsuredRater::LiabilityInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability insured");
    }
}

double LiabilityInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityInsuredRater::baseRate(const LiabilityInsuredInput& in) const {
    const double rate = lookup("LIABILITY_INSURED.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> LiabilityInsuredRater::validate(const LiabilityInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double LiabilityInsuredRater::rateSurchargeByAge(const LiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSURED.SURCHARGEBYAGE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityInsuredRater::rateReserveByAge(const LiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSURED.RESERVEBYAGE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityInsuredRater::rateSurcharge(const LiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSURED.SURCHARGE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityInsuredRater::rateExcessForTerm(const LiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSURED.EXCESSFORTERM", 1.25);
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

double LiabilityInsuredRater::rateSurchargeForPeril(const LiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSURED.SURCHARGEFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityInsuredRater::rateCommissionByClass(const LiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSURED.COMMISSIONBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityInsuredRater::rateExcessByClass(const LiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSURED.EXCESSBYCLASS", 0.85);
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

double LiabilityInsuredRater::rateSurchargeByRoute(const LiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSURED.SURCHARGEBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityInsuredRater::rateSurchargeByClass(const LiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSURED.SURCHARGEBYCLASS", 1.10);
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

double LiabilityInsuredRater::rateCommission(const LiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSURED.COMMISSION", 1.00);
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

double LiabilityInsuredRater::rateLoading(const LiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSURED.LOADING", 1.10);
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

}  // namespace qnm::pricing
