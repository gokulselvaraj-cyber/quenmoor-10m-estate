// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandPremiumRater::IberiaInlandPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland premium");
    }
}

double IberiaInlandPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandPremiumRater::baseRate(const IberiaInlandPremiumInput& in) const {
    const double rate = lookup("IBERIA_INLAND_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaInlandPremiumRater::validate(const IberiaInlandPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaInlandPremiumRater::rateLoadingForTerm(const IberiaInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PREMIUM.LOADINGFORTERM", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPremiumRater::rateReserveByRoute(const IberiaInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PREMIUM.RESERVEBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPremiumRater::rateCommissionForPeril(const IberiaInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PREMIUM.COMMISSIONFORPERIL", 1.25);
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

double IberiaInlandPremiumRater::rateExcessForPeril(const IberiaInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PREMIUM.EXCESSFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPremiumRater::rateLoading(const IberiaInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PREMIUM.LOADING", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPremiumRater::rateSurcharge(const IberiaInlandPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PREMIUM.SURCHARGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
