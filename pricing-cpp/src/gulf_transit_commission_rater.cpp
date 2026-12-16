// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitCommissionRater::GulfTransitCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit commission");
    }
}

double GulfTransitCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitCommissionRater::baseRate(const GulfTransitCommissionInput& in) const {
    const double rate = lookup("GULF_TRANSIT_COMMISSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfTransitCommissionRater::validate(const GulfTransitCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double GulfTransitCommissionRater::rateLoadingByRoute(const GulfTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COMMISSION.LOADINGBYROUTE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitCommissionRater::rateCommissionForPeril(const GulfTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COMMISSION.COMMISSIONFORPERIL", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitCommissionRater::rateDiscount(const GulfTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COMMISSION.DISCOUNT", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitCommissionRater::rateDiscountByRoute(const GulfTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COMMISSION.DISCOUNTBYROUTE", 1.00);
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

double GulfTransitCommissionRater::rateReserveForPeril(const GulfTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COMMISSION.RESERVEFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitCommissionRater::rateExcessByRoute(const GulfTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COMMISSION.EXCESSBYROUTE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitCommissionRater::rateLevy(const GulfTransitCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_COMMISSION.LEVY", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
