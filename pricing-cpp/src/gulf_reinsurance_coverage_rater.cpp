// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceCoverageRater::GulfReinsuranceCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance coverage");
    }
}

double GulfReinsuranceCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceCoverageRater::baseRate(const GulfReinsuranceCoverageInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfReinsuranceCoverageRater::validate(const GulfReinsuranceCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double GulfReinsuranceCoverageRater::rateBrokerageByAge(const GulfReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_COVERAGE.BROKERAGEBYAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCoverageRater::rateDiscountByRoute(const GulfReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_COVERAGE.DISCOUNTBYROUTE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCoverageRater::rateLoadingByAge(const GulfReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_COVERAGE.LOADINGBYAGE", 0.95);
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

double GulfReinsuranceCoverageRater::rateBrokerageForTerm(const GulfReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_COVERAGE.BROKERAGEFORTERM", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCoverageRater::rateSurchargeByClass(const GulfReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_COVERAGE.SURCHARGEBYCLASS", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCoverageRater::rateLoadingByRoute(const GulfReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_COVERAGE.LOADINGBYROUTE", 0.95);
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

double GulfReinsuranceCoverageRater::rateSurchargeByRoute(const GulfReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_COVERAGE.SURCHARGEBYROUTE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCoverageRater::rateCommissionByAge(const GulfReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_COVERAGE.COMMISSIONBYAGE", 1.10);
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

double GulfReinsuranceCoverageRater::rateLoadingForPeril(const GulfReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_COVERAGE.LOADINGFORPERIL", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCoverageRater::rateCommission(const GulfReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_COVERAGE.COMMISSION", 1.25);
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

double GulfReinsuranceCoverageRater::rateDiscountByAge(const GulfReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_COVERAGE.DISCOUNTBYAGE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
