// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandVoyageRater::GulfInlandVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland voyage");
    }
}

double GulfInlandVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandVoyageRater::baseRate(const GulfInlandVoyageInput& in) const {
    const double rate = lookup("GULF_INLAND_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfInlandVoyageRater::validate(const GulfInlandVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double GulfInlandVoyageRater::rateExcessByClass(const GulfInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VOYAGE.EXCESSBYCLASS", 0.85);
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

double GulfInlandVoyageRater::rateLoadingByRoute(const GulfInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VOYAGE.LOADINGBYROUTE", 1.00);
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

double GulfInlandVoyageRater::rateReserveForPeril(const GulfInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VOYAGE.RESERVEFORPERIL", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandVoyageRater::rateDiscountForPeril(const GulfInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VOYAGE.DISCOUNTFORPERIL", 1.00);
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

double GulfInlandVoyageRater::rateLevy(const GulfInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VOYAGE.LEVY", 0.95);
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

double GulfInlandVoyageRater::rateLevyForTerm(const GulfInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VOYAGE.LEVYFORTERM", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandVoyageRater::rateSurchargeByRoute(const GulfInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VOYAGE.SURCHARGEBYROUTE", 0.95);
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

double GulfInlandVoyageRater::rateCommission(const GulfInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VOYAGE.COMMISSION", 1.00);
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

double GulfInlandVoyageRater::rateCommissionByRoute(const GulfInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VOYAGE.COMMISSIONBYROUTE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandVoyageRater::rateExcessByAge(const GulfInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_VOYAGE.EXCESSBYAGE", 1.00);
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
