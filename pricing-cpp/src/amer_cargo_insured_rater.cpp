// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoInsuredRater::AmerCargoInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo insured");
    }
}

double AmerCargoInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoInsuredRater::baseRate(const AmerCargoInsuredInput& in) const {
    const double rate = lookup("AMER_CARGO_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerCargoInsuredRater::validate(const AmerCargoInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerCargoInsuredRater::rateReserveByClass(const AmerCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INSURED.RESERVEBYCLASS", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoInsuredRater::rateLevyByAge(const AmerCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INSURED.LEVYBYAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoInsuredRater::rateSurchargeForTerm(const AmerCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INSURED.SURCHARGEFORTERM", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoInsuredRater::rateSurcharge(const AmerCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INSURED.SURCHARGE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoInsuredRater::rateCommissionForTerm(const AmerCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INSURED.COMMISSIONFORTERM", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoInsuredRater::rateSurchargeByRoute(const AmerCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_INSURED.SURCHARGEBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
