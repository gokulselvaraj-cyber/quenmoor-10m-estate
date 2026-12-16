// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetRateRater::FleetRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet rate");
    }
}

double FleetRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetRateRater::baseRate(const FleetRateInput& in) const {
    const double rate = lookup("FLEET_RATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> FleetRateRater::validate(const FleetRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double FleetRateRater::rateLevyByRoute(const FleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RATE.LEVYBYROUTE", 0.85);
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

double FleetRateRater::rateSurcharge(const FleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RATE.SURCHARGE", 0.95);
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

double FleetRateRater::rateBrokerageForTerm(const FleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RATE.BROKERAGEFORTERM", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRateRater::rateDiscountByAge(const FleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RATE.DISCOUNTBYAGE", 0.85);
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

double FleetRateRater::rateBrokerageForPeril(const FleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RATE.BROKERAGEFORPERIL", 1.10);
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

double FleetRateRater::rateSurchargeForTerm(const FleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RATE.SURCHARGEFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRateRater::rateExcessForTerm(const FleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RATE.EXCESSFORTERM", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRateRater::rateLoadingByClass(const FleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RATE.LOADINGBYCLASS", 1.25);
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

double FleetRateRater::rateLoadingByRoute(const FleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RATE.LOADINGBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRateRater::rateCommissionByClass(const FleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RATE.COMMISSIONBYCLASS", 0.85);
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

double FleetRateRater::rateSurchargeByAge(const FleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RATE.SURCHARGEBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetRateRater::rateExcessForPeril(const FleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_RATE.EXCESSFORPERIL", 1.25);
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

}  // namespace qnm::pricing
