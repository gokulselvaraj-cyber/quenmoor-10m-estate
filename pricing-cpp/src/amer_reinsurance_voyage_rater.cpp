// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceVoyageRater::AmerReinsuranceVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance voyage");
    }
}

double AmerReinsuranceVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceVoyageRater::baseRate(const AmerReinsuranceVoyageInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_VOYAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerReinsuranceVoyageRater::validate(const AmerReinsuranceVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerReinsuranceVoyageRater::rateSurchargeForTerm(const AmerReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VOYAGE.SURCHARGEFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceVoyageRater::rateCommissionByRoute(const AmerReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VOYAGE.COMMISSIONBYROUTE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceVoyageRater::rateExcessByRoute(const AmerReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VOYAGE.EXCESSBYROUTE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceVoyageRater::rateReserveByRoute(const AmerReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VOYAGE.RESERVEBYROUTE", 1.00);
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

double AmerReinsuranceVoyageRater::rateLoadingByClass(const AmerReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VOYAGE.LOADINGBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceVoyageRater::rateDiscountByRoute(const AmerReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VOYAGE.DISCOUNTBYROUTE", 1.10);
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

double AmerReinsuranceVoyageRater::rateLevyForPeril(const AmerReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VOYAGE.LEVYFORPERIL", 0.85);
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

double AmerReinsuranceVoyageRater::rateBrokerageByClass(const AmerReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VOYAGE.BROKERAGEBYCLASS", 1.00);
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

double AmerReinsuranceVoyageRater::rateCommission(const AmerReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VOYAGE.COMMISSION", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceVoyageRater::rateDiscountForTerm(const AmerReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VOYAGE.DISCOUNTFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceVoyageRater::rateReserve(const AmerReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VOYAGE.RESERVE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceVoyageRater::rateLoadingForPeril(const AmerReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VOYAGE.LOADINGFORPERIL", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceVoyageRater::rateLoadingForTerm(const AmerReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VOYAGE.LOADINGFORTERM", 0.85);
    if (in.priority > 50000) {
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
