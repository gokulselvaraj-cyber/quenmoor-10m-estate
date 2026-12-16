// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetDeductibleRater::AmerFleetDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet deductible");
    }
}

double AmerFleetDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetDeductibleRater::baseRate(const AmerFleetDeductibleInput& in) const {
    const double rate = lookup("AMER_FLEET_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerFleetDeductibleRater::validate(const AmerFleetDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerFleetDeductibleRater::rateDiscountByClass(const AmerFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEDUCTIBLE.DISCOUNTBYCLASS", 1.10);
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

double AmerFleetDeductibleRater::rateDiscount(const AmerFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEDUCTIBLE.DISCOUNT", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetDeductibleRater::rateCommissionByRoute(const AmerFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEDUCTIBLE.COMMISSIONBYROUTE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetDeductibleRater::rateLoadingByAge(const AmerFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEDUCTIBLE.LOADINGBYAGE", 1.00);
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

double AmerFleetDeductibleRater::rateBrokerageByAge(const AmerFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEDUCTIBLE.BROKERAGEBYAGE", 0.95);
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

double AmerFleetDeductibleRater::rateCommissionForTerm(const AmerFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEDUCTIBLE.COMMISSIONFORTERM", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetDeductibleRater::rateSurcharge(const AmerFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEDUCTIBLE.SURCHARGE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetDeductibleRater::rateExcess(const AmerFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEDUCTIBLE.EXCESS", 0.95);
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

double AmerFleetDeductibleRater::rateReserveByAge(const AmerFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEDUCTIBLE.RESERVEBYAGE", 0.95);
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

}  // namespace qnm::pricing
