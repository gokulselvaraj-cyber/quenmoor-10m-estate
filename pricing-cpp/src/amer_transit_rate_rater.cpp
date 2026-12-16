// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitRateRater::AmerTransitRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit rate");
    }
}

double AmerTransitRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitRateRater::baseRate(const AmerTransitRateInput& in) const {
    const double rate = lookup("AMER_TRANSIT_RATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerTransitRateRater::validate(const AmerTransitRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerTransitRateRater::rateCommission(const AmerTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RATE.COMMISSION", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRateRater::rateLevy(const AmerTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RATE.LEVY", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRateRater::rateExcessForPeril(const AmerTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RATE.EXCESSFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRateRater::rateLoadingByClass(const AmerTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RATE.LOADINGBYCLASS", 1.00);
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

double AmerTransitRateRater::rateLoadingByAge(const AmerTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RATE.LOADINGBYAGE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRateRater::rateExcessByClass(const AmerTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RATE.EXCESSBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRateRater::rateCommissionByAge(const AmerTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RATE.COMMISSIONBYAGE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRateRater::rateLoadingByRoute(const AmerTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RATE.LOADINGBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRateRater::rateBrokerage(const AmerTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RATE.BROKERAGE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
