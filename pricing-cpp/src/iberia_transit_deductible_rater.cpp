// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitDeductibleRater::IberiaTransitDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit deductible");
    }
}

double IberiaTransitDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitDeductibleRater::baseRate(const IberiaTransitDeductibleInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaTransitDeductibleRater::validate(const IberiaTransitDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaTransitDeductibleRater::rateLevyByRoute(const IberiaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEDUCTIBLE.LEVYBYROUTE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitDeductibleRater::rateSurcharge(const IberiaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEDUCTIBLE.SURCHARGE", 1.25);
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

double IberiaTransitDeductibleRater::rateBrokerageForPeril(const IberiaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEDUCTIBLE.BROKERAGEFORPERIL", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitDeductibleRater::rateReserveForPeril(const IberiaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEDUCTIBLE.RESERVEFORPERIL", 1.00);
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

double IberiaTransitDeductibleRater::rateCommission(const IberiaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEDUCTIBLE.COMMISSION", 0.85);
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

double IberiaTransitDeductibleRater::rateBrokerageForTerm(const IberiaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEDUCTIBLE.BROKERAGEFORTERM", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitDeductibleRater::rateDiscount(const IberiaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEDUCTIBLE.DISCOUNT", 0.95);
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

double IberiaTransitDeductibleRater::rateReserveForTerm(const IberiaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEDUCTIBLE.RESERVEFORTERM", 0.95);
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

double IberiaTransitDeductibleRater::rateExcess(const IberiaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEDUCTIBLE.EXCESS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitDeductibleRater::rateDiscountForTerm(const IberiaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DEDUCTIBLE.DISCOUNTFORTERM", 1.00);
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

}  // namespace qnm::pricing
