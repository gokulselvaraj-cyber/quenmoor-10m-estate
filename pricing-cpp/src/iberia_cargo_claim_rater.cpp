// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoClaimRater::IberiaCargoClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo claim");
    }
}

double IberiaCargoClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoClaimRater::baseRate(const IberiaCargoClaimInput& in) const {
    const double rate = lookup("IBERIA_CARGO_CLAIM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaCargoClaimRater::validate(const IberiaCargoClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaCargoClaimRater::rateSurchargeByClass(const IberiaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CLAIM.SURCHARGEBYCLASS", 0.85);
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

double IberiaCargoClaimRater::rateSurchargeForPeril(const IberiaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CLAIM.SURCHARGEFORPERIL", 1.00);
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

double IberiaCargoClaimRater::rateSurchargeForTerm(const IberiaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CLAIM.SURCHARGEFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoClaimRater::rateDiscountByRoute(const IberiaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CLAIM.DISCOUNTBYROUTE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoClaimRater::rateCommissionByRoute(const IberiaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CLAIM.COMMISSIONBYROUTE", 1.00);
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

double IberiaCargoClaimRater::rateReserveByAge(const IberiaCargoClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_CLAIM.RESERVEBYAGE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
