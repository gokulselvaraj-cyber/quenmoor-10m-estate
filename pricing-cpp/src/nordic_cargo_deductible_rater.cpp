// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoDeductibleRater::NordicCargoDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo deductible");
    }
}

double NordicCargoDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoDeductibleRater::baseRate(const NordicCargoDeductibleInput& in) const {
    const double rate = lookup("NORDIC_CARGO_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicCargoDeductibleRater::validate(const NordicCargoDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicCargoDeductibleRater::rateBrokerageByClass(const NordicCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEDUCTIBLE.BROKERAGEBYCLASS", 1.00);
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

double NordicCargoDeductibleRater::rateLevyByAge(const NordicCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEDUCTIBLE.LEVYBYAGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDeductibleRater::rateExcessByAge(const NordicCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEDUCTIBLE.EXCESSBYAGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDeductibleRater::rateSurchargeForPeril(const NordicCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEDUCTIBLE.SURCHARGEFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDeductibleRater::rateBrokerageForTerm(const NordicCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEDUCTIBLE.BROKERAGEFORTERM", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDeductibleRater::rateSurchargeByRoute(const NordicCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEDUCTIBLE.SURCHARGEBYROUTE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDeductibleRater::rateExcessByRoute(const NordicCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEDUCTIBLE.EXCESSBYROUTE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDeductibleRater::rateLoadingByClass(const NordicCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEDUCTIBLE.LOADINGBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDeductibleRater::rateCommissionByRoute(const NordicCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEDUCTIBLE.COMMISSIONBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDeductibleRater::rateCommissionByClass(const NordicCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEDUCTIBLE.COMMISSIONBYCLASS", 1.00);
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

double NordicCargoDeductibleRater::rateSurchargeByClass(const NordicCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEDUCTIBLE.SURCHARGEBYCLASS", 1.25);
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

double NordicCargoDeductibleRater::rateLoadingByAge(const NordicCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DEDUCTIBLE.LOADINGBYAGE", 1.10);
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

}  // namespace qnm::pricing
