// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerReserveRater::ApacBrokerReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker reserve");
    }
}

double ApacBrokerReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerReserveRater::baseRate(const ApacBrokerReserveInput& in) const {
    const double rate = lookup("APAC_BROKER_RESERVE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacBrokerReserveRater::validate(const ApacBrokerReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacBrokerReserveRater::rateDiscount(const ApacBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RESERVE.DISCOUNT", 0.95);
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

double ApacBrokerReserveRater::rateLevyByRoute(const ApacBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RESERVE.LEVYBYROUTE", 1.25);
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

double ApacBrokerReserveRater::rateLoadingForTerm(const ApacBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RESERVE.LOADINGFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerReserveRater::rateReserveByRoute(const ApacBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RESERVE.RESERVEBYROUTE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerReserveRater::rateCommissionByRoute(const ApacBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RESERVE.COMMISSIONBYROUTE", 1.00);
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

double ApacBrokerReserveRater::rateLevyForTerm(const ApacBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RESERVE.LEVYFORTERM", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerReserveRater::rateReserveForPeril(const ApacBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RESERVE.RESERVEFORPERIL", 0.95);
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

double ApacBrokerReserveRater::rateLoadingByClass(const ApacBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RESERVE.LOADINGBYCLASS", 0.95);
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

double ApacBrokerReserveRater::rateDiscountForTerm(const ApacBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RESERVE.DISCOUNTFORTERM", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerReserveRater::rateLevyByClass(const ApacBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RESERVE.LEVYBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerReserveRater::rateExcess(const ApacBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RESERVE.EXCESS", 1.25);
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

double ApacBrokerReserveRater::rateReserveByClass(const ApacBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RESERVE.RESERVEBYCLASS", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerReserveRater::rateExcessByRoute(const ApacBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RESERVE.EXCESSBYROUTE", 0.85);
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

}  // namespace qnm::pricing
