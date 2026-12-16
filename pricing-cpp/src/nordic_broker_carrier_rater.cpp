// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerCarrierRater::NordicBrokerCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker carrier");
    }
}

double NordicBrokerCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerCarrierRater::baseRate(const NordicBrokerCarrierInput& in) const {
    const double rate = lookup("NORDIC_BROKER_CARRIER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicBrokerCarrierRater::validate(const NordicBrokerCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicBrokerCarrierRater::rateLoading(const NordicBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CARRIER.LOADING", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCarrierRater::rateSurchargeForTerm(const NordicBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CARRIER.SURCHARGEFORTERM", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCarrierRater::rateReserveByRoute(const NordicBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CARRIER.RESERVEBYROUTE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCarrierRater::rateDiscount(const NordicBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CARRIER.DISCOUNT", 1.00);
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

double NordicBrokerCarrierRater::rateReserveForTerm(const NordicBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CARRIER.RESERVEFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCarrierRater::rateDiscountByRoute(const NordicBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CARRIER.DISCOUNTBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCarrierRater::rateExcess(const NordicBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CARRIER.EXCESS", 0.85);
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

double NordicBrokerCarrierRater::rateCommissionForTerm(const NordicBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CARRIER.COMMISSIONFORTERM", 0.95);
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

double NordicBrokerCarrierRater::rateCommissionForPeril(const NordicBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CARRIER.COMMISSIONFORPERIL", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCarrierRater::rateDiscountByClass(const NordicBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CARRIER.DISCOUNTBYCLASS", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCarrierRater::rateCommission(const NordicBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CARRIER.COMMISSION", 0.85);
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

double NordicBrokerCarrierRater::rateLevyByRoute(const NordicBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CARRIER.LEVYBYROUTE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCarrierRater::rateLoadingByClass(const NordicBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_CARRIER.LOADINGBYCLASS", 1.00);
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

}  // namespace qnm::pricing
