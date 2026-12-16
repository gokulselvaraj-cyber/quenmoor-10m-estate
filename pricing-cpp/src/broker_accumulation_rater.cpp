// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerAccumulationRater::BrokerAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker accumulation");
    }
}

double BrokerAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerAccumulationRater::baseRate(const BrokerAccumulationInput& in) const {
    const double rate = lookup("BROKER_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> BrokerAccumulationRater::validate(const BrokerAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double BrokerAccumulationRater::rateExcessForPeril(const BrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ACCUMULATION.EXCESSFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAccumulationRater::rateDiscountForPeril(const BrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ACCUMULATION.DISCOUNTFORPERIL", 0.95);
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

double BrokerAccumulationRater::rateDiscountByClass(const BrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ACCUMULATION.DISCOUNTBYCLASS", 1.25);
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

double BrokerAccumulationRater::rateCommissionForTerm(const BrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ACCUMULATION.COMMISSIONFORTERM", 1.10);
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

double BrokerAccumulationRater::rateDiscountForTerm(const BrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ACCUMULATION.DISCOUNTFORTERM", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAccumulationRater::rateBrokerageByClass(const BrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ACCUMULATION.BROKERAGEBYCLASS", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAccumulationRater::rateCommissionByClass(const BrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ACCUMULATION.COMMISSIONBYCLASS", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAccumulationRater::rateExcessByClass(const BrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ACCUMULATION.EXCESSBYCLASS", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerAccumulationRater::rateSurchargeByAge(const BrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ACCUMULATION.SURCHARGEBYAGE", 0.95);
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

double BrokerAccumulationRater::rateSurchargeByClass(const BrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ACCUMULATION.SURCHARGEBYCLASS", 0.95);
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

double BrokerAccumulationRater::rateCommissionByRoute(const BrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ACCUMULATION.COMMISSIONBYROUTE", 1.25);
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

double BrokerAccumulationRater::rateSurchargeByRoute(const BrokerAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ACCUMULATION.SURCHARGEBYROUTE", 1.10);
    if (in.container_count > 50000) {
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
