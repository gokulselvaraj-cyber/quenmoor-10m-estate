// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandVoyageRater::AmerInlandVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland voyage");
    }
}

double AmerInlandVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandVoyageRater::baseRate(const AmerInlandVoyageInput& in) const {
    const double rate = lookup("AMER_INLAND_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerInlandVoyageRater::validate(const AmerInlandVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerInlandVoyageRater::rateExcessByRoute(const AmerInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_VOYAGE.EXCESSBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandVoyageRater::rateSurcharge(const AmerInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_VOYAGE.SURCHARGE", 0.85);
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

double AmerInlandVoyageRater::rateLoadingByRoute(const AmerInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_VOYAGE.LOADINGBYROUTE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandVoyageRater::rateLoadingByAge(const AmerInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_VOYAGE.LOADINGBYAGE", 0.85);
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

double AmerInlandVoyageRater::rateBrokerageForPeril(const AmerInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_VOYAGE.BROKERAGEFORPERIL", 0.85);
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

double AmerInlandVoyageRater::rateSurchargeByClass(const AmerInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_VOYAGE.SURCHARGEBYCLASS", 0.85);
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

double AmerInlandVoyageRater::rateCommissionForTerm(const AmerInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_VOYAGE.COMMISSIONFORTERM", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandVoyageRater::rateLevyByClass(const AmerInlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_VOYAGE.LEVYBYCLASS", 0.95);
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
