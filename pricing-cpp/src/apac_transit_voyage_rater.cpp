// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitVoyageRater::ApacTransitVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit voyage");
    }
}

double ApacTransitVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitVoyageRater::baseRate(const ApacTransitVoyageInput& in) const {
    const double rate = lookup("APAC_TRANSIT_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacTransitVoyageRater::validate(const ApacTransitVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacTransitVoyageRater::rateReserveByClass(const ApacTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VOYAGE.RESERVEBYCLASS", 0.85);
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

double ApacTransitVoyageRater::rateLoadingByRoute(const ApacTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VOYAGE.LOADINGBYROUTE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitVoyageRater::rateCommissionForPeril(const ApacTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VOYAGE.COMMISSIONFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitVoyageRater::rateReserveByRoute(const ApacTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VOYAGE.RESERVEBYROUTE", 0.95);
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

double ApacTransitVoyageRater::rateDiscountByClass(const ApacTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VOYAGE.DISCOUNTBYCLASS", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitVoyageRater::rateExcessByClass(const ApacTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VOYAGE.EXCESSBYCLASS", 0.85);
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

double ApacTransitVoyageRater::rateLoadingForPeril(const ApacTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VOYAGE.LOADINGFORPERIL", 1.00);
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

double ApacTransitVoyageRater::rateReserve(const ApacTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VOYAGE.RESERVE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitVoyageRater::rateSurchargeForTerm(const ApacTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VOYAGE.SURCHARGEFORTERM", 1.25);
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

double ApacTransitVoyageRater::rateCommissionByRoute(const ApacTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VOYAGE.COMMISSIONBYROUTE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
