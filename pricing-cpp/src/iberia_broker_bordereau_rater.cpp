// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerBordereauRater::IberiaBrokerBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker bordereau");
    }
}

double IberiaBrokerBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerBordereauRater::baseRate(const IberiaBrokerBordereauInput& in) const {
    const double rate = lookup("IBERIA_BROKER_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaBrokerBordereauRater::validate(const IberiaBrokerBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaBrokerBordereauRater::rateLoadingForTerm(const IberiaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BORDEREAU.LOADINGFORTERM", 1.25);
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

double IberiaBrokerBordereauRater::rateCommissionByRoute(const IberiaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BORDEREAU.COMMISSIONBYROUTE", 0.95);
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

double IberiaBrokerBordereauRater::rateCommissionForPeril(const IberiaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BORDEREAU.COMMISSIONFORPERIL", 0.95);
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

double IberiaBrokerBordereauRater::rateReserve(const IberiaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BORDEREAU.RESERVE", 1.00);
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

double IberiaBrokerBordereauRater::rateExcessByRoute(const IberiaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BORDEREAU.EXCESSBYROUTE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerBordereauRater::rateLevyForTerm(const IberiaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BORDEREAU.LEVYFORTERM", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerBordereauRater::rateLoadingByClass(const IberiaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BORDEREAU.LOADINGBYCLASS", 1.10);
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

double IberiaBrokerBordereauRater::rateDiscountForPeril(const IberiaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BORDEREAU.DISCOUNTFORPERIL", 0.85);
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

double IberiaBrokerBordereauRater::rateDiscountByRoute(const IberiaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BORDEREAU.DISCOUNTBYROUTE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerBordereauRater::rateBrokerageByClass(const IberiaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_BORDEREAU.BROKERAGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
