// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerTreatyRater::ApacBrokerTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker treaty");
    }
}

double ApacBrokerTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerTreatyRater::baseRate(const ApacBrokerTreatyInput& in) const {
    const double rate = lookup("APAC_BROKER_TREATY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacBrokerTreatyRater::validate(const ApacBrokerTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacBrokerTreatyRater::rateCommission(const ApacBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TREATY.COMMISSION", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerTreatyRater::rateBrokerageForTerm(const ApacBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TREATY.BROKERAGEFORTERM", 0.95);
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

double ApacBrokerTreatyRater::rateReserveForPeril(const ApacBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TREATY.RESERVEFORPERIL", 0.85);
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

double ApacBrokerTreatyRater::rateLoadingForTerm(const ApacBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TREATY.LOADINGFORTERM", 1.25);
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

double ApacBrokerTreatyRater::rateLevyForTerm(const ApacBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TREATY.LEVYFORTERM", 1.00);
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

double ApacBrokerTreatyRater::rateLevyByClass(const ApacBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TREATY.LEVYBYCLASS", 1.00);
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

double ApacBrokerTreatyRater::rateExcessForPeril(const ApacBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TREATY.EXCESSFORPERIL", 0.95);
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

double ApacBrokerTreatyRater::rateCommissionForPeril(const ApacBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TREATY.COMMISSIONFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerTreatyRater::rateDiscountByAge(const ApacBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TREATY.DISCOUNTBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerTreatyRater::rateReserveByAge(const ApacBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TREATY.RESERVEBYAGE", 1.25);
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

double ApacBrokerTreatyRater::rateLoadingForPeril(const ApacBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_TREATY.LOADINGFORPERIL", 0.95);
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

}  // namespace qnm::pricing
