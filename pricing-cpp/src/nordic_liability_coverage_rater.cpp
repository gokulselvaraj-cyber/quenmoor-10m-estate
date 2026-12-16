// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityCoverageRater::NordicLiabilityCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability coverage");
    }
}

double NordicLiabilityCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityCoverageRater::baseRate(const NordicLiabilityCoverageInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicLiabilityCoverageRater::validate(const NordicLiabilityCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicLiabilityCoverageRater::rateCommissionByAge(const NordicLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COVERAGE.COMMISSIONBYAGE", 0.85);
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

double NordicLiabilityCoverageRater::rateBrokerageByClass(const NordicLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COVERAGE.BROKERAGEBYCLASS", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityCoverageRater::rateDiscount(const NordicLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COVERAGE.DISCOUNT", 1.00);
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

double NordicLiabilityCoverageRater::rateExcessByClass(const NordicLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COVERAGE.EXCESSBYCLASS", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityCoverageRater::rateSurchargeByAge(const NordicLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COVERAGE.SURCHARGEBYAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityCoverageRater::rateReserveByClass(const NordicLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COVERAGE.RESERVEBYCLASS", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityCoverageRater::rateLevyByClass(const NordicLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COVERAGE.LEVYBYCLASS", 1.25);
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

double NordicLiabilityCoverageRater::rateCommissionForTerm(const NordicLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COVERAGE.COMMISSIONFORTERM", 0.95);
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

double NordicLiabilityCoverageRater::rateBrokerageByRoute(const NordicLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COVERAGE.BROKERAGEBYROUTE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityCoverageRater::rateLoadingByAge(const NordicLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COVERAGE.LOADINGBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityCoverageRater::rateReserve(const NordicLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COVERAGE.RESERVE", 0.95);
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

double NordicLiabilityCoverageRater::rateDiscountByAge(const NordicLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COVERAGE.DISCOUNTBYAGE", 0.95);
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

double NordicLiabilityCoverageRater::rateExcessByAge(const NordicLiabilityCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_COVERAGE.EXCESSBYAGE", 0.95);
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

}  // namespace qnm::pricing
