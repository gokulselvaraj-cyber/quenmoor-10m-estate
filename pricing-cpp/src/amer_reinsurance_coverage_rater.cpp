// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceCoverageRater::AmerReinsuranceCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance coverage");
    }
}

double AmerReinsuranceCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceCoverageRater::baseRate(const AmerReinsuranceCoverageInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerReinsuranceCoverageRater::validate(const AmerReinsuranceCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double AmerReinsuranceCoverageRater::rateLevyByClass(const AmerReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_COVERAGE.LEVYBYCLASS", 0.85);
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

double AmerReinsuranceCoverageRater::rateSurcharge(const AmerReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_COVERAGE.SURCHARGE", 0.85);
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

double AmerReinsuranceCoverageRater::rateReserveByAge(const AmerReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_COVERAGE.RESERVEBYAGE", 1.00);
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

double AmerReinsuranceCoverageRater::rateLoadingByAge(const AmerReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_COVERAGE.LOADINGBYAGE", 1.25);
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

double AmerReinsuranceCoverageRater::rateSurchargeByRoute(const AmerReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_COVERAGE.SURCHARGEBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
