// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerReserveRater::BrokerReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker reserve");
    }
}

double BrokerReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerReserveRater::baseRate(const BrokerReserveInput& in) const {
    const double rate = lookup("BROKER_RESERVE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> BrokerReserveRater::validate(const BrokerReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double BrokerReserveRater::rateBrokerageForTerm(const BrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RESERVE.BROKERAGEFORTERM", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReserveRater::rateLevyByRoute(const BrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RESERVE.LEVYBYROUTE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReserveRater::rateReserveByRoute(const BrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RESERVE.RESERVEBYROUTE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReserveRater::rateLevyForTerm(const BrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RESERVE.LEVYFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReserveRater::rateCommissionByAge(const BrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RESERVE.COMMISSIONBYAGE", 1.00);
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

double BrokerReserveRater::rateLevy(const BrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RESERVE.LEVY", 1.00);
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

double BrokerReserveRater::rateSurchargeForPeril(const BrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RESERVE.SURCHARGEFORPERIL", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerReserveRater::rateLevyForPeril(const BrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RESERVE.LEVYFORPERIL", 0.95);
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

double BrokerReserveRater::rateExcessByClass(const BrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_RESERVE.EXCESSBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
