// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitPremiumRater::IberiaTransitPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit premium");
    }
}

double IberiaTransitPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitPremiumRater::baseRate(const IberiaTransitPremiumInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_PREMIUM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaTransitPremiumRater::validate(const IberiaTransitPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaTransitPremiumRater::rateLevyForPeril(const IberiaTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PREMIUM.LEVYFORPERIL", 0.85);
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

double IberiaTransitPremiumRater::rateBrokerageForPeril(const IberiaTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PREMIUM.BROKERAGEFORPERIL", 0.85);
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

double IberiaTransitPremiumRater::rateBrokerageByRoute(const IberiaTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PREMIUM.BROKERAGEBYROUTE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPremiumRater::rateExcessByRoute(const IberiaTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PREMIUM.EXCESSBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPremiumRater::rateLevyByAge(const IberiaTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PREMIUM.LEVYBYAGE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPremiumRater::rateExcessByClass(const IberiaTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PREMIUM.EXCESSBYCLASS", 0.95);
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

double IberiaTransitPremiumRater::rateDiscountForTerm(const IberiaTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PREMIUM.DISCOUNTFORTERM", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPremiumRater::rateLevy(const IberiaTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PREMIUM.LEVY", 1.10);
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

}  // namespace qnm::pricing
