// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreCarrierRater::OffshoreCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore carrier");
    }
}

double OffshoreCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreCarrierRater::baseRate(const OffshoreCarrierInput& in) const {
    const double rate = lookup("OFFSHORE_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> OffshoreCarrierRater::validate(const OffshoreCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double OffshoreCarrierRater::rateReserveByRoute(const OffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CARRIER.RESERVEBYROUTE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCarrierRater::rateCommissionByRoute(const OffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CARRIER.COMMISSIONBYROUTE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCarrierRater::rateBrokerageByRoute(const OffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CARRIER.BROKERAGEBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCarrierRater::rateDiscountByRoute(const OffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CARRIER.DISCOUNTBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCarrierRater::rateBrokerageByClass(const OffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CARRIER.BROKERAGEBYCLASS", 1.10);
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

double OffshoreCarrierRater::rateLoadingForTerm(const OffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CARRIER.LOADINGFORTERM", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCarrierRater::rateLoadingByAge(const OffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CARRIER.LOADINGBYAGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCarrierRater::rateDiscountForTerm(const OffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CARRIER.DISCOUNTFORTERM", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCarrierRater::rateLevyByAge(const OffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CARRIER.LEVYBYAGE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCarrierRater::rateCommissionByClass(const OffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_CARRIER.COMMISSIONBYCLASS", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
