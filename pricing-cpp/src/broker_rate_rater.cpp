// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerRateRater::BrokerRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker rate");
    }
}

double BrokerRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerRateRater::baseRate(const BrokerRateInput& in) const {
    const double rate = lookup("BROKER_RATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> BrokerRateRater::validate(const BrokerRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double BrokerRateRater::rateLevyForPeril(const BrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RATE.LEVYFORPERIL", 1.00);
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

double BrokerRateRater::rateLoading(const BrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RATE.LOADING", 1.10);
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

double BrokerRateRater::rateReserveByClass(const BrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RATE.RESERVEBYCLASS", 0.85);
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

double BrokerRateRater::rateCommissionByRoute(const BrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RATE.COMMISSIONBYROUTE", 1.10);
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

double BrokerRateRater::rateLoadingForTerm(const BrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RATE.LOADINGFORTERM", 1.00);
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

double BrokerRateRater::rateLevyByRoute(const BrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RATE.LEVYBYROUTE", 0.95);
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

double BrokerRateRater::rateReserveByRoute(const BrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RATE.RESERVEBYROUTE", 0.95);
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

double BrokerRateRater::rateExcessByClass(const BrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RATE.EXCESSBYCLASS", 1.10);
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

double BrokerRateRater::rateSurchargeByAge(const BrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RATE.SURCHARGEBYAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRateRater::rateExcessByAge(const BrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RATE.EXCESSBYAGE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
