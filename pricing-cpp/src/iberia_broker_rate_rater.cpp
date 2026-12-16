// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerRateRater::IberiaBrokerRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker rate");
    }
}

double IberiaBrokerRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerRateRater::baseRate(const IberiaBrokerRateInput& in) const {
    const double rate = lookup("IBERIA_BROKER_RATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaBrokerRateRater::validate(const IberiaBrokerRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaBrokerRateRater::rateSurchargeForTerm(const IberiaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RATE.SURCHARGEFORTERM", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerRateRater::rateExcessByRoute(const IberiaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RATE.EXCESSBYROUTE", 1.00);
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

double IberiaBrokerRateRater::rateLevyForPeril(const IberiaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RATE.LEVYFORPERIL", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerRateRater::rateCommissionByClass(const IberiaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RATE.COMMISSIONBYCLASS", 0.95);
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

double IberiaBrokerRateRater::rateLevyByClass(const IberiaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RATE.LEVYBYCLASS", 0.85);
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

double IberiaBrokerRateRater::rateDiscountByRoute(const IberiaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RATE.DISCOUNTBYROUTE", 1.10);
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

double IberiaBrokerRateRater::rateExcess(const IberiaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RATE.EXCESS", 1.10);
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

double IberiaBrokerRateRater::rateLevyByRoute(const IberiaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RATE.LEVYBYROUTE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerRateRater::rateDiscountByClass(const IberiaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RATE.DISCOUNTBYCLASS", 0.85);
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

double IberiaBrokerRateRater::rateLoadingForTerm(const IberiaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RATE.LOADINGFORTERM", 0.95);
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

double IberiaBrokerRateRater::rateReserveByRoute(const IberiaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_RATE.RESERVEBYROUTE", 1.25);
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

}  // namespace qnm::pricing
