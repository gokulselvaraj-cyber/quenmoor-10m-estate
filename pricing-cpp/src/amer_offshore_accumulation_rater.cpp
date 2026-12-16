// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreAccumulationRater::AmerOffshoreAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore accumulation");
    }
}

double AmerOffshoreAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreAccumulationRater::baseRate(const AmerOffshoreAccumulationInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_ACCUMULATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerOffshoreAccumulationRater::validate(const AmerOffshoreAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerOffshoreAccumulationRater::rateDiscountByAge(const AmerOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ACCUMULATION.DISCOUNTBYAGE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreAccumulationRater::rateCommissionByAge(const AmerOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ACCUMULATION.COMMISSIONBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreAccumulationRater::rateLevyForTerm(const AmerOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ACCUMULATION.LEVYFORTERM", 0.95);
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

double AmerOffshoreAccumulationRater::rateSurchargeByAge(const AmerOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ACCUMULATION.SURCHARGEBYAGE", 1.25);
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

double AmerOffshoreAccumulationRater::rateCommissionForTerm(const AmerOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ACCUMULATION.COMMISSIONFORTERM", 0.85);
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

double AmerOffshoreAccumulationRater::rateBrokerage(const AmerOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ACCUMULATION.BROKERAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreAccumulationRater::rateExcessByAge(const AmerOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ACCUMULATION.EXCESSBYAGE", 1.25);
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

double AmerOffshoreAccumulationRater::rateSurcharge(const AmerOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ACCUMULATION.SURCHARGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreAccumulationRater::rateReserveByAge(const AmerOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ACCUMULATION.RESERVEBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreAccumulationRater::rateDiscountForPeril(const AmerOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ACCUMULATION.DISCOUNTFORPERIL", 0.95);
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

double AmerOffshoreAccumulationRater::rateBrokerageByRoute(const AmerOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ACCUMULATION.BROKERAGEBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreAccumulationRater::rateExcess(const AmerOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ACCUMULATION.EXCESS", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreAccumulationRater::rateDiscountByClass(const AmerOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ACCUMULATION.DISCOUNTBYCLASS", 1.10);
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

double AmerOffshoreAccumulationRater::rateBrokerageByAge(const AmerOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_ACCUMULATION.BROKERAGEBYAGE", 0.95);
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
