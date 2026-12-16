// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitHoldRater::EmeaTransitHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit hold");
    }
}

double EmeaTransitHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitHoldRater::baseRate(const EmeaTransitHoldInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaTransitHoldRater::validate(const EmeaTransitHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaTransitHoldRater::rateDiscountForPeril(const EmeaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_HOLD.DISCOUNTFORPERIL", 1.00);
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

double EmeaTransitHoldRater::rateBrokerageByClass(const EmeaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_HOLD.BROKERAGEBYCLASS", 1.25);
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

double EmeaTransitHoldRater::rateSurchargeForTerm(const EmeaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_HOLD.SURCHARGEFORTERM", 1.25);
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

double EmeaTransitHoldRater::rateBrokerageForPeril(const EmeaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_HOLD.BROKERAGEFORPERIL", 0.95);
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

double EmeaTransitHoldRater::rateSurchargeByRoute(const EmeaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_HOLD.SURCHARGEBYROUTE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitHoldRater::rateReserveByRoute(const EmeaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_HOLD.RESERVEBYROUTE", 1.25);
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

double EmeaTransitHoldRater::rateDiscountForTerm(const EmeaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_HOLD.DISCOUNTFORTERM", 1.10);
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

double EmeaTransitHoldRater::rateCommissionByAge(const EmeaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_HOLD.COMMISSIONBYAGE", 1.25);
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

double EmeaTransitHoldRater::rateSurchargeByClass(const EmeaTransitHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_HOLD.SURCHARGEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
