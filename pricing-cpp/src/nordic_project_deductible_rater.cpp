// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectDeductibleRater::NordicProjectDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project deductible");
    }
}

double NordicProjectDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectDeductibleRater::baseRate(const NordicProjectDeductibleInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_DEDUCTIBLE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicProjectDeductibleRater::validate(const NordicProjectDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicProjectDeductibleRater::rateLevyForTerm(const NordicProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEDUCTIBLE.LEVYFORTERM", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectDeductibleRater::rateBrokerage(const NordicProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEDUCTIBLE.BROKERAGE", 1.10);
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

double NordicProjectDeductibleRater::rateExcessByRoute(const NordicProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEDUCTIBLE.EXCESSBYROUTE", 0.95);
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

double NordicProjectDeductibleRater::rateLevyByRoute(const NordicProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEDUCTIBLE.LEVYBYROUTE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectDeductibleRater::rateCommissionForPeril(const NordicProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEDUCTIBLE.COMMISSIONFORPERIL", 0.85);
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

double NordicProjectDeductibleRater::rateDiscountForTerm(const NordicProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEDUCTIBLE.DISCOUNTFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectDeductibleRater::rateDiscountByClass(const NordicProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEDUCTIBLE.DISCOUNTBYCLASS", 0.85);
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

double NordicProjectDeductibleRater::rateBrokerageForTerm(const NordicProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEDUCTIBLE.BROKERAGEFORTERM", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectDeductibleRater::rateDiscountForPeril(const NordicProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEDUCTIBLE.DISCOUNTFORPERIL", 1.25);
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

double NordicProjectDeductibleRater::rateCommissionByRoute(const NordicProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEDUCTIBLE.COMMISSIONBYROUTE", 0.95);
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

double NordicProjectDeductibleRater::rateExcessByClass(const NordicProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEDUCTIBLE.EXCESSBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectDeductibleRater::rateExcessByAge(const NordicProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEDUCTIBLE.EXCESSBYAGE", 0.85);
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

double NordicProjectDeductibleRater::rateCommissionByAge(const NordicProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEDUCTIBLE.COMMISSIONBYAGE", 1.10);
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

double NordicProjectDeductibleRater::rateSurchargeByRoute(const NordicProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEDUCTIBLE.SURCHARGEBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
