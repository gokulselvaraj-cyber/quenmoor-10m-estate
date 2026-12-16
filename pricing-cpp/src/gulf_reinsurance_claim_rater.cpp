// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceClaimRater::GulfReinsuranceClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance claim");
    }
}

double GulfReinsuranceClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceClaimRater::baseRate(const GulfReinsuranceClaimInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_CLAIM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfReinsuranceClaimRater::validate(const GulfReinsuranceClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double GulfReinsuranceClaimRater::rateSurchargeByClass(const GulfReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CLAIM.SURCHARGEBYCLASS", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceClaimRater::rateBrokerageForPeril(const GulfReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CLAIM.BROKERAGEFORPERIL", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceClaimRater::rateDiscountByRoute(const GulfReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CLAIM.DISCOUNTBYROUTE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceClaimRater::rateCommissionForTerm(const GulfReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CLAIM.COMMISSIONFORTERM", 1.25);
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

double GulfReinsuranceClaimRater::rateLevyForPeril(const GulfReinsuranceClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CLAIM.LEVYFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
