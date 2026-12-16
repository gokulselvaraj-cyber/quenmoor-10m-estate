// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandCoverageRater::EmeaInlandCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland coverage");
    }
}

double EmeaInlandCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandCoverageRater::baseRate(const EmeaInlandCoverageInput& in) const {
    const double rate = lookup("EMEA_INLAND_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaInlandCoverageRater::validate(const EmeaInlandCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaInlandCoverageRater::rateSurchargeByRoute(const EmeaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COVERAGE.SURCHARGEBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCoverageRater::rateCommission(const EmeaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COVERAGE.COMMISSION", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCoverageRater::rateLevy(const EmeaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COVERAGE.LEVY", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCoverageRater::rateReserve(const EmeaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COVERAGE.RESERVE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCoverageRater::rateReserveForTerm(const EmeaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COVERAGE.RESERVEFORTERM", 0.85);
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

double EmeaInlandCoverageRater::rateExcessForTerm(const EmeaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COVERAGE.EXCESSFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCoverageRater::rateBrokerageForTerm(const EmeaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COVERAGE.BROKERAGEFORTERM", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCoverageRater::rateExcessByAge(const EmeaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COVERAGE.EXCESSBYAGE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCoverageRater::rateLevyByRoute(const EmeaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COVERAGE.LEVYBYROUTE", 0.95);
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

double EmeaInlandCoverageRater::rateLoadingForTerm(const EmeaInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COVERAGE.LOADINGFORTERM", 1.25);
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
