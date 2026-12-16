// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineCessionRater::AmerMarineCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine cession");
    }
}

double AmerMarineCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineCessionRater::baseRate(const AmerMarineCessionInput& in) const {
    const double rate = lookup("AMER_MARINE_CESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerMarineCessionRater::validate(const AmerMarineCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerMarineCessionRater::rateDiscountByRoute(const AmerMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CESSION.DISCOUNTBYROUTE", 1.10);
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

double AmerMarineCessionRater::rateDiscount(const AmerMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CESSION.DISCOUNT", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCessionRater::rateExcessByAge(const AmerMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CESSION.EXCESSBYAGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCessionRater::rateBrokerageForTerm(const AmerMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CESSION.BROKERAGEFORTERM", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCessionRater::rateLoadingByRoute(const AmerMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CESSION.LOADINGBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCessionRater::rateBrokerage(const AmerMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CESSION.BROKERAGE", 1.25);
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

double AmerMarineCessionRater::rateCommissionByRoute(const AmerMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CESSION.COMMISSIONBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCessionRater::rateDiscountByClass(const AmerMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CESSION.DISCOUNTBYCLASS", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineCessionRater::rateReserveForPeril(const AmerMarineCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_CESSION.RESERVEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
