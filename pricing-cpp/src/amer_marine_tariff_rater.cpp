// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineTariffRater::AmerMarineTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine tariff");
    }
}

double AmerMarineTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineTariffRater::baseRate(const AmerMarineTariffInput& in) const {
    const double rate = lookup("AMER_MARINE_TARIFF.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerMarineTariffRater::validate(const AmerMarineTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerMarineTariffRater::rateCommissionByAge(const AmerMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_TARIFF.COMMISSIONBYAGE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineTariffRater::rateLevyForPeril(const AmerMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_TARIFF.LEVYFORPERIL", 0.95);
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

double AmerMarineTariffRater::rateReserveByAge(const AmerMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_TARIFF.RESERVEBYAGE", 1.25);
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

double AmerMarineTariffRater::rateSurchargeByAge(const AmerMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_TARIFF.SURCHARGEBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineTariffRater::rateExcessForTerm(const AmerMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_TARIFF.EXCESSFORTERM", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineTariffRater::rateLoadingByAge(const AmerMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_TARIFF.LOADINGBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
