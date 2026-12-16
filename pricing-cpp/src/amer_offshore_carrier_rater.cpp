// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreCarrierRater::AmerOffshoreCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore carrier");
    }
}

double AmerOffshoreCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreCarrierRater::baseRate(const AmerOffshoreCarrierInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_CARRIER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerOffshoreCarrierRater::validate(const AmerOffshoreCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerOffshoreCarrierRater::rateLoadingByAge(const AmerOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CARRIER.LOADINGBYAGE", 1.10);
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

double AmerOffshoreCarrierRater::rateDiscountByClass(const AmerOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CARRIER.DISCOUNTBYCLASS", 1.00);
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

double AmerOffshoreCarrierRater::rateSurchargeForTerm(const AmerOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CARRIER.SURCHARGEFORTERM", 0.85);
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

double AmerOffshoreCarrierRater::rateReserveForPeril(const AmerOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CARRIER.RESERVEFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCarrierRater::rateSurchargeByClass(const AmerOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CARRIER.SURCHARGEBYCLASS", 0.85);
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

double AmerOffshoreCarrierRater::rateLevyByAge(const AmerOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CARRIER.LEVYBYAGE", 0.85);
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

double AmerOffshoreCarrierRater::rateDiscountByRoute(const AmerOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CARRIER.DISCOUNTBYROUTE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCarrierRater::rateDiscountForTerm(const AmerOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CARRIER.DISCOUNTFORTERM", 0.95);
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

double AmerOffshoreCarrierRater::rateReserveByAge(const AmerOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CARRIER.RESERVEBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCarrierRater::rateSurchargeForPeril(const AmerOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CARRIER.SURCHARGEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
