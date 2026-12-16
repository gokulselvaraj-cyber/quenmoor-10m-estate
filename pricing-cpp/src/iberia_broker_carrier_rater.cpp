// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerCarrierRater::IberiaBrokerCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker carrier");
    }
}

double IberiaBrokerCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerCarrierRater::baseRate(const IberiaBrokerCarrierInput& in) const {
    const double rate = lookup("IBERIA_BROKER_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaBrokerCarrierRater::validate(const IberiaBrokerCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaBrokerCarrierRater::rateSurchargeByClass(const IberiaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CARRIER.SURCHARGEBYCLASS", 0.95);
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

double IberiaBrokerCarrierRater::rateCommissionForPeril(const IberiaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CARRIER.COMMISSIONFORPERIL", 1.00);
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

double IberiaBrokerCarrierRater::rateDiscountByAge(const IberiaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CARRIER.DISCOUNTBYAGE", 1.25);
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

double IberiaBrokerCarrierRater::rateLevyForPeril(const IberiaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CARRIER.LEVYFORPERIL", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCarrierRater::rateReserveByRoute(const IberiaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CARRIER.RESERVEBYROUTE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCarrierRater::rateLevyForTerm(const IberiaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CARRIER.LEVYFORTERM", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCarrierRater::rateLoadingByClass(const IberiaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CARRIER.LOADINGBYCLASS", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCarrierRater::rateReserveForTerm(const IberiaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CARRIER.RESERVEFORTERM", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCarrierRater::rateExcessForTerm(const IberiaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CARRIER.EXCESSFORTERM", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerCarrierRater::rateExcessByRoute(const IberiaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_CARRIER.EXCESSBYROUTE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
