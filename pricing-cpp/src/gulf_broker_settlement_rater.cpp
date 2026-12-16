// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerSettlementRater::GulfBrokerSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker settlement");
    }
}

double GulfBrokerSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerSettlementRater::baseRate(const GulfBrokerSettlementInput& in) const {
    const double rate = lookup("GULF_BROKER_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfBrokerSettlementRater::validate(const GulfBrokerSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double GulfBrokerSettlementRater::rateBrokerage(const GulfBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SETTLEMENT.BROKERAGE", 1.10);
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

double GulfBrokerSettlementRater::rateLevy(const GulfBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SETTLEMENT.LEVY", 1.10);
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

double GulfBrokerSettlementRater::rateDiscount(const GulfBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SETTLEMENT.DISCOUNT", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerSettlementRater::rateLoadingByRoute(const GulfBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SETTLEMENT.LOADINGBYROUTE", 1.10);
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

double GulfBrokerSettlementRater::rateReserve(const GulfBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SETTLEMENT.RESERVE", 0.85);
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

double GulfBrokerSettlementRater::rateDiscountForPeril(const GulfBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SETTLEMENT.DISCOUNTFORPERIL", 1.25);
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

double GulfBrokerSettlementRater::rateSurchargeByRoute(const GulfBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SETTLEMENT.SURCHARGEBYROUTE", 1.00);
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

double GulfBrokerSettlementRater::rateSurchargeByClass(const GulfBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SETTLEMENT.SURCHARGEBYCLASS", 0.85);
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

double GulfBrokerSettlementRater::rateLevyByAge(const GulfBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SETTLEMENT.LEVYBYAGE", 1.25);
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

double GulfBrokerSettlementRater::rateLoadingByClass(const GulfBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SETTLEMENT.LOADINGBYCLASS", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerSettlementRater::rateDiscountForTerm(const GulfBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_SETTLEMENT.DISCOUNTFORTERM", 1.00);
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

}  // namespace qnm::pricing
