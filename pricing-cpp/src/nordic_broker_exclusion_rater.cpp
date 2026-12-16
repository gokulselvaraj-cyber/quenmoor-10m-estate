// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerExclusionRater::NordicBrokerExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker exclusion");
    }
}

double NordicBrokerExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerExclusionRater::baseRate(const NordicBrokerExclusionInput& in) const {
    const double rate = lookup("NORDIC_BROKER_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicBrokerExclusionRater::validate(const NordicBrokerExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicBrokerExclusionRater::rateExcessByClass(const NordicBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCLUSION.EXCESSBYCLASS", 1.10);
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

double NordicBrokerExclusionRater::rateExcessForPeril(const NordicBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCLUSION.EXCESSFORPERIL", 0.95);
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

double NordicBrokerExclusionRater::rateBrokerageForPeril(const NordicBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCLUSION.BROKERAGEFORPERIL", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerExclusionRater::rateLoadingForTerm(const NordicBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCLUSION.LOADINGFORTERM", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerExclusionRater::rateCommissionByRoute(const NordicBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCLUSION.COMMISSIONBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerExclusionRater::rateReserve(const NordicBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCLUSION.RESERVE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerExclusionRater::rateLoadingByRoute(const NordicBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCLUSION.LOADINGBYROUTE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerExclusionRater::rateDiscountByClass(const NordicBrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_EXCLUSION.DISCOUNTBYCLASS", 1.25);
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

}  // namespace qnm::pricing
