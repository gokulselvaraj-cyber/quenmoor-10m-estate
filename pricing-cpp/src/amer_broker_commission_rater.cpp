// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerCommissionRater::AmerBrokerCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker commission");
    }
}

double AmerBrokerCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerCommissionRater::baseRate(const AmerBrokerCommissionInput& in) const {
    const double rate = lookup("AMER_BROKER_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerBrokerCommissionRater::validate(const AmerBrokerCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerBrokerCommissionRater::rateDiscountByAge(const AmerBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COMMISSION.DISCOUNTBYAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCommissionRater::rateLevy(const AmerBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COMMISSION.LEVY", 1.10);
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

double AmerBrokerCommissionRater::rateDiscountByRoute(const AmerBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COMMISSION.DISCOUNTBYROUTE", 0.95);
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

double AmerBrokerCommissionRater::rateCommissionForTerm(const AmerBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COMMISSION.COMMISSIONFORTERM", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCommissionRater::rateDiscount(const AmerBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COMMISSION.DISCOUNT", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCommissionRater::rateDiscountForTerm(const AmerBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COMMISSION.DISCOUNTFORTERM", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCommissionRater::rateExcessByRoute(const AmerBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COMMISSION.EXCESSBYROUTE", 0.85);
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

double AmerBrokerCommissionRater::rateBrokerageForPeril(const AmerBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COMMISSION.BROKERAGEFORPERIL", 0.95);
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

double AmerBrokerCommissionRater::rateBrokerage(const AmerBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COMMISSION.BROKERAGE", 0.85);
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

double AmerBrokerCommissionRater::rateBrokerageByAge(const AmerBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COMMISSION.BROKERAGEBYAGE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCommissionRater::rateExcessForPeril(const AmerBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_COMMISSION.EXCESSFORPERIL", 0.85);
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

}  // namespace qnm::pricing
