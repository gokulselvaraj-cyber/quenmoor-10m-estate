// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreVoyageRater::GulfOffshoreVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore voyage");
    }
}

double GulfOffshoreVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreVoyageRater::baseRate(const GulfOffshoreVoyageInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfOffshoreVoyageRater::validate(const GulfOffshoreVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double GulfOffshoreVoyageRater::rateSurchargeByAge(const GulfOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_VOYAGE.SURCHARGEBYAGE", 1.10);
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

double GulfOffshoreVoyageRater::rateCommission(const GulfOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_VOYAGE.COMMISSION", 1.10);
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

double GulfOffshoreVoyageRater::rateDiscountByRoute(const GulfOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_VOYAGE.DISCOUNTBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreVoyageRater::rateLevyByRoute(const GulfOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_VOYAGE.LEVYBYROUTE", 1.00);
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

double GulfOffshoreVoyageRater::rateLoadingForTerm(const GulfOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_VOYAGE.LOADINGFORTERM", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreVoyageRater::rateCommissionForPeril(const GulfOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_VOYAGE.COMMISSIONFORPERIL", 1.25);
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

double GulfOffshoreVoyageRater::rateBrokerageByAge(const GulfOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_VOYAGE.BROKERAGEBYAGE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
