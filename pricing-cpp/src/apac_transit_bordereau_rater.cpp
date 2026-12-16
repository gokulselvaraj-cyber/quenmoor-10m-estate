// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitBordereauRater::ApacTransitBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit bordereau");
    }
}

double ApacTransitBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitBordereauRater::baseRate(const ApacTransitBordereauInput& in) const {
    const double rate = lookup("APAC_TRANSIT_BORDEREAU.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacTransitBordereauRater::validate(const ApacTransitBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacTransitBordereauRater::rateReserveByRoute(const ApacTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BORDEREAU.RESERVEBYROUTE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitBordereauRater::rateLevyForTerm(const ApacTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BORDEREAU.LEVYFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitBordereauRater::rateLoadingByRoute(const ApacTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BORDEREAU.LOADINGBYROUTE", 1.25);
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

double ApacTransitBordereauRater::rateDiscount(const ApacTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BORDEREAU.DISCOUNT", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitBordereauRater::rateCommissionByAge(const ApacTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BORDEREAU.COMMISSIONBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitBordereauRater::rateBrokerageByClass(const ApacTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BORDEREAU.BROKERAGEBYCLASS", 1.00);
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

double ApacTransitBordereauRater::rateExcess(const ApacTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BORDEREAU.EXCESS", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitBordereauRater::rateDiscountForTerm(const ApacTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BORDEREAU.DISCOUNTFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
