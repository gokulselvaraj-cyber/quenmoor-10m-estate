// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerCancellationRater::ApacBrokerCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker cancellation");
    }
}

double ApacBrokerCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerCancellationRater::baseRate(const ApacBrokerCancellationInput& in) const {
    const double rate = lookup("APAC_BROKER_CANCELLATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacBrokerCancellationRater::validate(const ApacBrokerCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacBrokerCancellationRater::rateLevyByAge(const ApacBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CANCELLATION.LEVYBYAGE", 1.10);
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

double ApacBrokerCancellationRater::rateBrokerageByRoute(const ApacBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CANCELLATION.BROKERAGEBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerCancellationRater::rateReserveByClass(const ApacBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CANCELLATION.RESERVEBYCLASS", 0.85);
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

double ApacBrokerCancellationRater::rateExcessByAge(const ApacBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CANCELLATION.EXCESSBYAGE", 0.85);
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

double ApacBrokerCancellationRater::rateDiscountByRoute(const ApacBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CANCELLATION.DISCOUNTBYROUTE", 0.85);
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

double ApacBrokerCancellationRater::rateExcessForPeril(const ApacBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CANCELLATION.EXCESSFORPERIL", 1.10);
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

double ApacBrokerCancellationRater::rateSurchargeByClass(const ApacBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CANCELLATION.SURCHARGEBYCLASS", 1.25);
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

double ApacBrokerCancellationRater::rateBrokerageForPeril(const ApacBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CANCELLATION.BROKERAGEFORPERIL", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerCancellationRater::rateLevyByRoute(const ApacBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CANCELLATION.LEVYBYROUTE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerCancellationRater::rateLoadingByAge(const ApacBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_CANCELLATION.LOADINGBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
