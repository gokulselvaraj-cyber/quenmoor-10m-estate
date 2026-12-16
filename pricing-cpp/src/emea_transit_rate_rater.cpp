// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitRateRater::EmeaTransitRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit rate");
    }
}

double EmeaTransitRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitRateRater::baseRate(const EmeaTransitRateInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_RATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaTransitRateRater::validate(const EmeaTransitRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaTransitRateRater::rateCommissionByAge(const EmeaTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RATE.COMMISSIONBYAGE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRateRater::rateReserveForTerm(const EmeaTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RATE.RESERVEFORTERM", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRateRater::rateDiscountForPeril(const EmeaTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RATE.DISCOUNTFORPERIL", 1.25);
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

double EmeaTransitRateRater::rateLevyByAge(const EmeaTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RATE.LEVYBYAGE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRateRater::rateBrokerageByAge(const EmeaTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RATE.BROKERAGEBYAGE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRateRater::rateCommissionByClass(const EmeaTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RATE.COMMISSIONBYCLASS", 0.85);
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

double EmeaTransitRateRater::rateBrokerage(const EmeaTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RATE.BROKERAGE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRateRater::rateReserve(const EmeaTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RATE.RESERVE", 1.10);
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

double EmeaTransitRateRater::rateBrokerageForPeril(const EmeaTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_RATE.BROKERAGEFORPERIL", 1.25);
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

}  // namespace qnm::pricing
