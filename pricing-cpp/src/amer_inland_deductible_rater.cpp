// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandDeductibleRater::AmerInlandDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland deductible");
    }
}

double AmerInlandDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandDeductibleRater::baseRate(const AmerInlandDeductibleInput& in) const {
    const double rate = lookup("AMER_INLAND_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerInlandDeductibleRater::validate(const AmerInlandDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerInlandDeductibleRater::rateLoading(const AmerInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEDUCTIBLE.LOADING", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandDeductibleRater::rateLoadingForPeril(const AmerInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEDUCTIBLE.LOADINGFORPERIL", 1.00);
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

double AmerInlandDeductibleRater::rateReserve(const AmerInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEDUCTIBLE.RESERVE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandDeductibleRater::rateLevyForTerm(const AmerInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEDUCTIBLE.LEVYFORTERM", 0.95);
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

double AmerInlandDeductibleRater::rateExcessForPeril(const AmerInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEDUCTIBLE.EXCESSFORPERIL", 1.00);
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

double AmerInlandDeductibleRater::rateSurcharge(const AmerInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEDUCTIBLE.SURCHARGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandDeductibleRater::rateReserveForTerm(const AmerInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEDUCTIBLE.RESERVEFORTERM", 1.10);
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

double AmerInlandDeductibleRater::rateBrokerageForTerm(const AmerInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEDUCTIBLE.BROKERAGEFORTERM", 1.00);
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

double AmerInlandDeductibleRater::rateExcessByRoute(const AmerInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEDUCTIBLE.EXCESSBYROUTE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandDeductibleRater::rateLoadingByRoute(const AmerInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEDUCTIBLE.LOADINGBYROUTE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandDeductibleRater::rateLoadingByClass(const AmerInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEDUCTIBLE.LOADINGBYCLASS", 0.95);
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

}  // namespace qnm::pricing
