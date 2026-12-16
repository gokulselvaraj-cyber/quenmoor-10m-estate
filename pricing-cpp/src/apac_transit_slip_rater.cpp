// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitSlipRater::ApacTransitSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit slip");
    }
}

double ApacTransitSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitSlipRater::baseRate(const ApacTransitSlipInput& in) const {
    const double rate = lookup("APAC_TRANSIT_SLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacTransitSlipRater::validate(const ApacTransitSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacTransitSlipRater::rateReserveByRoute(const ApacTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SLIP.RESERVEBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitSlipRater::rateExcessByRoute(const ApacTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SLIP.EXCESSBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitSlipRater::rateCommissionByRoute(const ApacTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SLIP.COMMISSIONBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitSlipRater::rateCommissionByAge(const ApacTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SLIP.COMMISSIONBYAGE", 0.85);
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

double ApacTransitSlipRater::rateExcessByClass(const ApacTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SLIP.EXCESSBYCLASS", 0.85);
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

double ApacTransitSlipRater::rateLoadingByRoute(const ApacTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SLIP.LOADINGBYROUTE", 1.00);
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

double ApacTransitSlipRater::rateCommission(const ApacTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SLIP.COMMISSION", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitSlipRater::rateCommissionForTerm(const ApacTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SLIP.COMMISSIONFORTERM", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitSlipRater::rateLoadingForPeril(const ApacTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SLIP.LOADINGFORPERIL", 1.25);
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

double ApacTransitSlipRater::rateExcessForTerm(const ApacTransitSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_SLIP.EXCESSFORTERM", 1.00);
    if (in.quantity > 25000000) {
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
