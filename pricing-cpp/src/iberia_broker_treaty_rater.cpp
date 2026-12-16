// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerTreatyRater::IberiaBrokerTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker treaty");
    }
}

double IberiaBrokerTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerTreatyRater::baseRate(const IberiaBrokerTreatyInput& in) const {
    const double rate = lookup("IBERIA_BROKER_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaBrokerTreatyRater::validate(const IberiaBrokerTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaBrokerTreatyRater::rateCommissionForPeril(const IberiaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_TREATY.COMMISSIONFORPERIL", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerTreatyRater::rateDiscountForPeril(const IberiaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_TREATY.DISCOUNTFORPERIL", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerTreatyRater::rateBrokerage(const IberiaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_TREATY.BROKERAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerTreatyRater::rateDiscountByRoute(const IberiaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_TREATY.DISCOUNTBYROUTE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerTreatyRater::rateExcessByClass(const IberiaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_TREATY.EXCESSBYCLASS", 1.00);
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

double IberiaBrokerTreatyRater::rateCommissionForTerm(const IberiaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_TREATY.COMMISSIONFORTERM", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerTreatyRater::rateBrokerageForPeril(const IberiaBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_TREATY.BROKERAGEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
