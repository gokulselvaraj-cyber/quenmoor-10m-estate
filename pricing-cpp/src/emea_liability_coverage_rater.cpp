// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityCoverageRater::EmeaLiabilityCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability coverage");
    }
}

double EmeaLiabilityCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityCoverageRater::baseRate(const EmeaLiabilityCoverageInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityCoverageRater::validate(const EmeaLiabilityCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaLiabilityCoverageRater::rateReserveForPeril(const EmeaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COVERAGE.RESERVEFORPERIL", 0.95);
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

double EmeaLiabilityCoverageRater::rateDiscountByClass(const EmeaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COVERAGE.DISCOUNTBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCoverageRater::rateExcessForTerm(const EmeaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COVERAGE.EXCESSFORTERM", 1.25);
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

double EmeaLiabilityCoverageRater::rateSurchargeByRoute(const EmeaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COVERAGE.SURCHARGEBYROUTE", 1.00);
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

double EmeaLiabilityCoverageRater::rateLevyByClass(const EmeaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COVERAGE.LEVYBYCLASS", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCoverageRater::rateExcessByAge(const EmeaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COVERAGE.EXCESSBYAGE", 1.00);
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

double EmeaLiabilityCoverageRater::rateBrokerageForPeril(const EmeaLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_COVERAGE.BROKERAGEFORPERIL", 0.95);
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
