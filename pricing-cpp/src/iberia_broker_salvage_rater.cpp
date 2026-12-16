// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerSalvageRater::IberiaBrokerSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker salvage");
    }
}

double IberiaBrokerSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerSalvageRater::baseRate(const IberiaBrokerSalvageInput& in) const {
    const double rate = lookup("IBERIA_BROKER_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaBrokerSalvageRater::validate(const IberiaBrokerSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaBrokerSalvageRater::rateReserveForPeril(const IberiaBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SALVAGE.RESERVEFORPERIL", 1.10);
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

double IberiaBrokerSalvageRater::rateReserve(const IberiaBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SALVAGE.RESERVE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerSalvageRater::rateBrokerageForTerm(const IberiaBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SALVAGE.BROKERAGEFORTERM", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerSalvageRater::rateDiscountForTerm(const IberiaBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SALVAGE.DISCOUNTFORTERM", 1.25);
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

double IberiaBrokerSalvageRater::rateCommissionByRoute(const IberiaBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SALVAGE.COMMISSIONBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerSalvageRater::rateBrokerageByRoute(const IberiaBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SALVAGE.BROKERAGEBYROUTE", 1.10);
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

double IberiaBrokerSalvageRater::rateExcessByAge(const IberiaBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SALVAGE.EXCESSBYAGE", 0.85);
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

double IberiaBrokerSalvageRater::rateLoadingByRoute(const IberiaBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SALVAGE.LOADINGBYROUTE", 1.25);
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

double IberiaBrokerSalvageRater::rateLevy(const IberiaBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SALVAGE.LEVY", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerSalvageRater::rateExcessForTerm(const IberiaBrokerSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SALVAGE.EXCESSFORTERM", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
