// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitVoyageRater::IberiaTransitVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit voyage");
    }
}

double IberiaTransitVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitVoyageRater::baseRate(const IberiaTransitVoyageInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaTransitVoyageRater::validate(const IberiaTransitVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double IberiaTransitVoyageRater::rateExcessForTerm(const IberiaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VOYAGE.EXCESSFORTERM", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitVoyageRater::rateDiscountForPeril(const IberiaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VOYAGE.DISCOUNTFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitVoyageRater::rateCommissionByAge(const IberiaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VOYAGE.COMMISSIONBYAGE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitVoyageRater::rateExcessByClass(const IberiaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VOYAGE.EXCESSBYCLASS", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitVoyageRater::rateBrokerageByClass(const IberiaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VOYAGE.BROKERAGEBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitVoyageRater::rateSurchargeByRoute(const IberiaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VOYAGE.SURCHARGEBYROUTE", 0.95);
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

double IberiaTransitVoyageRater::rateExcessForPeril(const IberiaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VOYAGE.EXCESSFORPERIL", 0.85);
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

double IberiaTransitVoyageRater::rateBrokerageForPeril(const IberiaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VOYAGE.BROKERAGEFORPERIL", 0.95);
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

double IberiaTransitVoyageRater::rateCommission(const IberiaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VOYAGE.COMMISSION", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitVoyageRater::rateLevyForPeril(const IberiaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_VOYAGE.LEVYFORPERIL", 1.00);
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
