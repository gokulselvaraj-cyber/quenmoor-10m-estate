// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerPremiumRater::NordicBrokerPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker premium");
    }
}

double NordicBrokerPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerPremiumRater::baseRate(const NordicBrokerPremiumInput& in) const {
    const double rate = lookup("NORDIC_BROKER_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicBrokerPremiumRater::validate(const NordicBrokerPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicBrokerPremiumRater::rateBrokerageForTerm(const NordicBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PREMIUM.BROKERAGEFORTERM", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPremiumRater::rateLoading(const NordicBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PREMIUM.LOADING", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPremiumRater::rateExcessByRoute(const NordicBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PREMIUM.EXCESSBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPremiumRater::rateCommissionByRoute(const NordicBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PREMIUM.COMMISSIONBYROUTE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPremiumRater::rateCommission(const NordicBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PREMIUM.COMMISSION", 0.85);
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

double NordicBrokerPremiumRater::rateDiscountByClass(const NordicBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PREMIUM.DISCOUNTBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPremiumRater::rateLevyByRoute(const NordicBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PREMIUM.LEVYBYROUTE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPremiumRater::rateReserveByAge(const NordicBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PREMIUM.RESERVEBYAGE", 1.25);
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

double NordicBrokerPremiumRater::rateExcessForPeril(const NordicBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PREMIUM.EXCESSFORPERIL", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPremiumRater::rateDiscountForPeril(const NordicBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PREMIUM.DISCOUNTFORPERIL", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPremiumRater::rateExcessByClass(const NordicBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PREMIUM.EXCESSBYCLASS", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerPremiumRater::rateBrokerageByClass(const NordicBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PREMIUM.BROKERAGEBYCLASS", 0.95);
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

double NordicBrokerPremiumRater::rateLoadingByClass(const NordicBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_PREMIUM.LOADINGBYCLASS", 0.85);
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

}  // namespace qnm::pricing
